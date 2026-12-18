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
    output logic signed [20:0] fx_l, fx_r
`ifdef EQREF
    , output logic mism
`endif
    );
    logic cd_busy;
    dc_g1 g1 (.clk, .rst, .p_sel, .p_we, .p_rdone, .p_addr, .p_raddr, .p_be, .p_wdata, .p_rdata, .p_hit, .irq_cmd, .irq_dma,
        .m_rd_req, .m_rd_main(), .m_rd_addr, .m_rd_ready, .m_rd_valid, .m_rd_data, .m_wr_req, .m_wr_addr, .m_wr_data, .m_wr_ready, .disc_present,
        .dbg_da(), .dbg_rs(), .dbg_bs(), .dbg_ds(), .dbg_q6(), .dbg_r(), .dbg_x(), .dbg_h(), .dbg(),
        .disc_req, .disc_fad, .disc_cnt, .disc_done, .cd_tick, .cd_busy, .cd_go, .cd_val, .cd_odd, .cd_q);
    aica_cdmix mix (.clk, .rst, .fx_we, .be(fx_be), .addr(fx_addr), .wdata(fx_wdata), .mono, .go(cd_go), .val(cd_val), .odd(cd_odd), .q(cd_q), .busy(cd_busy), .fx_l, .fx_r);
`ifdef EQREF
    // lock-step: the reference dc_g1 (dc_g1_ref.sv: the file as it was before the area rework) on the same inputs; every output compared in every clock (an address / data bus only while its request is out)
    logic [31:0] r_rdata; logic r_hit, r_icmd, r_idma, r_rreq, r_wreq, r_dreq, r_cgo, r_cval, r_codd; logic [23:3] r_raddr, r_waddr; logic [63:0] r_wdata, r_cq; logic [23:0] r_dfad; logic [6:0] r_dcnt;
    dc_g1_ref g1r (.clk, .rst, .p_sel, .p_we, .p_rdone, .p_addr, .p_raddr, .p_be, .p_wdata, .p_rdata(r_rdata), .p_hit(r_hit), .irq_cmd(r_icmd), .irq_dma(r_idma),
        .m_rd_req(r_rreq), .m_rd_main(), .m_rd_addr(r_raddr), .m_rd_ready, .m_rd_valid, .m_rd_data, .m_wr_req(r_wreq), .m_wr_addr(r_waddr), .m_wr_data(r_wdata), .m_wr_ready, .disc_present,
        .dbg_da(), .dbg_rs(), .dbg_bs(), .dbg_ds(), .dbg_q6(), .dbg_r(), .dbg_x(), .dbg_h(), .dbg(),
        .disc_req(r_dreq), .disc_fad(r_dfad), .disc_cnt(r_dcnt), .disc_done, .cd_tick, .cd_busy, .cd_go(r_cgo), .cd_val(r_cval), .cd_odd(r_codd), .cd_q(r_cq));
    wire same = r_rdata == p_rdata && r_hit == p_hit && r_icmd == irq_cmd && r_idma == irq_dma && r_rreq == m_rd_req && (!m_rd_req || r_raddr == m_rd_addr) && r_wreq == m_wr_req &&
                (!m_wr_req || (r_waddr == m_wr_addr && r_wdata == m_wr_data)) && r_dreq == disc_req && r_dfad == disc_fad && r_dcnt == disc_cnt && r_cgo == cd_go && r_cval == cd_val && r_codd == cd_odd && r_cq == cd_q;
    always_ff @(posedge clk) if (rst) mism <= 1'b0; else if (!same) mism <= 1'b1;
`endif
endmodule
