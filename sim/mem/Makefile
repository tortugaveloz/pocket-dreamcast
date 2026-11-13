# Verilator builds of the memory controllers' benches.
#   make sdram     build_sdram/Vdc_sdram     (tb_sdram.cpp)
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2
sdram: build_sdram/Vdc_sdram
build_sdram/Vdc_sdram: ../../rtl/mem/dc_sdram.sv tb_sdram.cpp
	$(VERILATOR) $(VFLAGS) --top-module dc_sdram -GT_INIT=300 --Mdir build_sdram ../../rtl/mem/dc_sdram.sv tb_sdram.cpp
clean:
	rm -rf build_*
