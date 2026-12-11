// vmu_sim_top : vmu_sys with its video output, as the Pocket's top level wires them (the bench drives clk_v itself, a twelfth of clk)
module vmu_sim_top #(parameter SPEED = 64) (
    input  logic clk, clk_v, rst_n, slots_done,
    input  logic bridge_wr, input logic [31:0] bridge_addr, input logic [31:0] bridge_wr_data, input logic bridge_rd, output logic [31:0] bridge_rd_data,
    input  logic [7:0] btn,
    input  logic inj_en, inj_ok, input logic [31:0] inj_date, inj_time,
    output logic [23:0] rgb, output logic hs, vs, de,
    output logic aud_valid, output logic signed [15:0] aud_sample,
    output logic running, overrun, formatted, game_installed
`ifdef VMU_DBG
    , output logic [511:0] dbg
`endif
);
  logic [8:0] vx_a; logic [7:0] vx_q; logic lcd_on;
  logic [1:0] pal; logic rc_alt, clk_manual, beep_on;
  vmu_sys #(.SPEED(SPEED)) u_sys (.clk(clk), .rst_n(rst_n), .slots_done(slots_done), .bridge_wr(bridge_wr), .bridge_addr(bridge_addr), .bridge_wr_data(bridge_wr_data),
      .bridge_rd(bridge_rd), .bridge_rd_data(bridge_rd_data), .btn(btn), .rc_alt(rc_alt), .beep_on(beep_on), .inj_en(inj_en), .inj_ok(inj_ok), .inj_date(inj_date), .inj_time(inj_time), .clk_v(clk_v), .vx_a(vx_a), .vx_q(vx_q), .lcd_on(lcd_on), .aud_valid(aud_valid), .aud_sample(aud_sample),
      .running(running), .overrun(overrun), .formatted(formatted), .game_installed(game_installed)
`ifdef VMU_DBG
      , .dbg(dbg)
`endif
  );
  vmu_settings u_set (.clk(clk), .bridge_wr(bridge_wr), .bridge_addr(bridge_addr), .bridge_wr_data(bridge_wr_data), .pal(pal), .rc_alt(rc_alt), .clk_manual(clk_manual), .beep_on(beep_on));
  vmu_video u_vid (.clk_v(clk_v), .lcd_on(lcd_on), .pal(pal), .vx_a(vx_a), .vx_q(vx_q), .rgb(rgb), .hs(hs), .vs(vs), .de(de)
`ifdef VMU_DBG
      , .dbg(dbg)
`endif
  );
endmodule
