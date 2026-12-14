// 200 MHz FLOAT and FTRC (single precision): the algorithm of sh4_fpu_misc (non-FPUSHARE), cut into stages of about two LUT levels or one carry chain. One operation per clock, latency FLT_LAT.
//   R1 magnitude / mantissa, class compares      R2 byte groups (FLOAT) / coarse right shift (FTRC)      R3 first byte (FLOAT) / fine right shift (FTRC)
//   R4 coarse left shift (FLOAT) / negate (FTRC) R5 leading zeros of the top byte                        R6 fine left shift, exponent
//   R7 round decision, range flags    R8 increment    R9 overflow / underflow    R10 pack, saturation  (R0: the inputs registered: latency 11)
module fp2_misc
  import sh4_fp_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
  input  logic        in_op,     // 0 FLOAT (a = integer), 1 FTRC (a = float)
  input  logic [31:0] in_a,
  input  logic        in_rm,
  output logic        out_v,
  output logic        out_vn,    // the value out_v takes in the next clock
  output logic [31:0] out_res,
  output logic [5:0]  out_flags
);
  `include "fp2_funcs.svh"
  // ---------------------------------------------------------------- R0: the inputs registered (the operand multiplexers of the controller end here)
  logic        r0_v, r0_op, r0_rm; logic [31:0] r0_a;
  always_ff @(posedge clk) begin r0_v <= in_v & ~rst; r0_op <= in_op; r0_a <= in_a; r0_rm <= in_rm; end
  // ---------------------------------------------------------------- R1
  logic        v1, op1, fs1, rm1, z1a, z1b, ef1, ge1, gt1, eq1, fa1, fb1, c3_1; logic [31:0] m1; logic [4:0] sa1;       // (the class compares of the operand as pieces: combined in R2)
  always_ff @(posedge clk) begin
    v1 <= r0_v & ~rst; op1 <= r0_op; rm1 <= r0_rm; fs1 <= r0_a[31]; z1a <= (r0_a[31:16] == 16'd0); z1b <= (r0_a[15:0] == 16'd0);
    m1  <= r0_op ? {1'b1, r0_a[22:0], 8'd0} : (r0_a[31] ? (~r0_a + 32'd1) : r0_a);
    sa1 <= 5'(8'd158 - r0_a[30:23]);
    ef1 <= (r0_a[30:23] == 8'hFF); ge1 <= (r0_a[30:23] >= 8'h9E); gt1 <= (r0_a[30:23] > 8'h9E); eq1 <= (r0_a[30:23] == 8'h9E); fa1 <= (r0_a[22:11] != 12'd0); fb1 <= (r0_a[10:0] != 11'd0); c3_1 <= (r0_a[30:23] < 8'd127);
  end
  // ---------------------------------------------------------------- R2
  wire z1 = z1a & z1b; wire c0_1 = ef1 & (fa1 | fb1), c1_1 = ge1, c2_1 = gt1 | (eq1 & (fa1 | fb1));
  logic        v2, op2, fs2, rm2, z2; logic [31:0] m2, tc2; logic [4:0] sa2; logic [2:0] cls2; logic [3:0] an2;
  always_ff @(posedge clk) begin
    v2 <= v1 & ~rst; op2 <= op1; fs2 <= fs1; rm2 <= rm1; z2 <= z1; m2 <= m1; sa2 <= sa1;
    // FTRC class: 0 NaN, 1 too big (+inf), 2 too small (-inf, NaN), 3 below one, 4 in range
    if (!fs1 && c0_1)      cls2 <= 3'd0;
    else if (!fs1 && c1_1) cls2 <= 3'd1;
    else if (fs1 && c2_1)  cls2 <= 3'd2;
    else if (c3_1)         cls2 <= 3'd3;
    else                   cls2 <= 3'd4;
    tc2 <= m1 >> {sa1[4:3], 3'b000};
    for (int g = 0; g < 4; g++) an2[g] <= |m1[31 - 8*g -: 8];
  end
  // ---------------------------------------------------------------- R3
  logic        v3, op3, fs3, rm3, z3; logic [31:0] m3, tf3; logic [2:0] cls3; logic [1:0] gi3;
  always_ff @(posedge clk) begin
    v3 <= v2 & ~rst; op3 <= op2; fs3 <= fs2; rm3 <= rm2; z3 <= z2; m3 <= m2; cls3 <= cls2;
    tf3 <= tc2 >> sa2[2:0];
    gi3 <= an2[0] ? 2'd0 : an2[1] ? 2'd1 : an2[2] ? 2'd2 : 2'd3;
  end
  // ---------------------------------------------------------------- R4
  logic        v4, op4, fs4, rm4, z4; logic [31:0] mc4, r4; logic [2:0] cls4; logic [1:0] gi4;
  always_ff @(posedge clk) begin
    v4 <= v3 & ~rst; op4 <= op3; fs4 <= fs3; rm4 <= rm3; z4 <= z3; cls4 <= cls3; gi4 <= gi3;
    mc4 <= m3 << {gi3, 3'b000};
    r4  <= fs3 ? (~tf3 + 32'd1) : tf3;
  end
  // ---------------------------------------------------------------- R5
  logic        v5, op5, fs5, rm5, z5; logic [31:0] mc5, r5; logic [2:0] cls5, lz5; logic [1:0] gi5;
  always_ff @(posedge clk) begin
    v5 <= v4 & ~rst; op5 <= op4; fs5 <= fs4; rm5 <= rm4; z5 <= z4; cls5 <= cls4; gi5 <= gi4; mc5 <= mc4; r5 <= r4;
    lz5 <= mc4[31] ? 3'd0 : mc4[30] ? 3'd1 : mc4[29] ? 3'd2 : mc4[28] ? 3'd3 : mc4[27] ? 3'd4 : mc4[26] ? 3'd5 : mc4[25] ? 3'd6 : 3'd7;
  end
  // ---------------------------------------------------------------- R6
  logic        v6, op6, fs6, rm6, z6; logic [31:0] r6; logic [2:0] cls6; logic signed [9:0] ex6;
  always_ff @(posedge clk) begin
    v6 <= v5 & ~rst; op6 <= op5; fs6 <= fs5; rm6 <= rm5; z6 <= z5; cls6 <= cls5;
    r6 <= op5 ? r5 : (mc5 << lz5);
    ex6 <= 10'sd158 - $signed({5'd0, gi5, lz5});
  end
  // ---------------------------------------------------------------- R7: rounding decision, range flags (FLOAT); FTRC passes
  logic        v7, op7, fs7, rm7, z7, up7, inx7, gt7, eq254_7, neg7, eq0_7; logic [31:0] r7; logic [2:0] cls7; logic [23:0] m24_7; logic [7:0] ex8_7;
  always_ff @(posedge clk) begin
    v7 <= v6 & ~rst; op7 <= op6; fs7 <= fs6; rm7 <= rm6; z7 <= z6; cls7 <= cls6; r7 <= r6;
    m24_7 <= r6[31:8]; ex8_7 <= ex6[7:0];
    up7 <= ~rm6 & r6[7] & ((|r6[6:0]) | r6[8]);
    inx7 <= r6[7] | (|r6[6:0]);
    gt7 <= (ex6 > 10'sd254); eq254_7 <= (ex6 == 10'sd254); neg7 <= ex6[9]; eq0_7 <= (ex6 == 10'sd0);
  end
  // ---------------------------------------------------------------- R8: increment of {exponent, fraction}
  logic        v8, op8, fs8, rm8, z8, inx8, gt8, eq254_8, neg8, eq0_8; logic [31:0] r8; logic [2:0] cls8; logic [30:0] sm8;
  always_ff @(posedge clk) begin
    v8 <= v7 & ~rst; op8 <= op7; fs8 <= fs7; rm8 <= rm7; z8 <= z7; cls8 <= cls7; r8 <= r7; inx8 <= inx7; gt8 <= gt7; eq254_8 <= eq254_7; neg8 <= neg7; eq0_8 <= eq0_7;
    sm8 <= {ex8_7, m24_7[22:0]} + {30'd0, up7};
  end
  // ---------------------------------------------------------------- R9: overflow / underflow
  logic        v9, op9, fs9, rm9, z9, inx9, ovf9, unf9; logic [31:0] r9; logic [2:0] cls9; logic [30:0] sm9;
  always_ff @(posedge clk) begin
    v9 <= v8 & ~rst; op9 <= op8; fs9 <= fs8; rm9 <= rm8; z9 <= z8; cls9 <= cls8; r9 <= r8; inx9 <= inx8; sm9 <= sm8;
    ovf9 <= gt8 | (eq254_8 & (sm8[30:23] == 8'hFF)); unf9 <= neg8 | (eq0_8 & (sm8[30:23] == 8'h00));
  end
  // ---------------------------------------------------------------- R10: pack / saturate
  assign out_vn = v9 & ~rst;
  always_ff @(posedge clk) begin
    out_v <= out_vn;
    out_flags <= 6'd0;
    if (!op9) begin
      if (z9)        out_res <= 32'd0;
      else if (unf9) begin out_res <= {fs9, 31'd0}; out_flags <= 6'b000011; end
      else if (ovf9) begin out_res <= rm9 ? {fs9, 31'h7F7FFFFF} : {fs9, 31'h7F800000}; out_flags <= 6'b000101; end
      else           begin out_res <= {fs9, sm9}; out_flags <= {5'd0, inx9}; end
    end else case (cls9)
      3'd0, 3'd2: begin out_res <= 32'h80000000; out_flags <= 6'b010000; end
      3'd1:       begin out_res <= 32'h7FFFFFFF; out_flags <= 6'b010000; end
      3'd3:       out_res <= 32'd0;
      default:    out_res <= r9;
    endcase
  end
endmodule

// 200 MHz FCMP/EQ and FCMP/GT: sh4_fpu_cmp split in two: the heavy part (the magnitude compare, the zero / NaN tests) is registered (A), the result is formed from the registers (B, combinational).
// The operands must be held for the clock after the one in which they are applied (as qr is during E and the start clock of an exclusive operation).
module fp2_cmp (
  input  logic        clk,
  input  logic        dbl,
  input  logic [63:0] a,
  input  logic [63:0] b,
  input  logic        gt,
  output logic        t,
  output logic        v
);
  // two register stages: slices of 8 bits (compare, equal, zero, NaN pieces), then their combination; t / v are formed from the second stage's registers
  logic [7:0] lt1, eq1, za1, zb1;
  logic       emd_a1, ems_a1, emd_b1, ems_b1, nzlo_a1, nzd_a1, nzs_a1, nzlo_b1, nzd_b1, nzs_b1, qd_a1, qs_a1, qd_b1, qs_b1, a63_1, b63_1, gt1, dbl1;
  logic [63:0] am, bm;
  always_comb begin am = a; bm = b; am[63] = 1'b0; bm[63] = 1'b0; end
  always_ff @(posedge clk) begin
    for (int k = 0; k < 8; k++) begin
      lt1[k] <= (am[8*k +: 8] < bm[8*k +: 8]); eq1[k] <= (am[8*k +: 8] == bm[8*k +: 8]); za1[k] <= (am[8*k +: 8] == 8'd0); zb1[k] <= (bm[8*k +: 8] == 8'd0);
    end
    emd_a1 <= (a[62:52] == 11'h7FF); ems_a1 <= (a[62:55] == 8'hFF); emd_b1 <= (b[62:52] == 11'h7FF); ems_b1 <= (b[62:55] == 8'hFF);
    nzlo_a1 <= (a[31:0] != 32'd0); nzd_a1 <= (a[51:32] != 20'd0); nzs_a1 <= (a[54:32] != 23'd0);
    nzlo_b1 <= (b[31:0] != 32'd0); nzd_b1 <= (b[51:32] != 20'd0); nzs_b1 <= (b[54:32] != 23'd0);
    qd_a1 <= a[51]; qs_a1 <= a[54]; qd_b1 <= b[51]; qs_b1 <= b[54];
    a63_1 <= a[63]; b63_1 <= b[63]; gt1 <= gt; dbl1 <= dbl;
  end
  logic lt_q, em_q, za_q, zb_q, na_q, nb_q, sa_q, sb_q, a63_q, b63_q, gt_q;
  logic lt_c;
  always_comb begin
    lt_c = lt1[0];
    for (int k = 1; k < 8; k++) lt_c = lt1[k] | (eq1[k] & lt_c);
  end
  always_ff @(posedge clk) begin
    lt_q <= lt_c;
    em_q <= &eq1; za_q <= &za1; zb_q <= &zb1;
    na_q <= dbl1 ? (emd_a1 & (nzlo_a1 | nzd_a1)) : (ems_a1 & nzs_a1);
    nb_q <= dbl1 ? (emd_b1 & (nzlo_b1 | nzd_b1)) : (ems_b1 & nzs_b1);
    sa_q <= (dbl1 ? (emd_a1 & (nzlo_a1 | nzd_a1)) : (ems_a1 & nzs_a1)) & (dbl1 ? qd_a1 : qs_a1);
    sb_q <= (dbl1 ? (emd_b1 & (nzlo_b1 | nzd_b1)) : (ems_b1 & nzs_b1)) & (dbl1 ? qd_b1 : qs_b1);
    a63_q <= a63_1; b63_q <= b63_1; gt_q <= gt1;
  end
  logic eq, g;
  always_comb begin
    eq = (za_q & zb_q) | (em_q & (a63_q == b63_q));
    if (a63_q != b63_q) g = ~a63_q & ~(za_q & zb_q);
    else if (!a63_q)    g = ~lt_q & ~em_q;
    else                g = lt_q;
    t = (gt_q ? g : eq) & ~(na_q | nb_q);
    v = sa_q | sb_q;
  end
endmodule
