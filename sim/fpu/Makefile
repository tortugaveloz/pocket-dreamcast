VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VF = -Wno-fatal -Wno-WIDTH --cc --exe --build -O2 -CFLAGS -O2
ifdef FPUSHARE            # make FPUSHARE=1 : FLOAT on the FMA unit (FPUSHARE_FLOAT, docs/fpushare.md); FPUSHARE=2 : FTRC too (FPUSHARE)
VF += +define+FPUSHARE_FLOAT -CFLAGS -DFPUSHARE_FLOAT
endif
ifeq ($(FPUSHARE),2)
VF += +define+FPUSHARE_FTRC -CFLAGS -DFPUSHARE_FTRC
endif
PKG = ../../rtl/sh4_fp_pkg.sv
all: build_fma/VTOP build_divsqrt/VTOP build_misc/VTOP build_dot/VTOP build_chain/VTOP build_cmp/VTOP
build_fma/VTOP: $(PKG) ../../rtl/sh4_fpu_fma.sv tb_fpu.cpp
	$(VERILATOR) $(VF) --top-module sh4_fpu_fma --prefix VTOP --Mdir build_fma $(PKG) ../../rtl/sh4_fpu_fma.sv tb_fpu.cpp -o VTOP
build_chain/VTOP: $(PKG) ../../rtl/sh4_fpu_fma.sv tb_dot.cpp
	$(VERILATOR) $(VF) -CFLAGS -DCHAIN --top-module sh4_fpu_fma --prefix VTOP --Mdir build_chain $(PKG) ../../rtl/sh4_fpu_fma.sv tb_dot.cpp -o VTOP
.PHONY: check-div8
check-div8: build_div8/Vsh4_fpu_divsqrt
	$<
	$< all-roots

# Independent integer reference, exception flags, completion timing and resets.
build_div8/Vsh4_fpu_divsqrt: $(PKG) ../../rtl/sh4_fpu_divsqrt.sv tb_div8.cpp
	$(VERILATOR) $(VF) --assert -DDIV4 -DDIV8 --top-module sh4_fpu_divsqrt --Mdir build_div8 $^
build_divsqrt/VTOP: $(PKG) ../../rtl/sh4_fpu_divsqrt.sv tb_fpu.cpp
	$(VERILATOR) $(VF) -CFLAGS -DSERIAL --top-module sh4_fpu_divsqrt --prefix VTOP --Mdir build_divsqrt $(PKG) ../../rtl/sh4_fpu_divsqrt.sv tb_fpu.cpp -o VTOP
build_misc/VTOP: $(PKG) ../../rtl/sh4_fpu_misc.sv tb_fpu.cpp
	$(VERILATOR) $(VF) -CFLAGS -DMISC --top-module sh4_fpu_misc --prefix VTOP --Mdir build_misc $(PKG) ../../rtl/sh4_fpu_misc.sv tb_fpu.cpp -o VTOP
build_dot/VTOP: $(PKG) ../../rtl/sh4_fpu_dot.sv tb_dot.cpp
	$(VERILATOR) $(VF) --top-module sh4_fpu_dot --prefix VTOP --Mdir build_dot $(PKG) ../../rtl/sh4_fpu_dot.sv tb_dot.cpp -o VTOP
# FLOAT on the FMA unit: make FPUSHARE=1 build_float/VTOP
build_float/VTOP: $(PKG) ../../rtl/sh4_fpu_fma.sv tb_fpu.cpp
	$(VERILATOR) $(VF) -CFLAGS -DFLOATFMA --top-module sh4_fpu_fma --prefix VTOP --Mdir build_float $(PKG) ../../rtl/sh4_fpu_fma.sv tb_fpu.cpp -o VTOP
# FTRC on the FMA unit: make FPUSHARE=2 build_ftrc/VTOP
build_ftrc/VTOP: $(PKG) ../../rtl/sh4_fpu_fma.sv tb_fpu.cpp
	$(VERILATOR) $(VF) -CFLAGS -DFTRCFMA --top-module sh4_fpu_fma --prefix VTOP --Mdir build_ftrc $(PKG) ../../rtl/sh4_fpu_fma.sv tb_fpu.cpp -o VTOP
build_cmp/VTOP: ../../rtl/sh4_fpu_misc.sv tb_cmp.cpp
	$(VERILATOR) $(VF) --top-module sh4_fpu_cmp --prefix VTOP --Mdir build_cmp $(PKG) ../../rtl/sh4_fpu_misc.sv tb_cmp.cpp -o VTOP

# FSCA's sequencer on the FMA unit, all 65536 angles
trig: build_trig/VTOP
build_trig/VTOP: $(PKG) ../../rtl/sh4_fpu_fma.sv ../../rtl/sh4_fpu_trig.sv ../../rtl/sh4_fpu_trigrom.sv trig_top.sv tb_trig.cpp
	$(VERILATOR) $(VF) --top-module trig_top --prefix VTOP --Mdir build_trig $(PKG) ../../rtl/sh4_fpu_fma.sv ../../rtl/sh4_fpu_trigrom.sv ../../rtl/sh4_fpu_trig.sv trig_top.sv tb_trig.cpp -o VTOP
