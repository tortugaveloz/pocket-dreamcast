#
# Dreamcast core constraints
#
# The system PLL: clk (general[0]) and clkp (general[1]) come from one VCO and are related; the SDRAM clock (general[2])
# only has a phase and its pins are timed by their fast registers. The video PLL's two clocks are the pixel clock.
derive_clock_uncertainty

# CPU200BU (docs/soc-cpu200.md): the 200 MHz CPU clock is the fourth output of the system PLL: one VCO with clk and clkp, so a related clock, in the group of clk.  Present only in that build.
set cpu200_clks {}
if {[get_collection_size [get_registers -nowarn {*dc_cpu2x*x2o_wv*}]] > 0} { set cpu200_clks { ic|u_pll|pll_sys|general[3].gpll~PLL_OUTPUT_COUNTER|divclk } }

set_clock_groups -asynchronous \
 -group { bridge_spiclk } \
 -group { clk_74a } \
 -group { clk_74b } \
 -group [concat { ic|u_pll|pll_sys|general[0].gpll~PLL_OUTPUT_COUNTER|divclk \
          ic|u_pll|pll_sys|general[1].gpll~PLL_OUTPUT_COUNTER|divclk } $cpu200_clks] \
 -group { ic|u_pll|pll_sys|general[2].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|u_pll|pll_vid|general[0].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|u_pll|pll_vid|general[1].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|audio|audio_pll|mf_audio_pll_inst|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk \
          ic|audio|audio_pll|mf_audio_pll_inst|altera_pll_i|general[1].gpll~PLL_OUTPUT_COUNTER|divclk }

# dc_sys: a read of a peripheral register. The request (pbr_a / pbr_m / pbr_o / pbr_h) is loaded in X_IDLE only, and the read word is taken
# (rq_mp / rq_oc / rq_hr) in X_PB2, three clocks later (X_PB0, X_PB, X_PB2): two clocks are given to the blocks' read muxes and the selection.
set_multicycle_path -setup -end 2 -from [get_registers {*|dc_sys:u_sys|pbr_*}] -to [get_registers {*|dc_sys:u_sys|rq_mp[*] *|dc_sys:u_sys|rq_oc[*] *|dc_sys:u_sys|rq_hr[*]}]
set_multicycle_path -hold -end 1 -from [get_registers {*|dc_sys:u_sys|pbr_*}] -to [get_registers {*|dc_sys:u_sys|rq_mp[*] *|dc_sys:u_sys|rq_oc[*] *|dc_sys:u_sys|rq_hr[*]}]

# CPU200BU: the request stages of dc_cpu2x (x2o_*: the read and the write request towards dc_top) are loaded only at the 200 MHz edges that are also 100 MHz edges (rdr / wrr are 1 only in the
# cycle before such an edge), so a value launched there is sampled by the 100 MHz registers one 100 MHz period (10 ns) later: setup 2 counted from the launch clock (the default relation of the
# closest edge pair, launch at the mid edge, is 5 ns), hold 1.  Every other path between the two clocks keeps the 5 ns of the closest edge pair.
if {[llength $cpu200_clks] > 0} {
  set_multicycle_path -setup 2 -start -from [get_registers {*dc_cpu2x*x2o_*}] -to [get_clocks {ic|u_pll|pll_sys|general[0].gpll~PLL_OUTPUT_COUNTER|divclk}]
  set_multicycle_path -hold  1 -start -from [get_registers {*dc_cpu2x*x2o_*}] -to [get_clocks {ic|u_pll|pll_sys|general[0].gpll~PLL_OUTPUT_COUNTER|divclk}]
}
