// Multiplier of the incremental 200 MHz SH-4 (MUL.L, MULS.W, MULU.W, DMULS.L, DMULU.L): operands are prepared at the end of RR (the DSP input registers), then
//   clock 0 (X)  : four 18 x 18 partial products (DSP, output registers)
//   clock 1      : mid = pp01 + pp10 (cross terms), q00, q11 registered
//   clock 2      : lo = q00[31:0] + (mid[15:0] << 16) with its carry; hA = high words (q00[35:32] + mid[36:16]); q11b
//   clock 3      : MACL: `lo` is valid (merged into the result pipeline in M3, the same stage as the data of a load); hi = hA + q11b + carry
//   clock 4+     : MACH: `hi` (held) is valid for the second micro-op of DMUL (it is in M3 one clock behind the first)
// A micro-op that is squashed (sq) clears its select flags; the select flags are registers one clock ahead of M3.
//
// MAC.W / MAC.L (docs/cpu-200mhz-incremental.md "MAC.W / MAC.L"): the unit also holds the two loaded operands, the product and the accumulate passes; the product uses the same DSP blocks, the accumulate the adders of `lo` / `hi`.
//   LD1 (xc ma1, M4)  : the load data goes into ra_r, which holds it (tok) until LD2 (and across a replay of the instruction: LD1 is then skipped by RR, see bu2_rr: the cache lines of the two operands may conflict)
//   LD2 (xc ma2, M4)  : the load data goes into rb_r, the product starts (the same pipeline as MUL: `lo` valid 5 clocks later, `lh` holds it)
//   ACS (RR, xc acs)  : MACH / MACL are read from the register file (ra_r / rb_r); pass A (clock after RR): P_lo + MACL; pass B: P_hi + MACH + carry; the result (saturation: S = 1) is injected in front of the product adders and
//                       arrives in lo / hi 6 clocks after the RR of ACS; ACH / ACL (the two micro-ops behind it: the register file writes of MACH / MACL) select hi / lo in their M4 (sh_q / sl_q)
//   S = 0: 64-bit sum of {MACH, MACL} + the (sign-extended) product. MAC.L S = 1: 48-bit saturation (MACH[31:16] unchanged); MAC.W S = 1: 32-bit saturation of MACL, MACH bit 0 = overflow.
module bu2_mulu (
  input  logic        clk, sq, rst,
  input  logic [31:0] ld_d,                     // MAC: the load data of the micro-op in M4 (aligned, zero extended)
  input  logic        m4_hw,                    // the load in M4 is a halfword (MAC.W)
  input  logic        xf_ma1, xf_ma2, xf_ach, xf_acl,  // X: the micro-op is LD1 / LD2 / ACH (its result is hi) / ACL (lo) (a valid micro-op with that xc bit: registers of RR)
  input  logic        c_acs, c_aw,          // RR: the micro-op that issues is ACS (reads MACH / MACL: starts the accumulate); c_aw: MAC.W (on ACS)
  input  logic        s_bit,                    // SR.S
  input  logic        cm, ev_clr,               // the micro-op that was in M4 commits (its register file write is enabled: LD1 / LD2 write the scratch register; valid in M5) / an exception or a branch event is raised: the operand token is dropped
  output logic        tok,                      // LD1's data is in ra_r (a replay of the instruction skips LD1)
  input  logic [31:0] ra, rb,                   // register file read data of RR (the operands)
  input  logic        mw, shi, slo,             // kind: 16-bit halves only / the high halves are signed / the low halves are signed (registers of RR)
  input  logic        v0, h0,                   // the micro-op (MUL / the MACH half of DMUL) issues in this clock
  input  logic [3:0]  mgo,                      // v0 | h0, four private cones of RR (a LUT that feeds four registers leaves three of them on the slow asdata input)
  output logic [31:0] lo, hi,
  output logic [1:0]  sl_q, sh_q                // M3: the result of the micro-op is `lo` / `hi` (two copies of each select: 16 bits each)
);
  (* dont_merge, preserve *) logic hi_en;      // the enable of the 32 hi flops: a copy of sl_q of its own (sl_q selects the result in the register file write data)
  (* dont_merge, preserve *) logic [3:0] mg_r;      // mg_r: a multiply is in the stage (one copy per DSP-side operand register: 18 loads each; the DSP blocks sit far from everything)
   logic [31:0] ra_r, rb_r; logic mw_r, shi_r, slo_r, v0_r, h0_r;          // one more register stage in front of the DSP blocks (they sit far from the register file): the result is valid one clock later (M4)
  logic signed [17:0] al, ah, bl, bh;
  logic signed [35:0] pp00, pp01, pp10, pp11, q00, q11;
  logic signed [36:0] mid;
  logic x_l, m1_l, m2_l, x_h, m1_h, m2_h;
  logic [31:0] hA, q11b; logic lo_c;
  logic [31:0] ma_a, ma_b; logic ms_r;                                // MAC: the two loaded operands (H1 / H2), then MACH (sign extended for MAC.L S = 1) / MACH; the DSP operands are (ma_a, ma_b) in the clock after the capture of LD2 (ms_r), else (ra_r, rb_r) = the register file read data
  wire [31:0] opA = ms_r ? ma_a : ra_r, opB = ms_r ? ma_b : rb_r;
  (* keep *) wire sg_al = slo_r & opA[15], sg_bl = slo_r & opB[15], sg_ah = shi_r & opA[31], sg_bh = shi_r & opB[31];     // the sign bits of the operands: a LUT of their own, so that the DSP-side registers have two LUTs behind the select flags (hold, fast corner)
  // ---- MAC.W / MAC.L state. The product runs in the pipeline above (started at M4 of LD2, `lo` valid 5 clocks later and held by `lh`); the accumulate has adders of its own (accL / accH: registered operands, registered results)
  //      and its result is injected into the registers in front of the product adders (q00 / q11b / hA: a multiplexer at the D side, nothing in front of the carry chains of `lo` / `hi`), so that it leaves the unit through lo / hi.
  //      Clocks behind the RR of ACS (r):  r + 1 (pa)  accL = P_lo + MACL (carry accC, overflow flag of the 32-bit sum);   MACH is copied into ma_a (MAC.L S = 1: MACH[15:0] sign extended) and ma_b
