// Fetch front end of the incremental 200 MHz SH-4: PC / next-PC mux, direct-mapped I-cache (M10K tags + data), a 4-slot window FIFO with credit flow control,
// the halfword register `dq_*` the decoder takes from, and the miss / fill FSM. Every register is reached through at most two LUT levels (see docs/cpu-200mhz-incremental.md).
//   S0  the window address is in (ln_q, w_q); the RAM address registers load npc_* at the same edge as ln_q / w_q
//   S1  M10K output registers: tag and data; pc1; tag compare (2 levels) -> hit_q, window staged in w2_*
//   S2  FIFO write (a free slot takes the staged window every clock; sv says when it is valid), miss detection from hit_q
//   S3  dq_ir <= halfword select of the head slot (one-hot ring over 4 slots x 4 halfwords)
// The sequential PC is split: the 2 low bits of the window address count on their own, the line part (27 bits) takes its +1 from a register (lninc_q, valid one clock after any
// change of the line part: `inc_ok`). Not here (added with the core): uncached fetch (P2), ICE, ICI, address errors.
module bu2_ifq #(
  parameter int ISETB = 8                       // 2^ISETB lines of 32 bytes
) (
  input  logic        clk,
  input  logic        rst,
  input  logic [2:0]  redir_vv,                 // a registered redirect, in three copies of one register (dont_merge in the caller): everything fetched so far is dropped
                                                // [0] the PC / address group, [1] the kill group (valid bits, FIFO), [2] the control group (credits, FSM)
  input  logic [31:0] redir_pc,
  output logic        dq_v,
  output logic [15:0] dq_ir,
  output logic [31:0] dq_pc,
  input  logic        dq_pop,                   // the consumer takes dq_* this clock (from a register)
  output logic        rd_req,
  output logic [28:0] rd_addr,
  input  logic        rd_ready,
  input  logic        rd_valid,
  input  logic [63:0] rd_data,
  input  logic        rd_last
);
  localparam int TW = 28 - ISETB - 5 + 2;       // tag bits + valid
  localparam int NS = 4;                        // FIFO slots
  typedef enum logic [2:0] {S_RUN, S_REQ, S_FILL, S_CHK, S_REF} st_t;
  st_t st;
  wire rv_p = redir_vv[0], rv_k = redir_vv[1], rv_c = redir_vv[2];
  logic        run_q, ref_q;                    // state flags as registers
  logic        rpend;                           // a redirect arrived while a fill was running: its window is fetched after the fill
  logic [28:0] raddr; logic [1:0] rh;
  // ---- S0: the PC
  logic [28:0] maddr; logic [1:0] mh;           // the window that missed (and its start halfword)
  logic [26:0] ln_q, lninc_q; logic [1:0] w_q; logic inc_ok, cr_nz;
  wire         w3  = (w_q == 2'd3);
  wire         adv = run_q & cr_nz & inc_ok;    // the next window of the stream is fetched
  logic [26:0] npc_ln; logic [1:0] npc_w;
  always_comb begin
    npc_ln = rv_p ? redir_pc[31:5] : ref_q ? maddr[28:2] : (adv & w3) ? lninc_q : ln_q;
    npc_w  = rv_p ? redir_pc[4:3]  : ref_q ? maddr[1:0]  : adv ? (w_q + 2'd1) : w_q;
  end
  always_ff @(posedge clk) begin
    if (rst) begin ln_q <= 27'h5000000 >> 0; w_q <= 2'd0; end else begin ln_q <= npc_ln; w_q <= npc_w; end
    lninc_q <= ln_q + 27'd1;
    inc_ok  <= ~(rv_c | ref_q | (adv & w3)) & ~rst;
  end
  logic [63:0] dq_data; logic [TW-1:0] tq;
  logic        wd_v, wt_v; logic [ISETB+1:0] wd_a; logic [ISETB-1:0] wt_a; logic [TW-1:0] wt_d; logic [63:0] wd_d;
  wire  [ISETB+1:0] ra_d = {npc_ln[ISETB-1:0], npc_w};
  bu2_ram #(.AW(ISETB+2), .DW(64), .OREG(1)) u_d (.clk, .we(wd_v), .wa(wd_a), .wd(wd_d), .ra(ra_d), .q(dq_data));
  bu2_ram #(.AW(ISETB),   .DW(TW), .OREG(1)) u_t (.clk, .we(wt_v), .wa(wt_a), .wd(wt_d), .ra(npc_ln[ISETB-1:0]), .q(tq));
  // valid / start halfword with the window address
  logic        fv0, fv1, fv2, miss3;
  logic [1:0]  fh0, fh1, fh2;
  logic [28:0] pc1, pc2;
  always_ff @(posedge clk) begin
    if (rst) begin fv0 <= 1'b1; fv1 <= 1'b0; fv2 <= 1'b0; end
    else begin
      fv0 <= (rv_k & (run_q | ref_q)) | ((ref_q | adv) & ~miss3);        // (a redirect during a fill only leaves its target behind: rpend)
      fv1 <= fv0 & ~rv_k & ~miss3;
      fv2 <= fv1 & ~rv_k & ~miss3;
    end
    fh0 <= rst ? 2'd0 : rv_p ? redir_pc[2:1] : ref_q ? mh : 2'd0;
    pc1 <= {ln_q, w_q}; fh1 <= fh0; fh2 <= fh1;
  end
  // ---- S1: compare (two LUT levels), stage the window
  logic        hit_q; logic [63:0] w2_d;
  wire         hit = tq[TW-1] & (tq[TW-2:0] == pc1[25:ISETB+2]);
  always_ff @(posedge clk) begin
    hit_q <= hit; w2_d <= dq_data; pc2 <= pc1;
  end
  assign miss3 = fv2 & ~hit_q & ~rv_c;
  // ---- S2: FIFO write
  (* ramstyle = "logic" *) logic [63:0] sd [0:NS-1]; (* ramstyle = "logic" *) logic [28:0] sp [0:NS-1]; (* ramstyle = "logic" *) logic [1:0] sh [0:NS-1];
  logic [NS-1:0] sv; logic [1:0] wp, rp; logic [15:0] sel16;     // sel16: one-hot {rp, h}, the halfword the next load takes
  logic        wr, ld, popw;
  assign wr = fv2 & hit_q & ~rv_k;
  always_ff @(posedge clk) begin
    for (int k = 0; k < NS; k++) if (~sv[k]) begin sd[k] <= w2_d; sp[k] <= pc2; sh[k] <= fh2; end   // (a free slot takes the window every clock: it only becomes valid when wr says so)
  end
  // ---- S3: halfword register
  wire hv = sv[rp];
  assign ld   = (~dq_v | dq_pop) & hv & ~rv_k;
  wire h3 = sel16[3] | sel16[7] | sel16[11] | sel16[15];
  assign popw = ld & h3;
  logic [15:0] hsel;
  always_comb begin
    hsel = '0;
    for (int k = 0; k < NS; k++) for (int j = 0; j < 4; j++) hsel |= {16{sel16[4*k+j]}} & sd[k][16*j +: 16];
  end
  wire [1:0] hcur = {|(sel16 & 16'b1100_1100_1100_1100), |(sel16 & 16'b1010_1010_1010_1010)};
  always_ff @(posedge clk) begin
    if (rst | rv_k) begin sv <= '0; wp <= 2'd0; rp <= 2'd0; sel16 <= 16'h0001; dq_v <= 1'b0; end
    else begin
      if (wr) begin
        sv[wp] <= 1'b1; wp <= wp + 2'd1;
        if (sv == '0) begin rp <= wp; sel16 <= 16'h0001 << {wp, fh2}; end     // the first window of a stream: start at its halfword
      end
      if (ld) begin
        sel16 <= {sel16[14:0], sel16[15]};
        if (h3) begin sv[rp] <= 1'b0; rp <= rp + 2'd1; end
      end
      if (ld) dq_v <= 1'b1; else if (dq_pop) dq_v <= 1'b0;
    end
    if (ld) begin dq_ir <= hsel; dq_pc <= {sp[rp], hcur, 1'b0}; end
  end
  // ---- credits: free slots not committed to a window in flight (4 - slots in use - windows in flight); a credit comes back one clock after the slot is freed
  logic [2:0] cr, ns_q; logic popw_q;
  wire  [2:0] cr_nx = cr - {2'b0, adv} + {2'b0, popw_q};
  always_ff @(posedge clk) begin
    popw_q <= popw & ~rv_k;
    if (rst | rv_c) begin ns_q <= 3'd0; end else ns_q <= ns_q + {2'b0, wr} - {2'b0, popw};
    if (rst) begin cr <= 3'd3; cr_nz <= 1'b1; end
    else if (rv_c) begin cr <= 3'd3; cr_nz <= 1'b1; end                                    // (the redirect's own window uses one)
    else if (ref_q) begin cr <= 3'd3 - ns_q; cr_nz <= (ns_q != 3'd3); end                    // (the refetched window uses one)
    else begin cr <= cr_nx; cr_nz <= (cr_nx != 3'd0); end
  end
  // ---- miss / fill FSM
  logic [1:0] beat;
  assign rd_req  = (st == S_REQ);
  assign rd_addr = {maddr[25:2], 5'd0};
  wire [ISETB-1:0] mix = maddr[ISETB+1:2];
  assign wd_v = (st == S_FILL) & rd_valid;
  assign wd_a = {mix, beat};
  assign wd_d = rd_data;
  assign wt_v = wd_v & rd_last;
  assign wt_a = mix;
  assign wt_d = {1'b1, maddr[25:ISETB+2]};
  always_ff @(posedge clk) begin
    if (rst) begin st <= S_RUN; run_q <= 1'b1; ref_q <= 1'b0; rpend <= 1'b0; beat <= 2'd0; end
    else begin
      if (rv_c && !(run_q | ref_q)) begin raddr <= redir_pc[31:3]; rh <= redir_pc[2:1]; rpend <= 1'b1; end
      case (st)
        S_RUN: begin
          maddr <= pc2; mh <= fh2;                                    // (loaded every clock: the value of the clock of the miss stays when the state leaves S_RUN)
          if (miss3) begin st <= S_REQ; run_q <= 1'b0; rpend <= 1'b0; end
        end
        S_REQ: if (rd_ready) begin st <= S_FILL; beat <= 2'd0; end
        S_FILL: if (rd_valid) begin
          beat <= beat + 2'd1;
          if (rd_last) st <= S_CHK;
        end
        S_CHK: if (!rv_c) begin
          if (rpend) begin maddr <= raddr; mh <= rh; end
          rpend <= 1'b0; st <= S_REF; ref_q <= 1'b1;
        end
        S_REF: begin st <= S_RUN; run_q <= 1'b1; ref_q <= 1'b0; end
        default: st <= S_RUN;
      endcase
    end
  end
endmodule
