# Verilator build of the combined CPU + GPU testbench (dc_top).
#   make               build/Vdc_top      (FIPR_SER = 0)
#   make FIPR_SER=1    build_s1/Vdc_top
#   TA_INTERIM=1       the interim ISP commands on the TA port instead of the tile accelerator (build_i, build_s1_i);
#                      the default 0 is the design as it is fitted
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
FIPR_SER ?= 0
TA_INTERIM ?= 0
VID_LONG ?= 0                            # 1: the read-out asks for 32-beat reads (the Pocket's setting)
B = build$(if $(filter 1,$(FIPR_SER)),_s1,)$(if $(filter 1,$(TA_INTERIM)),_i,)$(if $(filter 1,$(CPU200)),_c200,)
CPU = ../../rtl/sh4_pkg.sv ../../rtl/sh4_fp_pkg.sv ../../rtl/sh4_decode.sv ../../rtl/sh4_alu.sv ../../rtl/sh4_mul.sv \
      ../../rtl/sh4_regfile.sv ../../rtl/sh4_fwd.sv ../../rtl/sh4_fpu_fma.sv ../../rtl/sh4_fpu_divsqrt.sv \
      ../../rtl/sh4_fpu_misc.sv ../../rtl/sh4_fpu_dot.sv ../../rtl/sh4_fpu_trigrom.sv ../../rtl/sh4_fpu_trig.sv ../../rtl/sh4_fpu_trigrom.sv ../../rtl/sh4_fpu_trig.sv ../../rtl/sh4_fpu.sv ../../rtl/sh4_core.sv ../../rtl/sh4_mem.sv \
      ../../rtl/sh4_top.sv
GPU = ../../rtl/gpu/gpu_spg.sv ../../rtl/gpu/gpu_fbread.sv ../../rtl/gpu/gpu_video.sv ../../rtl/gpu/gpu_ta_pkg.sv ../../rtl/gpu/gpu_ta.sv ../../rtl/gpu/gpu_yuv.sv ../../rtl/gpu/gpu_olw.sv ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_sdpram_be.sv ../../rtl/gpu/gpu_tdpram.sv ../../rtl/gpu/gpu_delay.sv \
      ../../rtl/gpu/isp_tile.sv ../../rtl/gpu/tsp_shade.sv ../../rtl/gpu/tsp_texel.sv ../../rtl/gpu/tsp_tcache.sv \
      ../../rtl/gpu/tsp_front.sv ../../rtl/gpu/gpu_top.sv
AICA = ../../rtl/aica/aica_ram.sv ../../rtl/aica/aica_sdpram.sv ../../rtl/aica/arm7_core.sv ../../rtl/aica/aica_reg.sv \
       ../../rtl/aica/aica_chan.sv ../../rtl/aica/aica_dsp.sv ../../rtl/aica/aica_mix.sv ../../rtl/aica/aica_cdmix.sv ../../rtl/aica/aica_top.sv
CPU += $(if $(filter 1,$(CPU200)),$(B200),)
SOC = ../../rtl/soc/dc_sb.sv ../../rtl/soc/dc_vram_arb.sv ../../rtl/soc/dc_top.sv
# CPU200=1: the incremental 200 MHz CPU (rtl/bu2 + rtl/fp2, bu2_top) in place of sh4_top, on the one clock of the testbench (functional integration)
CPU200 ?= 0
B200 = ../../rtl/bu2/bu2_pkg.sv ../../rtl/bu2/bu2_ram.sv ../../rtl/bu2/bu2_ifq.sv ../../rtl/bu2/bu2_dec0.sv ../../rtl/bu2/bu2_decw.sv ../../rtl/bu2/bu2_rf.sv ../../rtl/bu2/bu2_rr.sv ../../rtl/bu2/bu2_tflag.sv ../../rtl/bu2/bu2_dc.sv ../../rtl/bu2/bu2_dfill.sv ../../rtl/bu2/bu2_wb.sv ../../rtl/bu2/bu2_mulu.sv ../../rtl/bu2/bu2_shd.sv ../../rtl/bu2/bu2_x.sv ../../rtl/bu2/bu2_core.sv ../../rtl/bu2/bu2_fpw.sv ../../rtl/bu2/bu2_mixfpu.sv ../../rtl/bu2/bu2_top.sv ../../rtl/soc/dc_xfifo.sv ../../rtl/soc/dc_cpu2x.sv ../../rtl/fp2/fp2_pkg.sv ../../rtl/fp2/fp2_fma.sv ../../rtl/fp2/fp2_misc.sv ../../rtl/fp2/fp2_divsqrt.sv ../../rtl/fp2/fp2_trig.sv ../../rtl/fp2/fp2_vseq.sv ../../rtl/fp2/fp2_fpu.sv ../../rtl/fp2/fp2_cop.sv
VEXTRA ?=
VFLAGS = $(if $(filter 1,$(CPU200)),-DCPU200BU -CFLAGS -DCPU200BU -I../../rtl/fp2 -I../../rtl/bu2,) -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2 -CFLAGS -I$(CURDIR)/../gpu $(VEXTRA)

