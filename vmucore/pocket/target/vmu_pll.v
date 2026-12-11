// vmu_pll.v : the video clock of the VMU core from the 74.25 MHz reference: 6.1875 MHz (74.25 / 12; 200 x 180 pictures of 330 x 312 clocks, 60.09 Hz) and the same 90 degrees later
// (video_rgb_clock_90: a quarter of 161,616 ps).  Everything else of the core runs on clk_74a itself.
`timescale 1 ps / 1 ps
module vmu_pll (
    input  wire refclk,
    output wire clk_vid, clk_vid_90, locked
);
    altera_pll #(
        .fractional_vco_multiplier("true"),
        .reference_clock_frequency("74.25 MHz"),
        .operation_mode("normal"),
        .number_of_clocks(2),
        .output_clock_frequency0("6.187500 MHz"), .phase_shift0("0 ps"), .duty_cycle0(50),
        .output_clock_frequency1("6.187500 MHz"), .phase_shift1("40404 ps"), .duty_cycle1(50),
        .pll_type("General"), .pll_subtype("General")
    ) pll_vid (
        .rst(1'b0), .outclk({clk_vid_90, clk_vid}), .locked(locked), .fboutclk(), .fbclk(1'b0), .refclk(refclk)
    );
endmodule
