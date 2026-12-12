module sh4_fpu_dot_top (
  input logic clk,
  input logic  rst,
  input logic  in_v,
  input logic [127:0] in_x,
  input logic [127:0] in_y,
  input logic  in_rm,
  input logic  in_dn,
  output logic  out_v,
  output logic [31:0] out_res,
  output logic [5:0] out_flags,
  output logic  ready);
  logic  r_rst;
  logic  r_in_v;
  logic [127:0] r_in_x;
  logic [127:0] r_in_y;
  logic  r_in_rm;
  logic  r_in_dn;
  logic  r_out_v;
  logic [31:0] r_out_res;
  logic [5:0] r_out_flags;
  logic  r_ready;
  logic  q_rst;
  logic  q_in_v;
  logic [127:0] q_in_x;
  logic [127:0] q_in_y;
  logic  q_in_rm;
  logic  q_in_dn;
  logic  q_out_v;
  logic [31:0] q_out_res;
  logic [5:0] q_out_flags;
  logic  q_ready;
  always_ff @(posedge clk) begin
    r_rst <= rst;
    r_in_v <= in_v;
    r_in_x <= in_x;
    r_in_y <= in_y;
    r_in_rm <= in_rm;
    r_in_dn <= in_dn;
    out_v <= q_out_v;
    out_res <= q_out_res;
    out_flags <= q_out_flags;
    ready <= q_ready;
  end
  sh4_fpu_dot u (.clk(clk), .rst(r_rst), .in_v(r_in_v), .in_x(r_in_x), .in_y(r_in_y), .in_rm(r_in_rm), .in_dn(r_in_dn), .out_v(q_out_v), .out_res(q_out_res), .out_flags(q_out_flags), .ready(q_ready));
endmodule
