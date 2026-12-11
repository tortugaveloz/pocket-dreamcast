// maple_pull_top.sv : dc_maple with PULL = 1 and the dc_padpull next to it (build macro PADPULL_TB: the controllers' mapped words are the bench's px_dat / px_conn and, with FIRST = 0, port A's pad_*),
// the clk74 side clocked by its own clk74. Same ports as dc_maple plus clk74, so tb_maple.cpp runs on it (make maplepull2 / 3 / 4 / 4a).
module maple_pull_top #(parameter int PADS = 4, parameter int FIRST = 1) (
    input  logic clk, clk74, rst,
    input  logic p_sel, p_we, input logic [7:2] p_addr, input logic [3:0] p_be, input logic [31:0] p_wdata, output logic [31:0] p_rdata,
    output logic m_rd_req, m_rd_aux, output logic [23:3] m_rd_addr, input logic m_rd_ready, m_rd_valid, input logic [63:0] m_rd_data,
    output logic m_wr_req, m_wr_aux, output logic [23:3] m_wr_addr, output logic [63:0] m_wr_data, output logic [7:0] m_wr_be, input logic m_wr_ready,
    input  logic [15:0] pad_btn, input logic [7:0] pad_lt, pad_rt, pad_jx, pad_jy, pad_j2x, pad_j2y,
    input  logic [191:0] px_dat, input logic [2:0] px_conn,
    output logic irq_done
);
    logic pl_start, pl_valid, pl_conn; logic [1:0] pl_port; logic [63:0] pl_dat;
    dc_maple #(.PADS(PADS), .PULL(1'b1), .PULL_FIRST(FIRST)) u (.*, .pl_start, .pl_port, .pl_valid, .pl_dat, .pl_conn);
    dc_padpull u_pl (.clk74, .clk, .key(128'd0), .joy(128'd0), .trig(64'd0), .stk(2'd0), .dpd(2'd0),
        .tb_word({px_dat, pad_btn, pad_lt, pad_rt, pad_jx, pad_jy, pad_j2x, pad_j2y}), .tb_conn({px_conn, 1'b1}),
        .start(pl_start), .port(pl_port), .valid(pl_valid), .dat(pl_dat), .conn(pl_conn));
endmodule
