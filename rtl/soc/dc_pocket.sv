// dc_pocket.sv : the console as it meets the Analogue Pocket's chips: dc_sys, the video memory on the PSRAMs (dc_vmem), the
// SDRAM's pins and clock. The clocks come from the PLL of the APF stage (not in this repository yet): clk 100 MHz,
// clkp = clk / 2 with the edges together (the PSRAMs), clk_dram = clk with the SDRAM's phase (docs/mem.md 5).
// The loader, the controller, the video and the sound output are the APF stage's side and stay as ports.
`default_nettype none
module dc_pocket #(
    parameter bit FIPR_SER = 1'b1,
    parameter int T_INIT   = 20000,
    parameter int T_WAKE   = 15000                  // the PSRAMs' power-up time, 150 us
) (
    input  wire         clk,
`ifdef CPU200BU
    input  wire         clk2,                   // 200 MHz CPU clock, the same PLL as clk
`endif
    input  wire         clkp,
    input  wire         clk_dram,
    input  wire         rst_n,
    input  wire         man_rst_n,
    input  wire         clk_74a,
    input  wire         slots_done,             // clk_74a: every data slot is loaded (the bridge's "all complete")
    // SDRAM pins
    output wire  [12:0] dram_a,
    output wire  [1:0]  dram_ba,
    inout  wire  [15:0] dram_dq,
    output wire  [1:0]  dram_dqm,
    output wire         dram_clk,
    output wire         dram_cke, dram_ras_n, dram_cas_n, dram_we_n,
    // PSRAM pins
    output wire  [21:16] cram0_a, cram1_a,
    inout  wire  [15:0] cram0_dq, cram1_dq,
    output wire         cram0_clk, cram1_clk,
    output wire         cram0_adv_n, cram1_adv_n,
    output wire         cram0_cre, cram1_cre,
    output wire         cram0_ce0_n, cram0_ce1_n, cram1_ce0_n, cram1_ce1_n,
    output wire         cram0_oe_n, cram1_oe_n,
    output wire         cram0_we_n, cram1_we_n,
    output wire         cram0_ub_n, cram0_lb_n, cram1_ub_n, cram1_lb_n,
    // the APF bridge's writes (clk_74a): the data slots' contents (docs/mem.md 3)
    input  wire         bridge_wr,
    input  wire  [31:0] bridge_addr,
    input  wire  [31:0] bridge_wr_data,
    input  wire         bridge_rd,              // the bridge's reads of the loader's window (the memory card's image read back): bridge_rd_data is the last word read
    output wire  [31:0] bridge_rd_data,
    // the disc (dc_discfeed): the bridge's target command "data slot read" (clk_74a) fills the aux space's ring
    input  wire         info_tgl,               // clk_74a: the disc image's information block is to be (re)read
    output wire         t_read,
    output wire  [15:0] t_id,
    output wire  [31:0] t_off, t_addr, t_len,
    input  wire         t_done,
    input  wire  [2:0]  t_err,
    // the controller on port A
    input  wire  [15:0] pad_btn,
    input  wire  [7:0]  pad_lt, pad_rt, pad_jx, pad_jy, pad_j2x, pad_j2y,
    // ports B, C, D (macro PADS, docs/ports.md): {btn, lt, rt, jx, jy, j2x, j2y} of 64 bits each, B in 63:0, and a bit each: the controller is plugged in
    input  wire [191:0] px_dat,
    input  wire  [2:0]  px_conn,
    // macro PADS_PULL (dc_padpull in the top level): a frame starts for port pl_port -> the word of its controller comes back
    output wire         pl_start,
    output wire  [1:0]  pl_port,
    input  wire         pl_valid,
    input  wire  [63:0] pl_dat,
    input  wire         pl_conn,
    // clock and calendar, CD audio
    input  wire         rtc_set,
    input  wire  [31:0] rtc_val,
    input  wire  [15:0] cd_l, cd_r,
    // video and sound out (the 100 MHz domain: vid_ce is the pixel enable, aud_valid a pulse a sample at 44.1 kHz)
    output wire         vid_ce, vid_hs, vid_vs, vid_de,
    output wire  [23:0] vid_rgb,
    output wire         vid_field, vid_il,
    output wire         aud_valid,
    output wire  [15:0] aud_l, aud_r,
    output wire  [7:0]  dbg_au,
    output wire  [31:0] dbg_pc,
    output wire  [1:0]  dbg_ret,
    output wire         dbg_run,                // the CPU is released from reset (a drop of it is a reset)
    output wire  [21:0] dbg_istnrm,
    output wire  [31:0] dbg_x,
    output wire  [35:0] dbg_st,
    output wire  [31:0] dbg_y,
    output wire  [127:0] dbg_s,
    output wire  [191:0] dbg_h,
    output wire  [31:0] dbg_d,                  // {the drive's packets, the disc supply}
    output wire  [95:0] dbg_e,                  // the bridge's writes outside the loader's window (dc_discfeed dbg2)
    output wire  [15:0] dbg_vm,
    output wire         ready
);
`ifdef DBG_OVERLAY
    localparam bit OBS_P = (`DBG_OVERLAY == 2);     // the CPU's retirements are counted (dc_top's profile, DBG_OVERLAY=2)
`else
    localparam bit OBS_P = 1'b0;
`endif
    // ---- SDRAM
    wire [12:0] pad_a; wire [1:0] pad_ba, pad_dqm; wire pad_ras_n, pad_cas_n, pad_we_n, pad_cke, pad_dq_oe;
    wire [15:0] pad_dq_o, pad_dq_i;
    assign dram_a = pad_a; assign dram_ba = pad_ba; assign dram_dqm = pad_dqm;
    assign dram_ras_n = pad_ras_n; assign dram_cas_n = pad_cas_n; assign dram_we_n = pad_we_n; assign dram_cke = pad_cke;
    assign dram_dq = pad_dq_oe ? pad_dq_o : 16'bz;
    assign pad_dq_i = dram_dq;
`ifdef VERILATOR
    assign dram_clk = clk_dram;
`else
    ALTDDIO_OUT #(.WIDTH(1)) u_dclk (.datain_h(1'b1), .datain_l(1'b0), .outclock(clk_dram), .dataout(dram_clk));
`endif
    // ---- video memory
    wire        vram_rd_req, vram_rd_burst, vram_rd_v32, vram_rd_long, vram_rd_ready, vram_rd_valid, vram_rd_last;
    wire [23:3] vram_rd_addr;
    wire [63:0] vram_rd_data;
    wire        vram_wr_req, vram_wr_burst, vram_wr_last, vram_wr_v32, vram_wr_long, vram_wr_ready;
    wire [23:3] vram_wr_addr;
    wire [63:0] vram_wr_data;
    wire [7:0]  vram_wr_be;
    logic [14:0] wk;
    logic        wake;
    always_ff @(posedge clk) begin
        if (!rst_n) begin wk <= '0; wake <= 1'b0; end
        else if (wk == 15'(T_WAKE)) wake <= 1'b1;
        else wk <= wk + 15'd1;
    end
    wire vm_ready;
    dc_vmem u_vmem (.clk, .clkp, .rst(!rst_n), .wake, .ready(vm_ready), .dbg(dbg_vm),
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst, .vram_rd_v32, .vram_rd_long, .vram_rd_ready, .vram_rd_valid, .vram_rd_data, .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be, .vram_wr_burst, .vram_wr_last, .vram_wr_v32, .vram_wr_long, .vram_wr_ready,
        .cram0_a, .cram1_a, .cram0_dq, .cram1_dq, .cram0_clk, .cram1_clk, .cram0_adv_n, .cram1_adv_n, .cram0_cre, .cram1_cre,
        .cram0_ce0_n, .cram0_ce1_n, .cram1_ce0_n, .cram1_ce1_n, .cram0_oe_n, .cram1_oe_n, .cram0_we_n, .cram1_we_n,
        .cram0_ub_n, .cram0_lb_n, .cram1_ub_n, .cram1_lb_n);
    // ---- the loader and the start
    wire        ld_req, ld_main, ld_ready, ld_idle;
    wire [23:3] ld_addr;
    wire [63:0] ld_data;
    wire [7:0]  ld_be;
    wire        gen_wr;
    wire [23:2] gen_word;
    wire [31:0] gen_data;
    wire        lr_req, lr_main, lr_ready, lr_valid;
    wire [23:3] lr_addr;
    wire [63:0] lr_data;
    dc_loader u_loader (.clk_74a, .clk, .rst(!rst_n), .bridge_wr, .bridge_addr, .bridge_wr_data,
        .ld_req, .ld_main, .ld_addr, .ld_data, .ld_be, .ld_ready, .idle(ld_idle),
        .gen_wr, .gen_word, .gen_data,
        .bridge_rd, .bridge_rd_data, .lr_req, .lr_main, .lr_addr, .lr_ready, .lr_valid, .lr_data);
    wire [15:0] dbg_g1, dbg_feed;
    wire        disc_present, disc_done, disc_req;
    wire [23:0] disc_fad;
    wire [6:0]  disc_cnt;
    dc_discfeed u_disc (.clk, .rst(!rst_n), .clk_74a, .disc_req, .disc_fad, .disc_cnt, .disc_done, .disc_present, .ld_idle, .info_tgl,
        .t_read, .t_id, .t_off, .t_addr, .t_len, .t_done, .t_err, .br_wr(bridge_wr), .br_addr(bridge_addr), .br_data(bridge_wr_data),
        .gen_wr, .gen_word, .gen_data,
        .dbg(dbg_feed), .dbg2(dbg_e));
    assign dbg_d = {dbg_g1, dbg_feed};
    logic [1:0] done_s;
    always_ff @(posedge clk) done_s <= {done_s[0], slots_done};
    // The CPU starts when every slot is loaded and the loader has written all it was given, and from then on it keeps running: the loader is busy again every time a
    // sector of the disc arrives (the feeder writes it through the same port), and running on `done_s[1] && ld_idle` reset the console at every disc read (the BIOS
    // booted, read the first sector, was reset, booted again...). Only the host's resets stop it.
    logic run_l;
    always_ff @(posedge clk) begin
        if (!rst_n || !man_rst_n) run_l <= 1'b0;
        else if (done_s[1] && ld_idle) run_l <= 1'b1;
    end
    wire run = run_l;
    // ---- the console
    wire sd_ready;
    dc_sys #(.FIPR_SER(FIPR_SER), .OBS(OBS_P), .T_INIT(T_INIT), .VID_LONG(1'b1)) u_sys (.clk,
`ifdef CPU200BU
        .clk2,
`endif
        .rst_n, .man_rst_n, .run(run && vm_ready),
        .sdram_ready(sd_ready),
        .pad_a, .pad_ba, .pad_ras_n, .pad_cas_n, .pad_we_n, .pad_cke, .pad_dqm, .pad_dq_o, .pad_dq_oe, .pad_dq_i,
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst, .vram_rd_v32, .vram_rd_long, .vram_rd_ready, .vram_rd_valid, .vram_rd_data, .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be, .vram_wr_burst, .vram_wr_last, .vram_wr_v32, .vram_wr_long, .vram_wr_ready,
        .ld_req, .ld_main, .ld_addr, .ld_data, .ld_be, .ld_ready, .lr_req, .lr_main, .lr_addr, .lr_ready, .lr_valid, .lr_data,
        .nmi_in(1'b0), .disc_present, .disc_req, .disc_fad, .disc_cnt, .disc_done, .pad_btn, .pad_lt, .pad_rt, .pad_jx, .pad_jy, .pad_j2x, .pad_j2y, .px_dat, .px_conn, .pl_start, .pl_port, .pl_valid, .pl_dat, .pl_conn,
        .cd_l, .cd_r, .rtc_set, .rtc_val, .aud_valid, .aud_l, .aud_r, .dbg_au,
        .vid_ce, .vid_hs, .vid_vs, .vid_de, .vid_rgb, .vid_field, .vid_il,
        .ret_n(dbg_ret), .dbg_pc, .dbg_st, .dbg_y, .dbg_s, .dbg_g1, .dbg_h, .dbg_istnrm, .dbg_x, .sleeping(), .exit_v(), .exit_code());
    assign ready = sd_ready && vm_ready;
    assign dbg_run = run && vm_ready;
endmodule
`default_nettype wire
