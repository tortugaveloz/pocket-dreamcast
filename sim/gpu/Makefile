# Verilator builds of the GPU block testbenches.
#   make isp L=4 AUTOSORT=1     -> build_isp_L4_A1/Visp_tile
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
L ?= 2
AUTOSORT ?= 1
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2
ISP = ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/isp_tile.sv
B = build_isp_L$(L)_A$(AUTOSORT)

isp: $(B)/Visp_tile
$(B)/Visp_tile: $(ISP) tb_isp.cpp isp_model.h
	$(VERILATOR) $(VFLAGS) --top-module isp_tile -GL=$(L) -GAUTOSORT=$(AUTOSORT) -CFLAGS "-DLANES=$(L) -DAUTOSORT=$(AUTOSORT)" --Mdir $(B) $(ISP) tb_isp.cpp
clean:
	rm -rf build_*

TSP = ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_delay.sv ../../rtl/gpu/tsp_shade.sv
tsp: build_tsp/Vtsp_shade
build_tsp/Vtsp_shade: $(TSP) tb_tsp.cpp tsp_model.h
	$(VERILATOR) $(VFLAGS) --top-module tsp_shade --Mdir build_tsp $(TSP) tb_tsp.cpp

GPU = ../../rtl/gpu/gpu_spg.sv ../../rtl/gpu/gpu_fbread.sv ../../rtl/gpu/gpu_video.sv ../../rtl/gpu/gpu_olw.sv ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_sdpram_be.sv ../../rtl/gpu/gpu_tdpram.sv ../../rtl/gpu/gpu_delay.sv ../../rtl/gpu/isp_tile.sv ../../rtl/gpu/tsp_shade.sv ../../rtl/gpu/tsp_texel.sv ../../rtl/gpu/tsp_tcache.sv ../../rtl/gpu/tsp_front.sv ../../rtl/gpu/gpu_ta_pkg.sv ../../rtl/gpu/gpu_ta.sv ../../rtl/gpu/gpu_yuv.sv ../../rtl/gpu/gpu_top.sv
GPUDEP = $(GPU) tb_gpu.cpp isp_model.h tsp_model.h front_model.h ta_model.h video_model.h
# gpu: with the interim ISP commands (simulation only; the tile-centric tests). gput: as built for the chip (+walker=1, +ta=1)
gpu: build_gpu/Vgpu_top
build_gpu/Vgpu_top: $(GPUDEP)
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --top-module gpu_top +define+NO_CUTS +define+VGA480 -GINTERIM=1 --Mdir build_gpu $(GPU) tb_gpu.cpp
gput: build_gput/Vgpu_top
build_gput/Vgpu_top: $(GPUDEP)
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --top-module gpu_top +define+NO_CUTS +define+VGA480 --Mdir build_gput $(GPU) tb_gpu.cpp
# the benches' model draws full-size pictures: VGA480 (no half-size drawing of the 240p build). gput is the full GPU (NO_CUTS). gputn: gput as the Pocket builds it (the default: no 24-bit packed read-out or write-back; the bench draws no such mode), MODVOL = 0
#   (no modifier volumes: no shadow in the model; the walker skips the volume list). Seed 13 +walker=1 ends with a read-out underflow in this
#   bench's memory model with MODVOL = 0, with or without the walker's skip (the rendered bytes are right)
gputn: build_gputn/Vgpu_top
build_gputn/Vgpu_top: $(GPUDEP)
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --top-module gpu_top +define+VGA480 -GMODVOL=0 -CFLAGS "-DNO888P -DNOMODVOL" --Mdir build_gputn $(GPU) tb_gpu.cpp

tex: build_texel/Vtsp_texel build_texdec/Vtsp_texdec
build_texel/Vtsp_texel: ../../rtl/gpu/tsp_texel.sv tb_tex.cpp
	$(VERILATOR) $(VFLAGS) --top-module tsp_texel -CFLAGS -DTEXEL --Mdir build_texel ../../rtl/gpu/tsp_texel.sv tb_tex.cpp
YUV ?= 3
build_texdec/Vtsp_texdec: ../../rtl/gpu/tsp_texel.sv tb_tex.cpp
	$(VERILATOR) $(VFLAGS) --top-module tsp_texdec -GYUV=$(YUV) -CFLAGS -DTEXDEC --Mdir build_texdec ../../rtl/gpu/tsp_texel.sv tb_tex.cpp

TC = ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_tdpram.sv ../../rtl/gpu/tsp_texel.sv ../../rtl/gpu/tsp_tcache.sv
tcache: build_tcache/Vtsp_tcache
build_tcache/Vtsp_tcache: $(TC) tb_tcache.cpp
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --top-module tsp_tcache -GPW=32 --Mdir build_tcache $(TC) tb_tcache.cpp

