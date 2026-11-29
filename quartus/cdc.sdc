create_clock -name cc -period 9.000 [get_ports cc]
create_clock -name sc -period 10.000 [get_ports sc]
set_clock_groups -asynchronous -group {cc} -group {sc}
derive_clock_uncertainty
