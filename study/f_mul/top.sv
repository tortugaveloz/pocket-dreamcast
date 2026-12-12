module sh4_mul_top (
  input logic clk,
  input logic  rst,
  input logic  start,
  input logic [3:0] kind,
  input logic [31:0] a,
  input logic [31:0] b,
  input logic  sbit,
  input logic  wr_h,
  input logic  wr_l,
  input logic [31:0] wdata,
  output logic [31:0] mach,
  output logic [31:0] macl,
  output logic  busy);
  logic  r_rst;
  logic  r_start;
  logic [3:0] r_kind;
  logic [31:0] r_a;
  logic [31:0] r_b;
  logic  r_sbit;
  logic  r_wr_h;
  logic  r_wr_l;
  logic [31:0] r_wdata;
  logic [31:0] r_mach;
  logic [31:0] r_macl;
  logic  r_busy;
  logic  q_rst;
  logic  q_start;
  logic [3:0] q_kind;
  logic [31:0] q_a;
  logic [31:0] q_b;
  logic  q_sbit;
  logic  q_wr_h;
  logic  q_wr_l;
  logic [31:0] q_wdata;
  logic [31:0] q_mach;
  logic [31:0] q_macl;
  logic  q_busy;
  always_ff @(posedge clk) begin
    r_rst <= rst;
    r_start <= start;
    r_kind <= kind;
    r_a <= a;
    r_b <= b;
    r_sbit <= sbit;
    r_wr_h <= wr_h;
    r_wr_l <= wr_l;
    r_wdata <= wdata;
    mach <= q_mach;
    macl <= q_macl;
    busy <= q_busy;
  end
  sh4_mul u (.clk(clk), .rst(r_rst), .start(r_start), .kind(r_kind), .a(r_a), .b(r_b), .sbit(r_sbit), .wr_h(r_wr_h), .wr_l(r_wr_l), .wdata(r_wdata), .mach(q_mach), .macl(q_macl), .busy(q_busy));
endmodule
