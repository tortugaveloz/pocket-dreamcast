module sh4_fpu_divsqrt_top (
  input logic clk,
  input logic  rst,
  input logic  in_v,
  input logic  in_sqrt,
  input logic [31:0] in_a,
  input logic [31:0] in_b,
  input logic  in_rm,
  input logic  in_dn,
  output logic  busy,
  output logic  out_v,
  output logic [31:0] out_res,
  output logic [5:0] out_flags);
  logic  r_rst;
  logic  r_in_v;
  logic  r_in_sqrt;
  logic [31:0] r_in_a;
  logic [31:0] r_in_b;
  logic  r_in_rm;
  logic  r_in_dn;
  logic  r_busy;
  logic  r_out_v;
  logic [31:0] r_out_res;
  logic [5:0] r_out_flags;
  logic  q_rst;
  logic  q_in_v;
  logic  q_in_sqrt;
  logic [31:0] q_in_a;
  logic [31:0] q_in_b;
  logic  q_in_rm;
  logic  q_in_dn;
  logic  q_busy;
  logic  q_out_v;
  logic [31:0] q_out_res;
  logic [5:0] q_out_flags;
  always_ff @(posedge clk) begin
    r_rst <= rst;
    r_in_v <= in_v;
    r_in_sqrt <= in_sqrt;
    r_in_a <= in_a;
    r_in_b <= in_b;
    r_in_rm <= in_rm;
    r_in_dn <= in_dn;
    busy <= q_busy;
    out_v <= q_out_v;
    out_res <= q_out_res;
    out_flags <= q_out_flags;
  end
  sh4_fpu_divsqrt u (.clk(clk), .rst(r_rst), .in_v(r_in_v), .in_sqrt(r_in_sqrt), .in_a(r_in_a), .in_b(r_in_b), .in_rm(r_in_rm), .in_dn(r_in_dn), .busy(q_busy), .out_v(q_out_v), .out_res(q_out_res), .out_flags(q_out_flags));
endmodule
