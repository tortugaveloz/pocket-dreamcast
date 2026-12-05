// dc_g1.sv : the G1 bus's drive: the ATA-style register block of the GD-ROM unit (0x005F7018, 0x005F7080-0x005F709C), the
// GD-DMA registers (0x005F7404-0x005F7418), the unit's packet protocol and its data, from a disc the system supplies.
// Sources (docs/periph.md 3): the register addresses, status bits, device select, DMA sequence and interrupts from
// KallistiOS (`g1ata.c`, `g1ata.h`, `asic.h`); the drive's side of the protocol (packet sequence, the opcodes, the answers) from
// the firmware of the GPL-licensed FPGA drive replacement zeldin/iceGDROM, **read as a reference for the behaviour** with the
// owner's permission (2026-11-13): this file is written from the facts, not from its code. What that firmware does is what an
// emulated drive does, not necessarily what a real one does.
//
// The disc: a block of information and a ring of raw sectors in the SDRAM's aux space (docs/remaining.md 4):
//   INFO  0x7FF000: +0x000 TOC of the low-density area (408 bytes), +0x200 TOC of the high-density area, +0x400 disc type
//         (0x80 GD-ROM, 0x20 XA, 0x10 CD-ROM, 0x00 CD-DA), +0x401 number of TOCs, +0x402 number of sessions, +0x408 + 4n the
//         session entries REQ_SES returns. Loaded by the bridge before the CPU starts; `disc_present` says so.
//   RING  0x800000: 1024 raw sectors of 2352 bytes, contiguous, sector FAD at 0x800000 + (FAD & 1023) * 2352. The system is asked
//         for sectors with disc_req (disc_fad, disc_cnt <= 64) and answers disc_done when they are in the ring.
// CD_READ serves 2048 bytes of user data (offset 16 of the raw sector, 24 with data-select bit 6 on an XA disc) or, with bit 4,
// the 2352 raw bytes, over PIO (a chunk of at most 512 bytes at a time) or DMA (to 0x5F7404, up to the length of 0x5F7408, started
// by 0x5F7418, ISTNRM bit 14 at its end). CD_PLAY and CD_SEEK are acknowledged and do nothing (no audio).
`default_nettype none
module dc_g1 (
    input  logic        clk,
    input  logic        rst,
    // registers: p_sel a one-clock strobe (writes act on it); p_rdone the clock a read's word is taken (a read's effects act on it)
    input  logic        p_sel,
    input  logic        p_we,
    input  logic        p_rdone,
    input  logic [11:2] p_addr,                 // offset from 0x005F7000: a write's (the strobe's)
    input  logic [11:2] p_raddr,                // a read's, from registers (the decode of the data read and of its effects)
    input  logic [3:0]  p_be,
    input  logic [31:0] p_wdata,
    output logic [31:0] p_rdata,
    output logic        p_hit,                  // the read is one of this block's registers (else the store answers)
    // interrupts
    output logic        irq_cmd,                // ISTEXT bit 0 (a level)
    output logic        irq_dma,                // ISTNRM bit 14 (a pulse)
    // the aux space (reads) and the main RAM (DMA writes), through dc_bmux masters
    output logic        m_rd_req,
    output logic        m_rd_main,                   // the read goes to the main RAM (macro DBG_AUDPC: the read-back probe); else the disc ring (aux)
    output logic [23:3] m_rd_addr,
    input  logic        m_rd_ready,
    input  logic        m_rd_valid,
    input  logic [63:0] m_rd_data,
    output logic        m_wr_req,
    output logic [23:3] m_wr_addr,
    output logic [63:0] m_wr_data,
    input  logic        m_wr_ready,
    // the disc service
    input  logic        disc_present,
    output logic [23:0]  dbg_da,                // observation (macro DBG_AUDPC): {bits 23:12 of the RAM address the DMA was started at, the beats written (12 bits)} of the last transfer
    output logic [159:0] dbg_rs,                // observation (macro DBG_AUDPC): {the beats, the sum of the 32-bit words} the GD DMA wrote to RAM 0x0CD00000..0x0CE1FFFF since the last transfer that started at 0x0CD00000
    output logic [63:0]  dbg_bs,                // observation (macro DBG_AUDPC): the sums of the words of the last transfer in two blocks of 128 beats (the second takes the rest), block 0 in the low word
    output logic [191:0] dbg_ds,                // observation (macro EV_GS): the sum of the 32-bit words the last six GD-DMA transfers wrote to main RAM, the newest in the low word
    output logic [191:0] dbg_q6,                // observation (macro EV_GQ): the last six disc requests {FAD (24), 0, count (7)}, the newest in the low word
    output logic [191:0] dbg_r,                 // observation (macro EV_GR): the last six different register reads {address (10), 0, hit, the word's low 16 bits}
    output logic [191:0] dbg_x,                 // observation (macro EV_GD): the last CD_READ, the counts, the state and the last packet
    output logic [191:0] dbg_h,                 // observation: the first 12 packets' opcodes, the first 3 CD_READs' {FAD, count (low byte)}
    output logic [15:0] dbg,                    // observation: {the last packet's opcode, packets taken (mod 16), CD_READs taken (mod 16)}
    output logic        disc_req,               // a pulse: sectors disc_fad ... + disc_cnt - 1 are wanted in the ring
    output logic [23:0] disc_fad,
    output logic [6:0]  disc_cnt,
    input  logic        disc_done
);
    localparam logic [23:3] INFO_B = 21'h0FFE00, RING_B = 21'h100000;
    // ---------------------------------------------------------------------------------------- registers
    logic [7:0]  status, error, ireason, secnum, feat, drvsel;
    logic [15:0] cyl;
    logic        nien, intrq;
    logic [28:5] dma_a;
    logic [31:0] dma_len;                       // as written (the unit never changes it)
    logic [24:3] gd_lend;                       // GDLEND (0x5F74F8): bytes done (in 8-byte beats: what the registers show is bits 24:5); the bytes left are dma_len - gd_lend, GDSTARD (0x5F74F4) is the start address + gd_lend
    logic        dma_dir, dma_en, dma_go, dma_busy;
`ifdef DBG_RBK
    logic [1:0] rb_s = 2'd0; logic rb_ab = 1'b0; logic [20:0] rb_a; logic [17:0] rb_n_l; logic [31:0] rb_sum, rb_ds;