//                                        r + 2 (pb)  accH = P_hi + MACH + accC
//                                        r + 3 (pf)  the saturation flag (S = 1) into a register
//                                        r + 4 (pc)  the result goes into q00 / q11b (hA = 0)
//                                        r + 5 (pe)  lo / hi take it (the product adders: q00 + 0, hA + q11b + 0): valid from r + 6 (the M4 of the micro-op behind ACS, ACH, is r + 6 at the earliest)
  logic f2a, f3a, f4a, f5a, f2b, f3b, f4b, f5b, mv_r, mx_x, mx_m1, mx_m2, hi_en2, lh;
  logic d1, d2, d3, d4, d5, g2, g3, g4, e2, e3, e4, ov_w, accC, svH, svL;
  (* dont_merge, preserve *) logic [3:0] pcq, mw1q, ml1q; logic [3:0] p_eq; logic ovq;          // private copies of the select flags of the injection (16 loads each)
  (* preserve *) logic [31:0] accL, accH;
  integer cyc = 0;
  logic f6a, f6b;
  wire cap1 = f5a, cap2 = f5b;      // (the DSP operands are loaded whether the load of LD2 commits or not: only the product flags are gated, one clock later, by the register file write enable)
  wire pa = d1, pb = d2, pf = d3, pe = d5;
  wire l1 = ml1q[0];
  wire [32:0] asum = {1'b0, lo} + {1'b0, rb_r};
  wire [32:0] hsum = {hi, 1'b1} + {ma_a, accC};                       // (the carry in as the extra LSB: one plain chain)
  wire [32:0] lsum2 = {1'b0, q00[31:0]} + {1'b0, mid[15:0], 16'd0};
  (* keep *) wire [3:0] satq;      // (S = 1) the 48-bit result of MAC.L does not fit (bits 31:15 of the high word are not all equal: partial equalities registered in pass F) / MAC.W: the 32-bit sum overflowed; one private cone per byte of the result
  assign satq[0] = ml1q[0] & ~(&p_eq) | ovq; assign satq[1] = ~(&p_eq) & ml1q[1] | ovq; assign satq[2] = ovq | (ml1q[2] & ~(&p_eq)); assign satq[3] = ml1q[3] & ~(&p_eq) | ovq;
  always_ff @(posedge clk) begin
    mg_r <= mgo | {4{f5b}}; mw_r <= f5b ? m4_hw : mw; shi_r <= f5b ? ~m4_hw : shi; slo_r <= f5b ? m4_hw : slo; v0_r <= v0; h0_r <= h0;
    ra_r <= ra; rb_r <= rb;                       // (the register file read data: nothing in front of these registers any more)
    al <= {{2{sg_al}}, opA[15:0]} & {18{mg_r[0]}};                bl <= {{2{sg_bl}}, opB[15:0]} & {18{mg_r[1]}};          // (the operands are zero when no multiply is in the stage: a real LUT in front of the DSP-side registers, so that their hold check has a LUT's delay behind it)
    ah <= (mw_r ? 18'sd0 : {{2{sg_ah}}, opA[31:16]}) & {18{mg_r[2]}}; bh <= (mw_r ? 18'sd0 : {{2{sg_bh}}, opB[31:16]}) & {18{mg_r[3]}};
    pp00 <= al * bl; pp01 <= al * bh; pp10 <= ah * bl; pp11 <= ah * bh;
    mid <= pp01 + pp10; q11 <= pp11;
    // the result of the accumulate goes into q00 / q11b (a multiplexer at their D side; hA is zero: the DSP pipeline is idle behind the product of the MAC), the product adders pass it to lo / hi
    for (int k = 0; k < 32; k++) begin
      q00[k]  <= pcq[k/8] ? (satq[k/8] ? ((k == 31) ? svH : svL) : accL[k]) : pp00[k];
      q11b[k] <= pcq[k/8] ? (mw1q[k/8] ? (ma_b[k] | ((k == 0) & ov_w)) : ml1q[k/8] ? ((k >= 16) ? ma_b[k] : satq[k/8] ? ((k == 15) ? ~svL : svL) : accH[k]) : accH[k]) : q11[k];
    end
    q00[35:32] <= pp00[35:32];
    hA <= {{28{q00[35]}}, q00[35:32]} + {{11{mid[36]}}, mid[36:16]};
    if (~lh | pe) lo <= lsum2[31:0];
    lo_c <= lsum2[32];
    if (hi_en | hi_en2 | pe) hi <= hA + q11b + {31'd0, lo_c};
    x_l <= v0_r & ~sq; m1_l <= x_l & ~sq; m2_l <= m1_l & ~sq; sl_q <= {2{(m2_l | e4) & ~sq}}; hi_en <= m2_l & ~sq;
    x_h <= h0_r & ~sq; m1_h <= x_h & ~sq; m2_h <= m1_h & ~sq; sh_q <= {2{(m2_h | g4) & ~sq}};
  end
  // ---- the MAC state: capture chains, product chain (T = the clock of the capture of LD2; `lo` is valid in T + 5, hi in T + 6), accumulate chains, operand token. Not instantiated when bu2_pkg::MAC_EN = 0 (decoder step < 24)
  generate if (bu2_pkg::MAC_EN) begin : g_mac
    always_ff @(posedge clk) begin
      ms_r <= f5b;
      if (cap1) ma_a <= ld_d; else if (pa) ma_a <= {l1 ? {16{ra_r[15]}} : ra_r[31:16], ra_r[15:0]};      // (LD1's data; at pass A: MACH, for MAC.L S = 1 MACH[15:0] sign extended)
      if (cap2) ma_b <= ld_d; else if (pa) ma_b <= ra_r;                                                  // (LD2's data; at pass A: MACH, kept for the result of the S = 1 modes)
      if (pa) begin {accC, accL} <= asum; ov_w <= (lo[31] == rb_r[31]) & (asum[31] != lo[31]); end
      if (pb) accH <= hsum[32:1];
      if (pf) begin p_eq <= {accH[15] ~^ accH[31], &(accH[20:16] ~^ {5{accH[31]}}), &(accH[25:21] ~^ {5{accH[31]}}), &(accH[30:26] ~^ {5{accH[31]}})}; ovq <= mw1q[0] & ov_w; svH <= ml1q[0] ? ~accH[31] : ~accL[31]; svL <= ml1q[0] ? ~accH[31] : accL[31]; end
      f2a <= xf_ma1 & ~sq; f3a <= f2a & ~sq; f4a <= f3a & ~sq; f5a <= f4a & ~sq; f6a <= f5a & ~sq;
      f2b <= xf_ma2 & ~sq; f3b <= f2b & ~sq; f4b <= f3b & ~sq; f5b <= f4b & ~sq; f6b <= f5b & ~sq;
      mv_r <= f5b & ~sq; mx_x <= mv_r & cm & ~sq; mx_m1 <= mx_x & ~sq; mx_m2 <= mx_m1 & ~sq; hi_en2 <= mx_m2 & ~sq;
      lh <= (mx_m2 | lh) & ~e4 & ~sq & ~rst;         // (lo is held until the edge in front of the M4 clock of ACL, in which it is selected: a MUL right behind ACL takes it in the next edge)
      d1 <= c_acs & ~sq; d2 <= d1 & ~sq; d3 <= d2 & ~sq; d4 <= d3 & ~sq; d5 <= d4 & ~sq; pcq <= {4{d3 & ~sq}};
      g2 <= xf_ach & ~sq; g3 <= g2 & ~sq; g4 <= g3 & ~sq;
      e2 <= xf_acl & ~sq; e3 <= e2 & ~sq; e4 <= e3 & ~sq;
      if (c_acs) begin mw1q <= {4{s_bit & c_aw}}; ml1q <= {4{s_bit & ~c_aw}}; end
      if (rst | ev_clr) tok <= 1'b0; else if (f6a & cm) tok <= 1'b1; else if (f6b & cm) tok <= 1'b0;
`ifdef BU2_MACDBG
      cyc <= cyc + 1; if (tok & ((f6b & cm) | ev_clr)) $display("MACTOKCLR %0d cap2cm=%b ev_clr=%b", cyc, f6b & cm, ev_clr); if (~tok & f6a & cm) $display("MACTOKSET %0d", cyc); if (xf_ma1 | xf_ma2 | c_acs | xf_ach | xf_acl) $display("MACX %0d ma1=%b ma2=%b acs=%b ach=%b acl=%b", cyc, xf_ma1, xf_ma2, c_acs, xf_ach, xf_acl);
      if (sl_q[0] | sh_q[0]) $display("MACSEL %0d sl=%b sh=%b lo=%08x hi=%08x lh=%b", cyc, sl_q[0], sh_q[0], lo, hi, lh);
      if (cap1 | cap2 | mx_x | mx_m2 | hi_en2 | pa | pb | pf | pe) $display("MACDBG cap1=%b cap2=%b cm=%b mxx=%b mxm2=%b hien2=%b pa=%b pb=%b pf=%b pe=%b lh=%b tok=%b | ld_d=%08x ra_r=%08x rb_r=%08x lo=%08x hi=%08x accL=%08x accH=%08x", cap1, cap2, cm, mx_x, mx_m2, hi_en2, pa, pb, pf, pe, lh, tok, ld_d, ra_r, rb_r, lo, hi, accL, accH);
`endif
`ifdef BU2_DBG
      if (pa & ~lh) $display("MAC TIMING: pass A before the product is valid");
`endif
    end
  end else begin : g_nomac
    assign ms_r = 1'b0; assign ma_a = '0; assign ma_b = '0; assign accL = '0; assign accH = '0; assign accC = 1'b0; assign ov_w = 1'b0; assign p_eq = '0; assign ovq = 1'b0; assign svH = 1'b0; assign svL = 1'b0;
    assign f2a = 1'b0; assign f3a = 1'b0; assign f4a = 1'b0; assign f5a = 1'b0; assign f6a = 1'b0; assign f2b = 1'b0; assign f3b = 1'b0; assign f4b = 1'b0; assign f5b = 1'b0; assign f6b = 1'b0;
    assign mv_r = 1'b0; assign mx_x = 1'b0; assign mx_m1 = 1'b0; assign mx_m2 = 1'b0; assign hi_en2 = 1'b0; assign lh = 1'b0; assign d1 = 1'b0; assign d2 = 1'b0; assign d3 = 1'b0; assign d4 = 1'b0; assign d5 = 1'b0; assign pcq = '0;
    assign g2 = 1'b0; assign g3 = 1'b0; assign g4 = 1'b0; assign e2 = 1'b0; assign e3 = 1'b0; assign e4 = 1'b0; assign mw1q = '0; assign ml1q = '0; assign tok = 1'b0;
  end endgenerate
endmodule
