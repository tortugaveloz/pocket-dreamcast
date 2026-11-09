# GPU blocks alone (tools/gpu_fits.sh): 100 MHz. The ports connect to other blocks of the same chip (the TA, the TSP, the
# memory arbiter): they are timed against a virtual clock carrying the clock-tree insertion delay seen by the internal
# registers (about 4.2 ns), with 2.5 ns of the neighbour's logic before an input and 1.0 ns of set-up after an output.
create_clock -name clk -period 10.000 [get_ports clk]
create_clock -name vclk -period 10.000
set_clock_latency -source 4.2 [get_clocks vclk]
derive_clock_uncertainty
set_input_delay  -clock vclk -max 2.5 [remove_from_collection [all_inputs] [get_ports clk]]
set_output_delay -clock vclk -max 1.0 [all_outputs]
# Hold at the ports is not analysed: the neighbours are registers on the same clock tree inside the chip, whose real
# insertion delay at the fast corner (about 2.4 ns) is not the 4.2 ns of the virtual clock. Internal hold is analysed.
set_false_path -hold -from [remove_from_collection [all_inputs] [get_ports clk]]
set_false_path -hold -to [all_outputs]
