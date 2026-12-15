// Multiplier of the incremental 200 MHz SH-4 (MUL.L, MULS.W, MULU.W, DMULS.L, DMULU.L): operands are prepared at the end of RR (the DSP input registers), then
//   clock 0 (X)  : four 18 x 18 partial products (DSP, output registers)
//   clock 1      : mid = pp01 + pp10 (cross terms), q00, q11 registered
//   clock 2      : lo = q00[31:0] + (mid[15:0] << 16) with its carry; hA = high words (q00[35:32] + mid[36:16]); q11b
//   clock 3      : MACL: `lo` is valid (merged into the result pipeline in M3, the same stage as the data of a load); hi = hA + q11b + carry
//   clock 4+     : MACH: `hi` (held) is valid for the second micro-op of DMUL (it is in M3 one clock behind the first)
// A micro-op that is squashed (sq) clears its select flags; the select flags are registers one clock ahead of M3.
module bu2_mulu (
  input  logic        clk, sq,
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
  (* keep *) wire sg_al = slo_r & ra_r[15], sg_bl = slo_r & rb_r[15], sg_ah = shi_r & ra_r[31], sg_bh = shi_r & rb_r[31];     // the sign bits of the operands: a LUT of their own, so that the DSP-side registers have two LUTs behind the select flags (hold, fast corner)
  always_ff @(posedge clk) begin
    mg_r <= mgo; ra_r <= ra; rb_r <= rb; mw_r <= mw; shi_r <= shi; slo_r <= slo; v0_r <= v0; h0_r <= h0;
    al <= {{2{sg_al}}, ra_r[15:0]} & {18{mg_r[0]}};                bl <= {{2{sg_bl}}, rb_r[15:0]} & {18{mg_r[1]}};          // (the operands are zero when no multiply is in the stage: a real LUT in front of the DSP-side registers, so that their hold check has a LUT's delay behind it)
    ah <= (mw_r ? 18'sd0 : {{2{sg_ah}}, ra_r[31:16]}) & {18{mg_r[2]}}; bh <= (mw_r ? 18'sd0 : {{2{sg_bh}}, rb_r[31:16]}) & {18{mg_r[3]}};
    pp00 <= al * bl; pp01 <= al * bh; pp10 <= ah * bl; pp11 <= ah * bh;
    mid <= pp01 + pp10; q00 <= pp00; q11 <= pp11;
    {lo_c, lo} <= {1'b0, q00[31:0]} + {1'b0, mid[15:0], 16'd0};
    hA <= {{28{q00[35]}}, q00[35:32]} + {{11{mid[36]}}, mid[36:16]};
    q11b <= q11[31:0];
    if (hi_en) hi <= hA + q11b + {31'd0, lo_c};
    x_l <= v0_r & ~sq; m1_l <= x_l & ~sq; m2_l <= m1_l & ~sq; sl_q <= {2{m2_l & ~sq}}; hi_en <= m2_l & ~sq;
    x_h <= h0_r & ~sq; m1_h <= x_h & ~sq; m2_h <= m1_h & ~sq; sh_q <= {2{m2_h & ~sq}};
  end
endmodule
