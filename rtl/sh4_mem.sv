// Memory-side blocks of the SH-4 core: a simple dual-port RAM, the operand cache and the instruction cache.
// See docs/cpu.md ("caches") for the protocol, the write-through / no-write-allocate semantics and what is not implemented.

// Simple dual-port RAM, synchronous read (old data on a read of the address being written), byte enables.
module sh4_sdp #(
  parameter int AW = 9,
  parameter int DW = 16
) (
  input  logic          clk,
  input  logic [AW-1:0] ra,
  output logic [DW-1:0] rq,
  input  logic          we,
  input  logic [(DW+7)/8-1:0] be,
  input  logic [AW-1:0] wa,
  input  logic [DW-1:0] wd
);
  (* ramstyle = "M10K, no_rw_check" *) logic [DW-1:0] mem [2**AW];
  always_ff @(posedge clk) begin
    for (int i = 0; i < DW; i++) if (we && be[i/8]) mem[wa][i] <= wd[i];
    rq <= mem[ra];
  end
endmodule

// Operand cache: 16 KiB, direct mapped, 32-byte lines (512 lines), write-through, no write-allocate, with a tagged next-line prefetch for main RAM (below).
//   The core presents the address in EX (tag and data are read then) and the result in MEM: m_rdata / m_miss. A miss makes
//   the core flush and re-execute the load once 'hold' drops (the line, or the uncached word, has arrived).
//   Stores are written into the line when it is present and always queued for the bus (8-entry write buffer).
//   Uncached (P2, or CCR.OCE = 0) loads are one bus read of the word, kept in a one-word buffer for the re-executed load.
//   P4: store queues SQ0/SQ1 (E0000000..E3FFFFFF) with the PREF burst, CCR and QACR0/1. The operand cache's address array (F4000000..F4FFFFFF) takes stores (the
//   entry's V bit and tag; Sonic Adventure flushes the cache with it after a GD-ROM DMA); its loads read 0, the data array and the instruction cache's arrays are not
//   implemented (a store to the instruction cache's address array invalidates the whole instruction cache).
//   CCR.ORA = 1: the on-chip RAM, 0x7C000000-0x7FFFFFFF: 8 KB of its own (the real chip takes half of its cache for it), no bus traffic; the
//   word is {addr[13] (CCR.OIX = 0) or addr[25] (OIX = 1), addr[11:2]} (the way Flycast maps it): a disc's license code has its stack there.
module sh4_dcache (
  input  logic        clk,
  input  logic        rst,
  input  logic        oc_inv,         // a pulse from outside: the whole operand cache is invalidated (as a CCR write with OCI), e.g. when a DMA has written the RAM
  // core, EX stage
  input  logic        e_req,
  input  logic        e_st,
  input  logic [31:0] e_addr,
  input  logic        e_regpg,       // e_addr[31:8] == FF0000 (formed fast by the core)
  // core, MEM stage: loads
  input  logic        m_mv,          // a genuine load is in MEM
  input  logic        m_done,        // ... and it completes now
  input  logic        m_last,        // the last micro-op of an instruction commits now
  input  logic        x_flush,       // an exception or interrupt is taken: forget everything pending
  output logic [31:0] m_rdata,
  output logic        m_miss,
  output logic        hold,
  // core, MEM stage: stores and maintenance (qualified by the core: committed this cycle)
  input  logic        w_req,
  input  logic [31:0] w_addr,
  input  logic [31:0] w_data,
  input  logic [3:0]  w_be,
  input  logic [2:0]  w_op,          // 0 store, 1 OCBI, 2 PREF
  output logic        w_full,
  output logic        sq_busy,       // a store-queue burst is pending or running (registered) ...
  output logic        sq_bsel,       // ... and which queue it sends (0: SQ0, 1: SQ1)
  // on-chip registers (CCR, QACR0/1)
  input  logic        creg_we,
  input  logic        creg_re,
  input  logic [31:0] creg_addr,
  input  logic [31:0] creg_wdata,
  output logic [31:0] creg_rdata,
  output logic        ccr_ice,
  output logic        ici_pulse,
  // bus: read channel (line fills of 4 x 64 bits, or one 64-bit beat)
  output logic        rd_req,
  output logic [28:0] rd_addr,
  output logic        rd_burst,
  output logic        rd_pf,          // the request is a prefetch (the arbiter serves an instruction fetch first)
  input  logic        rd_ready,
  input  logic        rd_valid,
  input  logic [63:0] rd_data,
  input  logic        rd_last,
  // bus: write channel (one beat per write, or four beats of a store-queue burst)
  output logic        wr_req,
  output logic [28:0] wr_addr,
  output logic [63:0] wr_data,
  output logic [7:0]  wr_be,
  output logic        wr_burst,
  output logic        wr_last,
  input  logic        wr_ready
);
  // ---------------------------------------------------------------- control registers
  logic [31:0] ccr; logic [4:2] qacr0, qacr1;       // (QACR0/1: only the AREA field, bits 4:2, is kept; the reserved bits read 0)
  logic        ccr_oce;
  assign ccr_oce = ccr[0];
  logic        ccr_ora, ccr_oix;
  assign ccr_ora = ccr[5];
  assign ccr_oix = ccr[7];
  assign ccr_ice = ccr[8];

  // ---------------------------------------------------------------- EX -> MEM address
  logic [31:0] ea_q; logic req_q, st_q;
  always_ff @(posedge clk) begin ea_q <= e_addr; req_q <= e_req; st_q <= e_st; end
  // copies of the MEM-stage address for the loads' decisions (the fits' worst paths of this module were ea_q -> the miss machine's state and ms_a: ea_q fed the tag compare, the
  // address class, three compares of the hazard check, the uncached words' compare, the early fill's compare and the three miss-address registers)
`ifdef SH4_PIPE
  (* preserve *) logic [28:0] ea_c;                 // the hazard / uncached-word compares
`else
  (* preserve *) logic [28:0] ea_c;                 // the hazard / uncached-word / early-fill compares
`endif
  (* preserve *) logic [28:0] ea_m;                 // the miss-address registers' source
  always_ff @(posedge clk) begin ea_c <= e_addr[28:0]; ea_m <= e_addr[28:0]; end

  // region of the access in MEM, decided from the EX address when it is registered
  // The on-chip peripherals' registers (BSC, DMAC, CPG, RTC, INTC, TMU, SCI, SCIF, UBC: 0xFF800000-0xFFFFFFFF) are not
  // in this core: their accesses go out on the bus as uncached accesses to physical 0x1F800000-0x1FFFFFFF, for the system
  // around the core to answer (docs/periph.md). The control registers of the cache block (0xFF00xxxx) stay here.
  wire         e_onchip = (e_addr[31:23] == 9'h1FF);
  wire         e_ocr = ccr_ora && (e_addr[31:26] == 6'b011111);      // 0x7C000000-0x7FFFFFFF with ORA: the on-chip RAM
  logic        p2, p4, cacheable, sel_ocr;
  always_ff @(posedge clk) begin
    p2 <= (e_addr[31:29] == 3'b101);
    p4 <= (e_addr[31:29] == 3'b111) && !e_onchip;
    cacheable <= ccr_oce & (e_addr[31:29] != 3'b101) & (e_addr[31:29] != 3'b111) & ~e_ocr;
    sel_ocr <= e_ocr;
  end
  logic        sel_ev, sel_od, sel_ub;
  always_ff @(posedge clk) begin
    sel_ev <= ccr_oce & (e_addr[31:29] != 3'b101) & (e_addr[31:29] != 3'b111) & ~e_addr[2] & ~e_ocr;
    sel_od <= ccr_oce & (e_addr[31:29] != 3'b101) & (e_addr[31:29] != 3'b111) &  e_addr[2] & ~e_ocr;
    sel_ub <= (((~ccr_oce | (e_addr[31:29] == 3'b101)) & (e_addr[31:29] != 3'b111)) | e_onchip) & ~e_ocr;
  end
  // the on-chip RAM (written in MEM by the commit of a store, read in EX like the cache's arrays)
  logic [31:0] ocr_q;
  logic        w_ocr;


  // ---------------------------------------------------------------- arrays
  typedef enum logic [2:0] {S_IDLE, S_WAIT, S_RD, S_DATA, S_INV} st_t;
  st_t st;
  logic        kind_fill;                   // the running miss is a line fill (else an uncached word)
  logic        oci_pend;                    // a CCR write with OCI waits for the cache to be idle (the sweep starts then; a miss that starts in the same clock or is running must not drop it)
  logic        ocbi_ih;                     // an OCBI invalidates its index: only if the tag hits (the hit is late), or, with D64K, always (an invalidated line that did not match is a refetch, the cache is write-through: the tag RAMs' write enables no longer wait for the four banks' hit)
`ifdef SH4_PIPE
  logic [7:0]  msb_q;                       // D64K: the physical bank of the miss in progress, one-hot, set where ms_a is
`else
  logic [7:0]  msb_q;                       // D64K: the bank (ms_a[IH:14]) of the miss in progress, one-hot, set where ms_a is
`endif
  logic [28:0] ms_a;                        // address of the miss in progress (line fill or uncached word); during the
                                            // CCR.OCI sweep (no miss then) bits 13:5 count the lines
  // 32 KiB, direct mapped (1024 lines: the index is address bits 14:5; the tag keeps bits 28:14, bit 14 being then the index's own)
`ifdef D64K
  localparam int IW = 11;                     // D64K (docs/fps15.md): 64 KiB, direct mapped, 2048 lines (four tag banks of 512; +30 M10K)
`elsif WI_DIW
  localparam int IW = `WI_DIW;                // what-if (docs/fps15.md): 2^(IW+5) bytes operand cache, direct mapped (11: 64 KiB, 12: 128 KiB, 13: 256 KiB)
`elsif WI_BIGD
  localparam int IW = 14;                     // what-if (docs/fps100.md bounds): a 512 KiB operand cache
`else
  localparam int IW = 10;
`endif
  localparam int IH = IW + 4;                 // the index's top address bit
  logic [IW-1:0] fill_idx; logic [14:0] fill_tag; logic [1:0] beat;
`ifdef SH4_PIPE
  // Preserve all nine guest set bits and the full physical tag. Fold
  // only the two extra bank bits of D64K. All table addresses use the
  // same permutation. Physical fill, hazard and bus addresses stay intact.
  function automatic logic [IH:5] cache_index(input logic [28:5] line);
    cache_index = line[IH:5];
`ifdef D64K
    cache_index[14] = line[14] ^ line[20];
    cache_index[15] = line[15] ^ line[18] ^ line[21];
`endif
  endfunction
  function automatic logic [IH:14] cache_bank(input logic [28:5] line);
    logic [IH:5] idx;
    idx = cache_index(line);
    return idx[IH:14];
  endfunction
  wire [IH:5] read_idx = cache_index(e_addr[28:5]);
  wire [IH:5] write_idx = cache_index(w_addr[28:5]);
  logic [IH:14] read_bank_q;
  always_ff @(posedge clk) read_bank_q <= read_idx[IH:14];
  assign fill_idx = cache_index(ms_a[28:5]); assign fill_tag = ms_a[28:14];
`else
  assign fill_idx = ms_a[IH:5]; assign fill_tag = ms_a[28:14];
