# Verilator build of the core testbench.
#   make            single-issue and dual-issue binaries in sim/build_s and sim/build_d
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
RTLT = ../rtl/sh4_mem.sv ../rtl/sh4_top.sv
RTL = ../rtl/sh4_pkg.sv ../rtl/sh4_fp_pkg.sv ../rtl/sh4_decode.sv ../rtl/sh4_alu.sv ../rtl/sh4_mul.sv ../rtl/sh4_regfile.sv ../rtl/sh4_fwd.sv ../rtl/sh4_fpu_fma.sv ../rtl/sh4_fpu_divsqrt.sv ../rtl/sh4_fpu_misc.sv ../rtl/sh4_fpu_dot.sv ../rtl/sh4_fpu.sv ../rtl/sh4_core.sv
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2

all: build_s/Vsh4_core build_t/Vsh4_top

build_s/Vsh4_core: $(RTL) tb_core.cpp
	$(VERILATOR) $(VFLAGS) --top-module sh4_core --Mdir build_s $(RTL) tb_core.cpp
clean:
	rm -rf build_s build_t

build_t/Vsh4_top: $(RTL) $(RTLT) tb_top.cpp
	$(VERILATOR) $(VFLAGS) --top-module sh4_top --Mdir build_t $(RTL) $(RTLT) tb_top.cpp
