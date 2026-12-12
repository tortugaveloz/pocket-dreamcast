module sh4n_core_top (
  input logic clk,
  input logic  rst,
  output logic  rd_req,
  output logic [28:0] rd_addr,
  input logic  rd_ready,
  input logic  rd_valid,
  input logic [63:0] rd_data,
  input logic  rd_last,
  output logic  dr_req,
  output logic  dr_st,
  output logic [31:0] dr_addr,
  output logic [1:0] dr_size,
  input logic [31:0] dr_data,
  output logic  dw_req,
  output logic [31:0] dw_addr,
  output logic [31:0] dw_data,
  output logic [3:0] dw_be,
  output logic [2:0] dw_op,
  output logic [1:0] ret_n,
  output logic [31:0] trc_pc);
  logic  r_rst;
  logic  r_rd_req;
  logic [28:0] r_rd_addr;
  logic  r_rd_ready;
  logic  r_rd_valid;
  logic [63:0] r_rd_data;
  logic  r_rd_last;
  logic  r_dr_req;
  logic  r_dr_st;
  logic [31:0] r_dr_addr;
  logic [1:0] r_dr_size;
  logic [31:0] r_dr_data;
  logic  r_dw_req;
  logic [31:0] r_dw_addr;
  logic [31:0] r_dw_data;
  logic [3:0] r_dw_be;
  logic [2:0] r_dw_op;
  logic [1:0] r_ret_n;
  logic [31:0] r_trc_pc;
  logic  q_rst;
  logic  q_rd_req;
  logic [28:0] q_rd_addr;
  logic  q_rd_ready;
  logic  q_rd_valid;
  logic [63:0] q_rd_data;
  logic  q_rd_last;
  logic  q_dr_req;
  logic  q_dr_st;
  logic [31:0] q_dr_addr;
  logic [1:0] q_dr_size;
  logic [31:0] q_dr_data;
  logic  q_dw_req;
  logic [31:0] q_dw_addr;
  logic [31:0] q_dw_data;
  logic [3:0] q_dw_be;
  logic [2:0] q_dw_op;
  logic [1:0] q_ret_n;
  logic [31:0] q_trc_pc;
  always_ff @(posedge clk) begin
    r_rst <= rst;
    rd_req <= q_rd_req;
    rd_addr <= q_rd_addr;
    r_rd_ready <= rd_ready;
    r_rd_valid <= rd_valid;
    r_rd_data <= rd_data;
    r_rd_last <= rd_last;
    dr_req <= q_dr_req;
    dr_st <= q_dr_st;
    dr_addr <= q_dr_addr;
    dr_size <= q_dr_size;
    r_dr_data <= dr_data;
    dw_req <= q_dw_req;
    dw_addr <= q_dw_addr;
    dw_data <= q_dw_data;
    dw_be <= q_dw_be;
    dw_op <= q_dw_op;
    ret_n <= q_ret_n;
    trc_pc <= q_trc_pc;
  end
  sh4n_core u (.clk(clk), .rst(r_rst), .rd_req(q_rd_req), .rd_addr(q_rd_addr), .rd_ready(r_rd_ready), .rd_valid(r_rd_valid), .rd_data(r_rd_data), .rd_last(r_rd_last), .dr_req(q_dr_req), .dr_st(q_dr_st), .dr_addr(q_dr_addr), .dr_size(q_dr_size), .dr_data(r_dr_data), .dw_req(q_dw_req), .dw_addr(q_dw_addr), .dw_data(q_dw_data), .dw_be(q_dw_be), .dw_op(q_dw_op), .ret_n(q_ret_n), .trc_pc(q_trc_pc));
endmodule
