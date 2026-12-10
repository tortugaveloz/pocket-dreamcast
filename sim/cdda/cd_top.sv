// cd_top (sim/cdda/run.sh): the GD-ROM unit (dc_g1, macro CDDA) with the CD part of the output mixer (aica_cdmix), as dc_sys / aica_top wire them; the backing store
// (the aux space), the disc service, the sound block's sample clock and the register writes of 0x2040 / 0x2044 are the testbench's.
module cd_top (
    input  logic clk, rst,
    input  logic p_sel, p_we, p_rdone, input logic [11:2] p_addr, p_raddr, input logic [3:0] p_be, input logic [31:0] p_wdata,
    output logic [31:0] p_rdata, output logic p_hit, output logic irq_cmd, irq_dma,
    output logic m_rd_req, output logic [23:3] m_rd_addr, input logic m_rd_ready, m_rd_valid, input logic [63:0] m_rd_data,
    output logic m_wr_req, output logic [23:3] m_wr_addr, output logic [63:0] m_wr_data, input logic m_wr_ready,
    input logic disc_present, disc_done, output logic disc_req, output logic [23:0] disc_fad, output logic [6:0] disc_cnt,
    input logic cd_tick,
    input logic fx_we, input logic [1:0] fx_be, input logic [6:2] fx_addr, input logic [15:0] fx_wdata, input logic mono,
    output logic cd_go, cd_val, cd_odd, output logic [63:0] cd_q,
    output logic signed [20:0] fx_l, fx_r);
    logic cd_busy;
    dc_g1 g1 (.clk, .rst, .p_sel, .p_we, .p_rdone, .p_addr, .p_raddr, .p_be, .p_wdata, .p_rdata, .p_hit, .irq_cmd, .irq_dma,
        .m_rd_req, .m_rd_main(), .m_rd_addr, .m_rd_ready, .m_rd_valid, .m_rd_data, .m_wr_req, .m_wr_addr, .m_wr_data, .m_wr_ready, .disc_present,
        .dbg_da(), .dbg_rs(), .dbg_bs(), .dbg_ds(), .dbg_q6(), .dbg_r(), .dbg_x(), .dbg_h(), .dbg(),
        .disc_req, .disc_fad, .disc_cnt, .disc_done, .cd_tick, .cd_busy, .cd_go, .cd_val, .cd_odd, .cd_q);
    aica_cdmix mix (.clk, .rst, .fx_we, .be(fx_be), .addr(fx_addr), .wdata(fx_wdata), .mono, .go(cd_go), .val(cd_val), .odd(cd_odd), .q(cd_q), .busy(cd_busy), .fx_l, .fx_r);
endmodule
