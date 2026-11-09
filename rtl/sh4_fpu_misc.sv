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
  // FLOAT
  logic        fs; logic [31:0] mag, sh; logic [5:0] lz; logic [37:0] rp_f;
  always_comb begin
    fs  = in_a[31];
    mag = fs ? (~in_a + 32'd1) : in_a;
    lz  = 6'd32;
    for (int i = 0; i < 32; i++) if (mag[i]) lz = 6'(31 - i);
    sh  = mag << lz;
    rp_f = rnd_pack(fs, (10'sd158 - $signed({4'd0, lz})), sh[31:8], sh[7], |sh[6:0], in_rm);   // 127 + (31 - lz)
    if (in_a == 32'd0) rp_f = 38'd0;
  end

  // FTRC
  logic [7:0]  e; logic [23:0] m24; logic [31:0] mi, t_res; logic [5:0] t_fl; logic [30:0] mg;
  always_comb begin
    mg = in_a[30:0]; e = in_a[30:23]; m24 = {1'b1, in_a[22:0]};
    mi = (e >= 8'd150) ? ({8'd0, m24} << (e - 8'd150)) : ({8'd0, m24} >> (8'd150 - e));
    t_fl = 6'd0;
    if (!in_a[31] && mg > 31'h7F800000)      begin t_res = 32'h80000000; t_fl[FV] = 1'b1; end    // NaN
    else if (!in_a[31] && mg > 31'h4EFFFFFF) begin t_res = 32'h7FFFFFFF; t_fl[FV] = 1'b1; end    // too big, +inf
    else if (in_a[31] && mg > 31'h4F000000)  begin t_res = 32'h80000000; t_fl[FV] = 1'b1; end    // too small, -inf, NaN
    else if (e < 8'd127)                     t_res = 32'd0;
    else                                     t_res = in_a[31] ? (~mi + 32'd1) : mi;
  end

  // FCMP
  logic a_nan, b_nan, a_snan, b_snan, a_z, b_z, eq, gt, inval; logic [30:0] ma, mb;
  always_comb begin
    ma = in_a[30:0]; mb = in_b[30:0];
    a_nan = (ma > 31'h7F800000); b_nan = (mb > 31'h7F800000);
    a_snan = a_nan & in_a[22]; b_snan = b_nan & in_b[22];
    a_z = (ma == 0); b_z = (mb == 0);
    eq = (a_z & b_z) | (in_a == in_b);
    if (in_a[31] != in_b[31]) gt = ~in_a[31] & ~(a_z & b_z);
    else if (!in_a[31])       gt = (ma > mb);
    else                      gt = (ma < mb);
    inval = a_snan | b_snan;
  end

  always_ff @(posedge clk) begin
    out_v <= in_v & ~rst;
    out_t <= 1'b0; out_res <= 32'd0; out_flags <= 6'd0;
    case (in_op)
      2'd0: begin out_res <= rp_f[31:0]; out_flags <= rp_f[37:32]; end
      2'd1: begin out_res <= t_res; out_flags <= t_fl; end
      2'd2: begin out_t <= ~(a_nan | b_nan) & eq; out_flags[FV] <= inval; end
      default: begin out_t <= ~(a_nan | b_nan) & gt; out_flags[FV] <= inval; end
    endcase
  end
endmodule
