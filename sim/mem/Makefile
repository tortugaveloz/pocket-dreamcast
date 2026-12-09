# Verilator builds of the memory controllers' benches.
#   make sdram     build_sdram/Vdc_sdram     (tb_sdram.cpp)
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2
sdram: build_sdram/Vdc_sdram
build_sdram/Vdc_sdram: ../../rtl/mem/dc_sdram.sv tb_sdram.cpp sdram_chip.h
	$(VERILATOR) $(VFLAGS) --top-module dc_sdram -GT_INIT=300 --Mdir build_sdram ../../rtl/mem/dc_sdram.sv tb_sdram.cpp
# the SDRAM controller with its stream buffers (SDR_SB, docs/prof-soc.md 4): the same bench
sdram_sb: build_sdram_sb/Vdc_sdram
build_sdram_sb/Vdc_sdram: ../../rtl/mem/dc_sdram.sv tb_sdram.cpp sdram_chip.h
	$(VERILATOR) $(VFLAGS) --top-module dc_sdram -GT_INIT=300 +define+SDR_SB --Mdir build_sdram_sb ../../rtl/mem/dc_sdram.sv tb_sdram.cpp
clean:
	rm -rf build_*

# the video memory on the PSRAMs (SystemVerilog bench with the chips' timed model: needs --timing)
vmem: build_vmem/Vtb_vmem
build_vmem/Vtb_vmem: ../../rtl/mem/dc_vmem.sv ../../rtl/mem/psram.sv cram_model.sv tb_vmem.sv
	$(VERILATOR) --binary --timing -j 8 -O2 -Wno-fatal -Wno-lint -Wno-style -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC -Wno-MULTIDRIVEN -Wno-TIMESCALEMOD \
	    --x-assign fast --x-initial fast -Mdir build_vmem --top-module tb_vmem $(VFLAGS_V) ../../rtl/mem/psram.sv ../../rtl/mem/dc_vmem.sv cram_model.sv tb_vmem.sv

# the CPU's on-chip peripherals (rtl/soc/dc_onchip.sv)
onchip: build_onchip/Vdc_onchip
build_onchip/Vdc_onchip: ../../rtl/soc/dc_onchip.sv tb_onchip.cpp
	$(VERILATOR) $(VFLAGS) --top-module dc_onchip --Mdir build_onchip ../../rtl/soc/dc_onchip.sv tb_onchip.cpp

# the APF bridge's loader (rtl/mem/dc_loader.sv)
loader: build_loader/Vdc_loader
build_loader/Vdc_loader: ../../rtl/mem/dc_loader.sv ../../rtl/mem/afifo.sv tb_loader.cpp
	$(VERILATOR) $(VFLAGS) --top-module dc_loader --Mdir build_loader ../../rtl/mem/dc_loader.sv ../../rtl/mem/afifo.sv tb_loader.cpp

# the 44.1 -> 48 kHz resampler (rtl/soc/dc_resamp.sv)
resamp: build_resamp/Vdc_resamp
build_resamp/Vdc_resamp: ../../rtl/soc/dc_resamp.sv tb_resamp.cpp
	$(VERILATOR) $(VFLAGS) --top-module dc_resamp --Mdir build_resamp ../../rtl/soc/dc_resamp.sv tb_resamp.cpp

# the Pocket bring-up core's engine (rtl/soc/dc_bringup.sv: dc_bringup_core, behavioural memories)
bringup: build_bringup/Vdc_bringup_core
build_bringup/Vdc_bringup_core: ../../rtl/soc/dc_bringup.sv tb_bringup.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module dc_bringup_core -GN_PS=1024 -GN_A=1024 -GN_B=1024 -GN_S=1024 -GN_ROM=256 "-GBIOS_HASH=64'h180f224811807faa" \
	    --Mdir build_bringup ../../rtl/soc/dc_bringup.sv tb_bringup.cpp

# the debug overlay and the raster of its own (rtl/soc/dc_overlay.sv)
overlay: build_overlay/Vovl_top
build_overlay/Vovl_top: ../../rtl/soc/dc_overlay.sv ovl_top.sv tb_overlay.cpp
	$(VERILATOR) $(VFLAGS) --top-module ovl_top --Mdir build_overlay ../../rtl/soc/dc_overlay.sv ovl_top.sv tb_overlay.cpp

# the Pocket's disc supply against a model of the bridge's target command
discfeed: build_discfeed/Vdiscfeed_top
build_discfeed/Vdiscfeed_top: ../../rtl/soc/dc_discfeed.sv discfeed_top.sv tb_discfeed.cpp
	$(VERILATOR) $(VFLAGS) --top-module discfeed_top --Mdir build_discfeed discfeed_top.sv ../../rtl/soc/dc_discfeed.sv tb_discfeed.cpp