all: $(B)/Vdc_top
$(B)/Vdc_top: $(CPU) $(GPU) $(AICA) $(SOC) tb_soc.cpp ../gpu/isp_model.h ../gpu/tsp_model.h ../gpu/front_model.h ../gpu/ta_model.h
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --top-module dc_top -GOBS=1 -GFIPR_SER=$(FIPR_SER) -GTA_INTERIM=$(TA_INTERIM) --Mdir $(B) $(CPU) $(GPU) $(AICA) $(SOC) tb_soc.cpp
clean:
	rm -rf build build_s1 build_i build_s1_i

# dc_sys: the same program through the SDRAM controller (rtl/mem) and the ext routing, a chip model behind the pads
#   make sys [FIPR_SER=1]   build_sys/Vdc_sys, build_sys_s1/Vdc_sys
MEM = ../../rtl/mem/dc_sdram.sv ../../rtl/mem/dc_bmux.sv ../../rtl/soc/dc_maple.sv ../../rtl/soc/dc_maple_ctl.sv ../../rtl/soc/dc_onchip.sv ../../rtl/soc/dc_g1.sv ../../rtl/soc/dc_hstore.sv ../../rtl/soc/dc_dma.sv ../../rtl/soc/dc_sys.sv
BS = build_sys$(if $(filter 1,$(FIPR_SER)),_s1,)$(if $(filter 1,$(VID_LONG)),_vl,)
sys: $(BS)/Vdc_sys
$(BS)/Vdc_sys: $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) tb_soc.cpp ../mem/sdram_chip.h ../gpu/isp_model.h ../gpu/tsp_model.h ../gpu/front_model.h ../gpu/ta_model.h
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN -CFLAGS -DSYS $(if $(filter 1,$(VID_LONG)),-CFLAGS -DVLONG,) -CFLAGS -I$(CURDIR)/../mem --top-module dc_sys -GOBS=1 -GFIPR_SER=$(FIPR_SER) -GVID_LONG=$(VID_LONG) -GT_INIT=300 --Mdir $(BS) $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) tb_soc.cpp

# the BIOS (a file the owner supplies, never in the repository) on dc_sys: what it touches and where it stops (tb_bios.cpp)
#   make bios [FIPR_SER=1];  build_bios_s1/Vdc_sys <bios.bin> [+cycles=N] [+trace]
BB = build_bios$(if $(filter 1,$(FIPR_SER)),_s1,)$(if $(filter 1,$(CPU200)),_c200,)
bios: $(BB)/Vdc_sys
$(BB)/Vdc_sys: $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) tb_bios.cpp ../mem/sdram_chip.h
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --public-flat-rw -CFLAGS -I$(CURDIR)/../mem --top-module dc_sys -GOBS=1 -GFIPR_SER=$(FIPR_SER) -GT_INIT=300 --Mdir $(BB) $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) tb_bios.cpp

# the video-memory arbiter against a slave with dc_vmem's burst rule
varb: build_varb/Vdc_vram_arb
build_varb/Vdc_vram_arb: ../../rtl/soc/dc_vram_arb.sv tb_varb.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module dc_vram_arb --Mdir build_varb ../../rtl/soc/dc_vram_arb.sv tb_varb.cpp

# a Flycast snapshot of a game on the whole console with the Pocket's video memory (PSRAMs with their timed model; --timing):
#   make snap [FIPR_SER=1];  build_snap/Vsnap_top <snapdir> <stub.rom> +cycles=N     (tools/snap_stub.py makes the ROM; docs/gpu-perf.md)
SNAP = ../../rtl/mem/dc_vmem.sv ../../rtl/mem/psram.sv ../mem/cram_model.sv snap_top.sv
SB ?= build_snap
SNAP_FSER ?= 1                            # FIPR_SER of the snapshot build (1: as on the Pocket)
SNAPDEF ?=                                # extra defines of docs/macros.md, e.g. +define+TC_BLK +define+SDR_SB (the default is the Pocket build's configuration)
snap: $(SB)/Vsnap_top
$(SB)/Vsnap_top: $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) $(SNAP) tb_snap.cpp ../mem/sdram_chip.h
	$(VERILATOR) --cc --exe --build -j 24 --timing -O2 -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT -Wno-MULTIDRIVEN -Wno-TIMESCALEMOD -Wno-lint -Wno-style -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC \
	    --x-assign fast --x-initial fast --public-flat-rw -CFLAGS -O2 -CFLAGS -I$(CURDIR)/../mem $(SNAPCF) --top-module snap_top $(SNAPDEF) -GFIPR_SER=$(SNAP_FSER) -GOBS=1 -GT_INIT=300 --Mdir $(SB) $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) $(SNAP) tb_snap.cpp

