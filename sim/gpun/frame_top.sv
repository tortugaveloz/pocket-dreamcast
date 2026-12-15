// (sim/gpun: gpu_top with the parameters of dc_sys / dc_top / dc_pocket as shipped, v0.2)  frame_top.sv : gpu_top (as the Pocket build has it) straight on dc_vmem and the two timed PSRAM models: the GPU alone with the Pocket's video-memory timing, for
// replaying a captured picture (tb_frame.cpp: registers, the TA stream, then STARTRENDER). Verilator --timing; the C++ side drives clk and clkp.
`timescale 1ns/1ps
module frame_top #(
    parameter real D_OUT   = 4.0,
    parameter real D_CK    = 4.0,
    parameter real D_IN    = 2.0,
    parameter real D_FLY   = 0.5,
    parameter real T_ACLK  = 9.0,
    parameter int  ISP_L   = 1,            // the shipping Pocket build (dc_sys.sv without NO_CUTS): ISP at 1 pixel a clock, no modifier volumes, no YUV in the texel decoders
    parameter bit  MODVOL  = 1'b0,
    parameter int  YUV     = 2
) (
    input  logic        clk,
    input  logic        clkp,
    input  logic        rst,
    input  logic        wake,
    output logic        vm_ready,
    input  logic        reg_we, reg_re,
    input  logic [10:0] reg_addr,
    input  logic [31:0] reg_wdata,
    output logic [31:0] reg_rdata,
    input  logic        ta_valid,
    output logic        ta_ready,
    input  logic [1:0]  ta_area,
    input  logic [63:0] ta_data,
    input  logic        ta_last,
    output logic        ta_empty,
    output logic        irq_render_done, rend_busy, irq_vblank_in, irq_vblank_out, irq_hblank, irq_yuv,
    output logic [4:0]  irq_list_end,
    output logic        vid_ce, vid_hs, vid_vs, vid_de, vid_field, vid_il,
    output logic [23:0] vid_rgb,
    output logic        vid_uf
);
    wire        g_rd_req, g_rd_burst, g_rd_v32, g_rd_long, g_rd_urgent, g_rd_ready, g_rd_valid, g_wr_req, g_wr_burst, g_wr_last, g_wr_v32, g_wr_long, g_wr_ready;
    wire [23:3] g_rd_addr, g_wr_addr; wire [63:0] g_wr_data, rsp_data; wire [7:0] g_wr_be; wire rsp_last; wire [7:0] arb_dbg;
    wire        vram_rd_req, vram_rd_burst, vram_rd_v32, vram_rd_long, vram_rd_ready, vram_rd_valid, vram_rd_last;
    wire [23:3] vram_rd_addr;
    wire [63:0] vram_rd_data;
    wire        vram_wr_req, vram_wr_burst, vram_wr_last, vram_wr_v32, vram_wr_long, vram_wr_ready;
    wire [23:3] vram_wr_addr;
    wire [63:0] vram_wr_data;
    wire [7:0]  vram_wr_be;
    wire [21:16] c0_a, c1_a;
    wire [15:0]  c0_dq, c1_dq;
    wire c0_clk, c1_clk, c0_adv, c1_adv, c0_cre, c1_cre, c0_ce0, c0_ce1, c1_ce0, c1_ce1, c0_oe, c1_oe, c0_we, c1_we, c0_ub, c0_lb, c1_ub, c1_lb;
    wire [15:0] vm_dbg;
    dc_vmem u_vmem (.clk, .clkp, .rst, .wake, .ready(vm_ready), .dbg(vm_dbg),
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst, .vram_rd_v32, .vram_rd_long, .vram_rd_ready, .vram_rd_valid, .vram_rd_data, .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be, .vram_wr_burst, .vram_wr_last, .vram_wr_v32, .vram_wr_long, .vram_wr_ready,
        .cram0_a(c0_a), .cram1_a(c1_a), .cram0_dq(c0_dq), .cram1_dq(c1_dq), .cram0_clk(c0_clk), .cram1_clk(c1_clk),
        .cram0_adv_n(c0_adv), .cram1_adv_n(c1_adv), .cram0_cre(c0_cre), .cram1_cre(c1_cre),
        .cram0_ce0_n(c0_ce0), .cram0_ce1_n(c0_ce1), .cram1_ce0_n(c1_ce0), .cram1_ce1_n(c1_ce1),
        .cram0_oe_n(c0_oe), .cram1_oe_n(c1_oe), .cram0_we_n(c0_we), .cram1_we_n(c1_we),
        .cram0_ub_n(c0_ub), .cram0_lb_n(c0_lb), .cram1_ub_n(c1_ub), .cram1_lb_n(c1_lb));
    dc_vram_arb u_arb (.clk, .rst, .dbg(arb_dbg),
        .c_rd_req(1'b0), .c_rd_addr(21'd0), .c_rd_burst(1'b0), .c_rd_v32(1'b0), .c_rd_ready(), .c_rd_valid(),
        .c_wr_req(1'b0), .c_wr_addr(21'd0), .c_wr_data(64'd0), .c_wr_be(8'd0), .c_wr_burst(1'b0), .c_wr_last(1'b0), .c_wr_v32(1'b0), .c_wr_long(1'b0), .c_wr_ready(),
        .g_rd_req, .g_rd_addr, .g_rd_burst, .g_rd_v32, .g_rd_long, .g_rd_urgent, .g_rd_ready, .g_rd_valid,
        .g_wr_req, .g_wr_addr, .g_wr_data, .g_wr_be, .g_wr_burst, .g_wr_last, .g_wr_v32, .g_wr_long, .g_wr_ready,
        .rsp_data, .rsp_last,
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst, .vram_rd_v32, .vram_rd_long, .vram_rd_ready, .vram_rd_valid, .vram_rd_data, .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be, .vram_wr_burst, .vram_wr_last, .vram_wr_v32, .vram_wr_long, .vram_wr_ready);
    logic [31:0] vid_ufs; logic [15:0] dbg_g;
    gpu_top #(.INTERIM(1'b0), .L(ISP_L), .AUTOSORT(1'b1), .MODVOL(MODVOL), .YUV(YUV), .VLONG(1'b1), .VXSH(4), .VFD(1024), .VURG(768), .TAF(64), .AXSH(1'b1)) u_gpu (
        .clk, .rst, .dbg_g, .vid_uf, .vid_ufs,
        .reg_we, .reg_re, .reg_addr, .reg_wdata, .reg_rdata,
        .ta_valid, .ta_ready, .ta_area, .ta_data, .ta_last, .ta_empty,
        .vm_rd_req(g_rd_req), .vm_rd_addr(g_rd_addr), .vm_rd_burst(g_rd_burst), .vm_rd_urgent(g_rd_urgent), .vm_rd_long(g_rd_long), .vm_rd_v32(g_rd_v32), .vm_rd_ready(g_rd_ready),
        .vm_rd_valid(g_rd_valid), .vm_rd_data(rsp_data), .vm_rd_last(rsp_last),
        .vm_wr_req(g_wr_req), .vm_wr_addr(g_wr_addr), .vm_wr_data(g_wr_data), .vm_wr_be(g_wr_be),
        .vm_wr_burst(g_wr_burst), .vm_wr_last(g_wr_last), .vm_wr_v32(g_wr_v32), .vm_wr_long(g_wr_long), .vm_wr_ready(g_wr_ready),
        .irq_render_done, .rend_busy, .irq_list_end, .irq_yuv, .irq_vblank_in, .irq_vblank_out, .irq_hblank,
        .vid_ce, .vid_hs, .vid_vs, .vid_de, .vid_rgb, .vid_field, .vid_il);
    // ---- the pads' delays (transport): FPGA to chip
    localparam real DO = D_OUT + D_FLY, DC = D_CK + D_FLY;
    logic [5:0]  m_a;     logic m_adv, m_cre, m_ce0, m_ce1, m_oe, m_we, m_ck0, m_ck1;
    logic m_ub0, m_lb0, m_ub1, m_lb1;
    logic [31:0] m_dq;    logic m_dq_oe;
    wire [31:0] o_dq = u_vmem.o_dq; wire o_dq_oe = u_vmem.o_dq_oe;
    initial begin m_ce0 = 1; m_ce1 = 1; m_adv = 1; m_oe = 1; m_we = 1; m_cre = 0; m_ck0 = 0; m_ck1 = 0; m_ub0 = 0; m_lb0 = 0; m_ub1 = 0; m_lb1 = 0; m_dq_oe = 0; m_dq = 0; m_a = 0; end
    always @(c0_a)   m_a   <= #(DO) c0_a;
    always @(c0_adv) m_adv <= #(DO) c0_adv;
    always @(c0_cre) m_cre <= #(DO) c0_cre;
    always @(c0_ce0) m_ce0 <= #(DO) c0_ce0;
    always @(c0_ce1) m_ce1 <= #(DO) c0_ce1;
    always @(c0_oe)  m_oe  <= #(DO) c0_oe;
    always @(c0_we)  m_we  <= #(DO) c0_we;
    always @(c0_ub)  m_ub0 <= #(DO) c0_ub;
    always @(c0_lb)  m_lb0 <= #(DO) c0_lb;
    always @(c1_ub)  m_ub1 <= #(DO) c1_ub;
    always @(c1_lb)  m_lb1 <= #(DO) c1_lb;
    always @(c0_clk) m_ck0 <= #(DC) c0_clk;
    always @(c1_clk) m_ck1 <= #(DC) c1_clk;
    always @(o_dq or o_dq_oe) begin m_dq <= #(DO) o_dq; m_dq_oe <= #(DO) o_dq_oe; end
    wire [15:0] ch0_do, ch1_do; wire ch0_oe, ch1_oe;
    cram_model #(.NAME("cram0"), .T_ACLK(T_ACLK), .SEED(0)) chip0 (.clk(m_ck0), .ce0_n(m_ce0), .ce1_n(m_ce1),
        .adv_n(m_adv), .we_n(m_we), .oe_n(m_oe), .cre(m_cre), .ub_n(m_ub0), .lb_n(m_lb0), .a(m_a), .strict(vm_ready), .dq_i(m_dq[31:16]), .dq_o(ch0_do), .dq_oe(ch0_oe));
    cram_model #(.NAME("cram1"), .T_ACLK(T_ACLK), .SEED(77)) chip1 (.clk(m_ck1), .ce0_n(m_ce0), .ce1_n(m_ce1),
        .adv_n(m_adv), .we_n(m_we), .oe_n(m_oe), .cre(m_cre), .ub_n(m_ub1), .lb_n(m_lb1), .a(m_a), .strict(vm_ready), .dq_i(m_dq[15:0]), .dq_o(ch1_do), .dq_oe(ch1_oe));
    logic [15:0] p0_d, p1_d; logic p0_oe = 0, p1_oe = 0;
    always @(ch0_do or ch0_oe) begin p0_d <= #(D_FLY + D_IN) ch0_do; p0_oe <= #(D_FLY + D_IN) ch0_oe; end
    always @(ch1_do or ch1_oe) begin p1_d <= #(D_FLY + D_IN) ch1_do; p1_oe <= #(D_FLY + D_IN) ch1_oe; end
    assign c0_dq = p0_oe ? p0_d : 16'bz;
    assign c1_dq = p1_oe ? p1_d : 16'bz;
endmodule
