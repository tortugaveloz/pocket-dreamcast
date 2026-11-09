# 100 MHz single clock for the whole CPU.
create_clock -name clk -period 10.000 [get_ports clk]
# The memory system is not in this compile: the ports are timed against a virtual clock that carries the insertion delay of
# the clock tree seen at the internal registers (about 4.2 ns for a design this size), as the on-chip caches would see it.
create_clock -name vclk -period 10.000
set_clock_latency -source 4.2 [get_clocks vclk]
derive_clock_uncertainty
# Hold guard band on the outputs (stricter than the bare model): the 4.2 ns virtual-clock latency is the slow-corner insertion
# delay and is applied in the fast corners too, where the real tree is about 2.4 ns, so every output path must carry about
# 1.8 ns of hold padding; the fitter's hold fixing lands within a few ps of zero, this margin makes it land with some slack.
set_clock_uncertainty -hold -add -from [get_clocks clk] -to [get_clocks vclk] 0.100
# Memory-system timing seen from the CPU top (the caches are not part of this compile for stage A,
# so their delays are modelled): block RAM clock-to-out plus hit select on data coming in, address setup
# of the next block RAM on requests going out.
set_input_delay  -clock vclk -max 3.0 [get_ports {dr_data* dr_miss replay_hold dw_full creg_rdata* if_rdata* if_rvalid if_rtag* if_ready}]
set_input_delay  -clock vclk -max 2.0 [get_ports {irq_* nmi_* rst_n man_rst_n}]
set_output_delay -clock vclk -max 1.0 [get_ports {dr_req dr_addr* dr_size* dw_req dw_addr* dw_data* dw_be* dw_op* creg_we creg_re creg_addr* creg_wdata* if_req if_addr* if_tag* irq_ack* sleeping ret_n* dbg_pc* trc_*}]
set_false_path -from [get_ports {big_endian}]
