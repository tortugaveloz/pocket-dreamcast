# Verilator build of the core testbench.
#   make            single-issue and dual-issue binaries in sim/build_s and sim/build_d
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
RTL = ../rtl/sh4_pkg.sv ../rtl/sh4_fp_pkg.sv ../rtl/sh4_decode.sv ../rtl/sh4_alu.sv ../rtl/sh4_mul.sv ../rtl/sh4_regfile.sv ../rtl/sh4_fwd.sv ../rtl/sh4_fpu_fma.sv ../rtl/sh4_fpu_divsqrt.sv ../rtl/sh4_fpu_misc.sv ../rtl/sh4_fpu_dot.sv ../rtl/sh4_fpu.sv ../rtl/sh4_core.sv
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 --top-module sh4_core -CFLAGS -O2

all: build_s/Vsh4_core build_d/Vsh4_core

build_s/Vsh4_core: $(RTL) tb_core.cpp
	$(VERILATOR) $(VFLAGS) -GDUAL=0 --Mdir build_s $(RTL) tb_core.cpp
build_d/Vsh4_core: $(RTL) tb_core.cpp
	$(VERILATOR) $(VFLAGS) -GDUAL=1 --Mdir build_d $(RTL) tb_core.cpp
clean:
	rm -rf build_s build_d
