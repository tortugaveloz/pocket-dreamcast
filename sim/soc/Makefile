# Verilator build of the combined CPU + GPU testbench (dc_top).
#   make               build/Vdc_top      (FIPR_SER = 0)
#   make FIPR_SER=1    build_s1/Vdc_top
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
FIPR_SER ?= 0
B = build$(if $(filter 1,$(FIPR_SER)),_s1,)
CPU = ../../rtl/sh4_pkg.sv ../../rtl/sh4_fp_pkg.sv ../../rtl/sh4_decode.sv ../../rtl/sh4_alu.sv ../../rtl/sh4_mul.sv \
      ../../rtl/sh4_regfile.sv ../../rtl/sh4_fwd.sv ../../rtl/sh4_fpu_fma.sv ../../rtl/sh4_fpu_divsqrt.sv \
      ../../rtl/sh4_fpu_misc.sv ../../rtl/sh4_fpu_dot.sv ../../rtl/sh4_fpu.sv ../../rtl/sh4_core.sv ../../rtl/sh4_mem.sv \
      ../../rtl/sh4_top.sv
GPU = ../../rtl/gpu/gpu_ta_pkg.sv ../../rtl/gpu/gpu_ta.sv ../../rtl/gpu/gpu_olw.sv ../../rtl/gpu/gpu_sdpram.sv ../../rtl/gpu/gpu_tdpram.sv ../../rtl/gpu/gpu_delay.sv \
      ../../rtl/gpu/isp_tile.sv ../../rtl/gpu/tsp_shade.sv ../../rtl/gpu/tsp_texel.sv ../../rtl/gpu/tsp_tcache.sv \
      ../../rtl/gpu/tsp_front.sv ../../rtl/gpu/gpu_top.sv
SOC = ../../rtl/soc/dc_sb.sv ../../rtl/soc/dc_vram_arb.sv ../../rtl/soc/dc_top.sv
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2 -CFLAGS -I$(CURDIR)/../gpu

all: $(B)/Vdc_top
$(B)/Vdc_top: $(CPU) $(GPU) $(SOC) tb_soc.cpp ../gpu/isp_model.h ../gpu/tsp_model.h ../gpu/front_model.h
	$(VERILATOR) $(VFLAGS) -Wno-MULTIDRIVEN --top-module dc_top -GOBS=1 -GFIPR_SER=$(FIPR_SER) --Mdir $(B) $(CPU) $(GPU) $(SOC) tb_soc.cpp
clean:
	rm -rf build build_s1
