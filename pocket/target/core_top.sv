//
// Dreamcast core top level: the Pocket's pins, the bridge, the clocks, the video and the sound around dc_pocket
//
// Instantiated by the real top-level: apf_top
//

`default_nettype none

module core_top (

    //
    // physical connections
    //

    ///////////////////////////////////////////////////
    // clock inputs 74.25mhz. not phase aligned, so treat these domains as asynchronous

    input wire clk_74a,  // mainclk1
    input wire clk_74b,  // mainclk1

    ///////////////////////////////////////////////////
    // cartridge interface
    // switches between 3.3v and 5v mechanically
    // output enable for multibit translators controlled by pic32

    // GBA AD[15:8]
    inout  wire [7:0] cart_tran_bank2,
    output wire       cart_tran_bank2_dir,

    // GBA AD[7:0]
    inout  wire [7:0] cart_tran_bank3,
    output wire       cart_tran_bank3_dir,

    // GBA A[23:16]
    inout  wire [7:0] cart_tran_bank1,
    output wire       cart_tran_bank1_dir,

    // GBA [7] PHI#
    // GBA [6] WR#
    // GBA [5] RD#
    // GBA [4] CS1#/CS#
    //     [3:0] unwired
    inout  wire [7:4] cart_tran_bank0,
    output wire       cart_tran_bank0_dir,

    // GBA CS2#/RES#
    inout  wire cart_tran_pin30,
    output wire cart_tran_pin30_dir,
    // when GBC cart is inserted, this signal when low or weak will pull GBC /RES low with a special circuit
    // the goal is that when unconfigured, the FPGA weak pullups won't interfere.
    // thus, if GBC cart is inserted, FPGA must drive this high in order to let the level translators
    // and general IO drive this pin.
    output wire cart_pin30_pwroff_reset,

    // GBA IRQ/DRQ
    inout  wire cart_tran_pin31,
    output wire cart_tran_pin31_dir,

    // infrared
    input  wire port_ir_rx,
    output wire port_ir_tx,
    output wire port_ir_rx_disable,

    // GBA link port
    inout  wire port_tran_si,
    output wire port_tran_si_dir,
    inout  wire port_tran_so,
    output wire port_tran_so_dir,
    inout  wire port_tran_sck,
    output wire port_tran_sck_dir,
    inout  wire port_tran_sd,
    output wire port_tran_sd_dir,

    ///////////////////////////////////////////////////
    // cellular psram 0 and 1, two chips (64mbit x2 dual die per chip)

    output wire [21:16] cram0_a,
    inout  wire [ 15:0] cram0_dq,
    input  wire         cram0_wait,
    output wire         cram0_clk,
    output wire         cram0_adv_n,
    output wire         cram0_cre,
    output wire         cram0_ce0_n,
    output wire         cram0_ce1_n,
    output wire         cram0_oe_n,
    output wire         cram0_we_n,
    output wire         cram0_ub_n,
    output wire         cram0_lb_n,

    output wire [21:16] cram1_a,
    inout  wire [ 15:0] cram1_dq,
    input  wire         cram1_wait,
    output wire         cram1_clk,
    output wire         cram1_adv_n,
    output wire         cram1_cre,
    output wire         cram1_ce0_n,
    output wire         cram1_ce1_n,
    output wire         cram1_oe_n,
    output wire         cram1_we_n,
    output wire         cram1_ub_n,
    output wire         cram1_lb_n,

    ///////////////////////////////////////////////////
    // sdram, 512mbit 16bit

    output wire [12:0] dram_a,
    output wire [ 1:0] dram_ba,
    inout  wire [15:0] dram_dq,
    output wire [ 1:0] dram_dqm,
    output wire        dram_clk,
    output wire        dram_cke,
    output wire        dram_ras_n,
    output wire        dram_cas_n,
    output wire        dram_we_n,

    ///////////////////////////////////////////////////
    // sram, 1mbit 16bit

    output wire [16:0] sram_a,
    inout  wire [15:0] sram_dq,
    output wire        sram_oe_n,
    output wire        sram_we_n,
    output wire        sram_ub_n,
    output wire        sram_lb_n,

    ///////////////////////////////////////////////////
    // vblank driven by dock for sync in a certain mode

    input wire vblank,

    ///////////////////////////////////////////////////
    // i/o to 6515D breakout usb uart

    output wire dbg_tx,
    input  wire dbg_rx,

    ///////////////////////////////////////////////////
    // i/o pads near jtag connector user can solder to

    output wire user1,
    input  wire user2,

    ///////////////////////////////////////////////////
    // RFU internal i2c bus

    inout  wire aux_sda,
    output wire aux_scl,

    ///////////////////////////////////////////////////
    // RFU, do not use
    output wire vpll_feed,


    //
    // logical connections
    //

    ///////////////////////////////////////////////////
    // video, audio output to scaler
    output wire [23:0] video_rgb,
    output wire        video_rgb_clock,
    output wire        video_rgb_clock_90,
    output wire        video_de,
    output wire        video_skip,
    output wire        video_vs,
    output wire        video_hs,

    output wire audio_mclk,
    input  wire audio_adc,
    output wire audio_dac,
    output wire audio_lrck,

    ///////////////////////////////////////////////////
    // bridge bus connection
    // synchronous to clk_74a
    output wire        bridge_endian_little,
    input  wire [31:0] bridge_addr,
    input  wire        bridge_rd,
    output reg  [31:0] bridge_rd_data,
    input  wire        bridge_wr,
    input  wire [31:0] bridge_wr_data,

    ///////////////////////////////////////////////////
    // controller data
    //
    // key bitmap:
    //   [0]    dpad_up
    //   [1]    dpad_down
    //   [2]    dpad_left
    //   [3]    dpad_right
    //   [4]    face_a
    //   [5]    face_b
    //   [6]    face_x
    //   [7]    face_y
    //   [8]    trig_l1
    //   [9]    trig_r1
    //   [10]   trig_l2
    //   [11]   trig_r2
    //   [12]   trig_l3
    //   [13]   trig_r3
    //   [14]   face_select
    //   [15]   face_start
    //   [28:16] <unused>
    //   [31:29] type
    // joy values - unsigned
    //   [ 7: 0] lstick_x
    //   [15: 8] lstick_y
    //   [23:16] rstick_x
    //   [31:24] rstick_y
    // trigger values - unsigned
    //   [ 7: 0] ltrig
    //   [15: 8] rtrig
    //
    input wire [31:0] cont1_key,
    input wire [31:0] cont2_key,
    input wire [31:0] cont3_key,
    input wire [31:0] cont4_key,
    input wire [31:0] cont1_joy,
    input wire [31:0] cont2_joy,
    input wire [31:0] cont3_joy,
    input wire [31:0] cont4_joy,
    input wire [15:0] cont1_trig,
    input wire [15:0] cont2_trig,
    input wire [15:0] cont3_trig,
    input wire [15:0] cont4_trig


);

  ////////////////////////////////////////////////////////////////////////////////////////
  // Pins that are not used

  assign port_ir_tx              = 0;
  assign port_ir_rx_disable      = 1;
  assign bridge_endian_little    = 1;      // the files' bytes arrive in order in each word: the Dreamcast is little-endian

  assign cart_tran_bank3         = 8'hzz;
  assign cart_tran_bank3_dir     = 1'b0;
  assign cart_tran_bank2         = 8'hzz;
  assign cart_tran_bank2_dir     = 1'b0;
  assign cart_tran_bank1         = 8'hzz;
  assign cart_tran_bank1_dir     = 1'b0;
  assign cart_tran_bank0         = 4'hf;
  assign cart_tran_bank0_dir     = 1'b1;
  assign cart_tran_pin30         = 1'b0;
  assign cart_tran_pin30_dir     = 1'bz;
  assign cart_pin30_pwroff_reset = 1'b0;
  assign cart_tran_pin31         = 1'bz;
  assign cart_tran_pin31_dir     = 1'b0;

  assign port_tran_so            = 1'bz;
  assign port_tran_so_dir        = 1'b0;
  assign port_tran_si            = 1'bz;
  assign port_tran_si_dir        = 1'b0;
  assign port_tran_sck           = 1'bz;
  assign port_tran_sck_dir       = 1'b0;
  assign port_tran_sd            = 1'bz;
  assign port_tran_sd_dir        = 1'b0;

  assign sram_a                  = 'h0;
  assign sram_dq                 = {16{1'bZ}};
  assign sram_oe_n               = 1;
  assign sram_we_n               = 1;
  assign sram_ub_n               = 1;
  assign sram_lb_n               = 1;

  assign dbg_tx                  = 1'bZ;
  assign user1                   = 1'bZ;
  assign aux_scl                 = 1'bZ;
  assign vpll_feed               = 1'bZ;

  ////////////////////////////////////////////////////////////////////////////////////////
  // Clocks

  wire clk, clk2, clkp, clk_dram, pll_sys_locked;
  wire clk_vid, clk_vid_90, pll_vid_locked;
  dc_pll u_pll (.refclk(clk_74a), .clk(clk), .clk2(clk2), .clkp(clkp), .clk_dram(clk_dram), .locked(pll_sys_locked),
                .clk_vid(clk_vid), .clk_vid_90(clk_vid_90), .locked_vid(pll_vid_locked));

  wire pll_locked_s74;
  synch_3 s_lock (pll_sys_locked & pll_vid_locked, pll_locked_s74, clk_74a);

  ////////////////////////////////////////////////////////////////////////////////////////
  // The bridge

  wire reset_n;                       // the host's: low until the Pocket has loaded the slots and lets the core run
  wire [31:0] cmd_bridge_rd_data;
  wire [31:0] ld_rd_data;
  wire core_ready_74;                 // dc_pocket.ready, seen from clk_74a

  // (the loader's window and the command space share the output multiplexer of core_bridge_cmd: ld_rd_data)
  always @(*) bridge_rd_data = cmd_bridge_rd_data;

  wire status_boot_done = pll_locked_s74;
  wire status_setup_done = pll_locked_s74;
  wire status_running = reset_n;

  wire dataslot_requestread;
  wire [15:0] dataslot_requestread_id;
  wire dataslot_requestread_ack = 1;
  wire dataslot_requestread_ok = 1;

  wire dataslot_requestwrite;
  wire [15:0] dataslot_requestwrite_id;
  wire [31:0] dataslot_requestwrite_size;
  wire dataslot_requestwrite_ack = core_ready_74;   // the memories are up: the loader can take the words
  wire dataslot_requestwrite_ok = 1;

  wire dataslot_update;
  wire [15:0] dataslot_update_id;
  wire [31:0] dataslot_update_size;

  wire dataslot_allcomplete;

  wire [31:0] rtc_epoch_seconds;
  wire [31:0] rtc_date_bcd;
  wire [31:0] rtc_time_bcd;
  wire rtc_valid;

  wire savestate_supported = 1'b0;
  wire [31:0] savestate_addr = 32'h0;
  wire [31:0] savestate_size = 32'h0;
  wire [31:0] savestate_maxloadsize = 32'h0;

  wire savestate_start;
  wire savestate_start_ack = 1'b0;
  wire savestate_start_busy = 1'b0;
  wire savestate_start_ok = 1'b0;
  wire savestate_start_err = 1'b0;

  wire savestate_load;
  wire savestate_load_ack = 1'b0;
  wire savestate_load_busy = 1'b0;
  wire savestate_load_ok = 1'b0;
  wire savestate_load_err = 1'b0;

  wire osnotify_inmenu;

  wire target_dataslot_request;                      // the disc's reads (dc_discfeed)
  wire [1:0] target_dataslot_request_type = 2'h0;

  wire target_dataslot_read = target_dataslot_request && target_dataslot_request_type == 2'h0;
  wire target_dataslot_write = target_dataslot_request && target_dataslot_request_type == 2'h1;
  wire target_dataslot_getfile = target_dataslot_request && target_dataslot_request_type == 2'h2;
  wire target_dataslot_openfile = target_dataslot_request && target_dataslot_request_type == 2'h3;

  wire target_dataslot_ack;
  wire target_dataslot_done;
  wire [2:0] target_dataslot_err;

  wire [15:0] target_dataslot_id;
  wire [31:0] target_dataslot_slotoffset;
  wire [31:0] target_dataslot_bridgeaddr;
  wire [31:0] target_dataslot_length;

  wire [31:0] target_buffer_param_struct = target_dataslot_bridgeaddr;
  wire [31:0] target_buffer_resp_struct = target_dataslot_bridgeaddr;

  // The two nonvolatile slots (data.json: "Flash save" and "Memory card", 128 KiB each; docs/vmu.md): the data table is indexed by the slot's place
  // in data.json (Game 0, Boot ROM 1, Flash 2, Flash save 3, Tracks 4..18, Track table 19, Memory card 20: tools/check_slots.py compares these numbers with the file).
  // The host writes the size of a file it loaded; a slot without a file has size 0 and would never be written back, so once the slots are loaded
  // the core writes both sizes (0x20000) into the table: the Pocket reads the two images back through the bridge when the core is quit.
  localparam [4:0] SLOT_FLASH_SAVE = 5'd3, SLOT_VMU = 5'd20;
  reg dt_done = 0, dt_second = 0;
  reg [9:0] datatable_addr = 10'h0;
  reg datatable_wren = 1'b0;
  reg [31:0] datatable_data = 32'h0;
  wire [31:0] datatable_q;

  core_bridge_cmd icb (

      .clk    (clk_74a),
      .reset_n(reset_n),

      .bridge_endian_little(bridge_endian_little),
      .bridge_addr         (bridge_addr),
      .bridge_rd           (bridge_rd),
      .bridge_rd_data      (cmd_bridge_rd_data),
      .ld_rd_data          (ld_rd_data),
      .bridge_wr           (bridge_wr),
      .bridge_wr_data      (bridge_wr_data),

      .status_boot_done (status_boot_done),
      .status_setup_done(status_setup_done),
      .status_running   (status_running),

      .dataslot_requestread    (dataslot_requestread),
      .dataslot_requestread_id (dataslot_requestread_id),
      .dataslot_requestread_ack(dataslot_requestread_ack),
      .dataslot_requestread_ok (dataslot_requestread_ok),

      .dataslot_requestwrite     (dataslot_requestwrite),
      .dataslot_requestwrite_id  (dataslot_requestwrite_id),
      .dataslot_requestwrite_size(dataslot_requestwrite_size),
      .dataslot_requestwrite_ack (dataslot_requestwrite_ack),
      .dataslot_requestwrite_ok  (dataslot_requestwrite_ok),

      .dataslot_update     (dataslot_update),
      .dataslot_update_id  (dataslot_update_id),
      .dataslot_update_size(dataslot_update_size),

      .dataslot_allcomplete(dataslot_allcomplete),

      .rtc_epoch_seconds(rtc_epoch_seconds),
      .rtc_date_bcd     (rtc_date_bcd),
      .rtc_time_bcd     (rtc_time_bcd),
      .rtc_valid        (rtc_valid),

      .savestate_supported  (savestate_supported),
      .savestate_addr       (savestate_addr),
      .savestate_size       (savestate_size),
      .savestate_maxloadsize(savestate_maxloadsize),

      .savestate_start     (savestate_start),
      .savestate_start_ack (savestate_start_ack),
      .savestate_start_busy(savestate_start_busy),
      .savestate_start_ok  (savestate_start_ok),
      .savestate_start_err (savestate_start_err),

      .savestate_load     (savestate_load),
      .savestate_load_ack (savestate_load_ack),
      .savestate_load_busy(savestate_load_busy),
      .savestate_load_ok  (savestate_load_ok),
      .savestate_load_err (savestate_load_err),

      .osnotify_inmenu(osnotify_inmenu),

      .target_dataslot_read    (target_dataslot_read),
      .target_dataslot_write   (target_dataslot_write),
      .target_dataslot_getfile (target_dataslot_getfile),
      .target_dataslot_openfile(target_dataslot_openfile),

      .target_dataslot_ack (target_dataslot_ack),
      .target_dataslot_done(target_dataslot_done),
      .target_dataslot_err (target_dataslot_err),

      .target_dataslot_id        (target_dataslot_id),
      .target_dataslot_slotoffset(target_dataslot_slotoffset),
      .target_dataslot_bridgeaddr(target_dataslot_bridgeaddr),
      .target_dataslot_length    (target_dataslot_length),

      .target_buffer_param_struct(target_buffer_param_struct),
      .target_buffer_resp_struct (target_buffer_resp_struct),

      .datatable_addr(datatable_addr),
      .datatable_wren(datatable_wren),
      .datatable_data(datatable_data),
      .datatable_q   (datatable_q)

  );


  // every slot loaded: sticky (the CPU waits for it and for the loader to be idle)
  reg slots_done = 0, slot0_seen = 0;
  always @(posedge clk_74a) begin
    if (dataslot_requestwrite) begin slots_done <= 0; if (dataslot_requestwrite_id == 16'h0) slot0_seen <= 1; end
    else if (dataslot_allcomplete && slot0_seen) slots_done <= 1;      // (an "all complete" before the boot ROM was asked for is not the load)
  end
  // (the two sizes into the data table: see datatable_addr)
  always @(posedge clk_74a) begin
    datatable_wren <= 1'b0;
    if (dataslot_requestwrite) begin dt_done <= 1'b0; dt_second <= 1'b0; end
    else if (slots_done && !dt_done) begin
      datatable_wren <= 1'b1; datatable_data <= 32'h0002_0000;
      datatable_addr <= {4'd0, dt_second ? SLOT_VMU : SLOT_FLASH_SAVE, 1'b1};
`ifdef VMU_OFF
      dt_done <= 1'b1;                                   // (no memory card in this build: only the flash save's size)
