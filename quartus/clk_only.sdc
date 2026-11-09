# sub-block compiles (FPU alone ...): the clock only, 100 MHz; inputs and outputs are virtual pins
create_clock -name clk -period 10.000 [get_ports clk]
derive_clock_uncertainty
