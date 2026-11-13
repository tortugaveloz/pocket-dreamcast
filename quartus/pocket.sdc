# dc_pocket (tools/soc_fits.sh with POCKET=1): the console and the Pocket's memory controllers on one 100 MHz clock, the
# PSRAMs' clock at half of it (one PLL, the edges together) and the SDRAM's clock at the same rate with its phase.
# The ports that are not the memory chips' pins connect to blocks of the same chip that are not in this design (the APF
# stage): timed against a virtual clock as in soc.sdc.
create_clock -name clk -period 10.000 [get_ports clk]
create_generated_clock -name clkp -source [get_ports clk] -divide_by 2 [get_ports clkp]
create_clock -name clk_dram -period 10.000 [get_ports clk_dram]
create_clock -name clk_74a -period 13.468 [get_ports clk_74a]
create_clock -name vclk -period 10.000
set_clock_latency -source 4.2 [get_clocks vclk]
derive_clock_uncertainty
set_clock_groups -asynchronous -group {clk clkp} -group {clk_dram} -group {clk_74a}
# the bridge's ports belong to clk_74a (its own tree: the same 4.2 ns of insertion delay is taken)
create_clock -name vclk74 -period 13.468
set_clock_latency -source 4.2 [get_clocks vclk74]
set_input_delay -clock vclk74 -max 2.5 [get_ports {bridge_wr bridge_addr* bridge_wr_data* slots_done}]
set_input_delay  -clock vclk -max 2.5 [remove_from_collection [all_inputs] [get_ports {clk clkp clk_dram clk_74a bridge_wr bridge_addr* bridge_wr_data* slots_done}]]
set_output_delay -clock vclk -max 1.0 [all_outputs]
set_false_path -hold -from [remove_from_collection [all_inputs] [get_ports {clk clkp clk_dram clk_74a}]]
set_clock_groups -asynchronous -group {vclk74 clk_74a}
set_false_path -hold -to [all_outputs]