`else
      dt_second <= 1'b1; if (dt_second) dt_done <= 1'b1;
`endif
    end
  end
  // the disc image (a slot the Pocket does not load): its information block is read once the cores starts and again when the slot is reloaded
  reg info_tgl = 0, slots_done_q = 0;
  always @(posedge clk_74a) begin
    slots_done_q <= slots_done;
    if ((slots_done && !slots_done_q) || (dataslot_update && dataslot_update_id == 16'd2)) info_tgl <= !info_tgl;
  end

  ////////////////////////////////////////////////////////////////////////////////////////
  // Reset

  reg [3:0] rs_s = 0;
  reg [1:0] mr_s = 0;
  reg [15:0] rcnt = 0;
  always @(posedge clk) begin
    rs_s <= {rs_s[2:0], pll_sys_locked & pll_vid_locked};
    mr_s <= {mr_s[0], reset_n};
    if (!rs_s[3]) rcnt <= 0;
    else if (rcnt != 16'hFFFF) rcnt <= rcnt + 1;
  end
  reg rst_n = 0;                               // registered: it fans out to the whole console; ~0.65 ms after the PLLs lock
  always @(posedge clk) rst_n <= rcnt == 16'hFFFF;
  wire man_rst_n = mr_s[1];

  ////////////////////////////////////////////////////////////////////////////////////////
  // The controller (clk_74a -> clk)

  reg [31:0] k1_a = 0, k1_b = 0, j1_a = 0, j1_b = 0;
  reg [15:0] t1_a = 0, t1_b = 0;
  always @(posedge clk) begin
    k1_a <= cont1_key; k1_b <= k1_a;
    j1_a <= cont1_joy; j1_b <= j1_a;
    t1_a <= cont1_trig; t1_b <= t1_a;
  end
  // Dreamcast: C B A Start Up Down Left Right Z Y X D (bit 0 up), the Pocket's face buttons by position
  // (Pocket B below = A, Pocket A right = B, Pocket Y left = X, Pocket X above = Y)
  wire dc_a = k1_b[5], dc_b = k1_b[4], dc_x = k1_b[7], dc_y = k1_b[6];
  wire dc_c = k1_b[11], dc_z = k1_b[10], dc_d = k1_b[14], dc_start = k1_b[15];
  // the settings "Stick" and "D-pad" (interact.json: the bridge writes 0x10000100 and 0x10000104, clk_74a): which of the Pocket's controls are the
  // Dreamcast's analog stick and D-pad (dc_padmap)
  reg [1:0] stk74 = 2'd1, dpd74 = 2'd1;
  wire [1:0] set_wv;                                   // the value of the word written (dc_wordval: the bridge's byte swap puts a value 1 in bits [25:24])
  dc_wordval u_wv (.d(bridge_wr_data), .v(set_wv));
  always @(posedge clk_74a) if (bridge_wr && bridge_addr[31:8] == 24'h100001) begin
    if (bridge_addr[7:2] == 6'd0) stk74 <= set_wv;
    if (bridge_addr[7:2] == 6'd1) dpd74 <= set_wv;
  end
  wire [1:0] set_stk, set_dpd;
  synch_3 #(.WIDTH(4)) u_pset ({dpd74, stk74}, {set_dpd, set_stk}, clk);
  wire [3:0] pm_dpad_c;
  wire [7:0] pm_jx_c, pm_jy_c;
  // (the mapped pad is a register of its own: the setting bits come from a shift-register RAM the fitter shares with the TA's, and the mapping
  //  -> the write data of the video memory's controller was a worst path of the whole-system fits; the pad lags the keys by one clock)
  reg  [3:0] pm_dpad = 4'd0;
  reg  [7:0] pm_jx = 8'h80, pm_jy = 8'h80;
  always @(posedge clk) begin pm_dpad <= pm_dpad_c; pm_jx <= pm_jx_c; pm_jy <= pm_jy_c; end
`ifdef DBG_OVERLAY
  localparam int DBGO = `DBG_OVERLAY;      // (macro DBG_OVERLAY=1: the disc supply's state over the picture; =2: where the time goes; docs/macros.md)
  generate if (DBGO == 1) begin : g_nopm
    assign pm_dpad_c = {k1_b[0], k1_b[1], k1_b[2], k1_b[3]}; assign pm_jx_c = 8'h80; assign pm_jy_c = 8'h80;      // (the disc supply's overlay: no pad mapping, the area goes to the overlay)
  end else begin : g_pm
    dc_padmap u_padmap (.clk(clk), .key(k1_b), .joy(j1_b), .stk(set_stk), .dpd(set_dpd), .dpad(pm_dpad_c), .jx(pm_jx_c), .jy(pm_jy_c));
  end endgenerate
`else
  dc_padmap u_padmap (.clk(clk), .key(k1_b), .joy(j1_b), .stk(set_stk), .dpd(set_dpd), .dpad(pm_dpad_c), .jx(pm_jx_c), .jy(pm_jy_c));
`endif
  wire dc_up = pm_dpad[3], dc_down = pm_dpad[2], dc_left = pm_dpad[1], dc_right = pm_dpad[0];
  wire [15:0] pad_btn_dc = {4'b0000, dc_d, dc_x, dc_y, dc_z, dc_right, dc_left, dc_down, dc_up, dc_start, dc_a, dc_b, dc_c};
  wire [7:0] pad_lt = k1_b[8] ? 8'hFF : t1_b[7:0];            // L1 or the analog trigger
  wire [7:0] pad_rt = k1_b[9] ? 8'hFF : t1_b[15:8];
  // what port A's controller is as dc_pocket takes it (macro PADS_A: from dc_padshare, with the other controllers; the chain above is then unused and goes away)
  wire [15:0] pa_btn; wire [7:0] pa_lt, pa_rt, pa_jx, pa_jy;
  // ports B, C, D (macro PADS = 2, 3, 4; docs/ports.md): the docked controllers 2 .. 4 of the Pocket, one dc_padport each; without the macro nothing is built
  wire [191:0] px_dat;
  wire         pl_start, pl_valid, pl_conn;       // (macro PADS_PULL: dc_maple <-> dc_padpull)
  wire [1:0]   pl_port;
  wire [63:0]  pl_dat;
`ifndef PADS_PULL
  assign pl_valid = 1'b0; assign pl_dat = 64'd0; assign pl_conn = 1'b0;
`endif
  wire [2:0]   px_conn;
`ifdef PADS
  localparam int NPADS = `PADS;
`ifdef PADS_SHARE
  // macro PADS_SHARE: one rotating synchroniser and one dc_padmap for all of them (rtl/soc/dc_padshare.sv); PADS_A: port A's controller as well; TRIG_BIN: one bit per trigger
`ifdef PADS_A
  localparam int PS_FIRST = 0;
`else
  localparam int PS_FIRST = 1;
`endif
`ifdef TRIG_BIN
  localparam bit PS_TB = 1'b1;
`else
  localparam bit PS_TB = 1'b0;
`endif
  wire [255:0] ps_dat; wire [3:0] ps_conn;
`ifdef PADS_PULL
  // macro PADS_PULL: nothing is stored: dc_maple asks for the word of a frame's controller (dc_padpull.sv)
  dc_padpull #(.TRIG_BIN(PS_TB)) u_pl (.clk74(clk_74a), .clk(clk),
      .key({cont4_key, cont3_key, cont2_key, cont1_key}), .joy({cont4_joy, cont3_joy, cont2_joy, cont1_joy}),
      .trig({cont4_trig, cont3_trig, cont2_trig, cont1_trig}), .stk(stk74), .dpd(dpd74),
      .start(pl_start), .port(pl_port), .valid(pl_valid), .dat(pl_dat), .conn(pl_conn));
  assign ps_dat = 256'd0; assign ps_conn = 4'd0;
`else
  dc_padshare #(.PORTS(NPADS), .FIRST(PS_FIRST), .TRIG_BIN(PS_TB)) u_ps (.clk74(clk_74a), .clk(clk),
      .key({cont4_key, cont3_key, cont2_key, cont1_key}), .joy({cont4_joy, cont3_joy, cont2_joy, cont1_joy}),
      .trig({cont4_trig, cont3_trig, cont2_trig, cont1_trig}), .stk(stk74), .dpd(dpd74), .dat(ps_dat), .conn(ps_conn));
`endif
  assign px_dat = ps_dat[255:64]; assign px_conn = ps_conn[3:1];
`ifdef PADS_A
  assign pa_btn = ps_dat[63:48]; assign pa_lt = ps_dat[47:40]; assign pa_rt = ps_dat[39:32]; assign pa_jx = ps_dat[31:24]; assign pa_jy = ps_dat[23:16];
`endif
`else
  wire [95:0] px_key = {cont4_key, cont3_key, cont2_key};
  wire [95:0] px_joy = {cont4_joy, cont3_joy, cont2_joy};
  wire [47:0] px_trg = {cont4_trig, cont3_trig, cont2_trig};
  genvar gp;
  generate for (gp = 1; gp < 4; gp = gp + 1) begin : g_px
    if (gp < NPADS) begin : g_on
      dc_padport u_px (.clk(clk), .key(px_key[32 * (gp - 1) +: 32]), .joy(px_joy[32 * (gp - 1) +: 32]), .trig(px_trg[16 * (gp - 1) +: 16]), .stk(set_stk), .dpd(set_dpd),
                       .dat(px_dat[64 * (gp - 1) +: 64]), .conn(px_conn[gp - 1]));
    end else begin : g_off
      assign px_dat[64 * (gp - 1) +: 64] = 64'd0; assign px_conn[gp - 1] = 1'b0;
    end
  end endgenerate
`endif
`else
  assign px_dat = 192'd0; assign px_conn = 3'd0;
`endif
`ifndef PADS_A
  assign pa_btn = pad_btn_dc; assign pa_lt = pad_lt; assign pa_rt = pad_rt; assign pa_jx = pm_jx; assign pa_jy = pm_jy;
`endif

  ////////////////////////////////////////////////////////////////////////////////////////
  // The console

  wire        vid_ce, vid_hs, vid_vs, vid_de, vid_field, vid_il;
  wire [23:0] vid_rgb;
  wire        aud_valid;
  wire [15:0] aud_l, aud_r;
  wire        dc_ready;
  wire [31:0] dbg_pc;
  wire [1:0]  dbg_ret;
  wire [31:0] dbg_x;
  wire [35:0] dbg_st;
  wire [31:0] dbg_y;
  wire [15:0] dbg_vm;
  wire [127:0] dbg_s;
  wire [31:0] dbg_d;  wire [95:0] dbg_e;
  wire [191:0] dbg_h;
  wire        dbg_run;
  wire [21:0] dbg_istnrm;
  wire [7:0]  dbg_au;

  // the calendar: seconds since 1950 (the Dreamcast's epoch) once, when the Pocket's clock is valid
  reg rtc_valid_s1 = 0, rtc_valid_s2 = 0, rtc_set = 0, rtc_done = 0;
  reg [31:0] rtc_val = 0, epoch_a = 0, epoch_b = 0;
  always @(posedge clk) begin
    rtc_valid_s1 <= rtc_valid; rtc_valid_s2 <= rtc_valid_s1;
    epoch_a <= rtc_epoch_seconds; epoch_b <= epoch_a;
    // the Dreamcast counts from 1950: 20 years before the Unix epoch; a date before 2001 (a host clock that was never set) becomes 2001-01-01:
    // the BIOS takes anything earlier than 1998 as an unset clock and asks for the date before it starts the disc
    rtc_val <= (epoch_b + 32'd631152000 < 32'd1609459200) ? 32'd1609459200 : epoch_b + 32'd631152000;
    rtc_set <= 1'b0;
    if (rtc_valid_s2 && !rtc_done && rst_n && man_rst_n) begin rtc_set <= 1'b1; rtc_done <= 1'b1; end
  end

  wire [11:0] audio_buffer_fill;
  wire rs_valid;
  wire [15:0] rs_l, rs_r;
  reg [15:0] rs_cnt = 0;
  reg play = 0;                                  // the FIFO is read only once 256 samples are queued (an empty read side gives silence: with a few
                                                 // samples in it the 5-clock crossing of the write pointer leaves it empty at every sample)
  always @(posedge clk) begin
    if (!rst_n) play <= 0;
    else if (audio_buffer_fill >= 12'd256) play <= 1;
    else if (audio_buffer_fill == 12'd0) play <= 0;
  end
  always @(posedge clk) if (rs_valid) rs_cnt <= rs_cnt + 1;
  dc_pocket u_dc (
      .clk(clk),
`ifdef CPU200BU
      .clk2(clk2),
`endif
      .clkp(clkp), .clk_dram(clk_dram), .rst_n(rst_n), .man_rst_n(1'b1),      // (never a manual reset: EXPEVT would read 0x20 and the BIOS take its manual-reset path, which waits)
      .clk_74a(clk_74a), .slots_done(slots_done && reset_n),     // (the CPU waits for the Pocket's Reset Exit as well)
      .dram_a(dram_a), .dram_ba(dram_ba), .dram_dq(dram_dq), .dram_dqm(dram_dqm), .dram_clk(dram_clk),
      .dram_cke(dram_cke), .dram_ras_n(dram_ras_n), .dram_cas_n(dram_cas_n), .dram_we_n(dram_we_n),
      .cram0_a(cram0_a), .cram1_a(cram1_a), .cram0_dq(cram0_dq), .cram1_dq(cram1_dq), .cram0_clk(cram0_clk), .cram1_clk(cram1_clk),
      .cram0_adv_n(cram0_adv_n), .cram1_adv_n(cram1_adv_n), .cram0_cre(cram0_cre), .cram1_cre(cram1_cre),
      .cram0_ce0_n(cram0_ce0_n), .cram0_ce1_n(cram0_ce1_n), .cram1_ce0_n(cram1_ce0_n), .cram1_ce1_n(cram1_ce1_n),
      .cram0_oe_n(cram0_oe_n), .cram1_oe_n(cram1_oe_n), .cram0_we_n(cram0_we_n), .cram1_we_n(cram1_we_n),
      .cram0_ub_n(cram0_ub_n), .cram0_lb_n(cram0_lb_n), .cram1_ub_n(cram1_ub_n), .cram1_lb_n(cram1_lb_n),
      .bridge_wr(bridge_wr), .bridge_addr(bridge_addr), .bridge_wr_data(bridge_wr_data), .bridge_rd(bridge_rd), .bridge_rd_data(ld_rd_data),
      .info_tgl(info_tgl), .t_read(target_dataslot_request), .t_id(target_dataslot_id), .t_off(target_dataslot_slotoffset),
      .t_addr(target_dataslot_bridgeaddr), .t_len(target_dataslot_length), .t_done(target_dataslot_done), .t_err(target_dataslot_err),
      .pad_btn(pa_btn), .pad_lt(pa_lt), .pad_rt(pa_rt),
      .pad_jx(pa_jx), .pad_jy(pa_jy), .pad_j2x(8'h80), .pad_j2y(8'h80), .px_dat(px_dat), .px_conn(px_conn), .pl_start(pl_start), .pl_port(pl_port), .pl_valid(pl_valid), .pl_dat(pl_dat), .pl_conn(pl_conn),   // (the stick from dc_padmap: the stick bytes are believed only of a dock pad with analog -- the Pocket's own controls send none that decode, and the character wheel of Sonic Adventure spun by itself on them)
      // The Pocket's calendar is NOT loaded into the console's clock (rtc_set is held low): the flash image (dc_flash.bin) stores the date
      // 2001-01-01, the BIOS takes a clock earlier than that stored date, or later than it by about a year or more, as unset and asks for the date
      // at every start (measured with the reference emulator: -60 s fails, +30 days passes, +1 year fails), and the clock starts at that date.
      .rtc_set(1'b0), .rtc_val(rtc_val), .cd_l(16'h0), .cd_r(16'h0),
      .vid_ce(vid_ce), .vid_hs(vid_hs), .vid_vs(vid_vs), .vid_de(vid_de), .vid_rgb(vid_rgb), .vid_field(vid_field), .vid_il(vid_il),
      .aud_valid(aud_valid), .aud_l(aud_l), .aud_r(aud_r),
      .dbg_au(dbg_au),
      .dbg_pc(dbg_pc), .dbg_ret(dbg_ret), .dbg_run(dbg_run), .dbg_x(dbg_x), .dbg_st(dbg_st), .dbg_y(dbg_y), .dbg_s(dbg_s), .dbg_d(dbg_d), .dbg_e(dbg_e), .dbg_h(dbg_h), .dbg_vm(dbg_vm), .dbg_istnrm(dbg_istnrm), .ready(dc_ready));

  synch_3 s_rdy (dc_ready, core_ready_74, clk_74a);

  ////////////////////////////////////////////////////////////////////////////////////////
  // Video: the pixels of the 100 MHz domain (vid_ce is 27/100 of it) to the Pocket's 27 MHz pixel clock

  reg [3:0] rv_s = 0;
  always @(posedge clk_vid) rv_s <= {rv_s[2:0], rst_n};
  wire rst_n_vid = rv_s[3];
  wire vf_rd;
`ifdef DBG_OVERLAY
  // (macro DBG_OVERLAY=1) the disc supply's state (dc_pocket dbg_d) as one row of 32 squares at the top left of the picture, white = 1, the first at the left:
  //   16 the drive's packets (dc_g1), then {disc present, job state (3), command state (3), the last command failed, the commands issued (7, up to 127), 1 spare}
  // (macro DBG_OVERLAY=2) where the time goes (dc_top's dbg_s, docs/profile-jsr.md): four rows of 32 squares of 8 x 8 pixels, white = 1, most significant
  //   bit first, 16 fields of 8 bits (tools/profread.py decodes a capture)
  wire o_hs_w, o_vs_w, o_de_w; wire [23:0] o_rgb_w;
  dc_overlay #(.N(128), .H(32), .W(32)) u_ovl (.clk(clk), .ce(vid_ce), .hs(vid_hs), .vs(vid_vs), .de(vid_de), .rgb(vid_rgb),
                    .data(DBGO == 2 ? dbg_s : {dbg_d, dbg_e}), .o_hs(o_hs_w), .o_vs(o_vs_w), .o_de(o_de_w), .o_rgb(o_rgb_w));
  wire        v_ce = vid_ce, v_hs = o_hs_w, v_vs = o_vs_w, v_de = o_de_w;
  wire [23:0] v_rgb = o_rgb_w;
`else
  wire        v_ce = vid_ce, v_hs = vid_hs, v_vs = vid_vs, v_de = vid_de;
  wire [23:0] v_rgb = vid_rgb;
`endif
  wire [27:0] vf_q;
  wire        vf_empty;
  wire [4:0]  vf_level_w;
`ifdef RGB480I
  // RGB480I (the RGB cable's 15 kHz modes at full size, video.json 640 x 480, the Pocket's scaler weaves the fields; docs/night-2026-12-10.md): the pixel clock is the
  // console's 13.5 MHz (dc_pll). During VS the picture's features go out on the blue bits 3:1 (the scaler reads them there: [1] interlaced, [2] odd field,
  // [3] last field); EVERY field is flagged the last one (measured: with the flag on one field of two the Pocket puts both fields on the same lines). A progressive
  // picture (a game's 240p) is sent as fields too, the odd flag alternating with each picture: each one is then shown on both line parities.
  reg         vf_vsq = 1'b0, vf_pt = 1'b0;
  always @(posedge clk) if (v_ce) begin vf_vsq <= v_vs; if (v_vs && !vf_vsq) vf_pt <= !vf_pt; end
  wire        vf_odd = vid_il ? vid_field : vf_pt;
  wire [23:0] v_rgbf = (v_vs && !v_de) ? {16'd0, 4'd0, 1'b1, vf_odd, 1'b1, 1'b0} : v_rgb;
  wire        vf_we = v_ce && vf_level_w < 5'd14;
`elsif VGA480
  wire        vf_we = v_ce && vf_level_w < 5'd14;
`else
  // The 240p build: the console runs its 15 kHz modes (an RGB cable, dc_onchip) with the 13.5 MHz pixel clock; the Pocket takes every
  // other pixel (6.75 MHz, dc_pll): 320 of the picture's 640 columns, 240 lines a field (480i shows each field as a picture), video.json 320 x 240
  // (5 x 6 on the Pocket's 1600 x 1440 screen). The phase restarts with every line's sync, so the kept columns are the same on every line.
  reg         vf_ph = 1'b0, vf_hs_q = 1'b0;
  always @(posedge clk) if (v_ce) begin vf_hs_q <= v_hs; vf_ph <= (v_hs && !vf_hs_q) ? 1'b1 : !vf_ph; end
  wire        vf_we = v_ce && !vf_ph && vf_level_w < 5'd14;
`endif
`ifndef RGB480I
  wire [23:0] v_rgbf = v_rgb;
`endif
  afifo #(.W(28), .AW(4)) u_vfifo (
      .wclk(clk), .wrst(!rst_n), .w_en(vf_we), .w_data({v_rgbf[23:16] , v_rgbf[15:8], v_rgbf[7:0], v_hs, v_vs, v_de, vid_field}),
      .w_level(vf_level_w),
      .rclk(clk_vid), .rrst(!rst_n_vid), .r_en(vf_rd), .r_data(vf_q), .r_empty(vf_empty));

  reg        vf_primed = 0;
  reg [4:0]  vf_wait = 0;
  assign     vf_rd = vf_primed && !vf_empty;
  reg [27:0] vf_last = 0;
  always @(posedge clk_vid) begin
    if (!rst_n_vid) begin vf_primed <= 0; vf_wait <= 0; end
    else if (!vf_primed) begin
      if (!vf_empty) begin
        // the first pixel is in: let eight more queue up before the reading starts (the writer's 3/4 clock pattern wobbles)
        vf_wait <= vf_wait + 1'b1;
        if (vf_wait == 5'd12) vf_primed <= 1;
      end
    end
    if (vf_rd) vf_last <= vf_q;
  end
  wire [27:0] vf_cur = vf_rd ? vf_q : vf_last;                   // an empty FIFO repeats the last pixel

  reg [23:0] o_rgb = 0;
  reg o_hs = 0, o_vs = 0, o_de = 0;
  always @(posedge clk_vid) begin
    o_rgb <= vf_cur[27:4];
    o_hs  <= vf_cur[3];
    o_vs  <= vf_cur[2];
    o_de  <= vf_cur[1];
  end
  assign video_rgb_clock    = clk_vid;
  assign video_rgb_clock_90 = clk_vid_90;
`ifdef RGB480I
  assign video_rgb  = o_de ? o_rgb : o_vs ? {16'd0, o_rgb[7:0]} : 24'h0;      // (during VS the blue byte carries the picture's features)
`else
  assign video_rgb  = o_de ? o_rgb : 24'h0;
`endif
  assign video_de   = o_de;
  assign video_skip = 1'b0;
  assign video_vs   = o_vs;
  assign video_hs   = o_hs;

  ////////////////////////////////////////////////////////////////////////////////////////
  // Sound: 44.1 kHz samples to 48 kHz

`ifdef NO_AUDIO
  // (NO_AUDIO, docs/profile-jsr.md: the sound output is not built: the 48 kHz stream is silence)
  assign rs_valid = 1'b0; assign rs_l = 16'd0; assign rs_r = 16'd0;
`else
  dc_resamp u_resamp (.clk(clk), .rst(!rst_n), .in_valid(aud_valid), .in_l(aud_l), .in_r(aud_r),
                      .out_valid(rs_valid), .out_l(rs_l), .out_r(rs_r));
`endif
  wire [31:0] au_bus = {rs_l, rs_r};
  audio audio (
      .clk_74b(clk_74b),
      .clk_sys(clk),
      .reset(!rst_n),
      .audio_bus_in(au_bus),
      .audio_bus_wr(rs_valid),
      .audio_playback_en(play),
      .audio_flush(1'b0),
      .audio_buffer_fill(audio_buffer_fill),
      .audio_mclk(audio_mclk),
      .audio_lrck(audio_lrck),
      .audio_dac (audio_dac)
  );

endmodule