FR = ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_tdpram.sv ../../rtl/gpu/gpu_delay.sv ../../rtl/gpu/tsp_texel.sv ../../rtl/gpu/tsp_tcache.sv ../../rtl/gpu/tsp_front.sv
front: build_front/Vtsp_front
build_front/Vtsp_front: $(FR) tb_front.cpp front_model.h
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --top-module tsp_front --Mdir build_front $(FR) tb_front.cpp

# the tile accelerator's integer specification against ideal arithmetic (no RTL)
tacheck: build_ta/ta_check
build_ta/ta_check: ta_check.cpp ta_model.h isp_model.h front_model.h
	mkdir -p build_ta && g++ -O2 -std=c++17 -o $@ ta_check.cpp
# the texel cache's contract (at most two lines of one set in a quad), exhaustively: ./build_ta/tcache_sets
sets: build_ta/tcache_sets
build_ta/tcache_sets: tcache_sets.cpp front_model.h
	mkdir -p build_ta && g++ -O2 -fopenmp -std=c++17 -o $@ tcache_sets.cpp

# the tile accelerator against ta_model.h
TA = ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_ta_pkg.sv ../../rtl/gpu/gpu_ta.sv
ta: build_tart/Vgpu_ta
build_tart/Vgpu_ta: $(TA) tb_ta.cpp ta_model.h isp_model.h front_model.h
	$(VERILATOR) $(VFLAGS) --top-module gpu_ta --Mdir build_tart $(TA) tb_ta.cpp
# tan: the TA without modifier volumes (MODVOL = 0, as the Pocket builds it): the volume lists are lists of no blocks
tan: build_tan/Vgpu_ta
build_tan/Vgpu_ta: $(TA) tb_ta.cpp ta_model.h isp_model.h front_model.h
	$(VERILATOR) $(VFLAGS) --top-module gpu_ta -GMODVOL=0 -CFLAGS -DNOMODVOL --Mdir build_tan $(TA) tb_ta.cpp
# tasp: the TA with the spill pool (TA_SPILL, docs/ta-spill.md; the pool of 2^SP bits records: 3 fills it in a short picture, 15 is the chip's) against the model with the same pool
SP ?= 3
tasp: build_tasp$(SP)/Vgpu_ta
build_tasp$(SP)/Vgpu_ta: $(TA) tb_ta.cpp ta_model.h isp_model.h front_model.h
	$(VERILATOR) $(VFLAGS) +define+TA_SPILL --top-module gpu_ta -GSP_BITS=$(SP) -CFLAGS -DTA_SPILL -CFLAGS -DTA_SP_BITS=$(SP) --Mdir build_tasp$(SP) $(TA) tb_ta.cpp
tatrace: $(TA) tb_ta.cpp ta_model.h
	$(VERILATOR) $(VFLAGS) -DTA_TRACE --top-module gpu_ta --Mdir build_tatr $(TA) tb_ta.cpp

# the sync generator and the frame-buffer read-out against video_model.h (POL=1: the syncs with VO_CONTROL's polarity)
VID = ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_spg.sv ../../rtl/gpu/gpu_fbread.sv ../../rtl/gpu/gpu_video.sv
POL ?= 1
LONGV ?= 0
VDIR = build_video_p$(POL)$(if $(filter 1,$(LONGV)),_l1,)
video: $(VDIR)/Vgpu_video
$(VDIR)/Vgpu_video: $(VID) tb_video.cpp video_model.h
	$(VERILATOR) $(VFLAGS) --top-module gpu_video -GPOL=$(POL) -GLONG=$(LONGV) -CFLAGS -DPOLV=$(POL) --Mdir $(VDIR) $(VID) tb_video.cpp

# the 240p picture's first line (docs/top-line.md): gpu_video with ChuChu's registers and the half-size read-out (rs_x, rs_y), XSH 4 like the core
TOPL = ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_spg.sv ../../rtl/gpu/gpu_fbread.sv ../../rtl/gpu/gpu_video.sv
TLDIR = build_topline$(TLX)
topline: $(TLDIR)/Vgpu_video
$(TLDIR)/Vgpu_video: $(TOPL) tb_topline.cpp
	$(VERILATOR) $(VFLAGS) --top-module gpu_video -GPOL=0 -GLONG=0 -GXSH=4 --Mdir $(TLDIR) $(TLEXTRA) $(TOPL) tb_topline.cpp
# tb_video with the 888 packed mode (the model has it, the release leaves it out: NO_CUTS puts it back)
video_nc:
	$(MAKE) video VDIR=build_video_nc VFLAGS="$(VFLAGS) +define+NO_CUTS"