`endif
  // Prefetch (docs/cpu-perf.md): a demand line fill of main RAM, and the first hit on a line that a prefetch brought, name the next line as a candidate. If the
  // candidate is not in the cache (a second copy of the tag RAM, read at the candidate's address) and the write buffer is empty, the cache reads it too, without
  // stopping the core: loads that hit other lines are served meanwhile; a load that misses waits for the end. The prefetch is best effort: its victim line is
  // invalidated first, and the line is made valid at the end only if nothing happened to it meanwhile (a store or OCBI to the line, a beat lost to a store's
  // write into the data array); otherwise it stays invalid.
  logic        kind_pf;                     // the running line fill is a prefetch
  logic        wb_empty;                    // nothing is waiting to go to the bus (and nothing is committing now): a read may go at once
  logic        pf_v, pf_rdy, pf_bad, pf_invd; logic [28:5] pf_a;
  logic [15:0] tm_q; logic pf_present;
  logic        dm_v; logic [28:0] dm_a;      // a load missed while a prefetch was running: its line is fetched when the prefetch ends (the core keeps waiting)
  assign pf_present = tm_q[15] && (tm_q[14:0] == pf_a[28:14]);

  logic [15:0] tag_q;
  logic        tag_hit;
  // A store that hits writes the data RAM a clock later, from registers (pw_*): the tags' read -> hit -> the data RAM's write enable, address and
  // data in one clock was the worst path of most fits with the 32 KiB cache (a RAM to a RAM, 3 levels and the routing). A load that reads the word in the
  // store's clock or the next is replayed (conflict: lst, pw2); an early fill's beat that arrives in the clock of the write is lost (the line is not
  // made valid), as it was when the store's write took the port in its own clock.
  logic        pw_v, pw2_v;
  logic [28:2] pw_a, pw2_a;
  logic [31:0] pw_d;
  logic [3:0]  pw_be;
  logic        tag_we; logic [IW-1:0] tag_wa; logic [15:0] tag_wd;
  // the tags in two banks of 512 (address bit 14 picks the bank): a store to the address array (entries 0-511, as software sees a
  // 16 KiB cache) writes the line of its tag's bit 14 and invalidates the other line of the pair in the same clock, so a loop that
  // invalidates the array by its entries reaches all 1024 lines
  generate if (IW >= 10 && IW <= 12) begin : g_tb
    localparam int NBK = 1 << (IW - 9);          // tag banks of 512 lines (address bits IH:14 pick the bank)
    logic [15:0] tq [NBK];
    logic [NBK-1:0] we_b, hit_b;
    logic        oaa_w;
    // the bank of the miss in progress, one-hot and registered (ms_a is set when the miss starts and the tag is written many clocks later; ms_a -> compare -> enable was a worst path)
    // (loaded where ms_a is: the sweep (S_INV) writes every bank at the index it counts)
    // the write enable of each bank from the write's own source and the bank bits of its own address (both early), not from the address mux
    wire         fw_we = fill_w && !tw_steal && rd_valid && rd_last && pf_last_ok;
    wire         ms_we = fw_we || st == S_INV || (!fill_w && st != S_INV && pf_inval);
    wire         wa_we = st != S_INV && (fill_w ? ocbi_commit : (pf_late || ocbi_ih));
    always_comb begin
      oaa_w = st_commit && w_oaa && st != S_INV;                  // (the address-array write of the tag write mux below)
      for (int k = 0; k < NBK; k++)
`ifdef SH4_PIPE
        we_b[k] = (ms_we && (msb_q[k] || st == S_INV)) || (wa_we && write_idx[IH:14] == (IW-9)'(k)) || oaa_w;
`else
        we_b[k] = (ms_we && (msb_q[k] || st == S_INV)) || (wa_we && w_addr[IH:14] == (IW-9)'(k)) || oaa_w;
`endif
    end
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && ((|we_b) != tag_we || (!oaa_w && tag_we && st != S_INV && we_b != NBK'(1 << tag_wa[IW-1:9])))) $error("sh4_dcache: the tag banks' write enables disagree with the tag write");
`endif
`ifdef SH4_PIPE
    // an address-array store writes every bank at its entry: the bank its tag selects takes the tag, the others are invalidated
`else
    // an address-array store writes every bank at its entry: the bank its tag's bits IH:14 name takes the tag, the others are invalidated
`endif
    genvar k;
    for (k = 0; k < NBK; k++) begin : g_bank
`ifdef SH4_PIPE
      wire [15:0] wdk = (oaa_w && cache_bank(w_data[28:5]) != (IW-9)'(k)) ? {1'b0, tag_wd[14:0]} : tag_wd;
`else
      wire [15:0] wdk = (oaa_w && w_data[IH:14] != (IW-9)'(k)) ? {1'b0, tag_wd[14:0]} : tag_wd;
`endif
      sh4_sdp #(.AW(9), .DW(16)) tags (.clk, .ra(e_addr[13:5]), .rq(tq[k]), .we(we_b[k]), .be(2'b11), .wa(tag_wa[8:0]), .wd(wdk));
      assign hit_b[k] = tq[k][15] && (tq[k][14:0] == ea_q[28:14]);
    end
    wire [15:0] tq0 = tq[0], tq1 = tq[1];        // (the testbench's probes)
    wire        we0 = we_b[0], we1 = we_b[1];
    // the hit: each bank compared at once, then the address bits pick (the bank mux in front of the compare was a level on the worst paths)
`ifdef SH4_PIPE
    assign tag_q = tq[read_bank_q];
    // Select a bank during the tag read. A single reduction now
    // combines its enable with the independent bank comparisons.
    (* preserve *) logic [NBK-1:0] bank_read_q;
    genvar i;
    for (i = 0; i < NBK; i++) begin : g_read
      always_ff @(posedge clk) bank_read_q[i] <= read_idx[IH:14] == (IW-9)'(i);
    end
    assign tag_hit = |(hit_b & bank_read_q);
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && tag_hit !== hit_b[read_bank_q])
      $error("sh4_dcache: bank selection changed a tag hit");
`endif
`else
    assign tag_q = tq[ea_q[IH:14]];
    assign tag_hit = hit_b[ea_q[IH:14]];
`endif
  end else begin : g_t1
`ifdef SH4_PIPE
    sh4_sdp #(.AW(IW), .DW(16)) tags (.clk, .ra(read_idx), .rq(tag_q), .we(tag_we), .be(2'b11), .wa(tag_wa), .wd(tag_wd));
`else
    sh4_sdp #(.AW(IW), .DW(16)) tags (.clk, .ra(e_addr[IH:5]), .rq(tag_q), .we(tag_we), .be(2'b11), .wa(tag_wa), .wd(tag_wd));
`endif
    assign tag_hit = tag_q[15] && (tag_q[14:0] == ea_q[28:14]);
  end endgenerate
  // a second copy of the tags, read at the prefetch candidate's address (the first one is read at every access's address); and a bit a line: the line came by prefetch and has not been used
`ifdef SH4_PIPE
  sh4_sdp #(.AW(IW), .DW(16)) tags_pf (.clk, .ra(cache_index(pf_a)), .rq(tm_q), .we(tag_we), .be(2'b11), .wa(tag_wa), .wd(tag_wd));
`else
  sh4_sdp #(.AW(IW), .DW(16)) tags_pf (.clk, .ra(pf_a[IH:5]), .rq(tm_q), .we(tag_we), .be(2'b11), .wa(tag_wa), .wd(tag_wd));
`endif
  logic        pfb_q, pfb_we, pfb_wd; logic [IW-1:0] pfb_wa;
`ifdef SH4_PIPE
  sh4_sdp #(.AW(IW), .DW(1)) pfbits (.clk, .ra(read_idx), .rq(pfb_q), .we(pfb_we), .be(1'b1), .wa(pfb_wa), .wd(pfb_wd));
`else
  sh4_sdp #(.AW(IW), .DW(1)) pfbits (.clk, .ra(e_addr[IH:5]), .rq(pfb_q), .we(pfb_we), .be(1'b1), .wa(pfb_wa), .wd(pfb_wd));
`endif

  logic [31:0] ev_q, od_q;
  logic        dw_en_ev, dw_en_od; logic [IW+1:0] dw_wa; logic [31:0] dw_wd_ev, dw_wd_od; logic [3:0] dw_be_ev, dw_be_od;
`ifdef SH4_PIPE
  sh4_sdp #(.AW(IW+2), .DW(32)) data_ev (.clk, .ra({read_idx, e_addr[4:3]}), .rq(ev_q), .we(dw_en_ev), .be(dw_be_ev), .wa(dw_wa), .wd(dw_wd_ev));
  sh4_sdp #(.AW(IW+2), .DW(32)) data_od (.clk, .ra({read_idx, e_addr[4:3]}), .rq(od_q), .we(dw_en_od), .be(dw_be_od), .wa(dw_wa), .wd(dw_wd_od));
`else
  sh4_sdp #(.AW(IW+2), .DW(32)) data_ev (.clk, .ra({e_addr[IH:5], e_addr[4:3]}), .rq(ev_q), .we(dw_en_ev), .be(dw_be_ev), .wa(dw_wa), .wd(dw_wd_ev));
  sh4_sdp #(.AW(IW+2), .DW(32)) data_od (.clk, .ra({e_addr[IH:5], e_addr[4:3]}), .rq(od_q), .we(dw_en_od), .be(dw_be_od), .wa(dw_wa), .wd(dw_wd_od));
`endif


  // ---------------------------------------------------------------- store queues
  typedef enum logic [2:0] {SQ_IDLE, SQ_WAIT, SQ_B0, SQ_B1, SQ_B2, SQ_B3} sq_t;
  sq_t sq_st; logic sq_sel; logic [28:5] sq_dest;

  // ---------------------------------------------------------------- write buffer
`ifdef WF16
  localparam int WFB = 4;                         // WF16 (docs/fps15.md): a write buffer of 16 entries (the stores wait at 13 queued), the store queues behind it
`else
  localparam int WFB = 3;
`endif
  localparam int WFT = (1 << WFB) - 3;            // w_full when this many are queued
  logic [WFB-1:0] wf_w, wf_r; logic [WFB:0] wf_n;
  logic        push, pop;
  // w_full = (wf_n >= 5) | (sq_st != SQ_IDLE), kept as two flags registered with the state they describe (the core's issue
  // decision uses it late in the clock)
  logic        wf_hi, sq_nz;
  assign w_full  = wf_hi | sq_nz;

  // The write buffer and the two store queues share one small RAM (MLAB, asynchronous read): 16 entries, two 32-bit halves.
  //   entries 0-7  : write buffer, lo = data, hi = {0, address[28:2], byte enables}
  //   entries 8-15 : store queue {SQ, line word pair}: lo = even word, hi = odd word (one 64-bit beat of the burst)
  // A write-buffer push and a store-queue write are never in the same cycle (P4 stores are not queued), nor are the two reads
  // (the write buffer is not drained during a store-queue burst).
  // no_rw_check: a read of the entry being written in the same cycle happens only with an empty write buffer (the head is not
  // used then) or for a store-queue store that lands during its own burst; the MLAB write takes effect at the clock edge, so
  // that read still returns the old word, as the flip-flops did.
  (* ramstyle = "MLAB, no_rw_check" *) logic [31:0] bq_lo [2 << WFB];
  (* ramstyle = "MLAB, no_rw_check" *) logic [31:0] bq_hi [2 << WFB];
  logic        bq_we_lo, bq_we_hi; logic [WFB:0] bq_wa, bq_ra; logic [31:0] bq_wd_hi, bq_lo_q, bq_hi_q;
  always_ff @(posedge clk) begin
    if (bq_we_lo) bq_lo[bq_wa] <= w_data;
    if (bq_we_hi) bq_hi[bq_wa] <= bq_wd_hi;
  end
  assign bq_lo_q = bq_lo[bq_ra];
  assign bq_hi_q = bq_hi[bq_ra];

  // ---------------------------------------------------------------- store / maintenance side (MEM)
  logic        st_commit, ocbi_commit, pref_commit, w_p4, w_sq;
  logic        w_cacheable, st_hit, w_oaa, oaa_q;
  assign st_commit   = w_req && (w_op == 3'd0);
  assign ocbi_commit = w_req && (w_op == 3'd1);
  assign pref_commit = w_req && (w_op == 3'd2);
  assign w_p4        = (w_addr[31:29] == 3'b111) && (w_addr[31:23] != 9'h1FF);
  assign w_sq        = (w_addr[31:26] == 6'b111000);
  assign w_oaa       = (w_addr[31:24] == 8'hF4);          // the operand cache's address array (P4, 0xF4000000 + entry * 32): a store sets the entry's V bit (data bit 0)
  assign w_ocr       = ccr_ora && (w_addr[31:26] == 6'b011111);
  assign w_cacheable = ccr_oce && (w_addr[31:29] != 3'b101) && (w_addr[31:29] != 3'b111) && !w_ocr;
  assign st_hit      = w_cacheable && tag_hit;          // (the access in MEM is the one whose tag was read in EX)
  assign push        = st_commit && !w_p4 && !w_ocr;
`ifdef D64K
  assign ocbi_ih     = ocbi_commit;
`else
  assign ocbi_ih     = ocbi_commit && st_hit;
`endif
  sh4_sdp #(.AW(11), .DW(32)) ocram (.clk, .ra({ccr_oix ? e_addr[25] : e_addr[13], e_addr[11:2]}), .rq(ocr_q),
      .we(st_commit && w_ocr), .be(w_be), .wa({ccr_oix ? w_addr[25] : w_addr[13], w_addr[11:2]}), .wd(w_data));
  // write buffer / store queue RAM write port
  assign bq_wa    = w_p4 ? (((WFB+1)'(1) << WFB) | (WFB+1)'(w_addr[5:3])) : (WFB+1)'(wf_w);
  assign bq_wd_hi = w_p4 ? w_data : {1'b0, w_addr[28:2], w_be};
  assign bq_we_lo = !rst && st_commit && (w_sq ? !w_addr[2] : !w_p4);
  assign bq_we_hi = !rst && st_commit && (w_sq ?  w_addr[2] : !w_p4);

  // last store / invalidate seen in MEM: a load right behind it read the arrays before the write landed
  logic        lst_v, lst_line; logic [28:0] lst_a;
  always_ff @(posedge clk) begin
    lst_v <= (st_commit && !w_p4) || (ocbi_commit && st_hit);
    lst_line <= ocbi_commit; lst_a <= w_addr[28:0];
    pw_v <= st_commit && st_hit && !rst; pw_a <= w_addr[28:2]; pw_d <= w_data; pw_be <= w_be;
    pw2_v <= pw_v && !rst; pw2_a <= pw_a;
  end
  logic        conflict;
  always_ff @(posedge clk) oaa_q <= st_commit && w_oaa;
`ifdef SH4_PIPE
`ifndef DC_CONF
  initial $error("SH4_PIPE requires DC_CONF");
`endif
`endif
`ifdef DC_CONF
  // DC_CONF (docs/fps15.md): the three address compares of the conflict check are made a clock ahead, in EX, on the address that ea_c will hold against the registers that lst_a / pw2_a will hold
  // (lst_a <= w_addr, pw2_a <= pw_a: the same registers' inputs): the check in MEM is an AND-OR of registers (ea_c -> the compares -> serve -> the miss machine was a worst path)
`ifdef SH4_PIPE
  // Keep the high fanout low address bits at one LUT after the
  // address adder. Each leaf compares three bits in parallel.
  (* keep *) wire [8:0] cf_last_eq, cf_prev_eq;
  genvar gc; generate for (gc = 0; gc < 9; gc = gc+1) begin : g_cf_eq
    assign cf_last_eq[gc] = (e_addr[2+3*gc +: 3] == w_addr[2+3*gc +: 3]);
    assign cf_prev_eq[gc] = (e_addr[2+3*gc +: 3] == pw_a[2+3*gc +: 3]);
  end endgenerate
  // EX captures [28:20], [19:8], [7:5], [4:2]. At MEM the last
  // store uses all groups and OCBI ignores only the word offset.
  logic [3:0] cf_last_q, cf_prev_q;
`else
  logic cf_l5_q, cf_l2_q, cf_p_q;
`endif
  always_ff @(posedge clk) begin
`ifdef SH4_PIPE
    cf_last_q <= {&cf_last_eq[8:6], &cf_last_eq[5:2], cf_last_eq[1:0]};
    cf_prev_q <= {&cf_prev_eq[8:6], &cf_prev_eq[5:2], cf_prev_eq[1:0]};
`else
    cf_l5_q <= (e_addr[28:5] == w_addr[28:5]);
    cf_l2_q <= (e_addr[28:2] == w_addr[28:2]);
    cf_p_q  <= (e_addr[28:2] == pw_a);
`endif
  end
`ifdef SH4_PIPE
  wire cf_l5_q = &cf_last_q[3:1];
  wire cf_l2_q = &cf_last_q;
  wire cf_p_q  = &cf_prev_q;
`endif
  assign conflict = oaa_q || (lst_v && (lst_line ? cf_l5_q : cf_l2_q)) || (pw2_v && cf_p_q);
`else
  assign conflict = oaa_q || (lst_v && (lst_line ? (lst_a[28:5] == ea_c[28:5]) : (lst_a[28:2] == ea_c[28:2]))) || (pw2_v && pw2_a == ea_c[28:2]);
`endif

  // ---------------------------------------------------------------- loads
`ifdef SH4_PIPE
  // The core retries the faulting micro-op (rp_ipc/rp_step), including in a delay slot.
  // Hold the one outstanding word until that load completes. A subsequent load, even
  // the second half of a MAC from the same address, needs its own external read.
  logic        ub_v, ub_hit, busy, serve, is_p4_ld;
  logic [26:0] ub_addr;
`else
  // uncached words fetched for a load that is being replayed: two entries (an instruction can load twice), forgotten when
  // the instruction commits, so that polling an uncached location reads it every time
  // The entries are used in program order within an instruction: ub_rp counts the uncached loads served since the instruction
  // started (it is cleared when the instruction commits or a load misses), so the data select is a register.
  logic [1:0]  ub_v; logic [26:0] ub_a0, ub_a1; logic [31:0] ub_d0, ub_d1; logic ub_rp, ub_slot, ub_used;
  logic        ub_hit, busy, serve, is_p4_ld;
`endif
  logic [31:0] ub_rd;
`ifdef SH4_PIPE
  assign ub_hit = ub_v && (ub_addr == ea_c[28:2]);
`else
  assign ub_hit  = ub_rp ? (ub_v[1] && ub_a1 == ea_c[28:2]) : (ub_v[0] && ub_a0 == ea_c[28:2]);
  assign ub_rd   = ub_rp ? ub_d1 : ub_d0;
`endif
  assign wb_empty = (wf_n == '0) && (sq_st == SQ_IDLE) && !o_v && !w_req;
  assign busy    = (st != S_IDLE) || oci_pend;
  logic busy_hit;                               // a hit is not served while a demand fill or the invalidation sweep runs (a prefetch leaves the other lines alone)
  assign busy_hit = ((st != S_IDLE) && !kind_pf && !(ef && st == S_DATA)) || oci_pend;   // (an early fill's victim is invalid before its data phase)
  assign is_p4_ld = p4;
`ifdef SH4_PIPE
`ifndef DC_CONF
  initial $error("SH4_PIPE requires DC_CONF");
`endif
  // A full cached store hit writes the physical word from pw_d now.
  // Select that register in parallel with tag lookup. A rejected
  // candidate is already a conflict, so its data cannot retire.
  logic full_main_q;
  wire fwd_word = cacheable && pw_v && full_main_q && cf_l2_q;
  wire fwd_allowed = fwd_word && !busy && !oc_inv && !oaa_q && !(pw2_v && cf_p_q);
  wire fwd_ok = tag_hit && fwd_allowed;
  // Settle the replay decision for both possible tag outcomes before
  // the selected tag RAM returns. Preserve a hit on an early fill even
  // when the tag is absent. A forwarded store still requires a tag hit.
  wire miss_uncached = !ub_hit || busy;
  wire miss_cached_hit = (conflict || (busy_hit && !fill_hit)) && !fwd_allowed;
  (* keep *) wire miss_absent = m_mv && !is_p4_ld &&
      (sel_ocr ? conflict : cacheable ? (conflict || !fill_hit) : miss_uncached);
  (* keep *) wire miss_present = m_mv && !is_p4_ld &&
      (sel_ocr ? conflict : cacheable ? miss_cached_hit : miss_uncached);
`endif
  always_comb begin
    if (is_p4_ld)      serve = 1'b1;
    else if (sel_ocr)  serve = !conflict;
`ifdef SH4_PIPE
    else if (cacheable) serve = (((tag_hit && !busy_hit) || fill_hit) && !conflict) || fwd_ok;
`else
    else if (cacheable) serve = ((tag_hit && !busy_hit) || fill_hit) && !conflict;
`endif
    else               serve = ub_hit && !busy;
    // (zero for P4 addresses other than the cache-block registers, so that the core can OR its own registers in)
`ifdef SH4_PIPE
    m_rdata = ({32{sel_ev && !fwd_word}} & ev_q) | ({32{sel_od && !fwd_word}} & od_q) |
              ({32{fwd_word}} & pw_d) | ({32{sel_ub}} & ub_rd) | ({32{sel_ocr}} & ocr_q) | creg_rdata;
    m_miss  = tag_hit ? miss_present : miss_absent;
`else
    m_rdata = ({32{sel_ev}} & ev_q) | ({32{sel_od}} & od_q) | ({32{sel_ub}} & ub_rd) | ({32{sel_ocr}} & ocr_q) | creg_rdata;
    m_miss  = m_mv && !serve;
`endif
  end
`ifdef SH4_PIPE
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst && (m_miss !== (m_mv && !serve)))
    $error("sh4_dcache: tag arbitration changed load retry");
`endif
`endif
  // Early release of a line fill: when three of the four beats are in, the replayed load is fetched again while the last one arrives (the load needs 8 clocks from
  // here to MEM and the beat 4 clocks; if the line were still busy the load misses again and is replayed once more).
  // Early fill: a demand fill of main RAM asks for the missing beat first (the SDRAM controller wraps the line's beats), runs like a
  // prefetch (its victim invalidated first, made valid at the end only if no store / OCBI touched the line and no beat was lost to a store that wanted
  // the data port) and releases the core as soon as that beat is written: the replayed load is served from the beats already in (fill_hit), hits to
  // other lines are served meanwhile.
  localparam bit EF_EN = 1'b1;
  logic ef, lf;
`ifdef PF_ALL
  assign ef = EF_EN && kind_fill && !kind_pf;                                  // (simulation: the tests' memory is not at 0x0C000000)
`else
  assign ef = EF_EN && kind_fill && !kind_pf && (ms_a[28:26] == 3'b011);    // main RAM only (the SDRAM controller wraps the beats; the video memory does not)
`endif
  assign lf = kind_pf || ef;                  // a fill that runs beside the core
`ifdef SH4_PIPE
  logic [3:0] bin;                            // the beats of the early fill written
`else
  logic [3:0] bin, bin_q;                     // the beats of the early fill written (bin_q: as the load in MEM read the data RAM, in EX)
`endif
  logic fhv, fhv_end;                         // the early fill's beats may be read (not spoiled; until a clock after its end)
`ifdef SH4_PIPE
  // Compare in EX, in short groups to keep the address adder's path short. Sample the beat as the data RAM
  // reads it (a write on this edge is too late). While fhv can be true in MEM, ms_a is still the address
  // sampled in EX: S_RD sets fhv, and the first edge out of S_IDLE after the last beat clears it via fhv_end.
  logic [3:0] fill_eq_q;
  logic fill_beat_q, fill_hit;
  always_ff @(posedge clk) begin
    for (int k = 0; k < 4; k++)
      fill_eq_q[k] <= (ms_a[5+6*k +: 6] == e_addr[5+6*k +: 6]);
    // A load can enter EX while a prefetch is still asking for a
    // grant. Until S_DATA the bitmap belongs to the previous fill.
    fill_beat_q <= (st == S_DATA) && bin[e_addr[4:3]];
  end
  assign fill_hit = fhv && (&fill_eq_q) && fill_beat_q;
`else
  logic fill_hit;
  assign fill_hit = fhv && (ms_a[28:5] == ea_c[28:5]) && bin_q[ea_c[4:3]];
`endif
  logic er;
`ifdef SH4_PIPE
  // The CPU's replay issue register can wake on the very edge that
  // writes the critical beat. A store stealing the RAM write does not
  // produce a valid beat. The normal bin path remains for later retries.
  wire accepting = rd_valid && !pw_v && (beat == ms_a[4:3]);
  assign er = (st == S_DATA) && kind_fill && !kind_pf &&
              (ef ? (bin[ms_a[4:3]] || accepting) : (beat == 2'd3));
`else
  assign er   = (st == S_DATA) && kind_fill && !kind_pf && (ef ? bin[ms_a[4:3]] : (beat == 2'd3));
`endif
  logic dm_drop;                               // the prefetch that ended brought the line the waiting load wants: nothing to fetch
  assign dm_drop = (st == S_IDLE) && pf_last_q && (dm_a[28:5] == pf_last_a);
`ifdef SH4_PIPE
  // A queued load already named the prefetched line. Wait for
  // its own beat in the data RAM, never a neighbouring word pair.
  // As with an early demand, the retry still checks the line in MEM.
  // The first cycle following a miss sets rp_wait. Hold the
  // wake until it can clear that register on the following edge.
  // pf_last_a samples ms_a on every edge. dm_beat qualifies the
  // same S_DATA edge and reuses the normal end-of-fill compare.
  wire dm_same = (dm_a[28:5] == pf_last_a);
  logic dm_beat;
  always_ff @(posedge clk) begin
    dm_beat <= dm_v && (st == S_DATA) && bin[dm_a[4:3]];
  end
  wire resume_pf = kind_pf && st == S_DATA && dm_v && dm_same &&
                   fhv && dm_beat && !oci_pend;
  assign hold = (((busy & ~er) | (dm_v & ~dm_drop)) & ~resume_pf) | (sq_st != SQ_IDLE);   // (a store-queue access replayed by the core waits for the burst too)
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst && resume_pf) begin
    if (!kind_fill || !bin[dm_a[4:3]] || (ms_a[28:5] != dm_a[28:5]) || pf_bad || !pf_invd || (ms_a[28:26] != 3'b011))
      $error("sh4_dcache: invalid prefetch wake");
  end
`endif
`else
  assign hold = (busy & ~er) | (dm_v & ~dm_drop) | (sq_st != SQ_IDLE);   // (a store-queue access replayed by the core waits for the burst too)
`endif
  assign sq_busy = (sq_st != SQ_IDLE);
  assign sq_bsel = sq_sel;

  logic start_fill, start_unc;
`ifdef SH4_PIPE
  // A cache fill already requires !tag_hit and !conflict. Under
  // these conditions neither a tag hit nor store forwarding can
  // supply the load. Keep the remaining checks off the tag path.
  (* keep *) wire fill_eligible = m_mv && !busy && cacheable && !is_p4_ld &&
                                  !sel_ocr && !fill_hit && !conflict;
  assign start_fill = fill_eligible && !tag_hit;
  // For an uncached load outside P4, select the OCR conflict or
  // uncached-buffer hit directly. A tag match cannot affect it.
  assign start_unc  = m_mv && !busy && !cacheable && !is_p4_ld &&
                      (sel_ocr ? conflict : !ub_hit);

  // The demand decision waits for the cache tag. Prepare the deferred
  // load or prefetch address first, then select the demand address in
  // one step. The existing state machine still decides when to write.
  (* keep *) wire [28:0] background_a = dm_v ? dm_a : {pf_a, 5'd0};
  (* keep *) wire demand_req = start_fill | start_unc;
  wire [28:0] next_ms_a = demand_req ? ea_m : background_a;
`else
  assign start_fill = m_mv && !serve && !busy && cacheable && !tag_hit && !conflict;
  assign start_unc  = m_mv && !serve && !busy && !cacheable && !is_p4_ld;
`endif

  // ---------------------------------------------------------------- RAM write ports
  // The tag written by an invalidation (OCBI, the OCI sweep) is not looked at: only its valid bit (0) matters.
  // A prefetch's beat is written unless a store that hit a line wants the data port in the same clock (the store wins and the prefetch is spoiled: it will not be made valid).
  logic trig_b;
  logic fill_w, pf_beat_lost, pf_same, pf_bad_eff, pf_last_ok, other_tag_w, pf_inval, tw_steal;
  assign fill_w = (st == S_DATA) && kind_fill;
  // An OCBI or an address-array store that commits while a fill runs beside the core (early fill, prefetch) takes the tag port: the fill
  // writes its tag only with its last beat, and if that is this clock the fill is not made valid (write-through: a refetch is all it costs).
  // The OCBI invalidates its index whether it hits or not (the hit is late; invalidating a clean line loses nothing). Before this an OCBI in
  // a fill's data phase was lost: the BIOS logo (OCBI, then the vertex through a store queue, then a load of it) read the stale line.
  assign tw_steal = fill_w && (ocbi_commit || (st_commit && w_oaa));
  assign pf_beat_lost = fill_w && rd_valid && pw_v;
  // (an early fill keeps its line through a store to it by the uncached alias: as on the chip, where the fill is over first, the line holds the
  // old words; the beats still to come were read before the store reached the SDRAM, whose controller takes a write only after the whole burst)
  // a store or OCBI to the line being prefetched (by the index alone: one to another line of that index spoils the fill too, which only costs a refetch)
`ifdef SH4_PIPE
  assign pf_same = (st != S_IDLE) && lf && ((st_commit && !w_p4 && (kind_pf || w_cacheable)) || ocbi_commit) && (write_idx == fill_idx);
`else
  assign pf_same = (st != S_IDLE) && lf && ((st_commit && !w_p4 && (kind_pf || w_cacheable)) || ocbi_commit) && (w_addr[IH:5] == ms_a[IH:5]);
`endif
  assign pf_bad_eff = pf_bad || pf_beat_lost || pf_same;
  assign pf_last_ok = !lf || !pf_bad_eff;
  assign other_tag_w = ocbi_ih || (st_commit && w_oaa);
  // A store or OCBI that reads the tags (in EX) before a prefetch's last beat and commits (in MEM) right after it, to that line, saw it invalid: it updated nothing, so the line is
  // invalidated again in that clock.
  logic pf_last_q, pf_last_k; logic [28:5] pf_last_a; logic pf_late;
`ifdef SH4_PIPE
  assign pf_late = pf_last_q && ((st_commit && !w_p4 && (pf_last_k || w_cacheable)) || ocbi_commit) && (write_idx == cache_index(pf_last_a));   // (index alone: the cache is write-through, invalidating a clean line loses nothing)
  // Keep the store's tag check clear of fills and address-array
  // changes. A store that follows a tag write can see the old tag.
  // pw_v already qualifies store, cacheability, hit and reset.
  always_ff @(posedge clk)
    full_main_q <= (&w_be) && (w_addr[28:26] == 3'b011) && !busy &&
                   !pf_last_q && !oaa_q && !lst_line;
`else
  assign pf_late = pf_last_q && ((st_commit && !w_p4 && (pf_last_k || w_cacheable)) || ocbi_commit) && (w_addr[IH:5] == pf_last_a[IH:5]);   // (index alone: the cache is write-through, invalidating a clean line loses nothing)
`endif
  assign pf_inval = (st == S_RD) && lf && !pf_invd && !other_tag_w;         // the victim of the prefetch is invalidated first
`ifdef SH4_PIPE
  // The only alternate source of tag data is a committed write to
  // the operand cache address array. Select it alongside port arbitration.
  wire tag_store = st_commit && w_oaa && st != S_INV;
  assign tag_wd = tag_store ? {w_data[0], w_data[28:14]} : {fill_w && !tw_steal, fill_tag};
`endif
  always_comb begin
`ifdef SH4_PIPE
    tag_we = 1'b0; tag_wa = ((fill_w && !tw_steal) || st == S_INV || pf_inval) ? fill_idx : write_idx;   // (pf_late: the store's line is w_addr's)
    dw_en_ev = 1'b0; dw_en_od = 1'b0; dw_wa = {cache_index(pw_a[28:5]), pw_a[4:3]};
`else
    tag_we = 1'b0; tag_wa = ((fill_w && !tw_steal) || st == S_INV || pf_inval) ? ms_a[IH:5] : w_addr[IH:5]; tag_wd = {fill_w && !tw_steal, fill_tag};   // (pf_late: the store's line is w_addr's)
    dw_en_ev = 1'b0; dw_en_od = 1'b0; dw_wa = {pw_a[IH:5], pw_a[4:3]};
`endif
    dw_wd_ev = pw_d; dw_wd_od = pw_d; dw_be_ev = pw_be; dw_be_od = pw_be;
`ifdef SH4_PIPE
    pfb_we = 1'b0; pfb_wa = {read_bank_q, ea_q[13:5]}; pfb_wd = 1'b0;
`else
    pfb_we = 1'b0; pfb_wa = ea_q[IH:5]; pfb_wd = 1'b0;
`endif
    // the data port: a fill's beat, or the write of a store that hit in the clock before (it wins: the beat is lost, pf_beat_lost)
    if (fill_w && !pw_v) begin
      dw_wa = {fill_idx, beat}; dw_wd_ev = rd_data[31:0]; dw_wd_od = rd_data[63:32]; dw_be_ev = 4'hF; dw_be_od = 4'hF;
      dw_en_ev = rd_valid; dw_en_od = rd_valid;
    end else if (pw_v) begin dw_en_ev = ~pw_a[2]; dw_en_od = pw_a[2]; end
    // the tag port (a store that hits does not use it)
    if (tw_steal) begin
      tag_we = 1'b1;
`ifndef SH4_PIPE
      if (st_commit) tag_wd = {w_data[0], w_data[28:14]};
`endif
    end else if (fill_w) begin
      tag_we = rd_valid && rd_last && pf_last_ok;
      if (rd_valid && rd_last) begin pfb_we = 1'b1; pfb_wa = fill_idx; pfb_wd = kind_pf && pf_last_ok; end         // (a line filled by a demand miss is not a prefetched one)
    end else if (st == S_INV) begin
      tag_we = 1'b1;
    end else begin
`ifdef SH4_PIPE
      if (pf_inval || pf_late) tag_we = 1'b1;                       // (the victim of a prefetch, no other tag write in this clock; a prefetched line that a store or OCBI missed)
`else
      if (pf_inval || pf_late) begin tag_we = 1'b1; tag_wd[15] = 1'b0; end                       // (the victim of a prefetch, no other tag write in this clock; a prefetched line that a store or OCBI missed)
`endif
      if (ocbi_ih) tag_we = 1'b1;
`ifdef SH4_PIPE
      if (st_commit && w_oaa) tag_we = 1'b1;   // (the entry's tag is written too, as the real array does)
`else
      if (st_commit && w_oaa) begin tag_we = 1'b1; tag_wd = {w_data[0], w_data[28:14]}; end   // (the entry's tag is written too, as the real array does)
`endif
    end
    // the first hit on a prefetched line clears its bit (not in a clock where a fill ends)
`ifdef SH4_PIPE
    if (!pfb_we && trig_b) begin pfb_we = 1'b1; pfb_wa = {read_bank_q, ea_q[13:5]}; pfb_wd = 1'b0; end
`else
    if (!pfb_we && trig_b) begin pfb_we = 1'b1; pfb_wa = ea_q[IH:5]; pfb_wd = 1'b0; end
`endif
  end
  // the first use of a prefetched line (main RAM only)
`ifdef PF_ALL
  localparam bit PF_ANY = 1'b1;                 // (simulation: the tests' memory is not at 0x0C000000)
`else
  localparam bit PF_ANY = 1'b0;
`endif
`ifdef PF_NEXT
  localparam bit PF_EN = 1'b1;                  // next-line prefetch on a miss (fps100: docs/fps100.md)
`else
  localparam bit PF_EN = 1'b0;                  // no next-line prefetch (area: docs/cpu-perf.md, merge section)
`endif
  // The game's own PREF @Rn of a cacheable main-RAM address names the line as the prefetch candidate (the machinery of the next-line prefetch, which the release leaves off:
  // the release has only this trigger; without the macro PREF it is gone too)

  assign trig_b = PF_EN && m_mv && serve && cacheable && tag_hit && pfb_q && (PF_ANY || ea_q[28:26] == 3'b011);
`ifdef SH4_PIPE

  // On a cached main-RAM hit in the last sixteen bytes, try one following
  // line. Do not cross a 4 KiB page or displace a pending PREF request.
  wire near_end = ea_q[4] && !(&ea_q[11:5]);
  wire stream_hint = !PF_EN && !pf_v && !busy && m_mv && !miss_present && tag_hit &&
                     cacheable && !is_p4_ld && !sel_ocr && ea_q[28:26] == 3'b011 && near_end;
`endif


  // ---------------------------------------------------------------- bus
  logic [1:0] sq_k;
  always_comb
    case (sq_st)
      SQ_B0: sq_k = 2'd0; SQ_B1: sq_k = 2'd1; SQ_B2: sq_k = 2'd2; default: sq_k = 2'd3;
    endcase
  logic sq_active;  assign sq_active = (sq_st >= SQ_B0);
  assign bq_ra = sq_active ? (((WFB+1)'(1) << WFB) | (WFB+1)'({sq_sel, sq_k})) : (WFB+1)'(wf_r);
  // the write channel is registered: a candidate beat (store-queue burst or the head of the write buffer) is loaded into the
  // output register when it is free or being accepted
  logic        c_v, c_burst, c_last; logic [28:0] c_addr; logic [63:0] c_data; logic [7:0] c_be;
  logic        o_v, o_burst, o_last; logic [28:0] o_addr; logic [63:0] o_data; logic [7:0] o_be;
  logic        load_o, take;
  always_comb begin
`ifdef SH4_PIPE
    // The arbiter returns data at least one clock after a grant. A demand
    // can request on the victim tag write itself when no store, OCBI or
    // PREF can take the port. Keep background fetches on their old schedule.
    rd_req   = (st == S_RD) && (!lf || pf_invd || (ef && !w_req));
`else
    rd_req   = (st == S_RD) && (!lf || pf_invd);                       // (a prefetch or an early fill asks once its victim is invalidated)
`endif
    rd_pf    = kind_pf;
    rd_addr  = {ms_a[28:5], kind_fill ? (ef ? {ms_a[4:3], 1'b0} : 3'd0) : ms_a[4:2], 2'd0};      // (bit 2: the half wanted of a single read; an early fill: the beat wanted first)
    rd_burst = kind_fill;
    if (sq_active) begin
      c_v = 1'b1; c_addr = {sq_dest, sq_k, 3'b000}; c_data = {bq_hi_q, bq_lo_q}; c_be = 8'hFF; c_burst = 1'b1; c_last = (sq_st == SQ_B3);
    end else begin
      c_v     = (wf_n != '0) && (sq_st == SQ_IDLE || sq_st == SQ_WAIT);
      c_addr  = {bq_hi_q[30:5], 3'b000};
      c_data  = {bq_lo_q, bq_lo_q};
      c_be    = bq_hi_q[4] ? {bq_hi_q[3:0], 4'h0} : {4'h0, bq_hi_q[3:0]};
      c_burst = 1'b0; c_last = 1'b1;
    end
  end
  assign load_o  = ~o_v | wr_ready;
  assign take    = c_v & load_o;
  assign pop     = take & ~sq_active;
  assign wr_req = o_v; assign wr_addr = o_addr; assign wr_data = o_data; assign wr_be = o_be; assign wr_burst = o_burst; assign wr_last = o_last;
  always_ff @(posedge clk) begin
    if (rst) o_v <= 1'b0;
    else if (load_o) begin
      o_v <= c_v; o_addr <= c_addr; o_data <= c_data; o_be <= c_be; o_burst <= c_burst; o_last <= c_last;
    end
  end

`ifdef SH4_PIPE
  // The tag arrives after the write buffer and queued-request decisions.
  // Prepare both outcomes in parallel. State enables are mutually exclusive.
  wire idle_sweep = oci_pend && !(creg_we && creg_addr == 32'hFF00001C);
  wire idle_pref = pf_v && pf_rdy && !oci_pend && wf_n == '0 && sq_st == SQ_IDLE && !o_v && !pf_present && !w_req && (PF_ANY || pf_a[28:26] == 3'b011);
  (* keep *) wire wait_fill = !idle_sweep && !wb_empty;
  (* keep *) wire wait_other = !idle_sweep && (start_unc ? !wb_empty : (dm_v && !dm_drop));
  (* keep *) wire read_fill = !idle_sweep && wb_empty;
  (* keep *) wire read_other = !idle_sweep && (start_unc ? wb_empty : (!dm_v && idle_pref));
  (* keep *) wire idle_to_wait = start_fill ? wait_fill : wait_other;
  (* keep *) wire idle_to_read = start_fill ? read_fill : read_other;

`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst && rd_req && lf && !pf_invd) begin
    if (!pf_inval || !tag_we || tag_wa != fill_idx || tag_wd[15] || !ef || rd_valid)
      $error("SH4 demand issued without reserved victim tag port");
  end
`endif
`endif
  // ---------------------------------------------------------------- registers
  always_ff @(posedge clk) begin
    ici_pulse <= 1'b0;
    if (rst) begin
      st <= S_IDLE; oci_pend <= 1'b0; ccr <= 32'd0; qacr0 <= 3'd0; qacr1 <= 3'd0; wf_w <= '0; wf_r <= '0; wf_n <= '0;
`ifdef SH4_PIPE
      ub_v <= 1'b0; sq_st <= SQ_IDLE; kind_fill <= 1'b0; beat <= 2'd0;
`else
      ub_v <= 2'b00; ub_rp <= 1'b0; ub_slot <= 1'b0; ub_used <= 1'b0; sq_st <= SQ_IDLE; kind_fill <= 1'b0; beat <= 2'd0;
`endif
      fhv <= 1'b0; bin <= 4'd0; wf_hi <= 1'b0; sq_nz <= 1'b0; kind_pf <= 1'b0; pf_v <= 1'b0; pf_rdy <= 1'b0; pf_bad <= 1'b0; pf_invd <= 1'b0; pf_last_q <= 1'b0; dm_v <= 1'b0;
    end else begin
      // write buffer
      if (push) wf_w <= wf_w + 1'b1;
      if (pop)  wf_r <= wf_r + 1'b1;
      wf_n <= wf_n + (WFB+1)'(push) - (WFB+1)'(pop);
      wf_hi <= (push & ~pop) ? (wf_n >= (WFT - 1)) : (pop & ~push) ? (wf_n >= (WFT + 1)) : (wf_n >= WFT);
`ifdef SH4_PIPE
      // A replayed branch can retire before its slot. Only consumption of the
      // load, a store or a flush can discard the pending result.
      if (m_done || st_commit || x_flush) ub_v <= 1'b0;
`else
      // stores clear the uncached word buffer (it may hold the word being written)
      if (st_commit) ub_v <= 2'b00;
`endif
      if (oc_inv) oci_pend <= 1'b1;
      // the instruction cache's address array (0xF0000000-0xF0FFFFFF): a store (a program invalidating code it loaded, entry by entry) invalidates the
      // whole instruction cache (its entries and tags are not built; stores that come in a loop are taken by the one sweep, or one more after it)
      if (st_commit && w_addr[31:24] == 8'hF0) ici_pulse <= 1'b1;
      // control registers
      if (creg_we) begin
        if (creg_addr == 32'hFF00001C) begin
          ccr <= creg_wdata & 32'h0000B3A7;               // OCI and ICI are commands, not stored
          if (creg_wdata[3]) oci_pend <= 1'b1;
          if (creg_wdata[11]) ici_pulse <= 1'b1;
        end
        if (creg_addr == 32'hFF000038) qacr0 <= creg_wdata[4:2];
        if (creg_addr == 32'hFF00003C) qacr1 <= creg_wdata[4:2];
      end
`ifndef SH4_PIPE
      // The words are forgotten when the instruction that used them commits (a replay starts at a delay slot's branch, whose own
      // commit must not wipe them), and when an exception or interrupt is taken.
      if (m_mv && sel_ub && !is_p4_ld && serve) ub_used <= 1'b1;
      if (m_miss) begin ub_rp <= 1'b0; ub_used <= 1'b0; end                 // the instruction restarts; its words stay
      else if (m_mv && sel_ub && !is_p4_ld) ub_rp <= 1'b1;               // (a second load of the instruction uses entry 1)
      if (m_last) begin
        ub_rp <= 1'b0; ub_used <= 1'b0;
        if (ub_used || (m_mv && sel_ub && serve)) ub_v <= 2'b00;
      end
      if (x_flush) begin ub_v <= 2'b00; ub_rp <= 1'b0; ub_used <= 1'b0; end
`endif
      // store-queue burst
      case (sq_st)
        SQ_IDLE: if (pref_commit && w_sq) begin
          sq_sel <= w_addr[5]; sq_dest <= {(w_addr[5] ? qacr1 : qacr0), w_addr[25:5]}; sq_st <= SQ_WAIT;
        end
        SQ_WAIT: if (wf_n == '0 && !o_v) sq_st <= SQ_B0;
        SQ_B0: if (take) sq_st <= SQ_B1;
        SQ_B1: if (take) sq_st <= SQ_B2;
        SQ_B2: if (take) sq_st <= SQ_B3;
        SQ_B3: if (take) sq_st <= SQ_IDLE;
        default: sq_st <= SQ_IDLE;
      endcase
      case (sq_st)
        SQ_IDLE: sq_nz <= pref_commit && w_sq;
        SQ_B3:   sq_nz <= ~take;
        SQ_WAIT, SQ_B0, SQ_B1, SQ_B2: sq_nz <= 1'b1;
        default: sq_nz <= 1'b0;
      endcase
      // prefetch bookkeeping
`ifdef SH4_PIPE
      // The synchronous prefetch tag port cannot see a fill committed
      // on the same edge. Wait for a clean read after a tag write. This
      // also avoids relying on mixed-port read-during-write data.
      pf_rdy <= pf_v && !tag_we;
`else
      pf_rdy <= pf_v;
`endif
      pf_last_q <= fill_w && lf && rd_valid && rd_last && pf_last_ok; pf_last_a <= ms_a[28:5]; pf_last_k <= kind_pf;
      if (pf_v && pf_rdy && pf_present) pf_v <= 1'b0;                                                   // (the candidate is in the cache already)
      if (lf && st != S_IDLE && (pf_same || pf_beat_lost)) pf_bad <= 1'b1;
      // the early fill's beats
`ifdef SH4_PIPE
      fhv_end <= fill_w && rd_valid && rd_last;
`else
      bin_q <= bin; fhv_end <= fill_w && rd_valid && rd_last;
`endif
      if (fill_w && rd_valid && !pw_v) bin[beat] <= 1'b1;
`ifdef SH4_PIPE
      if (fhv_end || (lf && st != S_IDLE && (pf_same || pf_beat_lost)) ||
          (kind_pf && (oc_inv || oci_pend))) fhv <= 1'b0;
      if (resume_pf) dm_v <= 1'b0;
`else
      if (fhv_end || (lf && st != S_IDLE && (pf_same || pf_beat_lost))) fhv <= 1'b0;
`endif
      if (!dm_v) dm_a <= ea_m;                                                       // (the address follows the load in MEM until one is queued: no tag compare in its enable; dm_a is looked at only while dm_v is set)
`ifdef SH4_PIPE
      if (miss_absent && cacheable && !tag_hit && !conflict && kind_pf && st != S_IDLE && !dm_v) dm_v <= 1'b1;
      // Preload the next address on a possible hint while the slot
      // is empty. Tag checks still qualify pf_v. The first tag read
      // after acceptance is discarded, as on an explicit PREF.
      if (!PF_EN && !pf_v && m_mv && near_end)
        pf_a <= {ea_q[28:12], ea_q[11:5] + 7'd1};
      if (stream_hint) begin
        pf_v <= 1'b1;
        pf_rdy <= 1'b0;
      end
`else
      if (m_miss && cacheable && !tag_hit && !conflict && kind_pf && st != S_IDLE && !dm_v) dm_v <= 1'b1;
`endif
      if (trig_b) begin pf_v <= 1'b1; pf_a <= ea_q[28:5] + 24'd1; pf_rdy <= 1'b0; end                      // (the first use of a prefetched line)
`ifdef PREF
      if (pref_commit && !w_sq && !w_p4 && w_cacheable && (PF_ANY || w_addr[28:26] == 3'b011)) begin pf_v <= 1'b1; pf_a <= w_addr[28:5]; pf_rdy <= 1'b0; end   // (the game's PREF of a cacheable line)
`endif
      // miss machine
      case (st)
        S_IDLE: begin
`ifdef SH4_PIPE
          if (idle_to_wait) st <= S_WAIT;
          else if (idle_to_read) st <= S_RD;
          else if (idle_sweep) st <= S_INV;
          if (idle_sweep) begin ms_a[IH:5] <= '0; oci_pend <= 1'b0; end
          else if (start_fill) begin kind_fill <= 1'b1; ms_a <= next_ms_a; msb_q <= 8'b00000001 << cache_bank(ea_m[28:5]); pf_bad <= 1'b0; pf_invd <= 1'b0; end
          else if (start_unc) begin kind_fill <= 1'b0; ms_a <= next_ms_a; msb_q <= 8'b00000001 << cache_bank(ea_m[28:5]); end
`else
          if (oci_pend && !(creg_we && creg_addr == 32'hFF00001C)) begin st <= S_INV; ms_a[IH:5] <= '0; oci_pend <= 1'b0; end
          else if (start_fill) begin st <= wb_empty ? S_RD : S_WAIT; kind_fill <= 1'b1; ms_a <= ea_m; msb_q <= 8'b00000001 << ea_m[IH:14]; pf_bad <= 1'b0; pf_invd <= 1'b0; end
          else if (start_unc) begin st <= wb_empty ? S_RD : S_WAIT; kind_fill <= 1'b0; ms_a <= ea_m; msb_q <= 8'b00000001 << ea_m[IH:14]; ub_slot <= ub_rp; end
`endif
          else if (dm_v) begin
            dm_v <= 1'b0;
`ifdef SH4_PIPE
            if (!dm_drop) begin kind_fill <= 1'b1; ms_a <= next_ms_a; msb_q <= 8'b00000001 << cache_bank(dm_a[28:5]); pf_bad <= 1'b0; pf_invd <= 1'b0; end      // (the line that the prefetch brought needs no fetch; this fill starts clean: with the previous prefetch's pf_invd still set its victim was never invalidated and the beats of the line went under the old line's valid tag)
`else
            if (!dm_drop) begin st <= S_WAIT; kind_fill <= 1'b1; ms_a <= dm_a; msb_q <= 8'b00000001 << dm_a[IH:14]; pf_bad <= 1'b0; pf_invd <= 1'b0; end      // (the line that the prefetch brought needs no fetch; this fill starts clean: with the previous prefetch's pf_invd still set its victim was never invalidated and the beats of the line went under the old line's valid tag)
`endif
          end
`ifdef SH4_PIPE
          else if (idle_pref) begin
            kind_fill <= 1'b1; kind_pf <= 1'b1; ms_a <= next_ms_a; msb_q <= 8'b00000001 << cache_bank(pf_a[28:5]); pf_v <= 1'b0; pf_rdy <= 1'b0; pf_bad <= 1'b0; pf_invd <= 1'b0;
`else
          else if (pf_v && pf_rdy && !oci_pend && wf_n == '0 && sq_st == SQ_IDLE && !o_v && !pf_present && !w_req && (PF_ANY || pf_a[28:26] == 3'b011)) begin
            st <= S_RD; kind_fill <= 1'b1; kind_pf <= 1'b1; ms_a <= {pf_a, 5'd0}; msb_q <= 8'b00000001 << pf_a[IH:14]; pf_v <= 1'b0; pf_rdy <= 1'b0; pf_bad <= 1'b0; pf_invd <= 1'b0;
`endif
          end
        end
        S_WAIT: if (wf_n == '0 && sq_st == SQ_IDLE && !o_v) st <= S_RD;
`ifdef SH4_PIPE
        S_RD: begin
          if (pf_inval) pf_invd <= 1'b1;
          if (rd_req && rd_ready) begin st <= S_DATA; beat <= ef ? ms_a[4:3] : 2'd0; bin <= 4'd0;
            // PREF invalidated its victim before requesting the bus.
            // Keep any intervening store, lost beat or invalidation fatal.
            fhv <= ef || (kind_pf && ms_a[28:26] == 3'b011 &&
                          !pf_bad_eff && !oci_pend && !oc_inv);
          end
        end
`else
        S_RD:   if (pf_inval) pf_invd <= 1'b1;
                else if (rd_req && rd_ready) begin st <= S_DATA; beat <= ef ? ms_a[4:3] : 2'd0; bin <= 4'd0; fhv <= ef; end
`endif
        S_DATA: if (rd_valid) begin
          if (kind_fill) begin
            beat <= beat + 2'd1;
            if (rd_last) begin
              st <= S_IDLE; kind_pf <= 1'b0;
              // a demand fill of main RAM names the next line
              if (PF_EN && !kind_pf && (PF_ANY || ms_a[28:26] == 3'b011)) begin pf_v <= 1'b1; pf_a <= ms_a[28:5] + 24'd1; pf_rdy <= 1'b0; end
            end
          end
          else begin
`ifdef SH4_PIPE
            ub_rd <= ms_a[2] ? rd_data[63:32] : rd_data[31:0];
            ub_addr <= ms_a[28:2];
            ub_v <= !x_flush; st <= S_IDLE;
`else
            if (ub_slot) begin ub_d1 <= ms_a[2] ? rd_data[63:32] : rd_data[31:0]; ub_a1 <= ms_a[28:2]; end
            else         begin ub_d0 <= ms_a[2] ? rd_data[63:32] : rd_data[31:0]; ub_a0 <= ms_a[28:2]; end
            ub_v[ub_slot] <= 1'b1; st <= S_IDLE;
`endif
          end
        end
        S_INV: begin
          ms_a[IH:5] <= ms_a[IH:5] + 1'b1;
          if (&ms_a[IH:5]) st <= S_IDLE;
        end
        default: st <= S_IDLE;
      endcase
    end
  end

  // register read in MEM: the selects are decoded from the EX address and registered (creg_addr is that address, registered)
  logic rs_ccr, rs_qa0, rs_qa1;
  always_ff @(posedge clk) begin
    rs_ccr <= e_regpg && (e_addr[7:2] == 6'h07);
    rs_qa0 <= e_regpg && (e_addr[7:2] == 6'h0E);
    rs_qa1 <= e_regpg && (e_addr[7:2] == 6'h0F);
  end
  assign creg_rdata = ({32{rs_ccr}} & ccr) | ({32{rs_qa0}} & {27'd0, qacr0, 2'd0}) | ({32{rs_qa1}} & {27'd0, qacr1, 2'd0});
`ifdef VERILATOR
  int iaa_n = 0;
  always_ff @(posedge clk) if (st_commit && w_addr[31:24] == 8'hF0) begin iaa_n <= iaa_n + 1; if (iaa_n < 8 || iaa_n % 256 == 0) $display("IAA store %0d: %h data %h", iaa_n, w_addr, w_data); end
`endif
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst && w_full != ((wf_n >= WFT) | (sq_st != SQ_IDLE))) $error("w_full flags disagree with the state");
`endif
endmodule

// Instruction cache: IWAYS ways of 2^ISETB sets of 32-byte lines (default 2 ways x 128 sets = 8 KiB; IWAYS = 1, ISETB = 8 is the earlier direct-mapped 8 KiB), LRU for two
// ways (one bit a set: the way used last), an invalid way is filled first. One request is handled at a time (accepted every second cycle at best, 8 bytes each).
// Uncached fetch (P2, or CCR.ICE = 0) is one 64-bit bus read per request. Why two ways: Sonic's code has pairs of routines 320 KiB apart that call each
// other and share sets (docs/cpu-perf.md 1.3): 8 KiB two-way has 46 % of the misses of 8 KiB direct mapped for the same RAM.
module sh4_icache #(
  parameter int IWAYS = 2,
  parameter int ISETB = 7,
  parameter bit IHASH = 1'b0,                     // the set's top five bits XOR the five address bits above the index (pairs of routines
                                                  // a multiple of the cache's size apart, which call each other, no longer share a set)
  parameter int TGW = 3                           // width of the request's tag (passed through to the answer)
) (
  input  logic        clk,
  input  logic        rst,
  input  logic        ice,
  input  logic        ici,
  // core
  input  logic        if_req,
`ifdef SH4_PIPE
  input  logic        if_redirect,              // the core discards the previous lookup
`endif
  input  logic [31:0] if_addr,
  input  logic [4:0]  if_hx,                      // with IHASH: the index's top five bits of if_addr, hashed (formed by the core before its address select)
  input  logic [TGW-1:0] if_tag,
  output logic        if_ready,
  output logic        if_rvalid,
`ifdef SH4_PIPE
  output logic [15:0] if_half0, if_half1,
  output logic        if_second,
`endif
  output logic [63:0] if_rdata,
  output logic [TGW-1:0] if_rtag,
  // bus read channel
  output logic        rd_req,
  output logic [28:0] rd_addr,
  output logic        rd_burst,
  input  logic        rd_ready,
  input  logic        rd_valid,
  input  logic [63:0] rd_data,
  input  logic        rd_last
);
  localparam int TW = 24 - ISETB;                 // tag bits: address bits 28 .. ISETB + 5
`ifdef SH4_PIPE
  typedef enum logic [2:0] {S_IDLE, S_RD, S_DATA, S_RE, S_RESP, S_INV, S_PW
                          , S_LOOK
                         } st_t;
`else
  typedef enum logic [2:0] {S_IDLE, S_RD, S_DATA, S_RE, S_RESP, S_INV, S_PW} st_t;
`endif
  st_t st;
  logic        a_v; logic [31:0] a_addr; logic [TGW-1:0] a_tag;
  logic        a_cacheable, a_fill;
`ifdef SH4_PIPE
  // Preserve the 1024-cycle invalidation sweep, one line per clock.
  // This keeps boot, interrupt and bus arbitration timing unchanged on ICI.
  localparam int INV_W = ISETB + (IWAYS == 2 ? 1 : 0);
  logic [INV_W-1:0] inv_cnt; logic [1:0] beat; logic [63:0] ubuf; logic ici_pend;
`else
  logic [ISETB-1:0] inv_cnt; logic [1:0] beat; logic [63:0] ubuf; logic ici_pend;
`endif
  logic        fill_way;                          // the way being filled (IWAYS = 2), and the one read back in S_RESP
`ifdef IC_PF
  // IC_PF (docs/fps15.md): next-line prefetch for main RAM (IWAYS = 1): a demand fill, and the first hit on a prefetched line, name the line IC_PFD lines on as a candidate; if it is not in the
  // cache (a second copy of the tags) its victim is invalidated and it is read beside the fetch: hits are served meanwhile, a miss waits for the end (S_PW), then looks again (chk).
 `ifndef IC_PFD
  `define IC_PFD 1
 `endif
  typedef enum logic [2:0] {P_IDLE, P_CHK, P_INV, P_RD, P_DATA} pst_t;
  pst_t        pst;
  logic        pf_v;  logic [28:5] pf_a;  logic [1:0] pf_beat;
  logic        pf_busy;  assign pf_busy = (pst != P_IDLE);
  logic        chk, pw_unc;                       // S_RESP after a wait: look at the tags first; the waiting miss is an uncached one
  logic [TW:0] pf_tq;  logic pfb_q, pfb_we, pfb_wd;  logic [ISETB-1:0] pfb_wa;
  wire [ISETB-1:0] pf_ix;
`ifdef PF_ALL
  localparam bit IPF_ANY = 1'b1;                  // (simulation: the tests' memory is not at 0x0C000000)
`else
  localparam bit IPF_ANY = 1'b0;
`endif
`ifdef VERILATOR
  longint n_pf_start = 0, n_pf_wait = 0, n_pf_hit = 0;
  final if ($test$plusargs("btbstats")) $display("IC_PF: %0d prefetches started, %0d demand misses that waited for one, %0d first hits on a prefetched line", n_pf_start, n_pf_wait, n_pf_hit);
`endif
`endif
`ifdef IC_EF
  // IC_EF (docs/fps15.md): the fill of a main-RAM line asks for the missing 8 bytes first (the SDRAM controller wraps the line's beats, as for the operand cache's early fill) and answers
  // the fetch from the first beat (written into the data RAM, read back, a clock later) while the other three come in; the next request waits for the end of the fill as before
`ifdef SH4_PIPE
  wire         efi = a_fill && (a_addr[28:26] == 3'b011);
`else
  wire         efi = a_fill && (a_addr[28:26] == 3'b011) && (IWAYS == 1);
`endif
  logic [1:0]  er;                                // the early answer: 0 none, 1 the first beat is written, the RAM is read, 2 the answer is on the bus, 3 answered
`endif

`ifdef SH4_PIPE
`ifndef IC_EF
  initial $error("SH4_PIPE requires IC_EF");
`endif
`ifdef IC_PF
  initial $error("SH4_PIPE cannot be used with IC_PF");
`endif
  // The fill owns its address until the last beat. The ordinary request
  // register can then accept a subsequent fetch without gating if_ready
  // on the redirect target. Only an exact match may use a returning beat.
  logic [28:3] fill_addr;
  logic stream, answer;
  wire [1:0] slot = fill_addr[4:3] + beat;
  wire same_line = a_cacheable && a_addr[28:5] == fill_addr[28:5];
  wire deliver = a_v && (beat == 2'd0 || (same_line && a_addr[4:3] == slot));
  wire reread = st == S_RE || st == S_LOOK;
`endif
  logic [31:0] ra_addr;
`ifdef IC_EF
`ifdef SH4_PIPE
  assign ra_addr = (reread || er == 2'd1) ? a_addr : if_addr;
`else
  assign ra_addr = (st == S_RE || er == 2'd1) ? a_addr : if_addr;
`endif
`else
  assign ra_addr = (st == S_RE) ? a_addr : if_addr;
`endif
  function automatic logic [ISETB-1:0] ix(input logic [31:0] a);
    ix = a[ISETB+4:5];
    if (IHASH) ix[ISETB-1 -: 5] = a[ISETB+4 -: 5] ^ a[ISETB+9 -: 5];
  endfunction
  wire [ISETB-1:0] a_ix = ix(a_addr);
  logic [ISETB-1:0] ra_ix;
  always_comb begin
    ra_ix = ix(ra_addr);
`ifdef IC_EF
`ifdef SH4_PIPE
    if (IHASH && !reread && er != 2'd1) ra_ix[ISETB-1 -: 5] = if_hx;
`else
    if (IHASH && st != S_RE && er != 2'd1) ra_ix[ISETB-1 -: 5] = if_hx;
`endif
`else
    if (IHASH && st != S_RE) ra_ix[ISETB-1 -: 5] = if_hx;
`endif          // (the XOR not behind the core's address select: the redirect -> index was a worst path)
  end
  logic [TW:0] tag_q [IWAYS]; logic [63:0] data_q [IWAYS];
  logic        tag_we [IWAYS]; logic [ISETB-1:0] tag_wa; logic [TW:0] tag_wd;
  logic        d_we [IWAYS]; logic [ISETB+1:0] d_wa;
  logic        fill_w, inv_w;
  genvar gw;
  generate for (gw = 0; gw < IWAYS; gw++) begin : g_way
    sh4_sdp #(.AW(ISETB), .DW(TW + 1)) tags (.clk, .ra(ra_ix), .rq(tag_q[gw]), .we(tag_we[gw]), .be(3'b111), .wa(tag_wa), .wd(tag_wd));
    sh4_sdp #(.AW(ISETB + 2), .DW(64)) data (.clk, .ra({ra_ix, ra_addr[4:3]}), .rq(data_q[gw]), .we(d_we[gw]), .be(8'hFF), .wa(d_wa), .wd(rd_data));
  end endgenerate

`ifdef IC_PF
  assign pf_ix = ix({3'b000, pf_a, 5'd0});
  sh4_sdp #(.AW(ISETB), .DW(TW + 1)) tags_pf (.clk, .ra(pf_ix), .rq(pf_tq), .we(tag_we[0]), .be(3'b111), .wa(tag_wa), .wd(tag_wd));
  sh4_sdp #(.AW(ISETB), .DW(1)) pfbits (.clk, .ra(ra_ix), .rq(pfb_q), .we(pfb_we), .be(1'b1), .wa(pfb_wa), .wd(pfb_wd));
`endif
`ifdef IC_ACLS
  logic        a_acls;                                                    // IC_ACLS: the address class (not P2, not P4) of the request in flight, a register of its own (a_addr[31:29] -> a_cacheable -> the response's data mux -> DQ_PRE's decode was a worst path)
  always_ff @(posedge clk) if (if_req && if_ready) a_acls <= (if_addr[31:29] != 3'b101) && (if_addr[31:29] != 3'b111);
`ifndef SH4_PIPE
  assign a_cacheable = ice && a_acls;
`elsif BTB
  // An eight-bit tag may already commit fetch to a predicted target.
  // Keep the cache mode that applied when that request was accepted.
  generate if (TGW == 8) begin : g_tagged_ice
    logic a_ice;
    always_ff @(posedge clk) if (if_req && if_ready) a_ice <= ice;
    assign a_cacheable = a_ice && a_acls;
  end else begin : g_live_ice
    assign a_cacheable = ice && a_acls;
  end endgenerate
`else
  assign a_cacheable = ice && a_acls;
`endif
`else
  assign a_cacheable = ice && (a_addr[31:29] != 3'b101) && (a_addr[31:29] != 3'b111);
`endif
  logic [IWAYS-1:0] hit_w; logic hit;
  always_comb begin
    for (int w = 0; w < IWAYS; w++) hit_w[w] = tag_q[w][TW] && (tag_q[w][TW-1:0] == a_addr[28:ISETB+5]);
  end
  assign hit = |hit_w;

  // the way used last, per set (a RAM of one bit: read with the tags, written when a request hits or a line is filled)
  logic        mru_q, mru_we, mru_wd; logic [ISETB-1:0] mru_wa;
  generate if (IWAYS == 2) begin : g_lru
    sh4_sdp #(.AW(ISETB), .DW(1)) mru (.clk, .ra(ra_ix), .rq(mru_q), .we(mru_we), .be(1'b1), .wa(mru_wa), .wd(mru_wd));
  end else begin : g_nolru
    assign mru_q = 1'b0;
  end endgenerate
  logic victim;                                   // the way a miss fills: an invalid one first, else the one not used last
  always_comb begin
    victim = 1'b0;
    if (IWAYS == 2) victim = !tag_q[0][TW] ? 1'b0 : !tag_q[1][TW] ? 1'b1 : !mru_q;
  end

  // (not while an ICI waits: a request taken in the clock the sweep starts would be looked up after it with tags read for another address)
`ifdef SH4_PIPE
  // Restrict cancellation to cacheable main RAM, as with IC_EF. Other
  // physical regions may have side effects even in a cacheable alias.
  // P2 / P4, ICE off, pending invalidations and active fills still drain.
  wire replace_ok = if_redirect && a_cacheable && (a_addr[28:26] == 3'b011) && !ici;
  assign if_ready = !ici_pend && (((st == S_IDLE) && (!a_v || replace_ok)) || (stream && !a_v));
`else
  assign if_ready = !a_v && (st == S_IDLE) && !ici_pend;
`endif
  logic        rsel;                              // the way whose data answers: the one that hit, or the one just filled
  always_comb begin
    rsel = 1'b0;
`ifdef SH4_PIPE
    // Early data in S_DATA precedes the tag write on the final beat.
    if (IWAYS == 2) rsel = (st == S_IDLE) ? hit_w[1] : fill_way;
`else
    if (IWAYS == 2) rsel = (st == S_RESP) ? fill_way : hit_w[1];
`endif
  end
`ifdef SH4_PIPE
  // DQ needs only the halfword at the request offset. Read it in each
  // way in parallel with the tag checks. The full line still feeds the
  // fetch queue. An uncached answer uses the first lane.
  // The stream answers from the saved beat, including when another
  // request is accepted on the same edge.
  wire from_ubuf = answer || ((st == S_RESP) && !a_cacheable);
  wire [63:0] words0 = from_ubuf ? ubuf : data_q[0];
  assign if_half0 = words0[16*a_tag[1:0] +: 16];
  assign if_half1 = data_q[IWAYS == 1 ? 0 : 1][16*a_tag[1:0] +: 16];
  assign if_second = rsel && !from_ubuf;
`endif
  always_comb begin
    if_rvalid = 1'b0; if_rdata = data_q[IWAYS == 1 ? 0 : rsel]; if_rtag = a_tag;
    if (st == S_IDLE && a_v && a_cacheable && hit) if_rvalid = 1'b1;
    if (st == S_RESP) begin if_rvalid = 1'b1; if_rdata = a_cacheable ? data_q[IWAYS == 1 ? 0 : rsel] : ubuf; end
`ifdef IC_PF
    if (st == S_RESP && chk && !hit) if_rvalid = 1'b0;     // (after a wait: the line is not there, it is fetched first)
`endif
`ifdef IC_EF
    if (er == 2'd2) if_rvalid = 1'b1;               // (if_rdata: the data RAM's output, read at the first beat's address)
`endif
`ifdef SH4_PIPE
    if (answer) begin if_rvalid = 1'b1; if_rdata = ubuf; end
`endif
    fill_w = (st == S_DATA) && a_fill && rd_valid;
    inv_w  = (st == S_INV);
`ifdef SH4_PIPE
    tag_wa = inv_w ? inv_cnt[ISETB-1:0] : a_ix; tag_wd = {1'b1, a_addr[28:ISETB+5]};
`else
    tag_wa = inv_w ? inv_cnt : a_ix; tag_wd = {1'b1, a_addr[28:ISETB+5]};
`endif
`ifdef IC_EF
    d_wa = {a_ix, efi ? (beat + a_addr[4:3]) : beat};
`else
    d_wa = {a_ix, beat};
`endif
`ifdef SH4_PIPE
    if (st == S_DATA) begin
      tag_wa = ix({3'b0, fill_addr, 3'b0});
      tag_wd = {1'b1, fill_addr[28:ISETB+5]};
      d_wa = {tag_wa, slot};
    end
`endif
    for (int w = 0; w < IWAYS; w++) begin
      d_we[w] = fill_w && (IWAYS == 1 || fill_way == (w != 0));
      tag_we[w] = (fill_w && rd_last && (IWAYS == 1 || fill_way == (w != 0))) || inv_w;
`ifdef SH4_PIPE
      if (inv_w && IWAYS == 2) tag_we[w] = (inv_cnt[INV_W-1] == (w != 0));
`endif
    end
    if (inv_w) tag_wd[TW] = 1'b0;                 // (the tag of an invalid line is not looked at)
`ifdef IC_PF
    pfb_we = 1'b0; pfb_wa = a_ix; pfb_wd = 1'b0;
    if (pst == P_INV) begin tag_wa = pf_ix; tag_wd = {1'b0, pf_a[28:ISETB+5]}; tag_we[0] = 1'b1; end
    if (pst == P_DATA) begin
      d_wa = {pf_ix, pf_beat}; d_we[0] = rd_valid;
      tag_wa = pf_ix; tag_wd = {1'b1, pf_a[28:ISETB+5]}; if (rd_valid && rd_last) tag_we[0] = 1'b1;
      if (rd_valid && rd_last) begin pfb_we = 1'b1; pfb_wa = pf_ix; pfb_wd = 1'b1; end
    end else if (st == S_IDLE && a_v && a_cacheable && hit && pfb_q) begin pfb_we = 1'b1; pfb_wa = a_ix; pfb_wd = 1'b0; end   // the first use of a prefetched line
`endif
    mru_we = 1'b0; mru_wa = a_ix; mru_wd = 1'b0;
    if (IWAYS == 2) begin
      if (st == S_IDLE && a_v && a_cacheable && hit) begin mru_we = 1'b1; mru_wd = hit_w[1]; end
`ifdef SH4_PIPE
      // The old path is discarded. Avoid an MRU read/write collision if
      // the replacement uses the same set.
      if (a_v && if_req && if_ready) mru_we = 1'b0;
`endif
      if (fill_w && rd_last) begin mru_we = 1'b1; mru_wd = fill_way; end
`ifdef SH4_PIPE
      // a_addr may already belong to a different request. Update the
      // MRU for the same set as the tag written by the completing fill.
      if (fill_w && rd_last) mru_wa = tag_wa;
`endif
    end
    rd_req   = (st == S_RD);
`ifdef IC_PF
    rd_req   = (st == S_RD) || (pst == P_RD);
`endif
`ifdef IC_EF
    rd_addr  = a_fill ? {a_addr[28:5], efi ? a_addr[4:3] : 2'b00, 3'd0} : {a_addr[28:3], 3'd0};
`else
    rd_addr  = a_fill ? {a_addr[28:5], 5'd0} : {a_addr[28:3], 3'd0};
`endif
    rd_burst = a_fill;
`ifdef IC_PF
    if (pst == P_RD) begin rd_addr = {pf_a, 5'd0}; rd_burst = 1'b1; end
`endif
  end

`ifdef SH4_PIPE
  always_ff @(posedge clk) begin
    if (rst) begin stream <= 1'b0; answer <= 1'b0; end
    else begin
      if (st == S_RD && rd_ready) begin
        stream <= efi;
        fill_addr <= rd_addr[28:3];
      end else if (st == S_DATA && rd_valid && rd_last) stream <= 1'b0;
      answer <= stream && rd_valid && deliver;
    end
  end
`endif
  always_ff @(posedge clk) begin
    if (rst) begin
      st <= S_IDLE; a_v <= 1'b0; inv_cnt <= '0; beat <= 2'd0; a_fill <= 1'b0; ici_pend <= 1'b0; fill_way <= 1'b0;
`ifdef IC_PF
      pst <= P_IDLE; pf_v <= 1'b0; chk <= 1'b0; pw_unc <= 1'b0;
`endif
`ifdef IC_EF
      er <= 2'd0;
`endif
    end else begin
      if (ici) ici_pend <= 1'b1;
`ifdef IC_PF
      if (ici_pend && st == S_IDLE && !a_v && !pf_busy) begin st <= S_INV; inv_cnt <= '0; ici_pend <= 1'b0; end
`else
      if (ici_pend && st == S_IDLE && !a_v) begin st <= S_INV; inv_cnt <= '0; ici_pend <= 1'b0; end
`endif
      if (if_req && if_ready) begin a_v <= 1'b1; a_addr <= if_addr; a_tag <= if_tag; end
      case (st)
`ifdef SH4_PIPE
        // If a second request has just replaced a_v, the capture above
        // owns the slot and no miss for the old request reaches S_RD.
        S_IDLE: if (a_v && !(if_req && if_ready)) begin
`else
        S_IDLE: if (a_v) begin
`endif
          if (a_cacheable && hit) a_v <= 1'b0;                      // answered above
`ifdef IC_PF
          else if (pf_busy) begin st <= S_PW; pw_unc <= !a_cacheable; end   // (a prefetch has the bus: wait for it)
`endif
          else begin a_fill <= a_cacheable; st <= S_RD; fill_way <= victim;
`ifdef IC_EF
            er <= 2'd0;
`endif
          end
        end
        S_RD:   if (rd_ready) begin st <= S_DATA; beat <= 2'd0; end
`ifdef SH4_PIPE
        S_DATA: if (rd_valid) begin
          if (a_fill) begin
            beat <= beat + 2'd1;
            if (stream && deliver) begin ubuf <= rd_data; a_v <= 1'b0; end
            // Re-lookup after tag and data writes are visible. A request
            // for an earlier beat, a different line or an uncached region
            // is neither lost nor answered with the line being filled.
            if (rd_last) st <= !stream ? S_RE :
                ((a_v && !deliver) || (if_req && if_ready)) ? S_LOOK : S_IDLE;
          end else begin ubuf <= rd_data; st <= S_RESP; end
        end
        S_LOOK: st <= S_IDLE;
`else
`ifdef IC_EF
        S_DATA: begin
          if (rd_valid) begin
            if (a_fill) begin beat <= beat + 2'd1; if (rd_last) st <= (er == 2'd2 || er == 2'd3) ? S_IDLE : S_RE; end
            else begin ubuf <= rd_data; st <= S_RESP; end
          end
          // the early answer: the first beat is written (er 1), read back (er 2: the answer is on the bus), answered (er 3)
          if (rd_valid && a_fill && rd_last) er <= 2'd0;
          else if (efi && er == 2'd0 && rd_valid && beat == 2'd0) er <= 2'd1;
          else if (er == 2'd1) er <= 2'd2;
          else if (er == 2'd2) er <= 2'd3;
          if (er == 2'd2) a_v <= 1'b0;                                                   // (the request is done, the fill goes on)
        end
`else
        S_DATA: if (rd_valid) begin
          if (a_fill) begin beat <= beat + 2'd1; if (rd_last) st <= S_RE; end
          else begin ubuf <= rd_data; st <= S_RESP; end
        end
`endif
`endif
        S_RE:   st <= S_RESP;                                       // re-read the filled line
`ifdef IC_PF
        S_PW:   if (!pf_busy) begin
                  if (pw_unc) begin a_fill <= 1'b0; st <= S_RD; end
                  else begin chk <= 1'b1; st <= S_RE; end
                end
        S_RESP: begin
          if (chk && !hit) begin chk <= 1'b0; a_fill <= 1'b1; st <= S_RD; fill_way <= 1'b0; end
          else begin a_v <= 1'b0; st <= S_IDLE; chk <= 1'b0; end
        end
`else
        S_RESP: begin a_v <= 1'b0; st <= S_IDLE; end
`endif
        S_INV:  begin inv_cnt <= inv_cnt + 1'b1; if (&inv_cnt) st <= S_IDLE; end
        default: st <= S_IDLE;
      endcase
`ifdef IC_PF
`ifdef VERILATOR
      if (pst == P_INV) n_pf_start <= n_pf_start + 1;
      if (st == S_PW && !pf_busy) n_pf_wait <= n_pf_wait + 1;
      if (st == S_IDLE && a_v && hit && pfb_q) n_pf_hit <= n_pf_hit + 1;
`endif
      // the prefetch: candidates, then check / invalidate / read
      begin
        // a candidate: the demand fill that ends, and the first hit on a prefetched line, name the line `IC_PFD lines on
        logic       cand;  logic [28:5] cand_a;
        cand = 1'b0; cand_a = (a_addr[28:5] + 24'(`IC_PFD));
        if (a_cacheable && ((a_addr[28:26] == 3'b011 && cand_a[28:26] == 3'b011) || IPF_ANY)) begin
          if (st == S_RESP && (!chk || hit) && (a_fill || pfb_q || chk)) cand = 1'b1;          // (a fill that ends, or a hit after the wait)
          if (st == S_IDLE && a_v && hit && pfb_q) cand = 1'b1;                                 // (the first use of a prefetched line)
        end
        if (cand && !pf_v && pst == P_IDLE) begin pf_v <= 1'b1; pf_a <= cand_a; end
        case (pst)
          P_IDLE: if (pf_v && st == S_IDLE && !a_v && !ici_pend && !ici) begin pst <= P_CHK; pf_v <= 1'b0; end
          P_CHK:  if (pf_tq[TW] && pf_tq[TW-1:0] == pf_a[28:ISETB+5]) pst <= P_IDLE; else pst <= P_INV;
          P_INV:  pst <= P_RD;
          P_RD:   if (rd_ready) begin pst <= P_DATA; pf_beat <= 2'd0; end
          P_DATA: if (rd_valid) begin pf_beat <= pf_beat + 2'd1; if (rd_last) pst <= P_IDLE; end
          default: pst <= P_IDLE;
        endcase
      end
`endif
    end
  end
endmodule
