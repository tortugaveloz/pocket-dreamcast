// vmu_sys : the VMU core with its clocking, the card formatter and the bridge's windows, on one clock (clk_74a: the bridge's own).
//   bridge window 0x0030_0000 + 64 KiB : the VMU BIOS (data slot 30), written by the loader
//   bridge window 0x0022_0000 + 128 KiB: the memory card (data slot 21), written when the slot is loaded, read back when the core is quit
//   bridge window 0x0024_0000 + 64 KiB: the VMU game (data slot 23, a .vms named by the instance JSON), kept in a staging RAM and installed on a card that has no format mark
//   `slots_done` (level): the Pocket has loaded every slot.  The card is formatted if it has no mark, then the CPU starts.
//   When the slots are loaded again while the core runs (the Pocket's Load Game), slots_done falls: the CPU is held in reset, the RAMs are swept, the staging count and the formatter start
//   over, and everything runs again from the new files, as after a power-on (the bitstream is not reloaded).
module vmu_sys #(parameter SPEED = 1) (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        slots_done,
    input  logic        bridge_wr,
    input  logic [31:0] bridge_addr,
    input  logic [31:0] bridge_wr_data,
    input  logic        bridge_rd,
    output logic [31:0] bridge_rd_data,
    input  logic [7:0]  btn,
    input  logic        rc_alt,
    input  logic        beep_on,           // the firmware's startup beep is heard (0: silenced, vmu_audio)
    input  logic        inj_en, input logic inj_ok, input logic [31:0] inj_date, input logic [31:0] inj_time,      // the clock preset (vmu_core)
    input  logic        clk_v,
    input  logic [8:0]  vx_a,
    output logic [7:0]  vx_q,
    output logic        lcd_on,
    output logic        aud_valid,
    output logic signed [15:0] aud_sample,
    output logic        running,
    output logic        overrun,
    output logic        formatted,
    output logic        game_installed
