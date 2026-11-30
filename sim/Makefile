# Verilator build of the core testbench.
#   make            single-issue and dual-issue binaries in sim/build_s and sim/build_d
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
RTLT = ../rtl/sh4_mem.sv ../rtl/sh4_top.sv
RTL = ../rtl/sh4_pkg.sv ../rtl/sh4_fp_pkg.sv ../rtl/sh4_decode.sv ../rtl/sh4_alu.sv ../rtl/sh4_mul.sv ../rtl/sh4_regfile.sv ../rtl/sh4_fwd.sv ../rtl/sh4_fpu_fma.sv ../rtl/sh4_fpu_divsqrt.sv ../rtl/sh4_fpu_misc.sv ../rtl/sh4_fpu_dot.sv ../rtl/sh4_fpu_trigrom.sv ../rtl/sh4_fpu_trig.sv ../rtl/sh4_fpu.sv ../rtl/sh4_core.sv
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2

all: build_s/Vsh4_core build_t/Vsh4_top

build_s/Vsh4_core: $(RTL) tb_core.cpp
	$(VERILATOR) $(VFLAGS) --top-module sh4_core --Mdir build_s $(RTL) tb_core.cpp
clean:
	rm -rf build_s build_t build_s1 build_t1

# FIPR_SER = 1 (FIPR / FTRV on the FMA unit, no dot-product unit): make ser
ser: build_s1/Vsh4_core build_t1/Vsh4_top
build_s1/Vsh4_core: $(RTL) tb_core.cpp
	$(VERILATOR) $(VFLAGS) -GFIPR_SER=1 --top-module sh4_core --Mdir build_s1 $(RTL) tb_core.cpp
build_t1/Vsh4_top: $(RTL) $(RTLT) tb_top.cpp
	$(VERILATOR) $(VFLAGS) -DPF_ALL -GFIPR_SER=1 --top-module sh4_top --Mdir build_t1 $(RTL) $(RTLT) tb_top.cpp

# replay of a real program's snapshot (tools/replay.md): the core + caches with the issue-stage observation signals
replay: build_r/Vsh4_top
build_r/Vsh4_top: $(RTL) $(RTLT) tb_replay.cpp
	$(VERILATOR) $(VFLAGS) +define+REPLAY_OBS --public-flat-rw --top-module sh4_top --Mdir build_r $(RTL) $(RTLT) tb_replay.cpp

replay1: build_r1/Vsh4_top
build_r1/Vsh4_top: $(RTL) $(RTLT) tb_replay.cpp
	$(VERILATOR) $(VFLAGS) +define+REPLAY_OBS --public-flat-rw -GFIPR_SER=1 --top-module sh4_top --Mdir build_r1 $(RTL) $(RTLT) tb_replay.cpp

build_t/Vsh4_top: $(RTL) $(RTLT) tb_top.cpp
	$(VERILATOR) $(VFLAGS) -DPF_ALL --top-module sh4_top --Mdir build_t $(RTL) $(RTLT) tb_top.cpp

