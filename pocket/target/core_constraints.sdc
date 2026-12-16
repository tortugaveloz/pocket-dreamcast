#
# Dreamcast core constraints
#
# The system PLL: clk (general[0]) and clkp (general[1]) come from one VCO and are related; the SDRAM clock (general[2])
# only has a phase and its pins are timed by their fast registers. The video PLL's two clocks are the pixel clock.
derive_clock_uncertainty

# CPU200BU (docs/soc-cpu200.md): the 200 MHz CPU clock is the fourth output of the system PLL: one VCO with clk and clkp, so a related clock, in the group of clk.  Present only in that build.
set cpu200_clks {}
if {[get_collection_size [get_registers -nowarn {*dc_cpu2x*ib_tx*}]] > 0} { set cpu200_clks { ic|u_pll|pll_sys|general[3].gpll~PLL_OUTPUT_COUNTER|divclk } }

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

# ---- dc_cpu2x crossing begin (tools/socf_fit.sh takes this block for its own SDC: keep it self-contained)
# CPU200BU (rtl/soc/dc_cpu2x.sv, docs/soc200.md section 10): clk (100 MHz) and clk2 (the CPU, 150 MHz) are one PLL's outputs and stay RELATED clocks (every path between them that is not listed
# here is timed against the closest edge pair), but the crossing itself does not use any edge relation: asynchronous FIFOs with gray pointers (dc_xfifo) and toggle handshakes.
#  * gray pointers: the hop into the first synchroniser flop: max delay 4.0 ns (the bits of two successive pointer values must not overtake each other: less than one source period), no hold check
#  * the toggles (ib_t, oc_t), the resets and `sleeping` into their first flop, and the interrupt bus copy ib_tx (stable for 8 clk after the toggle): false paths
#  * the FIFO memories are M10K blocks written in one clock and read in the other: not a timed path (an entry is read at least two read clocks after its write)
if {[llength $cpu200_clks] > 0} {
  set_max_delay -from [get_registers {*dc_xfifo*|wg[*]}] -to [get_registers {*dc_xfifo*|wg1[*]}] 4.0
  set_max_delay -from [get_registers {*dc_xfifo*|rg[*]}] -to [get_registers {*dc_xfifo*|rg1[*]}] 4.0
  set_false_path -hold -from [get_registers {*dc_xfifo*|wg[*]}] -to [get_registers {*dc_xfifo*|wg1[*]}]
  set_false_path -hold -from [get_registers {*dc_xfifo*|rg[*]}] -to [get_registers {*dc_xfifo*|rg1[*]}]
  set_false_path -to [get_registers {*dc_cpu2x*|ib_s[0] *dc_cpu2x*|oc_s[0] *dc_cpu2x*|rn_s[0] *dc_cpu2x*|mn_s[0] *dc_cpu2x*|slp_s[0]}]
  set_false_path -from [get_registers {*dc_cpu2x*|ib_tx[*]}] -to [get_registers {*dc_cpu2x*|irq_q *dc_cpu2x*|nmi_q *dc_cpu2x*|lvl_q[*] *dc_cpu2x*|code_q[*]}]
}
# ---- dc_cpu2x crossing end
