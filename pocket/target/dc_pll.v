// dc_pll.v : the Pocket core's two PLLs from the 74.25 MHz reference (docs/apf.md).
//   system : clk 100.000 MHz, clkp 50.000 MHz (the same VCO, divide by 10 and 20: the edges together, the PSRAMs), clk_dram
//            100 MHz with the SDRAM's phase (7000 ps = -3 ns; to be found on the board)
//   video  : 27.000 MHz (the Dreamcast's pixel clock; VCO 891 MHz / 33) and the same 90 degrees later, for video_rgb_clock_90
`timescale 1 ps / 1 ps
module dc_pll (
    input  wire refclk,
    output wire clk, clkp, clk_dram, clk_cpu, locked,
    output wire clk_vid, clk_vid_90, locked_vid
);
`ifdef CPU_X
    // the CPU on its own clock (rtl/sh4_cdc.sv crosses the bus): from the same 1000 MHz VCO as the others, CPU_MHZ = 1000 / N
    altera_pll #(
        .fractional_vco_multiplier("true"),
        .reference_clock_frequency("74.25 MHz"),
        .operation_mode("normal"),
        .number_of_clocks(4),
        .output_clock_frequency0("100.000000 MHz"), .phase_shift0("0 ps"), .duty_cycle0(50),
        .output_clock_frequency1("50.000000 MHz"),  .phase_shift1("0 ps"), .duty_cycle1(50),
        .output_clock_frequency2("100.000000 MHz"), .phase_shift2("7000 ps"), .duty_cycle2(50),
        .output_clock_frequency3("111.111111 MHz"), .phase_shift3("0 ps"), .duty_cycle3(50),
        .pll_type("General"), .pll_subtype("General")
    ) pll_sys (
        .rst(1'b0), .outclk({clk_cpu, clk_dram, clkp, clk}), .locked(locked), .fboutclk(), .fbclk(1'b0), .refclk(refclk)
    );
`else
    altera_pll #(
        .fractional_vco_multiplier("true"),
        .reference_clock_frequency("74.25 MHz"),
        .operation_mode("normal"),
        .number_of_clocks(3),
        .output_clock_frequency0("100.000000 MHz"), .phase_shift0("0 ps"), .duty_cycle0(50),
        .output_clock_frequency1("50.000000 MHz"),  .phase_shift1("0 ps"), .duty_cycle1(50),
        .output_clock_frequency2("100.000000 MHz"), .phase_shift2("7000 ps"), .duty_cycle2(50),
        .pll_type("General"), .pll_subtype("General")
    ) pll_sys (
        .rst(1'b0), .outclk({clk_dram, clkp, clk}), .locked(locked), .fboutclk(), .fbclk(1'b0), .refclk(refclk)
    );
    assign clk_cpu = clk;
`endif
    altera_pll #(
        .fractional_vco_multiplier("true"),
        .reference_clock_frequency("74.25 MHz"),
        .operation_mode("normal"),
        .number_of_clocks(2),
        .output_clock_frequency0("27.000000 MHz"), .phase_shift0("0 ps"), .duty_cycle0(50),
        .output_clock_frequency1("27.000000 MHz"), .phase_shift1("9259 ps"), .duty_cycle1(50),
        .pll_type("General"), .pll_subtype("General")
    ) pll_vid (
        .rst(1'b0), .outclk({clk_vid_90, clk_vid}), .locked(locked_vid), .fboutclk(), .fbclk(1'b0), .refclk(refclk)
    );
endmodule
