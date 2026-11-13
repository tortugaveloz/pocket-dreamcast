#
# Dreamcast core constraints
#
# The system PLL: clk (general[0]) and clkp (general[1]) come from one VCO and are related; the SDRAM clock (general[2])
# only has a phase and its pins are timed by their fast registers. The video PLL's two clocks are the pixel clock.
derive_clock_uncertainty

set_clock_groups -asynchronous \
 -group { bridge_spiclk } \
 -group { clk_74a } \
 -group { clk_74b } \
 -group { ic|u_pll|pll_sys|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk \
          ic|u_pll|pll_sys|altera_pll_i|general[1].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|u_pll|pll_sys|altera_pll_i|general[2].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|u_pll|pll_vid|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|u_pll|pll_vid|altera_pll_i|general[1].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|audio|audio_pll|mf_audio_pll_inst|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk \
          ic|audio|audio_pll|mf_audio_pll_inst|altera_pll_i|general[1].gpll~PLL_OUTPUT_COUNTER|divclk }