`endif
    logic [31:0] ds_sum; logic ds_irq_q;
`ifdef DBG_RBK
    assign m_rd_main = rb_s == 2'd1 || rb_s == 2'd2;
`else
    assign m_rd_main = 1'b0;
`endif
    // what the progress registers show: whole 32-byte units, and while the transfer runs one sector behind the writes (a reader that follows them never meets a
    // half-written cache line or a word still on its way to the RAM); the exact count once it is over
    wire  [24:3] gd_beh   = (gd_lend > 22'd256) ? gd_lend - 22'd256 : 22'd0;
    wire  [31:0] gd_shown = {7'd0, dma_busy ? gd_beh[24:5] : gd_lend[24:5], 5'd0};
    logic        dfin, dwt;                     // gd_lend >= dma_len, registered; the first clock of G_DB has passed
    logic [7:0]  dtype, ntoc, nsess;
    logic        pres_q;
    wire a_alt  = p_raddr == 10'h006, a_data = p_raddr == 10'h020, a_err = p_raddr == 10'h021, a_cnt = p_raddr == 10'h022,
         a_sec  = p_raddr == 10'h023, a_cyl_l = p_raddr == 10'h024, a_cyl_h = p_raddr == 10'h025, a_drv = p_raddr == 10'h026,
         a_stat = p_raddr == 10'h027;
    wire a_dadr = p_raddr == 10'h101, a_dlen = p_raddr == 10'h102, a_ddir = p_raddr == 10'h103, a_den = p_raddr == 10'h105,
         a_dgo  = p_raddr == 10'h106, a_bpst = p_raddr == 10'h13B, a_ard = p_raddr == 10'h13D, a_lend = p_raddr == 10'h13E;
    // The register writes happen a clock after the strobe (the decode of the pb address was a path to the registers): the strobes of one
    // access are at least three clocks apart, and a read of the register comes after.
    logic        w_v;
    logic [9:0]  w_a;
    logic [3:0]  w_be;
    logic [31:0] w_data;
    always_ff @(posedge clk) begin w_v <= p_sel && p_we && !rst; w_a <= p_addr; w_be <= p_be; w_data <= p_wdata; end
    wire wa_alt = w_a == 10'h006, wa_data = w_a == 10'h020, wa_err = w_a == 10'h021, wa_cnt = w_a == 10'h022, wa_sec = w_a == 10'h023, wa_cyl_l = w_a == 10'h024,
         wa_cyl_h = w_a == 10'h025, wa_drv = w_a == 10'h026, wa_stat = w_a == 10'h027, wa_dadr = w_a == 10'h101, wa_dlen = w_a == 10'h102,
         wa_ddir = w_a == 10'h103, wa_den = w_a == 10'h105, wa_dgo = w_a == 10'h106;
    assign p_hit = a_alt | a_data | a_err | a_cnt | a_sec | a_cyl_l | a_cyl_h | a_drv | a_stat | a_dadr | a_dlen | a_ddir | a_den | a_dgo | a_bpst | a_ard | a_lend;

    // the data FIFO: 256 words; the packet comes in through the data register, the data goes out of it
    logic [15:0] ff [256];
    logic [8:0]  wp, rp, fl;
    logic [15:0] fq;
    logic        ff_we; logic [7:0] ff_wa; logic [15:0] ff_wd;
    always_ff @(posedge clk) begin
        if (ff_we) ff[ff_wa] <= ff_wd;
        fq <= ff[rp[7:0]];
    end
    always_comb begin
        p_rdata = 32'd0;
        if (a_alt || a_stat) p_rdata = {24'd0, status};
        else if (a_data) p_rdata = {16'd0, fq};
        else if (a_err)  p_rdata = {24'd0, error};
        else if (a_cnt)  p_rdata = {24'd0, ireason};
        else if (a_sec)  p_rdata = {24'd0, secnum};
        else if (a_cyl_l) p_rdata = {24'd0, cyl[7:0]};
        else if (a_cyl_h) p_rdata = {24'd0, cyl[15:8]};
        else if (a_drv)  p_rdata = {24'd0, drvsel};
        else if (a_dadr) p_rdata = {3'd0, dma_a, 5'd0};
        else if (a_dlen) p_rdata = dma_len;
        else if (a_ddir) p_rdata = {31'd0, dma_dir};
        else if (a_den)  p_rdata = {31'd0, dma_en};
        else if (a_dgo)  p_rdata = {31'd0, dma_busy};
        else if (a_bpst) p_rdata = 32'd3;                                  // the bus protection's check: passed
        else if (a_ard)  p_rdata = {3'd0, dma_a, 5'd0} + gd_shown;   // (whole 32-byte units, like GDLEND: a reader that follows it never meets a half-written cache line)
        else if (a_lend) p_rdata = gd_shown;
    end

    // ---------------------------------------------------------------------------------------- one beat of the aux space
    logic        br_go, br_busy, br_v;
    logic [23:3] br_a;
    logic [63:0] br_q;

    // ---------------------------------------------------------------------------------------- the command
    typedef enum logic [4:0] {
        G_IDLE, G_PKT, G_DEC, G_CONST, G_FILL, G_FILLW, G_WORDS, G_PIO, G_OUTW, G_NEXT, G_NEED, G_NEEDW, G_CHUNK, G_DMAW,
        G_DB, G_DBW, G_DBV, G_INFO, G_INFOW, G_FIN
    } g_t;
    g_t          g;
    logic [95:0] pkt;
    logic [2:0]  pw;
    logic        dflag;
    logic [7:0]  op;
    logic        k_sect;
    logic [2:0]  kconst;
    // the packet's checks, registers (the bytes they read come with the first three words of the packet, long before the decode)
    logic [7:0]  opc;
    logic        o_fin0, o_71, o_11, o_12, o_13, o_14, o_15, o_20, o_30, o_40;     // the opcode's class, one flag each
    logic        f_11a, f_11b, f_toc, f_ses, f_scd;
    logic        scd_f0;                        // CD_SCD's format 0 (100 bytes: the Q bits spread one to a byte); format 1 is 14 bytes
    logic [7:0]  nbytes;
    logic [23:3] fa;                            // next beat to fill from
    logic [6:0]  fleft;                         // beats left in the chunk
    logic [2:0]  fw;                            // words of the beat still to push
    logic [1:0]  bw;                            // the word of br_q pushed next
    logic        ses_st;                        // REQ_SES: the status word goes first
    logic        ses_beat;                      // the chunk is REQ_SES's six bytes
    logic [23:0] fad;
    logic [15:0] scnt;
    logic [8:0]  sbeat, beats_s;
    logic [1:0]  soffb;                         // beats before the data in the raw sector (0, 2, 3)
    logic [23:0] win_lo;
    logic [6:0]  win_n;                         // the window of the ring: sectors win_lo ... win_lo + win_n - 1
    logic        nw;                            // G_NEED's first clock has passed
    logic        inw_q;                         // the next sector (fad) is in the window, registered
    always_ff @(posedge clk) inw_q <= 24'(fad - win_lo) < 24'(win_n);
    logic [23:3] dma_wa;                        // the next beat the DMA writes: GDSTAR's (bits 23:5) + the beats written since it was set
    logic [7:0]  ses_n;

    wire [7:0] pb [12];
    genvar gi;
    generate for (gi = 0; gi < 12; gi++) begin : g_pb assign pb[gi] = pkt[8 * gi +: 8]; end endgenerate
    wire [23:0] pfad     = {pb[2], pb[3], pb[4]};
    // (CD_READ's minutes / seconds / frames form is not built: the sector number is always the FAD of bytes 2-4)
    wire [15:0] pcnt     = {pb[9], pb[10]};
    // the ring is contiguous (2352 bytes = 294 beats a slot, so that the bridge can fill many sectors with one command): the slot's first beat,
    // a register (it follows `fad` a clock later; the sequencer is more than a clock from using it)
    // (the product in a DSP block: 64 ALUTs of adders otherwise)
    (* multstyle = "dsp" *) logic [18:0] rbase;
    always_ff @(posedge clk) rbase <= 19'(fad[9:0] * 10'd294);
    wire [20:0] sect_b   = RING_B + 21'(rbase) + 21'(soffb) + 21'(sbeat);        // the beat of the sector being read

    function automatic logic [7:0] cbyte(input logic [2:0] k, input logic [2:0] i);
        case (k)
            3'd1: case (i) 3'd0: cbyte = 8'hBA; 3'd1: cbyte = 8'h06; 3'd2: cbyte = 8'h0D; 3'd3: cbyte = 8'hCA; 3'd4: cbyte = 8'h6A; default: cbyte = 8'h1F; endcase
            3'd2: case (i) 3'd0: cbyte = "R"; 3'd1: cbyte = "e"; 3'd2: cbyte = "v"; 3'd3: cbyte = " "; 3'd4: cbyte = "5"; 3'd5: cbyte = "."; 3'd6: cbyte = "0"; default: cbyte = "7"; endcase
            default: cbyte = 8'h00;
        endcase
    endfunction
    // CD_SCD (sub-code Q) with the Q buffer all zero, as an idle drive of a data disc has it: the header (0, audio status 0 = none playing, 0, the
    // total length), then in format 1 ten more bytes of zero and in format 0 the 96 bytes of the Q bits (a 0 is 0x3F, a 1 is 0x7F) of Q = 0 and its
    // CRC (the complement of the CRC-16 of zeros: 0xFFFF)
    function automatic logic [7:0] scdb(input logic [8:0] n, input logic f0);
        if (n == 9'd3) return f0 ? 8'd100 : 8'd14;
        if (n < 9'd4 || !f0) return 8'd0;
        return n < 9'd84 ? 8'h3F : 8'h7F;
    endfunction
    // constant streams (<= 10 bytes; CD_SCD: up to 100): the word at index wp
    wire [7:0] cb0 = kconst == 3'd5 ? (wp == 9'd0 ? 8'hF0 : 8'h00) :             // REQ_ERROR: a valid, current error record (0xF0), sense key 0, the rest zero
                     kconst == 3'd4 ? scdb({wp[7:0], 1'b0}, scd_f0) : wp[2:0] == 3'd0 && wp[3] ? 8'd0 : cbyte(kconst, {wp[1:0], 1'b0});
    wire [7:0] cb1 = kconst == 3'd4 ? scdb({wp[7:0], 1'b1}, scd_f0) : cbyte(kconst, {wp[1:0], 1'b1});

    task automatic finish(input logic [7:0] e);
        // a command that ended well leaves DRDY alone (0x40, as the reference emulator reports it): the game's drive server polls the alternate status
        // after the last read's DMA and the sector read stalled there with 0x50 (DRDY + DSC)
        error <= e; ireason <= 8'd3; status <= e == 8'd0 ? 8'h40 : 8'h51; intrq <= 1'b1; g <= G_IDLE;
    endtask
    task automatic present(input logic [8:0] words);
        ireason <= 8'd2; cyl <= {6'd0, words, 1'b0} ; fl <= words; rp <= 9'd0; status <= 8'h58; intrq <= 1'b1; g <= G_PIO;
    endtask
    task automatic start_fill(input logic [23:3] a, input logic [6:0] beats);
        fa <= a; fleft <= beats; wp <= 9'd0; g <= G_FILL;
    endtask

    always_comb begin
        ff_we = 1'b0; ff_wa = wp[7:0]; ff_wd = 16'd0;
        if (g == G_CONST) begin ff_we = 1'b1; ff_wd = {cb1, cb0}; end
        else if (g == G_WORDS) begin ff_we = 1'b1; ff_wd = ses_st ? {8'd0, secnum & 8'h0F} : br_q[16 * bw +: 16]; end
        else if (g == G_PKT || g == G_OUTW) ff_we = 1'b0;
    end

    always_ff @(posedge clk) begin
        disc_req <= 1'b0; irq_dma <= 1'b0; br_go <= 1'b0;
        // ---- the backing-store read (the FIFO fill takes br_q's words by index, bw)
        br_v <= 1'b0;
        if (br_go) begin m_rd_req <= 1'b1; m_rd_addr <= br_a; br_busy <= 1'b1; end
        if (m_rd_req && m_rd_ready) m_rd_req <= 1'b0;
        if (br_busy && m_rd_valid) begin br_q <= m_rd_data; br_v <= 1'b1; br_busy <= 1'b0; end
`ifdef DBG_RBK
        // ---- probe: after a transfer of 500+ sectors, the RAM it wrote is read back (while the unit is idle) and summed: to compare with what was written
        if (ds_irq_q && dma_len[21:11] >= 11'd500 && (rb_s == 2'd0 || rb_s == 2'd3)) begin
            rb_a <= {dma_a[23:5], 2'b00}; rb_n_l <= dma_len[20:3]; rb_sum <= '0; rb_ds <= ds_sum; rb_ab <= 1'b0; rb_s <= 2'd1;
        end
        if (rb_s == 2'd1 && g == G_IDLE && !br_busy && !m_rd_req) begin m_rd_req <= 1'b1; m_rd_addr <= rb_a; rb_s <= 2'd2; end
        if (rb_s == 2'd2) begin
            if (g != G_IDLE) begin rb_ab <= 1'b1; rb_s <= 2'd3; end
            else if (m_rd_valid) begin
                rb_sum <= rb_sum + m_rd_data[31:0] + m_rd_data[63:32]; rb_a <= rb_a + 21'd1; rb_n_l <= rb_n_l - 18'd1;
                rb_s <= (rb_n_l == 18'd1) ? 2'd3 : 2'd1;
            end
        end
`endif
        pres_q <= disc_present;
        dfin <= dma_len[31:25] == 7'd0 && {gd_lend, 3'd0} >= dma_len[24:0];     // (a transfer is never 32 MiB: the RAM is 16)
        // ---- register writes
        if (w_v) begin
            if (wa_alt) begin
                if (w_be[0]) begin nien <= w_data[1]; if (w_data[2]) begin g <= G_IDLE; status <= 8'h00; intrq <= 1'b0; ireason <= 8'd0; end end
            end
            else if (wa_err) feat <= w_data[7:0];
            else if (wa_cnt) ireason <= w_data[7:0];
            else if (wa_sec) secnum <= w_data[7:0];
            else if (wa_cyl_l) cyl[7:0] <= w_data[7:0];
            else if (wa_cyl_h) cyl[15:8] <= w_data[7:0];
            else if (wa_drv) drvsel <= w_data[7:0];
            else if (wa_dadr) begin dma_a <= w_data[28:5]; dma_wa <= {w_data[23:5], 2'b00}; end
            else if (wa_dlen) dma_len <= w_data;
            else if (wa_ddir) dma_dir <= w_data[0];
            else if (wa_den)  dma_en <= w_data[0];
            else if (wa_dgo)  begin if (w_data[0] && dma_en) begin dma_go <= 1'b1; gd_lend <= '0; end end
            else if (wa_stat) begin                                          // a command
                intrq <= 1'b0; status <= 8'h80; dflag <= feat[0]; op <= w_data[7:0];
                case (w_data[7:0])
                    8'hA0: begin ireason <= 8'd1; pw <= 3'd0; status <= 8'h58; g <= G_PKT; end
                    8'hEF: begin
                        if (feat == 8'd3) begin error <= 8'd0; status <= 8'h50; end else begin error <= 8'h04; status <= 8'h51; end
                        intrq <= 1'b1;
                    end
                    default: begin error <= 8'h04; status <= 8'h51; intrq <= 1'b1; end
                endcase
            end
            else if (wa_data) begin
                if (g == G_PKT) begin
                    pkt[16 * pw +: 16] <= w_data[15:0]; pw <= pw + 3'd1;
                    if (pw == 3'd5) begin status <= 8'hD0; g <= G_DEC; end
                end else if (g == G_OUTW) begin               // SET_MODE's data: taken and dropped
                    rp <= rp + 9'd1;
                    if (rp + 9'd1 == fl) begin status <= 8'hD0; finish(8'd0); end
                end
            end
        end
        // ---- a read's effects
        if (p_rdone) begin
            if (a_stat) intrq <= 1'b0;
            if (a_data && g == G_PIO) begin
                rp <= rp + 9'd1;
                if (rp + 9'd1 == fl) begin status <= 8'hD0; g <= G_NEXT; end
            end
        end
        // ---- the disc information, once
        if (disc_present && !pres_q && g == G_IDLE) begin br_go <= 1'b1; br_a <= INFO_B + 21'(24'h400 >> 3); g <= G_INFO; end
        // ---- the sequencer
        if (g != G_NEED) nw <= 1'b0;                   // (G_NEED's wait starts over at every entry, whatever left it)
        case (g)
            G_INFO: if (br_v) begin dtype <= br_q[7:0]; ntoc <= br_q[15:8]; nsess <= br_q[23:16]; secnum <= br_q[7:0] | 8'h02; g <= G_IDLE; end
            G_DEC: begin
                case (1'b1)                                            // (the opcode as one-hot flags, registered with it)
                    o_fin0: finish(8'd0);
                    o_71: begin kconst <= 3'd1; nbytes <= 8'd6; wp <= 9'd0; k_sect <= 1'b0; g <= G_CONST;
                        secnum[3:0] <= (dtype == 8'h80 || dtype == 8'h20) ? 4'd1 : 4'd2; end    // the drive spun up: PAUSE (a GD-ROM or an XA disc), else STANDBY
                    o_11: begin
                        if (f_11a) begin kconst <= 3'd2; nbytes <= 8'd8; wp <= 9'd0; k_sect <= 1'b0; g <= G_CONST; end
                        else if (f_11b) begin kconst <= 3'd3; nbytes <= 8'd10; wp <= 9'd0; k_sect <= 1'b0; g <= G_CONST; end
                        else finish(8'h50);
                    end
                    o_12: begin
                        if (f_11b) begin ireason <= 8'd0; cyl <= 16'd10; fl <= 9'd5; rp <= 9'd0; status <= 8'h58; intrq <= 1'b1; g <= G_OUTW; end
                        else finish(8'h50);
                    end
                    o_13: begin kconst <= 3'd5; nbytes <= 8'd10; wp <= 9'd0; k_sect <= 1'b0; g <= G_CONST; end
                    o_14: begin
                        if (f_toc) begin k_sect <= 1'b0; ses_beat <= 1'b0; start_fill(INFO_B + (pb[1][0] ? 21'd64 : 21'd0), 7'd51); end
                        else finish(8'h50);
                    end
                    o_15: begin
                        if (f_ses) begin
                            k_sect <= 1'b0; ses_beat <= 1'b1; ses_n <= pb[2];
                            start_fill(INFO_B + 21'd129 + 21'(pb[2][2:1]), 7'd1);        // 0x408 + 4n: the beat 129 + n / 2, the half n[0]
                        end else finish(8'h50);
                    end
                    o_20: finish(8'd0);
                    o_30: begin
                        fad <= pfad; scnt <= pcnt; sbeat <= 9'd0;
                        beats_s <= pb[1][4] ? 9'd294 : 9'd256;
                        soffb <= pb[1][4] ? 2'd0 : (pb[1][6] && dtype == 8'h20) ? 2'd3 : 2'd2;
                        k_sect <= 1'b1; ses_beat <= 1'b0;
                        if (pcnt == 16'd0) finish(8'd0); else g <= G_NEED;
                    end
                    o_40: begin
                        // (the drive answers a length it does not know with an error: 14 for format 1, 100 for format 0, exactly)
                        if (f_scd) begin
                            kconst <= 3'd4; scd_f0 <= pb[1] == 8'd0; nbytes <= pb[4]; wp <= 9'd0; k_sect <= 1'b0; g <= G_CONST;
                        end else finish(8'h04);
                    end
                    default: finish(8'h04);
                endcase
            end
            // a constant, a word a clock into the FIFO
            G_CONST: begin
                wp <= wp + 9'd1;
                if ({wp[7:0], 1'b0} + 9'd2 >= {1'b0, nbytes}) present(wp + 9'd1);
            end
            // beats of the aux space into the FIFO, four words each
            G_FILL: begin br_go <= 1'b1; br_a <= fa; g <= G_FILLW; end
            G_FILLW: if (br_v) begin
                if (ses_beat) begin                                     // REQ_SES: the status nibble, 0, the session's entry (4 bytes)
                    ses_st <= 1'b1; bw <= {pb[2][0], 1'b0}; fw <= 3'd3;      // (the status word, then the entry's two words: the beat's half n[0])
                end else begin ses_st <= 1'b0; bw <= 2'd0; fw <= 3'd4; end
                g <= G_WORDS;
            end
            G_WORDS: begin
                wp <= wp + 9'd1; fw <= fw - 3'd1; ses_st <= 1'b0; if (!ses_st) bw <= bw + 2'd1;
                if (fw == 3'd1) begin
                    fa <= fa + 21'd1; fleft <= fleft - 7'd1;
                    if (fleft == 7'd1) present(wp + 9'd1);        // (REQ_SES: three words)
                    else g <= G_FILL;
                end
            end
            // after the host has read a chunk
            G_NEXT: begin
                if (!k_sect) finish(8'd0);
                else if (sbeat == beats_s) begin sbeat <= 9'd0; fad <= fad + 24'd1; scnt <= scnt - 16'd1; g <= G_NEED; end
                else g <= G_CHUNK;
            end
            // sectors: is the next one in the ring?
            // (the window test registered (inw_q): the state waits its first clock for it; fad, win_lo, win_n hold in G_NEED)
            G_NEED: if (!nw) nw <= 1'b1; else begin
                nw <= 1'b0;
                if (scnt == 16'd0) begin
                    if (dflag) begin dma_busy <= 1'b0; dma_go <= 1'b0; irq_dma <= 1'b1; end
                    finish(8'd0);
                end
                else if (inw_q) begin
                    if (dflag) g <= G_DMAW; else g <= G_CHUNK;
                end
                else begin disc_req <= 1'b1; disc_fad <= fad; disc_cnt <= scnt > 16'd64 ? 7'd64 : scnt[6:0]; g <= G_NEEDW; end
            end
            G_NEEDW: if (disc_done) begin win_lo <= fad; win_n <= disc_cnt; g <= G_NEED; end
            // PIO: a chunk of at most 64 beats (512 bytes) of the sector
            G_CHUNK: begin
                k_sect <= 1'b1;
                start_fill(sect_b, (beats_s - sbeat > 9'd64) ? 7'd64 : 7'(beats_s - sbeat));
                sbeat <= sbeat + ((beats_s - sbeat > 9'd64) ? 9'd64 : (beats_s - sbeat));
            end
            // DMA: wait for the host's start, then a beat at a time ring -> main RAM
            G_DMAW: if (dma_go) begin dma_busy <= 1'b1; g <= G_DB; end
            // (the compare of the bytes done with the length is registered (dfin) and read in the second clock of the state: it was a 32-bit
            //  compare into the state register)
            G_DB: if (!dwt) dwt <= 1'b1; else begin
                dwt <= 1'b0;
                if (dfin) begin scnt <= 16'd0; g <= G_NEED; end
                else if (sbeat == beats_s) begin sbeat <= 9'd0; fad <= fad + 24'd1; scnt <= scnt - 16'd1; g <= G_NEED; end
                else begin br_go <= 1'b1; br_a <= sect_b; g <= G_DBW; end
            end
            G_DBW: if (br_v) begin m_wr_req <= 1'b1; m_wr_addr <= dma_wa; m_wr_data <= br_q; g <= G_DBV; end
            G_DBV: if (m_wr_req && m_wr_ready) begin
                m_wr_req <= 1'b0; dma_wa <= dma_wa + 21'd1; sbeat <= sbeat + 9'd1;
                gd_lend <= gd_lend + 22'd1; g <= G_DB;
            end
            default: ;
        endcase
        if (rst) begin
            m_rd_req <= 1'b0; br_busy <= 1'b0;
`ifdef DBG_RBK
            rb_s <= 2'd0; rb_ab <= 1'b0;
`endif
            dwt <= 1'b0; nw <= 1'b0; g <= G_IDLE; status <= 8'h00; error <= 8'd0; ireason <= 8'd0; secnum <= 8'h06; feat <= 8'd0; drvsel <= 8'd0; cyl <= 16'd0;
            nien <= 1'b0; intrq <= 1'b0; dma_en <= 1'b0; dma_go <= 1'b0; dma_busy <= 1'b0; dma_a <= '0; dma_len <= '0; gd_lend <= '0; dma_dir <= 1'b0;
            win_lo <= '0; win_n <= '0; dtype <= 8'd0; ntoc <= 8'd0; nsess <= 8'd0; pres_q <= 1'b0; m_wr_req <= 1'b0; dma_wa <= '0;
        end
    end
    assign irq_cmd = intrq && !nien;
    always_ff @(posedge clk) begin
        opc   <= op == 8'hA0 ? pb[0] : 8'hFF;
        begin
            logic [7:0] opn; opn = op == 8'hA0 ? pb[0] : 8'hFF;
            o_fin0 <= opn == 8'h00 || opn == 8'h70; o_71 <= opn == 8'h71; o_11 <= opn == 8'h11; o_12 <= opn == 8'h12; o_13 <= opn == 8'h13;
            o_14 <= opn == 8'h14; o_15 <= opn == 8'h15; o_20 <= opn == 8'h20 || opn == 8'h21; o_30 <= opn == 8'h30; o_40 <= opn == 8'h40;
        end
        f_11a <= pb[2] == 8'd18 && pb[4] == 8'd8;
        f_11b <= pb[2] == 8'd0 && pb[4] == 8'd10;
        f_toc <= pb[1] < ntoc;
        f_ses <= pb[2] < nsess;
        f_scd <= pb[3] == 8'd0 && ((pb[1] == 8'd1 && pb[4] == 8'd14) || (pb[1] == 8'd0 && pb[4] == 8'd100));
    end
    logic [7:0] d_op;
    logic [3:0] d_np, d_nr;
    logic       d_dec;
    always_ff @(posedge clk) begin
        d_dec <= g == G_DEC;
        if (g == G_DEC && !d_dec) begin d_op <= pb[0]; d_np <= d_np + 4'd1; if (pb[0] == 8'h30) d_nr <= d_nr + 4'd1; end
        if (rst) begin d_np <= '0; d_nr <= '0; d_op <= '0; end
    end
    assign dbg = {d_op, d_np, d_nr};
    // observation (the overlay): the first four CD_READs {FAD, count} (32 bits each: the FAD's 24 bits, a zero, the count's 7) and the opcodes of the
    // last eight packets (the newest in the low byte)
    logic [127:0] h_rd;
    logic [63:0]  h_op;
    logic [2:0]   h_rn;
    logic         h_dec;
    always_ff @(posedge clk) begin
        h_dec <= g == G_DEC;
        if (g == G_DEC && !h_dec) h_op <= {h_op[55:0], pb[0]};
        if (disc_req && h_rn != 3'd4) begin h_rd <= {h_rd[95:0], disc_fad, 1'b0, disc_cnt}; h_rn <= h_rn + 3'd1; end
        if (rst) begin h_rd <= '0; h_op <= '0; h_rn <= '0; end
    end
    assign dbg_h = {h_rd, h_op};
    // observation (macro EV_GR): the last six reads of this block's registers that differ from the one before them: {the read's address (10 bits), 6'd0, the low 16 bits of the word}
    logic [191:0] r_h; logic [25:0] r_last, r_q; logic r_v;
    always_ff @(posedge clk) begin
        r_q <= {p_raddr, p_rdata[15:0]}; r_v <= p_rdone;                  // registered first: the word comes out of a long mux
        if (r_v && r_q[25:16] < 10'h140 && r_q != r_last) begin r_last <= r_q; r_h <= {r_h[159:0], 6'd0, r_q}; end      // only 0x5F7000..0x5F74FF (the G2 DMA channels are polled all the time)
        if (rst) begin r_h <= '0; r_last <= '0; r_v <= 1'b0; end
    end
    assign dbg_r = r_h;
    logic [191:0] q6_h;
    always_ff @(posedge clk) begin
        if (disc_req) q6_h <= {q6_h[159:0], disc_fad, 1'b0, disc_cnt};
        if (rst) q6_h <= '0;
    end
    assign dbg_q6 = q6_h;
    // the sum of the words of one DMA transfer (reset when the host starts it, kept when it ends): to compare with the image's
    logic [191:0] ds_h; logic [11:0] bn; logic [31:0] bs0, bs1; logic ds_go_q;
    always_ff @(posedge clk) begin
        ds_go_q <= dma_busy; ds_irq_q <= irq_dma;
        if (dma_busy && !ds_go_q) ds_sum <= '0;
        else if (m_wr_req && m_wr_ready) ds_sum <= ds_sum + m_wr_data[31:0] + m_wr_data[63:32];
        if (ds_irq_q) ds_h <= {ds_h[159:0], ds_sum};
        if (dma_busy && !ds_go_q) begin bn <= '0; bs0 <= '0; bs1 <= '0; end
        else if (m_wr_req && m_wr_ready) begin
            bn <= bn + 12'd1;
            if (bn[11:7] != 5'd0) bs1 <= bs1 + m_wr_data[31:0] + m_wr_data[63:32];
            else bs0 <= bs0 + m_wr_data[31:0] + m_wr_data[63:32];
        end
        if (rst) begin ds_sum <= '0; ds_h <= '0; bn <= '0; bs0 <= '0; bs1 <= '0; end
    end
    assign dbg_ds = ds_h;
`ifdef DBG_RBK
    assign dbg_rs = {rb_sum, rb_ds, rb_ab, rb_s, 11'd0, rb_n_l, 64'd0};   // the read-back probe: {sum read back, sum written, {aborted, state, beats left}}
`else
    assign dbg_rs = 160'd0;
`endif
    assign dbg_da = {dma_a[23:12], bn};
    assign dbg_bs = {bs1, bs0};
    // observation (macro EV_GD): {the last CD_READ's FAD (24), a zero, its count (7)} {CD_READs taken (16), packets taken (16)} {0, the command state (5), status, error,
    // interrupt reason} {the DMA flags, GDLEND} {the last packet's bytes 0..3} {0, the DMA length}
    logic [23:0] x_fad; logic [6:0] x_cnt; logic [15:0] x_nr, x_np; logic x_dec;
    always_ff @(posedge clk) begin
        x_dec <= g == G_DEC;
        if (disc_req) begin x_fad <= disc_fad; x_cnt <= disc_cnt; x_nr <= x_nr + 16'd1; end
        if (g == G_DEC && !x_dec) x_np <= x_np + 16'd1;
        if (rst) begin x_fad <= '0; x_cnt <= '0; x_nr <= '0; x_np <= '0; end
    end
    // the DMA: {enable, go, busy, direction, the command interrupt level, nien, dflag, the sector's feature bit 0}, GDLEND, the DMA length
    assign dbg_x = {x_fad, 1'b0, x_cnt, x_nr, x_np, 3'd0, 5'(g), status, error, ireason,
                    dma_en, dma_go, dma_busy, dma_dir, intrq, nien, dflag, feat[0], {gd_lend[23:3], 3'd0},
                    pb[0], pb[1], pb[2], pb[3], 8'd0, dma_len[23:0]};
endmodule
`default_nettype wire
