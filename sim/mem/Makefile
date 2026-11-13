# Verilator builds of the memory controllers' benches.
#   make sdram     build_sdram/Vdc_sdram     (tb_sdram.cpp)
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2
sdram: build_sdram/Vdc_sdram
build_sdram/Vdc_sdram: ../../rtl/mem/dc_sdram.sv tb_sdram.cpp sdram_chip.h
	$(VERILATOR) $(VFLAGS) --top-module dc_sdram -GT_INIT=300 --Mdir build_sdram ../../rtl/mem/dc_sdram.sv tb_sdram.cpp
clean:
	rm -rf build_*

# the video memory on the PSRAMs (SystemVerilog bench with the chips' timed model: needs --timing)
vmem: build_vmem/Vtb_vmem
build_vmem/Vtb_vmem: ../../rtl/mem/dc_vmem.sv ../../rtl/mem/psram.sv cram_model.sv tb_vmem.sv
	$(VERILATOR) --binary --timing -j 8 -O2 -Wno-fatal -Wno-lint -Wno-style -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC -Wno-MULTIDRIVEN -Wno-TIMESCALEMOD \
	    --x-assign fast --x-initial fast -Mdir build_vmem --top-module tb_vmem $(VFLAGS_V) ../../rtl/mem/psram.sv ../../rtl/mem/dc_vmem.sv cram_model.sv tb_vmem.sv
