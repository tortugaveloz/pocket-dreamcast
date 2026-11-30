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
 -group { ic|u_pll|pll_sys|general[0].gpll~PLL_OUTPUT_COUNTER|divclk \
          ic|u_pll|pll_sys|general[1].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|u_pll|pll_sys|general[2].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|u_pll|pll_vid|general[0].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|u_pll|pll_vid|general[1].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|audio|audio_pll|mf_audio_pll_inst|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk \
          ic|audio|audio_pll|mf_audio_pll_inst|altera_pll_i|general[1].gpll~PLL_OUTPUT_COUNTER|divclk }

# dc_sys: a read of a peripheral register. The request (pbr_a / pbr_m / pbr_o / pbr_h) is loaded in X_IDLE only, and the read word is taken
# (rq_mp / rq_oc / rq_hr) in X_PB2, three clocks later (X_PB0, X_PB, X_PB2): two clocks are given to the blocks' read muxes and the selection.
set_multicycle_path -setup -end 2 -from [get_registers {*|dc_sys:u_sys|pbr_*}] -to [get_registers {*|dc_sys:u_sys|rq_mp[*] *|dc_sys:u_sys|rq_oc[*] *|dc_sys:u_sys|rq_hr[*]}]
set_multicycle_path -hold -end 1 -from [get_registers {*|dc_sys:u_sys|pbr_*}] -to [get_registers {*|dc_sys:u_sys|rq_mp[*] *|dc_sys:u_sys|rq_oc[*] *|dc_sys:u_sys|rq_hr[*]}]
