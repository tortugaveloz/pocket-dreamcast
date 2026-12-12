module sh4_fpu_fma_top (
  input logic clk,
  input logic  rst,
  input logic  in_v,
  input logic [1:0] in_op,
  input logic [1:0] in_chain,
  input logic [31:0] in_a,
  input logic [31:0] in_b,
  input logic [31:0] in_c,
  input logic  in_rm,
  input logic  in_dn,
  output logic  out_v,
  output logic [31:0] out_res,
  output logic [5:0] out_flags);
  logic  r_rst;
  logic  r_in_v;
  logic [1:0] r_in_op;
  logic [1:0] r_in_chain;
  logic [31:0] r_in_a;
  logic [31:0] r_in_b;
  logic [31:0] r_in_c;
  logic  r_in_rm;
  logic  r_in_dn;
  logic  r_out_v;
  logic [31:0] r_out_res;
  logic [5:0] r_out_flags;
  logic  q_rst;
  logic  q_in_v;
  logic [1:0] q_in_op;
  logic [1:0] q_in_chain;
  logic [31:0] q_in_a;
  logic [31:0] q_in_b;
  logic [31:0] q_in_c;
  logic  q_in_rm;
  logic  q_in_dn;
  logic  q_out_v;
  logic [31:0] q_out_res;
  logic [5:0] q_out_flags;
  always_ff @(posedge clk) begin
    r_rst <= rst;
    r_in_v <= in_v;
    r_in_op <= in_op;
    r_in_chain <= in_chain;
    r_in_a <= in_a;
    r_in_b <= in_b;
    r_in_c <= in_c;
    r_in_rm <= in_rm;
    r_in_dn <= in_dn;
    out_v <= q_out_v;
    out_res <= q_out_res;
    out_flags <= q_out_flags;
  end
  sh4_fpu_fma u (.clk(clk), .rst(r_rst), .in_v(r_in_v), .in_op(r_in_op), .in_chain(r_in_chain), .in_a(r_in_a), .in_b(r_in_b), .in_c(r_in_c), .in_rm(r_in_rm), .in_dn(r_in_dn), .out_v(q_out_v), .out_res(q_out_res), .out_flags(q_out_flags));
endmodule
