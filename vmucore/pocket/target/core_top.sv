//
// VMU core top level: the Pocket's pins, the bridge, the clocks, the video and the sound around vmu_sys (docs/vmucore.md)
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
  // Pins that are not used (as the Dreamcast core's)

  assign port_ir_tx              = 0;
  assign port_ir_rx_disable      = 1;
  assign bridge_endian_little    = 1;      // the files' bytes arrive in order in each word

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

  assign dram_a = 13'h0; assign dram_ba = 2'h0; assign dram_dq = {16{1'bZ}}; assign dram_dqm = 2'h3; assign dram_clk = 1'b0; assign dram_cke = 1'b0;
  assign dram_ras_n = 1'b1; assign dram_cas_n = 1'b1; assign dram_we_n = 1'b1;
  assign cram0_a = 6'h0; assign cram0_dq = {16{1'bZ}}; assign cram0_clk = 1'b0; assign cram0_adv_n = 1'b1; assign cram0_cre = 1'b0; assign cram0_ce0_n = 1'b1;
  assign cram0_ce1_n = 1'b1; assign cram0_oe_n = 1'b1; assign cram0_we_n = 1'b1; assign cram0_ub_n = 1'b1; assign cram0_lb_n = 1'b1;
  assign cram1_a = 6'h0; assign cram1_dq = {16{1'bZ}}; assign cram1_clk = 1'b0; assign cram1_adv_n = 1'b1; assign cram1_cre = 1'b0; assign cram1_ce0_n = 1'b1;
  assign cram1_ce1_n = 1'b1; assign cram1_oe_n = 1'b1; assign cram1_we_n = 1'b1; assign cram1_ub_n = 1'b1; assign cram1_lb_n = 1'b1;

  assign dbg_tx                  = 1'bZ;
  assign user1                   = 1'bZ;
  assign aux_scl                 = 1'bZ;
  assign vpll_feed               = 1'bZ;

  ////////////////////////////////////////////////////////////////////////////////////////
  // Clocks: the core runs on clk_74a (the bridge's clock: no crossing for the bridge, the card, the keys); only the video has a clock of its own

  wire clk_vid, clk_vid_90, pll_locked;
  vmu_pll u_pll (.refclk(clk_74a), .clk_vid(clk_vid), .clk_vid_90(clk_vid_90), .locked(pll_locked));
  wire pll_locked_s74;
  synch_3 s_lock (pll_locked, pll_locked_s74, clk_74a);
  reg [9:0] rcnt = 0;
  reg rst_n = 0;
  always @(posedge clk_74a) begin
    if (!pll_locked_s74) begin rcnt <= 0; rst_n <= 0; end
    else if (rcnt != 10'h3FF) rcnt <= rcnt + 1'b1;
    else rst_n <= 1;
  end

  ////////////////////////////////////////////////////////////////////////////////////////
  // The bridge (the Dreamcast core's, unchanged)

  wire reset_n;
  wire [31:0] cmd_bridge_rd_data;
  wire [31:0] ld_rd_data;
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
  wire dataslot_requestwrite_ack = 1'b1;           // the memories are always up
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

  // (the core asks the host for nothing: no target commands)
  wire target_dataslot_ack;
  wire target_dataslot_done;
  wire [2:0] target_dataslot_err;
  wire [15:0] target_dataslot_id;
  wire [31:0] target_dataslot_slotoffset;
  wire [31:0] target_dataslot_bridgeaddr;
  wire [31:0] target_dataslot_length;
  wire [31:0] target_buffer_param_struct = 32'h0;
  wire [31:0] target_buffer_resp_struct = 32'h0;

  // The memory card (data slot 21, nonvolatile, 128 KiB): the data table is indexed by the slot's place in data.json (tools/check_vmu_pkg.py compares it with
  // SLOT_VMU).  The host writes the size of a file it loaded; a card with no file has size 0 and would not be written back, so once the slots are loaded the core writes
  // 0x20000 into the table: the Pocket reads the image back through the bridge when the core is quit.
  localparam [4:0] SLOT_VMU = 5'd21;
  reg dt_done = 0;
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
      .target_dataslot_read    (1'b0),
      .target_dataslot_write   (1'b0),
      .target_dataslot_getfile (1'b0),
      .target_dataslot_openfile(1'b0),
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

  // every slot loaded: the VMU BIOS (id 30) was asked for and the host says all is complete (sticky until the next load)
  reg slots_done = 0, bios_seen = 0;
  always @(posedge clk_74a) begin
    if (dataslot_requestwrite) begin slots_done <= 0; if (dataslot_requestwrite_id == 16'd30) bios_seen <= 1; end
    else if (dataslot_allcomplete && bios_seen) slots_done <= 1;
  end
  always @(posedge clk_74a) begin
    datatable_wren <= 1'b0;
    if (dataslot_requestwrite) dt_done <= 1'b0;
    else if (slots_done && !dt_done) begin
      datatable_wren <= 1'b1; datatable_data <= 32'h0002_0000; datatable_addr <= {4'd0, SLOT_VMU, 1'b1}; dt_done <= 1'b1;
    end
  end

  ////////////////////////////////////////////////////////////////////////////////////////
  // The keys: the Pocket's pad as the VMU's port 3 (bit 0 up, 1 down, 2 left, 3 right, 4 A, 5 B, 6 mode, 7 sleep)

  reg [7:0] btn = 0;
  always @(posedge clk_74a) btn <= {cont1_key[15], cont1_key[14], cont1_key[5], cont1_key[4], cont1_key[3:0]};

  // the settings (interact.json: the bridge writes 0x10000100, 4, 8): vmu_settings
  wire [1:0] pal; wire rc_alt, clk_manual, beep_on;
  vmu_settings u_set (.clk(clk_74a), .bridge_wr(bridge_wr), .bridge_addr(bridge_addr), .bridge_wr_data(bridge_wr_data), .pal(pal), .rc_alt(rc_alt), .clk_manual(clk_manual), .beep_on(beep_on));

  ////////////////////////////////////////////////////////////////////////////////////////
  // The VMU

  wire [8:0] vx_a; wire [7:0] vx_q; wire lcd_on;
  wire aud_valid; wire signed [15:0] aud_sample;
  wire vmu_running, vmu_overrun, vmu_formatted, vmu_game;
`ifdef VMU_DBG
  wire [511:0] vmu_dbg;
`endif
  vmu_sys u_vmu (
      .clk(clk_74a), .rst_n(rst_n), .slots_done(slots_done && reset_n),
      .bridge_wr(bridge_wr), .bridge_addr(bridge_addr), .bridge_wr_data(bridge_wr_data), .bridge_rd(bridge_rd), .bridge_rd_data(ld_rd_data),
      .btn(btn), .rc_alt(rc_alt), .beep_on(beep_on), .inj_en(!clk_manual), .inj_ok(rtc_valid), .inj_date(rtc_date_bcd), .inj_time({8'd0, rtc_time_bcd[23:0]}), .clk_v(clk_vid), .vx_a(vx_a), .vx_q(vx_q), .lcd_on(lcd_on),
      .aud_valid(aud_valid), .aud_sample(aud_sample), .running(vmu_running), .overrun(vmu_overrun), .formatted(vmu_formatted), .game_installed(vmu_game)
`ifdef VMU_DBG
      , .dbg(vmu_dbg)
`endif
  );

  ////////////////////////////////////////////////////////////////////////////////////////
  // Video: 200 x 180 at 6.1875 MHz

  wire [23:0] v_rgb; wire v_hs, v_vs, v_de;
  vmu_video u_vid (.clk_v(clk_vid), .lcd_on(lcd_on), .pal(pal), .vx_a(vx_a), .vx_q(vx_q), .rgb(v_rgb), .hs(v_hs), .vs(v_vs), .de(v_de)
`ifdef VMU_DBG
      , .dbg(vmu_dbg)
`endif
  );
  assign video_rgb_clock    = clk_vid;
  assign video_rgb_clock_90 = clk_vid_90;
  assign video_rgb  = v_rgb;
  assign video_de   = v_de;
  assign video_skip = 1'b0;
  assign video_vs   = v_vs;
  assign video_hs   = v_hs;

  ////////////////////////////////////////////////////////////////////////////////////////
  // Sound: the buzzer as 48 kHz samples (mono on both channels)

  wire [11:0] audio_buffer_fill;
  reg play = 0;                                  // the FIFO is read only once 256 samples are queued (as the Dreamcast core's)
  always @(posedge clk_74a) begin
    if (!rst_n) play <= 0;
    else if (audio_buffer_fill >= 12'd256) play <= 1;
    else if (audio_buffer_fill == 12'd0) play <= 0;
  end
  audio audio (
      .clk_74b(clk_74b),
      .clk_sys(clk_74a),
      .reset(!rst_n),
      .audio_bus_in({aud_sample, aud_sample}),
      .audio_bus_wr(aud_valid),
      .audio_playback_en(play),
      .audio_flush(1'b0),
      .audio_buffer_fill(audio_buffer_fill),
      .audio_mclk(audio_mclk),
      .audio_lrck(audio_lrck),
      .audio_dac (audio_dac)
  );

endmodule
