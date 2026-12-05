// two Maple hosts (the one before the area change and this one) on the same inputs, each with its own memory port
module eq_top (
    input  logic clk, rst,
    input  logic p_sel, p_we, input logic [7:2] p_addr, input logic [3:0] p_be, input logic [31:0] p_wdata,
    input  logic [15:0] pad_btn, input logic [7:0] pad_lt, pad_rt, pad_jx, pad_jy, pad_j2x, pad_j2y,
    output logic a_rd_req, output logic [23:3] a_rd_addr, input logic a_rd_ready, a_rd_valid, input logic [63:0] a_rd_data,
    output logic a_wr_req, output logic [23:3] a_wr_addr, output logic [63:0] a_wr_data, output logic [7:0] a_wr_be, input logic a_wr_ready, output logic a_irq,
    output logic b_rd_req, output logic [23:3] b_rd_addr, input logic b_rd_ready, b_rd_valid, input logic [63:0] b_rd_data,
    output logic b_wr_req, output logic [23:3] b_wr_addr, output logic [63:0] b_wr_data, output logic [7:0] b_wr_be, input logic b_wr_ready, output logic b_irq,
    output logic [31:0] a_rdata, b_rdata);
    dc_maple_old ua (.clk, .rst, .p_sel, .p_we, .p_addr, .p_be, .p_wdata, .p_rdata(a_rdata), .m_rd_req(a_rd_req), .m_rd_addr(a_rd_addr),
        .m_rd_ready(a_rd_ready), .m_rd_valid(a_rd_valid), .m_rd_data(a_rd_data), .m_wr_req(a_wr_req), .m_wr_addr(a_wr_addr), .m_wr_data(a_wr_data),
        .m_wr_be(a_wr_be), .m_wr_ready(a_wr_ready), .pad_btn, .pad_lt, .pad_rt, .pad_jx, .pad_jy, .pad_j2x, .pad_j2y, .irq_done(a_irq));
    dc_maple ub (.clk, .rst, .p_sel, .p_we, .p_addr, .p_be, .p_wdata, .p_rdata(b_rdata), .m_rd_req(b_rd_req), .m_rd_addr(b_rd_addr),
        .m_rd_ready(b_rd_ready), .m_rd_valid(b_rd_valid), .m_rd_data(b_rd_data), .m_wr_req(b_wr_req), .m_wr_addr(b_wr_addr), .m_wr_data(b_wr_data),
        .m_wr_be(b_wr_be), .m_wr_ready(b_wr_ready), .pad_btn, .pad_lt, .pad_rt, .pad_jx, .pad_jy, .pad_j2x, .pad_j2y, .irq_done(b_irq));
endmodule
