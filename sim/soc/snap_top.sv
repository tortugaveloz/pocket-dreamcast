// snap_top.sv : dc_sys with the video memory as the Pocket has it: dc_vmem on two behavioural PSRAMs with the datasheet's timings
// (sim/mem/cram_model.sv; the pads and delays as in sim/mem/tb_vmem.sv), for the benches that run the whole console against its real
// memory timing (tb_snap.cpp: a Flycast snapshot of a game on the RTL). Verilator --timing; the C++ side advances the time (10 ns a clock)
// and drives clk and clkp (clkp = clk / 2, rising edges together).
`timescale 1ns/1ps
module snap_top #(
    parameter bit FIPR_SER = 1'b1,
    parameter bit OBS      = 1'b1,
    parameter int T_INIT   = 300,
    parameter real D_OUT   = 4.0,
    parameter real D_CK    = 4.0,
    parameter real D_IN    = 2.0,
    parameter real D_FLY   = 0.5,
    parameter real T_ACLK  = 9.0
) (
    input  logic        clkp,
    input  logic        wake,
    output logic        vm_ready,
    input  logic        clk,
`ifdef CPU200BU
    input  logic        clk2,
`endif
    input  logic        rst_n,
    input  logic        man_rst_n,
    input  logic        run,                    // the loader is done: the CPU may start
    output logic        sdram_ready,
    // ---- the SDRAM chip's pads (registered; the pins' wrapper does the tri-state and the clock)
    output logic [12:0] pad_a,
    output logic [1:0]  pad_ba,
    output logic        pad_ras_n, pad_cas_n, pad_we_n, pad_cke,
    output logic [1:0]  pad_dqm,
    output logic [15:0] pad_dq_o,
    output logic        pad_dq_oe,
    input  logic [15:0] pad_dq_i,
    // ---- video memory port (dc_top's)
    // ---- the loader (aux space, or main RAM with ld_main)
    input  logic        ld_req,
    input  logic        ld_main,
    input  logic [23:3] ld_addr,
    input  logic [63:0] ld_data,
    input  logic [7:0]  ld_be,
    output logic        ld_ready,
    input  logic        lr_req,
    input  logic        lr_main,
    input  logic [23:3] lr_addr,
    output logic        lr_ready,
    output logic        lr_valid,
    output logic [63:0] lr_data,
    // ---- the rest of the console's ports (dc_top's)
    input  logic        nmi_in,
    // the disc (docs/periph.md 3): the drive's information block and ring are in the aux space; the bridge fills them on request
    input  logic        disc_present,
    output logic        disc_req,
    output logic [23:0] disc_fad,
    output logic [6:0]  disc_cnt,
    input  logic        disc_done,
    // the controller on port A (buttons in the console's order, 1 = pressed; sticks 0x80 centred)
    input  logic [15:0] pad_btn,
    input  logic [7:0]  pad_lt, pad_rt, pad_jx, pad_jy, pad_j2x, pad_j2y,
    input  logic [191:0] px_dat,
    input  logic [2:0]   px_conn,
    output logic         pl_start,
    output logic [1:0]   pl_port,
    input  logic         pl_valid,
    input  logic [63:0]  pl_dat,
    input  logic         pl_conn,
    input  logic [15:0] cd_l,
    input  logic [15:0] cd_r,
    input  logic        rtc_set,
    input  logic [31:0] rtc_val,
    output logic        aud_valid,
    output logic [15:0] aud_l,
    output logic [15:0] aud_r,
    output logic [7:0]  dbg_au,
    output logic        vid_ce, vid_hs, vid_vs, vid_de,
    output logic [23:0] vid_rgb,
    output logic        vid_field,
    output logic        vid_il,
    output logic [1:0]  ret_n,
    output logic [31:0] dbg_pc,
    output logic [35:0] dbg_st,
    output logic [31:0] dbg_y,                  // {the glue's state, the SDRAM controller's}
    output logic [63:0] dbg_s,                  // the picture's reads (dc_top)
    output logic [15:0] dbg_g1,                 // the drive's packets (dc_g1)
    output logic [191:0] dbg_h,                 // the drive's packet history (dc_g1)
    output logic [21:0] dbg_istnrm,
    output logic [31:0] dbg_x,                  // the external bus state: {sleeping, state, a read and a write waiting, the read address}
    output logic        sleeping,
    output logic        exit_v,                 // OBS: a write to 0x1FFF0000 (the tests' exit register) and its word
    output logic [31:0] exit_code
);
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
    dc_vmem u_vmem (.clk, .clkp, .rst(!rst_n), .wake, .ready(vm_ready), .dbg(vm_dbg),
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst, .vram_rd_v32, .vram_rd_long, .vram_rd_ready, .vram_rd_valid, .vram_rd_data, .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be, .vram_wr_burst, .vram_wr_last, .vram_wr_v32, .vram_wr_long, .vram_wr_ready,
        .cram0_a(c0_a), .cram1_a(c1_a), .cram0_dq(c0_dq), .cram1_dq(c1_dq), .cram0_clk(c0_clk), .cram1_clk(c1_clk),
        .cram0_adv_n(c0_adv), .cram1_adv_n(c1_adv), .cram0_cre(c0_cre), .cram1_cre(c1_cre),
        .cram0_ce0_n(c0_ce0), .cram0_ce1_n(c0_ce1), .cram1_ce0_n(c1_ce0), .cram1_ce1_n(c1_ce1),
        .cram0_oe_n(c0_oe), .cram1_oe_n(c1_oe), .cram0_we_n(c0_we), .cram1_we_n(c1_we),
        .cram0_ub_n(c0_ub), .cram0_lb_n(c0_lb), .cram1_ub_n(c1_ub), .cram1_lb_n(c1_lb));
    dc_sys #(.FIPR_SER(FIPR_SER), .OBS(OBS), .T_INIT(T_INIT), .VID_LONG(1'b1)) u_sys (.*, .run(run && vm_ready));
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
