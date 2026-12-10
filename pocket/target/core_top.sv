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

  wire clk, clkp, clk_dram, pll_sys_locked;
  wire clk_vid, clk_vid_90, pll_vid_locked;
  dc_pll u_pll (.refclk(clk_74a), .clk(clk), .clkp(clkp), .clk_dram(clk_dram), .locked(pll_sys_locked),
                .clk_vid(clk_vid), .clk_vid_90(clk_vid_90), .locked_vid(pll_vid_locked));

  wire pll_locked_s74;
  synch_3 s_lock (pll_sys_locked & pll_vid_locked, pll_locked_s74, clk_74a);

  ////////////////////////////////////////////////////////////////////////////////////////
  // The bridge

  wire reset_n;                       // the host's: low until the Pocket has loaded the slots and lets the core run
  wire [31:0] cmd_bridge_rd_data;
  wire core_ready_74;                 // dc_pocket.ready, seen from clk_74a

  always @(*) begin
    casex (bridge_addr)
      32'hF8XX_XXXX: bridge_rd_data = cmd_bridge_rd_data;
      default:       bridge_rd_data = 32'h0;
    endcase
  end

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

  wire [9:0] datatable_addr = 10'h0;
  wire datatable_wren = 1'b0;
  wire [31:0] datatable_data = 32'h0;
  wire [31:0] datatable_q;

  core_bridge_cmd icb (

      .clk    (clk_74a),
      .reset_n(reset_n),

      .bridge_endian_little(bridge_endian_little),
      .bridge_addr         (bridge_addr),
      .bridge_rd           (bridge_rd),
      .bridge_rd_data      (cmd_bridge_rd_data),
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
  always @(posedge clk_74a) if (bridge_wr && bridge_addr[31:8] == 24'h100001) begin
    if (bridge_addr[7:2] == 6'd0) stk74 <= bridge_wr_data[1:0];
    if (bridge_addr[7:2] == 6'd1) dpd74 <= bridge_wr_data[1:0];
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
`ifdef DBG_FEED
  assign pm_dpad_c = {k1_b[0], k1_b[1], k1_b[2], k1_b[3]}; assign pm_jx_c = 8'h80; assign pm_jy_c = 8'h80;      // (the debug build: no pad mapping, the area goes to the overlay)
`else
  dc_padmap u_padmap (.clk(clk), .key(k1_b), .joy(j1_b), .stk(set_stk), .dpd(set_dpd), .dpad(pm_dpad_c), .jx(pm_jx_c), .jy(pm_jy_c));
`endif
  wire dc_up = pm_dpad[3], dc_down = pm_dpad[2], dc_left = pm_dpad[1], dc_right = pm_dpad[0];
  wire [15:0] pad_btn_dc = {4'b0000, dc_d, dc_x, dc_y, dc_z, dc_right, dc_left, dc_down, dc_up, dc_start, dc_a, dc_b, dc_c};
  wire [7:0] pad_lt = k1_b[8] ? 8'hFF : 8'h00;                // the L1 key only: a pad's trigger bytes are not used (a pad that rests at 0xFF there made Marvel vs. Capcom 1 ignore the D-pad)
  wire [7:0] pad_rt = k1_b[9] ? 8'hFF : 8'h00;                // the R1 key only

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
`ifdef BRINGUP
  dc_bringup #(.BIOS_HASH(`BIOS_HASH)) u_dc (
      .dbg_in({audio_buffer_fill[11:0], rs_cnt[15:12]}),
`else
  dc_pocket u_dc (
`endif
      .clk(clk), .clkp(clkp), .clk_dram(clk_dram), .rst_n(rst_n), .man_rst_n(1'b1),      // (never a manual reset: EXPEVT would read 0x20 and the BIOS take its manual-reset path, which waits)
      .clk_74a(clk_74a), .slots_done(slots_done && reset_n),     // (the CPU waits for the Pocket's Reset Exit as well)
      .dram_a(dram_a), .dram_ba(dram_ba), .dram_dq(dram_dq), .dram_dqm(dram_dqm), .dram_clk(dram_clk),
      .dram_cke(dram_cke), .dram_ras_n(dram_ras_n), .dram_cas_n(dram_cas_n), .dram_we_n(dram_we_n),
      .cram0_a(cram0_a), .cram1_a(cram1_a), .cram0_dq(cram0_dq), .cram1_dq(cram1_dq), .cram0_clk(cram0_clk), .cram1_clk(cram1_clk),
      .cram0_adv_n(cram0_adv_n), .cram1_adv_n(cram1_adv_n), .cram0_cre(cram0_cre), .cram1_cre(cram1_cre),
      .cram0_ce0_n(cram0_ce0_n), .cram0_ce1_n(cram0_ce1_n), .cram1_ce0_n(cram1_ce0_n), .cram1_ce1_n(cram1_ce1_n),
      .cram0_oe_n(cram0_oe_n), .cram1_oe_n(cram1_oe_n), .cram0_we_n(cram0_we_n), .cram1_we_n(cram1_we_n),
      .cram0_ub_n(cram0_ub_n), .cram0_lb_n(cram0_lb_n), .cram1_ub_n(cram1_ub_n), .cram1_lb_n(cram1_lb_n),
      .bridge_wr(bridge_wr), .bridge_addr(bridge_addr), .bridge_wr_data(bridge_wr_data),
      .info_tgl(info_tgl), .t_read(target_dataslot_request), .t_id(target_dataslot_id), .t_off(target_dataslot_slotoffset),
      .t_addr(target_dataslot_bridgeaddr), .t_len(target_dataslot_length), .t_done(target_dataslot_done), .t_err(target_dataslot_err),
      .pad_btn(pad_btn_dc), .pad_lt(pad_lt), .pad_rt(pad_rt),
      .pad_jx(pm_jx), .pad_jy(pm_jy), .pad_j2x(8'h80), .pad_j2y(8'h80),   // (the stick from dc_padmap: the stick bytes are believed only of a dock pad with analog -- the Pocket's own controls send none that decode, and the character wheel of Sonic Adventure spun by itself on them)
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
`ifdef DBG_FEED
  // (debug build, DBG_FEED) the disc supply's state (dc_pocket dbg_d) as one row of 32 squares at the top left of the picture, white = 1, the first at the left:
  //   16 the drive's packets (dc_g1), then {disc present, job state (3), command state (3), the last command failed, the commands issued (7, up to 127), 1 spare}
  wire o_hs_w, o_vs_w, o_de_w; wire [23:0] o_rgb_w;
  dc_overlay #(.N(128), .H(32), .W(32)) u_ovl (.clk(clk), .ce(vid_ce), .hs(vid_hs), .vs(vid_vs), .de(vid_de), .rgb(vid_rgb),
                    .data({dbg_d, dbg_e}), .o_hs(o_hs_w), .o_vs(o_vs_w), .o_de(o_de_w), .o_rgb(o_rgb_w));
  wire        v_ce = vid_ce, v_hs = o_hs_w, v_vs = o_vs_w, v_de = o_de_w;
  wire [23:0] v_rgb = o_rgb_w;
`elsif DBG_PROF
  // where the time goes (dc_top macro DBG_PROF, docs/profile-jsr.md): four rows of 32 squares of 8 x 8 pixels at the top left, white = 1, most significant
  // bit first, 16 fields of 8 bits (dc_top's dbg_s, tools/profread.py decodes a capture)
  wire o_hs_w, o_vs_w, o_de_w; wire [23:0] o_rgb_w;
  dc_overlay #(.N(128), .H(32)) u_ovl (.clk(clk), .ce(vid_ce), .hs(vid_hs), .vs(vid_vs), .de(vid_de), .rgb(vid_rgb),
                    .data(dbg_s), .o_hs(o_hs_w), .o_vs(o_vs_w), .o_de(o_de_w), .o_rgb(o_rgb_w));
  wire        v_ce = vid_ce, v_hs = o_hs_w, v_vs = o_vs_w, v_de = o_de_w;
  wire [23:0] v_rgb = o_rgb_w;
`elsif DBG_AUD
  // The sound block's eight flags (aica_top dbg_f) as squares at the top left of the picture: one row of eight, white = set, the first at the left:
  // 0 sample valid, 1 a sample that is not 0, 2 the sound CPU's reset released, 3 256 fetches of the sound CPU, 4 its fast interrupt,
  // 5 a write by it, 6 a write by the main CPU into the sound RAM, 7 a channel read the sound RAM (so a channel plays)
  wire o_hs_w, o_vs_w, o_de_w; wire [23:0] o_rgb_w;
  dc_overlay #(.N(8), .H(8), .W(8)) u_ovl (.clk(clk), .ce(vid_ce), .hs(vid_hs), .vs(vid_vs), .de(vid_de), .rgb(vid_rgb),
                    .data(dbg_au), .o_hs(o_hs_w), .o_vs(o_vs_w), .o_de(o_de_w), .o_rgb(o_rgb_w));
  wire        v_ce = vid_ce, v_hs = o_hs_w, v_vs = o_vs_w, v_de = o_de_w;
  wire [23:0] v_rgb = o_rgb_w;
`elsif DBG_AUDPC
  // Both looks at once (the smallest one that tells the two stories): rows of sixteen squares at the top left, white = 1, most significant bit
  // first. Row 0: the sound block's eight flags (see DBG_AUD). Then the CPU's program counter (bits 28..1) sampled every 2^23 clocks
  // (this build: the RAM probe of dc_sys (dbg_h) after the PC: writes counted (8), fills counted (8), the written bytes of the word 0xEE8090 (64), the last fill's (64); the older probes are not drawn)
  // (one sample; successive frames show where it wanders), then (the FPU probe, not drawn now; in turn every ~0.7 s, the top two squares of the 32 say which: 0 = the first FPU exception's, 1 = the FMA operand A, 2 = B, 3 = A and B low bits and the op) the first FPU exception's {DN, cause (6), enable (5), flags (5), op (5)} (22 squares) and the last general exception's SPC bits 10..1 (10 squares), then eight 8-bit counts of the Holly normal interrupts' rising edges (ISTNRM bits 0, 2, 7, 9, 12, 14, 19, 21); the sound flags are not drawn.
  reg [22:0] pc_tmr = 0; reg [27:0] pcs0 = 0; reg pc_arm = 0; reg [21:0] ist_q = 0; reg [7:0] ic0 = 0, ic2 = 0, ic7 = 0, ic9 = 0, ic12 = 0, ic14 = 0, ic19 = 0, ic21 = 0;     // (dbg_pc is the retiring instruction's only while dbg_ret is not 0)
  always @(posedge clk) begin
    pc_tmr <= pc_tmr + 23'd1;
    ist_q <= dbg_istnrm;                                   // rising edges of the Holly normal interrupts (8-bit counts)
    if (dbg_istnrm[0]  & ~ist_q[0])  ic0  <= ic0  + 8'd1;
    if (dbg_istnrm[2]  & ~ist_q[2])  ic2  <= ic2  + 8'd1;
    if (dbg_istnrm[7]  & ~ist_q[7])  ic7  <= ic7  + 8'd1;
    if (dbg_istnrm[9]  & ~ist_q[9])  ic9  <= ic9  + 8'd1;
    if (dbg_istnrm[12] & ~ist_q[12]) ic12 <= ic12 + 8'd1;
    if (dbg_istnrm[14] & ~ist_q[14]) ic14 <= ic14 + 8'd1;
    if (dbg_istnrm[19] & ~ist_q[19]) ic19 <= ic19 + 8'd1;
    if (dbg_istnrm[21] & ~ist_q[21]) ic21 <= ic21 + 8'd1;
    if (pc_tmr == 23'd0) pc_arm <= 1'b1;
    if (pc_arm && dbg_ret != 2'd0) begin pcs0 <= dbg_pc[28:1]; pc_arm <= 1'b0; end
  end
  wire o_hs_w, o_vs_w, o_de_w; wire [23:0] o_rgb_w;
  // the GD DMA transfer log of dc_g1 (dbg_h[63:0] = {write pointer, shown index, FAD (24), RAM address bits 23:11 (13), sectors (11)}): in turn 0 {index, FAD}, 1 {index, address, sectors}, 2 {pointer}
  reg [27:0] jc_c = 28'd0; always @(posedge clk) jc_c <= jc_c + 28'd1;
  // the entry shown changes every 0.34 s (dc_g1's lg_t); its two parts take 0.17 s each
  reg [24:0] jt = 25'd0; always @(posedge clk) jt <= jt + 25'd1;
  reg [35:0] sn_o;
`ifdef DBG_VID
  // the video read-out's observation at the first late pixel of the last run (dc_top dbg_s), one half after the other:
  //   tag 0 {the arbiters' state (24: gpu_top's read channel 16, dc_vram_arb's 8), the read-out's state bits 11:4 (8)}
  //   tag 1 {the read-out's state bits 3:0, runs of late pixels (8), 256s of late pixels (8), 12 zeros}
  //   the read-out's state: {fetcher state (3), vact lact drain wv pv hv, FIFO fill / 256 (3)}
  always @* begin
    if (!jt[24]) sn_o = {4'd0, dbg_s[63:32]};
    else         sn_o = {4'd1, dbg_s[31:0]};
  end
`else
  always @* begin                                                           // the read-back of the last 500+ sector transfer, one value after the other
    case (jt[24:23])
      2'd0:    sn_o = {4'd3, dbg_h[159:128]};                            // the sum of the RAM read back
      2'd1:    sn_o = {4'd4, dbg_h[127:96]};                             // the sum of what was written
      default: sn_o = {4'd5, dbg_h[95:64]};                              // {aborted, state, beats left}
    endcase
  end
`endif
  dc_overlay #(.N(112), .H(56), .W(16)) u_ovl (.clk(clk), .ce(vid_ce), .hs(vid_hs), .vs(vid_vs), .de(vid_de), .rgb(vid_rgb),
                    .data({36'd0, dbg_st, sn_o, 4'd0}), .o_hs(o_hs_w), .o_vs(o_vs_w), .o_de(o_de_w), .o_rgb(o_rgb_w));
  wire        v_ce = vid_ce, v_hs = o_hs_w, v_vs = o_vs_w, v_de = o_de_w;
  wire [23:0] v_rgb = o_rgb_w;
`elsif DBG_PC
  // The smallest look inside (macro DBG_PC): squares of 8 x 8 pixels at the top left of the picture, three rows of 32, white = 1,
  // most significant bit first: row 0 and row 1 are the CPU's program counter (bits 28..1) sampled every 2^23 clocks, the older one
  // in row 1; row 2 is the normal interrupt status (22 bits, in its low end). The picture itself is the console's.
  reg [22:0] pc_tmr = 0; reg [27:0] pcs0 = 0, pcs1 = 0; reg [21:0] ist0 = 0; reg pc_arm = 0;     // (dbg_pc is the retiring instruction's only while dbg_ret is not 0)
  always @(posedge clk) begin
    pc_tmr <= pc_tmr + 23'd1;
    if (pc_tmr == 23'd0) pc_arm <= 1'b1;
    if (pc_arm && dbg_ret != 2'd0) begin pcs1 <= pcs0; pcs0 <= dbg_pc[28:1]; ist0 <= dbg_istnrm; pc_arm <= 1'b0; end
  end
  wire o_hs_w, o_vs_w, o_de_w; wire [23:0] o_rgb_w;
  dc_overlay #(.N(96), .H(24)) u_ovl (.clk(clk), .ce(vid_ce), .hs(vid_hs), .vs(vid_vs), .de(vid_de), .rgb(vid_rgb),
                    .data({pcs0, 4'b0, pcs1, 4'b0, 10'b0, ist0}), .o_hs(o_hs_w), .o_vs(o_vs_w), .o_de(o_de_w), .o_rgb(o_rgb_w));
  wire        v_ce = vid_ce, v_hs = o_hs_w, v_vs = o_vs_w, v_de = o_de_w;
  wire [23:0] v_rgb = o_rgb_w;
`elsif DBG_OVERLAY
  // A build that cannot be looked into: a raster of its own until the console's video is the 27 MHz one, and the CPU's program
  // counter and the interrupt status as squares over the picture (rtl/soc/dc_overlay.sv)
  // the values shown are taken once a frame (a picture of a moving value is a blur), and the instructions retired are counted
  reg [31:0] pc_snap = 0, ret_cnt = 0; reg [21:0] ist_snap = 0; reg pvs_q = 0;
  reg [31:0] pcs0 = 0, pcs1 = 0, pcs2 = 0, pcs3 = 0, ret_prev = 0;
  reg [27:0] pc_max = 0;                         // the highest program counter seen (the part below 0x10000000: 0x8C000000 is RAM, 0xA0000000 is ROM)
  reg [3:0]  rst_cnt = 0; reg run_q = 0;        // CPU resets (drops of the run signal)
  always @(posedge clk) begin
    ret_cnt <= ret_cnt + dbg_ret;
    run_q <= dbg_run; if (run_q && !dbg_run && rst_cnt != 4'hF) rst_cnt <= rst_cnt + 1;
    if (dbg_pc[27:0] > pc_max && dbg_pc[31:29] == 3'b100) pc_max <= dbg_pc[27:0];
    pvs_q <= m_vs;
    // a profile of the program counter: one sample every 2^22 instructions retired (the frame's rate would only show the vblank handler)
    if (ret_cnt[21:0] < 22'd2 && ret_prev[21:0] >= 22'd2) begin pcs3 <= pcs2; pcs2 <= pcs1; pcs1 <= pcs0; pcs0 <= dbg_pc; end
    ret_prev <= ret_cnt;
  end
  wire fb_ce, fb_hs, fb_vs, fb_de; wire [23:0] fb_rgb;
  dc_vfall u_vfall (.clk(clk), .rst(!rst_n), .ce(fb_ce), .hs(fb_hs), .vs(fb_vs), .de(fb_de), .rgb(fb_rgb));
  reg [11:0] ce_w = 0; reg [11:0] ce_n = 0; reg is_vga = 0;
  always @(posedge clk) begin
    ce_w <= ce_w + 1;
    if (vid_ce) ce_n <= ce_n + 1;
    if (ce_w == 12'hFFF) begin is_vga <= ce_n > 12'd900; ce_n <= 0; end      // 27/100 of 4096 is 1106 pixel enables, 13.5/100 is 553
  end
  wire m_ce = is_vga ? vid_ce : fb_ce, m_hs = is_vga ? vid_hs : fb_hs, m_vs = is_vga ? vid_vs : fb_vs, m_de = is_vga ? vid_de : fb_de;
  wire [23:0] m_rgb = is_vga ? vid_rgb : fb_rgb;
  wire o_ce = m_ce, o_hs_w, o_vs_w, o_de_w; wire [23:0] o_rgb_w;
  dc_overlay u_ovl (.clk(clk), .ce(m_ce), .hs(m_hs), .vs(m_vs), .de(m_de), .rgb(m_rgb), .data({dbg_d, dbg_h}),                         // (row 1: the normal interrupt status; the third CD_READ is dropped)                    // (the rows of the video-memory statistics and of the glue are off: dbg_y, dbg_s, dbg_vm)
                    .o_hs(o_hs_w), .o_vs(o_vs_w), .o_de(o_de_w), .o_rgb(o_rgb_w));
  wire        v_ce = m_ce, v_hs = o_hs_w, v_vs = o_vs_w, v_de = o_de_w;
  wire [23:0] v_rgb = o_rgb_w;
`elsif VID_TEST
  // (experiment) colour bars in place of the picture, through the same output path (the game keeps running behind): bars that shift or drop out
  // show a fault of the output (the pixel FIFO to the Pocket's clock), clean bars one of the picture's read-out
  wire        v_ce = vid_ce, v_hs = vid_hs, v_vs = vid_vs, v_de = vid_de;
  reg [9:0]   t_x = 10'd0;
  always @(posedge clk) if (v_ce) t_x <= v_de ? t_x + 10'd1 : 10'd0;
  wire [23:0] v_rgb = {t_x[7] ? 8'hD0 : 8'h40, t_x[6] ? 8'hD0 : 8'h40, t_x[5] ? 8'hD0 : 8'h40};
`elsif VID240_DOT
  // (test) the 240p build with a mark: a white square of 4 x 2 console pixels at the picture's top left while the console runs a progressive mode
  // (SPG_CONTROL interlace off: the game's 240p), none in 480i
  wire        v_ce = vid_ce, v_hs = vid_hs, v_vs = vid_vs, v_de = vid_de;
  reg [9:0]   dt_x = 10'd0, dt_y = 10'd0; reg dt_de = 1'b0;
  always @(posedge clk) if (vid_ce) begin
    dt_de <= vid_de; dt_x <= vid_de ? dt_x + 10'd1 : 10'd0;
    if (vid_vs) dt_y <= 10'd0; else if (dt_de && !vid_de) dt_y <= dt_y + 10'd1;
  end
  wire [23:0] v_rgb = (!vid_il && dt_x < 10'd4 && dt_y < 10'd2) ? 24'hFFFFFF : vid_rgb;
`else
  wire        v_ce = vid_ce, v_hs = vid_hs, v_vs = vid_vs, v_de = vid_de;
  wire [23:0] v_rgb = vid_rgb;
`endif
  wire [27:0] vf_q;
  wire        vf_empty;
  wire [4:0]  vf_level_w;
`ifdef VID240
  // The 240p build: the console runs its 15 kHz modes (an RGB cable, dc_onchip CABLE_RGB) with the 13.5 MHz pixel clock; the Pocket takes every
  // other pixel (6.75 MHz, dc_pll): 320 of the picture's 640 columns, 240 lines a field (480i shows each field as a picture), video.json 320 x 240
  // (5 x 6 on the Pocket's 1600 x 1440 screen). The phase restarts with every line's sync, so the kept columns are the same on every line.
  reg         vf_ph = 1'b0, vf_hs_q = 1'b0;
  always @(posedge clk) if (v_ce) begin vf_hs_q <= v_hs; vf_ph <= (v_hs && !vf_hs_q) ? 1'b1 : !vf_ph; end
  wire        vf_we = v_ce && !vf_ph && vf_level_w < 5'd14;
`else
  wire        vf_we = v_ce && vf_level_w < 5'd14;
`endif
  afifo #(.W(28), .AW(4)) u_vfifo (
      .wclk(clk), .wrst(!rst_n), .w_en(vf_we), .w_data({v_rgb[23:16] , v_rgb[15:8], v_rgb[7:0], v_hs, v_vs, v_de, vid_field}),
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
  assign video_rgb  = o_de ? o_rgb : 24'h0;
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
`ifdef DBG_PCAUD
  // (profiling build, DBG_PCAUD: no sound out; each 48 kHz sample carries the last retiring pc of the CPU (CPU_PCOUT netlist):
  //  left = pc[16:1], right = {pc[23:17], 1, left[7:0] ^ left[15:8]}; tools/pc_audio.py makes a profile from a capture of the HDMI audio)
  reg  [23:1] pa_pc = 23'd0;
  always @(posedge clk) if (dbg_ret != 2'd0) pa_pc <= dbg_pc[23:1];
  wire [15:0] pa_l = pa_pc[16:1];
  wire [15:0] pa_r = {pa_pc[23:17], 1'b1, pa_l[7:0] ^ pa_l[15:8]};
  wire [31:0] au_bus = {pa_l, pa_r};
`else
  wire [31:0] au_bus = {rs_l, rs_r};
`endif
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
