// eq_top (sim/g1_eq/run.sh): dc_g1 and the version before its area change (dc_g1_old.sv) on the same inputs; the outputs side by side
module eq_top (
    input  logic clk, rst, p_sel, p_we, p_rdone, input logic [11:2] p_addr, p_raddr, input logic [3:0] p_be, input logic [31:0] p_wdata,
    input  logic m_rd_ready, m_rd_valid, input logic [63:0] m_rd_data, input logic m_wr_ready, disc_present, disc_done,
    output logic [31:0] a_rdata, b_rdata, output logic a_hit, b_hit, a_icmd, b_icmd, a_idma, b_idma,
    output logic a_rreq, b_rreq, output logic [23:3] a_raddr, b_raddr, output logic a_wreq, b_wreq, output logic [23:3] a_waddr, b_waddr,
    output logic [63:0] a_wdata, b_wdata, output logic a_dreq, b_dreq, output logic [23:0] a_dfad, b_dfad, output logic [6:0] a_dcnt, b_dcnt);
    dc_g1_old a (.clk, .rst, .p_sel, .p_we, .p_rdone, .p_addr, .p_raddr, .p_be, .p_wdata, .p_rdata(a_rdata), .p_hit(a_hit), .irq_cmd(a_icmd), .irq_dma(a_idma),
        .m_rd_req(a_rreq), .m_rd_main(), .m_rd_addr(a_raddr), .m_rd_ready, .m_rd_valid, .m_rd_data, .m_wr_req(a_wreq), .m_wr_addr(a_waddr), .m_wr_data(a_wdata),
        .m_wr_ready, .disc_present, .dbg_da(), .dbg_rs(), .dbg_bs(), .dbg_ds(), .dbg_q6(), .dbg_r(), .dbg_x(), .dbg_h(), .dbg(),
        .disc_req(a_dreq), .disc_fad(a_dfad), .disc_cnt(a_dcnt), .disc_done);
    dc_g1 b (.clk, .rst, .p_sel, .p_we, .p_rdone, .p_addr, .p_raddr, .p_be, .p_wdata, .p_rdata(b_rdata), .p_hit(b_hit), .irq_cmd(b_icmd), .irq_dma(b_idma),
        .m_rd_req(b_rreq), .m_rd_main(), .m_rd_addr(b_raddr), .m_rd_ready, .m_rd_valid, .m_rd_data, .m_wr_req(b_wreq), .m_wr_addr(b_waddr), .m_wr_data(b_wdata),
        .m_wr_ready, .disc_present, .dbg_da(), .dbg_rs(), .dbg_bs(), .dbg_ds(), .dbg_q6(), .dbg_r(), .dbg_x(), .dbg_h(), .dbg(),
        .disc_req(b_dreq), .disc_fad(b_dfad), .disc_cnt(b_dcnt), .disc_done);
endmodule
