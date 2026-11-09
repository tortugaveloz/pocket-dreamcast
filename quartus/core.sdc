# 100 MHz single clock for the whole CPU.
create_clock -name clk -period 10.000 [get_ports clk]
derive_clock_uncertainty
# Memory-system timing seen from the CPU top (the caches are not part of this compile for stage A,
# so their delays are modelled): block RAM clock-to-out plus hit select on data coming in, address setup
# of the next block RAM on requests going out.
set_input_delay  -clock clk -max 3.0 [get_ports {dr_data* d_wait if_rdata* if_rvalid if_rtag* if_ready}]
set_input_delay  -clock clk -max 2.0 [get_ports {irq_* nmi_* rst_n man_rst_n}]
set_output_delay -clock clk -max 1.0 [get_ports {dr_* dw_* if_req if_addr* if_tag* irq_ack* sleeping ret_n* dbg_pc* trc_*}]
set_false_path -from [get_ports {big_endian}]
