# core + caches (sh4_top): 110 MHz (cpu-clk study), the bus ports are timed against a virtual clock that carries the clock-tree insertion
# delay seen by the internal registers (about 4.2 ns for a design of this size), as the peripherals on the same chip would see it.
create_clock -name clk -period 9.091 [get_ports clk]
create_clock -name vclk -period 9.091
set_clock_latency -source 4.2 [get_clocks vclk]
derive_clock_uncertainty
set_input_delay  -clock vclk -max 2.5 [get_ports {rd_ready rd_valid rd_data* rd_last wr_ready irq_* nmi_* rst_n man_rst_n}]
set_output_delay -clock vclk -max 1.0 [get_ports {rd_req rd_addr* rd_burst wr_req wr_addr* wr_data* wr_be* wr_burst wr_last irq_ack* sleeping ret_n* dbg_pc* trc_*}]
set_false_path -from [get_ports {big_endian}]
