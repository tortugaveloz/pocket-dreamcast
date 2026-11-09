// FLOAT, FTRC and FCMP/EQ, FCMP/GT (single precision), one register stage.
module sh4_fpu_misc
  import sh4_fp_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
  input  logic [1:0]  in_op,     // 0 FLOAT (a = integer), 1 FTRC (a = float), 2 FCMP/EQ, 3 FCMP/GT (a = FRn, b = FRm)
  input  logic [31:0] in_a,
  input  logic [31:0] in_b,
  input  logic        in_rm,
  input  logic        in_dn,     // (unused: denormal inputs convert and compare by value)
  output logic        out_v,
  output logic [31:0] out_res,
  output logic [5:0]  out_flags,
  output logic        out_t
);
  // Four register stages.
  //   R1: FLOAT magnitude, FTRC classification, FCMP result      R2: FLOAT leading-zero count, FTRC shift
  //   R3: FLOAT normalising shift, FTRC sign and saturation      R4: FLOAT rounding and packing, result select
  // ---------------------------------------------------------------- R1
  logic        v1, fs1, rm1; logic [1:0] op1; logic [31:0] mag1, a1; logic [2:0] cls1; logic t1; logic [5:0] fl1;
  logic a_nan, b_nan, a_snan, b_snan, a_z, b_z, eq, gt; logic [30:0] ma, mb;
  logic [30:0] mg;
  always_comb begin
    ma = in_a[30:0]; mb = in_b[30:0]; mg = in_a[30:0];
    a_nan = (ma > 31'h7F800000); b_nan = (mb > 31'h7F800000);
    a_snan = a_nan & in_a[22]; b_snan = b_nan & in_b[22];
    a_z = (ma == 0); b_z = (mb == 0);
    eq = (a_z & b_z) | (in_a == in_b);
    if (in_a[31] != in_b[31]) gt = ~in_a[31] & ~(a_z & b_z);
    else if (!in_a[31])       gt = (ma > mb);
    else                      gt = (ma < mb);
  end
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; op1 <= in_op; rm1 <= in_rm; a1 <= in_a;
    fs1  <= in_a[31];
    mag1 <= in_a[31] ? (~in_a + 32'd1) : in_a;
    // FTRC class: 0 NaN, 1 too big (+inf), 2 too small (-inf, NaN), 3 below one, 4 in range
    if (!in_a[31] && mg > 31'h7F800000)      cls1 <= 3'd0;
    else if (!in_a[31] && mg > 31'h4EFFFFFF) cls1 <= 3'd1;
    else if (in_a[31] && mg > 31'h4F000000)  cls1 <= 3'd2;
    else if (in_a[30:23] < 8'd127)           cls1 <= 3'd3;
    else                                     cls1 <= 3'd4;
    t1  <= (in_op[0] ? gt : eq) & ~(a_nan | b_nan);
    fl1 <= 6'd0;
    fl1[FV] <= a_snan | b_snan;
  end

  // ---------------------------------------------------------------- R2
  logic        v2, fs2, rm2; logic [1:0] op2; logic [31:0] mag2, mi2; logic [5:0] lz2; logic [2:0] cls2; logic t2; logic [5:0] fl2; logic a_zero2;
  logic [5:0] lzc; logic [31:0] mi;
  always_comb begin
    lzc = 6'd32;
    for (int i = 0; i < 32; i++) if (mag1[i]) lzc = 6'(31 - i);
    mi = (a1[30:23] >= 8'd150) ? ({8'd0, 1'b1, a1[22:0]} << (a1[30:23] - 8'd150)) : ({8'd0, 1'b1, a1[22:0]} >> (8'd150 - a1[30:23]));
  end
  always_ff @(posedge clk) begin
    v2 <= v1 & ~rst; op2 <= op1; rm2 <= rm1; fs2 <= fs1; mag2 <= mag1; lz2 <= lzc; mi2 <= mi; cls2 <= cls1; t2 <= t1; fl2 <= fl1;
    a_zero2 <= (a1 == 32'd0);
  end

  // ---------------------------------------------------------------- R3
  logic        v3, fs3, rm3; logic [1:0] op3; logic [31:0] sh3, tr3; logic [5:0] lz3; logic [5:0] fl3, tfl3; logic t3; logic a_zero3;
  logic [31:0] t_res; logic [5:0] t_fl;
  always_comb begin
    t_fl = 6'd0; t_res = 32'd0;
    case (cls2)
      3'd0: begin t_res = 32'h80000000; t_fl[FV] = 1'b1; end
      3'd1: begin t_res = 32'h7FFFFFFF; t_fl[FV] = 1'b1; end
      3'd2: begin t_res = 32'h80000000; t_fl[FV] = 1'b1; end
      3'd3: t_res = 32'd0;
      default: t_res = fs2 ? (~mi2 + 32'd1) : mi2;
    endcase
  end
  always_ff @(posedge clk) begin
    v3 <= v2 & ~rst; op3 <= op2; rm3 <= rm2; fs3 <= fs2; lz3 <= lz2; sh3 <= mag2 << lz2; tr3 <= t_res; tfl3 <= t_fl; t3 <= t2; fl3 <= fl2;
    a_zero3 <= a_zero2;
  end

  // ---------------------------------------------------------------- R4
  logic [37:0] rp_f;
  always_comb begin
    rp_f = rnd_pack(fs3, (10'sd158 - $signed({4'd0, lz3})), sh3[31:8], sh3[7], |sh3[6:0], rm3);   // 127 + (31 - lz)
    if (a_zero3) rp_f = 38'd0;
  end
  always_ff @(posedge clk) begin
    out_v <= v3 & ~rst;
    out_t <= 1'b0; out_res <= 32'd0; out_flags <= 6'd0;
    case (op3)
      2'd0: begin out_res <= rp_f[31:0]; out_flags <= rp_f[37:32]; end
      2'd1: begin out_res <= tr3; out_flags <= tfl3; end
      default: begin out_t <= t3; out_flags <= fl3; end
    endcase
  end
endmodule