`ifdef VMU_DBG
    , output logic [511:0] dbg
`endif
);
  wire win_fl  = bridge_addr[31:17] == 15'h0011;        // 0x00220000
  wire win_rom = bridge_addr[31:16] == 16'h0030;        // 0x00300000
  wire win_gm  = bridge_addr[31:16] == 16'h0024;        // 0x00240000
  logic        fm_busy, fm_done, fm_we; logic fm_start;
  // the staging RAM of the .vms (64 KiB) and the number of words that were written to it
  logic [31:0] stg [0:16383];
  logic [13:0] st_a; logic [31:0] st_d;
  logic [14:0] gw;
  logic sd_q;                                            // slots_done one clock ago: a fall = a load that starts
  always_ff @(posedge clk) sd_q <= slots_done;
  wire reload = sd_q && !slots_done;
  always_ff @(posedge clk) begin
    if (bridge_wr && win_gm) stg[bridge_addr[15:2]] <= bridge_wr_data;
    st_d <= stg[st_a];
    if (!rst_n || reload) gw <= 15'd0;
    else if (bridge_wr && win_gm && ({1'b0, bridge_addr[15:2]} + 15'd1 > gw)) gw <= {1'b0, bridge_addr[15:2]} + 15'd1;
  end
  logic fm_game;
  logic [14:0] fm_ra, fm_wa; logic [31:0] fm_wd;
  logic [31:0] fl_rd;
  logic [7:0]  ocr; logic mc; logic [3:0] qn;
  logic        cpu_rst_n;
  // the card's read-back (the Pocket reads the slot when the core is quit): like the Dreamcast core's loader (rtl/mem/dc_loader.sv, whose saves are read back
  // correctly on the Pocket), the word is read when bridge_rd rises, from the address the bridge shows then, and bridge_rd_data holds the last word read.  (Answering
  // straight from the address the bridge shows, a word a few clocks after it, returned the NEXT word on the Pocket: the saved card was shifted by one word at every
  // quit, and the firmware's file manager then failed with "System error 70".)
  logic prev_rd; logic [2:0] rd_ph; logic [14:0] br_ra; logic [31:0] lr_q;
  always_ff @(posedge clk) begin
    prev_rd <= bridge_rd;
    if (!rst_n) rd_ph <= 3'd0;
    else if (bridge_rd && !prev_rd && win_fl) begin br_ra <= bridge_addr[16:2]; rd_ph <= 3'd1; end
    else if (rd_ph != 3'd0) begin
      rd_ph <= (rd_ph == 3'd5) ? 3'd0 : rd_ph + 3'd1;
      if (rd_ph == 3'd5) lr_q <= fl_rd;
    end
  end
`ifdef VMU_DBG
  logic snoop; logic [14:0] snoop_a;
`endif
  logic [14:0] fl_a_mux;
  assign fl_a_mux = fm_busy ? (fm_we ? fm_wa : fm_ra) : (bridge_wr && win_fl) ? bridge_addr[16:2] :
`ifdef VMU_DBG
      snoop ? snoop_a :
`endif
      br_ra;
  assign bridge_rd_data = lr_q;
  // the format check starts once, when the slots are loaded and the core is out of reset (whichever comes last)
  logic started;
  always_ff @(posedge clk) begin
    fm_start <= 1'b0;
    if (!rst_n || !slots_done) started <= 1'b0;
    else if (!started) begin started <= 1'b1; fm_start <= 1'b1; end
  end
  vmu_fmt u_fmt (.clk(clk), .rst_n(rst_n && slots_done), .start(fm_start), .busy(fm_busy), .done(fm_done), .o_formatted(formatted), .o_game(fm_game), .ra(fm_ra), .rd(fl_rd),
                 .we(fm_we), .wa(fm_wa), .wd(fm_wd), .gw(gw), .sa(st_a), .sd(st_d));
  always_ff @(posedge clk) begin
    if (!rst_n || !slots_done) running <= 1'b0;          // (a load that starts stops the CPU: it is not started again until the card is checked)
    else if (fm_done) running <= 1'b1;
  end
  // the RAM sweep after a load that starts (the CPU is in reset: cpu_rst_n is low): 512 clocks
  logic clr; logic [9:0] clr_n;
  always_ff @(posedge clk) begin
    if (!rst_n) begin clr <= 1'b0; clr_n <= 10'd0; end
    else if (reload) begin clr <= 1'b1; clr_n <= 10'd0; end
    else if (clr) begin clr_n <= clr_n + 10'd1; if (clr_n == 10'd520) clr <= 1'b0; end
  end

`ifdef VMU_DBG
  // diagnostic kit: two snapshots of the flash words the firmware's file manager looks at, shown by vmu_video as rows of squares (16 rows of 32 bits, row 0 first):
  //   rows 0-7 shortly after the card check, rows 8-15 about 12 s later.  Each snapshot: root word 0, root word 17 (+0x44), root word 18 (+0x48), block 0 word 0,
  //   directory block 253 word 0, FAT block 254 word 0, block 199 word 0, and {writes to the card window (16 bits), flags}.
  logic [31:0] snap [0:15];
  logic [14:0] snap_a [0:6];
  initial begin snap_a[0] = 15'd32640; snap_a[1] = 15'd32657; snap_a[2] = 15'd32658; snap_a[3] = 15'd0; snap_a[4] = 15'd32384; snap_a[5] = 15'd32512; snap_a[6] = 15'd25472; end
  logic [15:0] cardw; logic [31:0] run_cnt; logic [3:0] sn_i; logic sn_set; logic [1:0] sn_ph; logic [14:0] sn_a; logic [3:0] fm_cnt;
  logic [31:0] stamp0;
  always_ff @(posedge clk) begin
    if (!rst_n) begin cardw <= 16'd0; run_cnt <= 32'd0; sn_i <= 4'd15; sn_ph <= 2'd0; fm_cnt <= 4'd0; end
    else begin
      if (bridge_wr && win_fl && cardw != 16'hFFFF) cardw <= cardw + 16'd1;
      if (fm_start && fm_cnt != 4'hF) fm_cnt <= fm_cnt + 4'd1;
      if (running) run_cnt <= run_cnt + 32'd1;
      // start a snapshot (set 0 at 2,000 clocks after the CPU runs, set 1 at 12 s)
      if (sn_i == 4'd15 && !fm_busy) begin
        if (running && run_cnt == 32'd2000) begin sn_set <= 1'b0; sn_i <= 4'd0; sn_ph <= 2'd0; end
      end else if (sn_i != 4'd15) begin
        sn_ph <= sn_ph + 2'd1;
        if (sn_i < 4'd7) begin
          if (sn_ph == 2'd3) begin snap[{sn_set, sn_i[2:0]}] <= fl_rd; sn_i <= sn_i + 4'd1; sn_ph <= 2'd0; end
        end else begin
          snap[{sn_set, 3'd7}] <= {cardw, fm_cnt, formatted, game_installed, 2'd0, 8'd0};
          sn_i <= 4'd15;
        end
      end
    end
  end

  // what the Pocket wrote into the card window, and what the formatter saw when it decided
  logic [31:0] w_root0, w_199, w_last_a, w_root_cnt, e_rd; logic [15:0] e_cnt199, e_cardw_fs, e_cardw_end; logic [7:0] e_slots, e_rsts; logic e_sd_q, e_rst_q; logic [15:0] e_rom_w;
  logic [14:0] e_firstidx; logic e_first_seen; logic [14:0] e_lastidx;
  always_ff @(posedge clk) begin
    e_sd_q <= slots_done; e_rst_q <= rst_n;
    if (slots_done && !e_sd_q && e_slots != 8'hFF) e_slots <= e_slots + 8'd1;
    if (!rst_n && e_rst_q && e_rsts != 8'hFF) e_rsts <= e_rsts + 8'd1;
    if (bridge_wr && win_fl) begin
      w_last_a <= {17'd0, bridge_addr[16:2]}; e_lastidx <= bridge_addr[16:2];
      if (!e_first_seen) begin e_first_seen <= 1'b1; e_firstidx <= bridge_addr[16:2]; end
      if (bridge_addr[16:2] == 15'd32640) begin w_root0 <= bridge_wr_data; w_root_cnt <= w_root_cnt + 32'd1; end
      if (bridge_addr[16:2] == 15'd25472) begin w_199 <= bridge_wr_data; e_cnt199 <= e_cnt199 + 16'd1; end
    end
    if (bridge_wr && win_rom && e_rom_w != 16'hFFFF) e_rom_w <= e_rom_w + 16'd1;
    if (fm_start) e_cardw_fs <= cardw;
    if (fm_busy && fm_ra == 15'd32640) e_rd <= fl_rd;
    e_cardw_end <= cardw;
  end
  assign snoop = (sn_i != 4'd15) && !fm_busy;
  assign snoop_a = snap_a[sn_i[2:0] > 3'd6 ? 3'd6 : sn_i[2:0]];
  always_comb begin
    for (int k = 0; k < 8; k++) dbg[32 * k +: 32] = snap[k];
    dbg[32*8  +: 32] = w_root0;
    dbg[32*9  +: 32] = w_199;
    dbg[32*10 +: 32] = {e_cnt199, w_root_cnt[15:0]};
    dbg[32*11 +: 32] = {e_cardw_fs, e_cardw_end};
    dbg[32*12 +: 32] = e_rd;
    dbg[32*13 +: 32] = {1'b0, e_firstidx, 1'b0, e_lastidx};
    dbg[32*14 +: 32] = {e_rom_w, e_slots, e_rsts};
    dbg[32*15 +: 32] = 32'hA5A5A5A5;
  end
`endif
  assign game_installed = fm_game;
  assign cpu_rst_n = rst_n && running;
  vmu_clk #(.SPEED(SPEED)) u_clk (.clk(clk), .rst_n(cpu_rst_n), .ocr(ocr), .rc_alt(rc_alt), .mc(mc), .qn(qn));
  logic buz, buz_en;
  vmu_core u_core (
      .clk(clk), .rst_n(cpu_rst_n), .clr(clr), .mc(mc), .qn(qn), .btn(btn),
      .inj_en(inj_en), .inj_ok(inj_ok), .inj_date(inj_date), .inj_time(inj_time), .rom_we(bridge_wr && win_rom), .rom_wa(bridge_addr[15:2]), .rom_wd(bridge_wr_data),
      .fl_we(fm_busy ? fm_we : (bridge_wr && win_fl)), .fl_a(fl_a_mux), .fl_wd(fm_busy ? fm_wd : bridge_wr_data), .fl_rd(fl_rd),
      .clk_v(clk_v), .vx_a(vx_a), .vx_q(vx_q),
      .o_ocr(ocr), .o_lcd_on(lcd_on), .o_buz(buz), .o_buz_en(buz_en), .o_overrun(overrun), .o_retire(), .o_retire_irq());
  // The firmware's startup beep (a tone of about 11,000 machine cycles that begins at cycle ~1,050 after the reset: american v1.05 and japanese v1.04, measured with the
  // model and the RTL): while `beep_on` is 0 the buzzer is silent from the reset until that first tone ends, or for 4,096 cycles if none starts (then a game's or the firmware's
  // later sounds are never touched), and for at most 24,576 cycles of a tone that does not end.  With beep_on = 1 nothing is gated.
  logic [1:0]  bp;                                       // 0 waiting for the first tone, 1 in it, 2 over
  logic [14:0] bp_n;
  always_ff @(posedge clk) begin
    if (!cpu_rst_n) begin bp <= 2'd0; bp_n <= 15'd0; end
    else if (mc && bp != 2'd2) begin
      bp_n <= bp_n + 15'd1;
      if (bp == 2'd0) begin if (buz_en) begin bp <= 2'd1; bp_n <= 15'd0; end else if (bp_n == 15'd4095) bp <= 2'd2; end
      else if (!buz_en || bp_n == 15'd24575) bp <= 2'd2;
    end
  end
  wire quiet = !beep_on && bp != 2'd2;
  vmu_audio u_aud (.clk(clk), .rst_n(rst_n), .buz_en(buz_en && !quiet), .buz(buz), .valid(aud_valid), .sample(aud_sample));
endmodule
