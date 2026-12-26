# Verilator build of the core testbench.
#   make            single-issue and dual-issue binaries in sim/build_s and sim/build_d
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
RTLT = ../rtl/sh4_mem.sv ../rtl/sh4_top.sv
RTL = ../rtl/sh4_pkg.sv ../rtl/sh4_fp_pkg.sv ../rtl/sh4_decode.sv ../rtl/sh4_alu.sv ../rtl/sh4_mul.sv ../rtl/sh4_regfile.sv ../rtl/sh4_fwd.sv ../rtl/sh4_fpu_fma.sv ../rtl/sh4_fpu_divsqrt.sv ../rtl/sh4_fpu_misc.sv ../rtl/sh4_fpu_dot.sv ../rtl/sh4_fpu_trigrom.sv ../rtl/sh4_fpu_trig.sv ../rtl/sh4_fpu.sv ../rtl/sh4_core.sv
VEXTRA ?=                                 # extra defines, e.g. +define+DIV4 +define+PREF +define+FPUOV (docs/macros.md)
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2 $(VEXTRA)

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

build_t/Vsh4_top: $(RTL) $(RTLT) tb_top.cpp
	$(VERILATOR) $(VFLAGS) -DPF_ALL --top-module sh4_top --Mdir build_t $(RTL) $(RTLT) tb_top.cpp


# what-if WI_FPUFAST (docs/fps15.md): the FPU on a clock ticked N times per core clock; core alone, FIPR_SER = 1, the lean build's CPU macros
FASTDEF = +define+WI_FPUFAST +define+DIV4 +define+PREF +define+FPUOV +define+FPUSHARE
build_f/Vsh4_core: $(RTL) tb_core.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw -CFLAGS -DWI_FPUFAST $(FASTDEF) -GFIPR_SER=1 --top-module sh4_core --Mdir build_f $(RTL) tb_core.cpp
build_ft/Vsh4_top: $(RTL) $(RTLT) tb_top.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw -CFLAGS -DWI_FPUFAST $(FASTDEF) -DPF_ALL -GFIPR_SER=1 --top-module sh4_top --Mdir build_ft $(RTL) $(RTLT) tb_top.cpp

# a core + caches build with extra defines (XDEF), for a macro under test: make build_x/Vsh4_top XDEF="+define+IC_EF +define+DIV4 +define+PREF +define+FPUOV +define+FPUSHARE"; FIPR_SER = 1
build_x/Vsh4_top: $(RTL) $(RTLT) tb_top.cpp
	$(VERILATOR) $(VFLAGS) -DPF_ALL $(XDEF) -GFIPR_SER=1 --top-module sh4_top --Mdir build_x $(RTL) $(RTLT) tb_top.cpp

# Match paired profiles to the wrapper. Preserve the standalone BTB default.
# Read both VEXTRA (in VFLAGS) and XDEF. One +define+ can name several switches.
SB_DEFS := $(subst +, ,$(filter +define+% -D%,$(VFLAGS) $(XDEF)))
SB_FETCH = -GBTBE=1 -GTGW=8
ifneq ($(filter SH4_PAIR -DSH4_PAIR SH4_PAIR=% -DSH4_PAIR=%,$(SB_DEFS)),)
ifeq ($(filter BTB -DBTB BTB=% -DBTB=%,$(SB_DEFS)),)
SB_FETCH = -GBTBE=0 -GTGW=3
endif
endif
build_sb/Vsh4_core: $(RTL) tb_core.cpp
	$(VERILATOR) $(VFLAGS) $(XDEF) $(SB_FETCH) -GFIPR_SER=1 --top-module sh4_core --Mdir build_sb $(RTL) ../rtl/sh4_mem.sv tb_core.cpp

# experiment builds of the max package (docs/fps15.md, tools/max_check.sh): a second build directory for XDEF variants (rm -rf build_xv build_sbv first: make does not see XDEF change)
build_xv/Vsh4_top: $(RTL) $(RTLT) tb_top.cpp
	$(VERILATOR) $(VFLAGS) -DPF_ALL $(XDEF) -GFIPR_SER=1 --top-module sh4_top --Mdir build_xv $(RTL) $(RTLT) tb_top.cpp
build_sbv/Vsh4_core: $(RTL) tb_core.cpp
	$(VERILATOR) $(VFLAGS) $(XDEF) $(SB_FETCH) -GFIPR_SER=1 --top-module sh4_core --Mdir build_sbv $(RTL) ../rtl/sh4_mem.sv tb_core.cpp
