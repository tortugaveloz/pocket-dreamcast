// dc_pll.v : the Pocket core's two PLLs from the 74.25 MHz reference (docs/apf.md).
//   system : clk 100.000 MHz, clkp 50.000 MHz (the same VCO, divide by 10 and 20: the edges together, the PSRAMs), clk_dram
//            100 MHz with the SDRAM's phase (7000 ps = -3 ns; to be found on the board)
//   video  : 27.000 MHz (the Dreamcast's pixel clock; VCO 891 MHz / 33) and the same 90 degrees later, for video_rgb_clock_90
`timescale 1 ps / 1 ps
module dc_pll (
    input  wire refclk,
    output wire clk, clk2, clkp, clk_dram, locked,
    output wire clk_vid, clk_vid_90, locked_vid
);
    altera_pll #(
        .fractional_vco_multiplier("true"),
        .reference_clock_frequency("74.25 MHz"),
        .operation_mode("normal"),
`ifdef CPU200BU
        // the 200 MHz CPU clock (general[3]): the same VCO as clk, a rising edge together with every second one of it (rtl/soc/dc_cpu2x.sv)
        .number_of_clocks(4),
        .output_clock_frequency3("200.000000 MHz"), .phase_shift3("0 ps"), .duty_cycle3(50),
`else
        .number_of_clocks(3),
`endif
        .output_clock_frequency0("100.000000 MHz"), .phase_shift0("0 ps"), .duty_cycle0(50),
        .output_clock_frequency1("50.000000 MHz"),  .phase_shift1("0 ps"), .duty_cycle1(50),
        .output_clock_frequency2("100.000000 MHz"), .phase_shift2("7000 ps"), .duty_cycle2(50),
        .pll_type("General"), .pll_subtype("General")
    ) pll_sys (
`ifdef CPU200BU
        .rst(1'b0), .outclk({clk2, clk_dram, clkp, clk}), .locked(locked),
`else
        .rst(1'b0), .outclk({clk_dram, clkp, clk}), .locked(locked),
`endif .fboutclk(), .fbclk(1'b0), .refclk(refclk)
    );
    altera_pll #(
        .fractional_vco_multiplier("true"),
        .reference_clock_frequency("74.25 MHz"),
        .operation_mode("normal"),
        .number_of_clocks(2),
`ifdef RGB480I
        // RGB480I: the console's 13.5 MHz pixel clock itself (core_top RGB480I)
        .output_clock_frequency0("13.500000 MHz"), .phase_shift0("0 ps"), .duty_cycle0(50),
        .output_clock_frequency1("13.500000 MHz"), .phase_shift1("18518 ps"), .duty_cycle1(50),
`elsif VGA480
        .output_clock_frequency0("27.000000 MHz"), .phase_shift0("0 ps"), .duty_cycle0(50),
        .output_clock_frequency1("27.000000 MHz"), .phase_shift1("9259 ps"), .duty_cycle1(50),
`else
        // the 240p build: 320 pixels a line, every other one of the console's 13.5 MHz pixel clock (core_top, not VGA480)
        .output_clock_frequency0("6.750000 MHz"), .phase_shift0("0 ps"), .duty_cycle0(50),
        .output_clock_frequency1("6.750000 MHz"), .phase_shift1("37037 ps"), .duty_cycle1(50),
`endif
        .pll_type("General"), .pll_subtype("General")
    ) pll_vid (
        .rst(1'b0), .outclk({clk_vid_90, clk_vid}), .locked(locked_vid), .fboutclk(), .fbclk(1'b0), .refclk(refclk)
    );
endmodule