# one captured picture on the GPU alone with the Pocket's video-memory timing (tb_snap +cap= makes the files):  make frame;  build_frame/Vframe_top <prefix> +mode=3
FR = ../../rtl/soc/dc_vram_arb.sv ../../rtl/mem/dc_vmem.sv ../../rtl/mem/psram.sv ../mem/cram_model.sv frame_top.sv
FB ?= build_frame
FRAMEDEF ?=                               # e.g. -GISP_L=1 -GMODVOL=0 -GYUV=2: the Pocket build's GPU parameters
frame: $(FB)/Vframe_top
$(FB)/Vframe_top: $(GPU) $(FR) tb_frame.cpp
	$(VERILATOR) --cc --exe --build -j 24 --timing -O2 -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT -Wno-MULTIDRIVEN -Wno-TIMESCALEMOD -Wno-lint -Wno-style -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC \
	    --x-assign fast --x-initial fast --public-flat-rw -CFLAGS -O2 --top-module frame_top $(FRAMEDEF) --Mdir $(FB) $(GPU) $(FR) tb_frame.cpp

# a program in main RAM on dc_sys with the CPU's memory-side signals logged every clock (tb_cm.cpp, docs/cpu-perf.md)
#   make cm [FIPR_SER=1];  build_cm_s1/Vdc_sys <prog.bin> [+cycles=N] [+log=file]
BCM = build_cm$(if $(filter 1,$(FIPR_SER)),_s1,)
cm: $(BCM)/Vdc_sys
$(BCM)/Vdc_sys: $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) tb_cm.cpp ../mem/sdram_chip.h
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --public-flat-rw -CFLAGS -I$(CURDIR)/../mem --top-module dc_sys -GOBS=1 -GFIPR_SER=$(FIPR_SER) -GT_INIT=300 --Mdir $(BCM) $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) tb_cm.cpp

# CD-DA through the whole console (docs/cdda.md): dc_sys with the macro CDDA, a program (tests/soc/cdda.S) that plays six sectors of the testbench's disc
#   make cdsys [FIPR_SER=1];  build_cdsys/Vdc_sys <prog.bin> [+cycles=N]   (tools/cdda_sys.sh assembles and runs it)
BCD = build_cdsys$(if $(filter 1,$(FIPR_SER)),_s1,)
cdsys: $(BCD)/Vdc_sys
$(BCD)/Vdc_sys: $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) tb_cdsys.cpp ../mem/sdram_chip.h
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --public-flat-rw -DCDDA -CFLAGS -I$(CURDIR)/../mem --top-module dc_sys -GOBS=1 -GFIPR_SER=$(FIPR_SER) -GT_INIT=300 --Mdir $(BCD) $(CPU) $(GPU) $(AICA) $(SOC) $(MEM) tb_cdsys.cpp

# dc_maple alone: the controller and the memory card against a memory model (make maple; build_maple/Vdc_maple <empty-card.bin> [+seed=N])
maple: build_maple/Vdc_maple
build_maple/Vdc_maple: ../../rtl/soc/dc_maple.sv tb_maple.cpp
	$(VERILATOR) $(VFLAGS) --top-module dc_maple --Mdir build_maple ../../rtl/soc/dc_maple.sv tb_maple.cpp
# the same with controllers on ports B .. (PADS = 2, 3, 4: docs/ports.md): make maple2 maple3 maple4 -> build_maple<n>/Vdc_maple
maple2 maple3 maple4: maple%: build_maple%/Vdc_maple
build_maple%/Vdc_maple: ../../rtl/soc/dc_maple.sv tb_maple.cpp
	$(VERILATOR) $(VFLAGS) -CFLAGS -DPADN=$* -GPADS=$* --top-module dc_maple --Mdir build_maple$* ../../rtl/soc/dc_maple.sv tb_maple.cpp
# the same with the controllers' words asked for (PADS_PULL, dc_padpull; docs/ports.md): make maplepull2 maplepull3 maplepull4 maplepull4a (4a: port A through it too)
maplepull2 maplepull3 maplepull4 maplepull4a: maplepull%: build_maplepull%/Vmaple_pull_top
build_maplepull%/Vmaple_pull_top: ../../rtl/soc/dc_maple.sv ../../rtl/soc/dc_padpull.sv ../../rtl/soc/dc_padmap.sv maple_pull_top.sv tb_maple.cpp
	$(VERILATOR) $(VFLAGS) +define+PADPULL_TB -CFLAGS -DPULLTB $(if $(findstring a,$*),-CFLAGS -DPULLA,) -CFLAGS -DPADN=$(subst a,,$*) -GPADS=$(subst a,,$*) $(if $(findstring a,$*),-GFIRST=0,-GFIRST=1) --top-module maple_pull_top --Mdir build_maplepull$* ../../rtl/soc/dc_maple.sv ../../rtl/soc/dc_padpull.sv ../../rtl/soc/dc_padmap.sv maple_pull_top.sv tb_maple.cpp
