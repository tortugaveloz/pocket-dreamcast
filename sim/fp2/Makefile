# unit tests of the 200 MHz FPU units (vectors through the Verilated unit, compared with tools/fpu_model.py by tools/test_fpu.py):
#   make -C sim/fp2 fma     then   FPU_SIM_ROOT=$PWD/sim/fp2/root python3 tools/test_fpu.py fma 200000 1
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VF = -I$(abspath ../../rtl/fp2) -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2
PKG = $(abspath ../../rtl/sh4_fp_pkg.sv) $(abspath ../../rtl/fp2/fp2_pkg.sv)
R = root/sim/fpu
fma: $(R)/build_fma/VTOP $(R)/build_chain/VTOP
$(R)/build_fma/VTOP: $(PKG) $(abspath ../../rtl/fp2/fp2_fma.sv) $(abspath ../fpu/tb_fpu.cpp)
	$(VERILATOR) $(VF) --top-module fp2_fma --prefix VTOP --Mdir $(R)/build_fma $(PKG) $(abspath ../../rtl/fp2/fp2_fma.sv) $(abspath ../fpu/tb_fpu.cpp) -o VTOP
$(R)/build_chain/VTOP: $(PKG) $(abspath ../../rtl/fp2/fp2_fma.sv) $(abspath ../fpu/tb_dot.cpp)
	$(VERILATOR) $(VF) -CFLAGS -DCHAIN -CFLAGS -DCDV=14 --top-module fp2_fma --prefix VTOP --Mdir $(R)/build_chain $(PKG) $(abspath ../../rtl/fp2/fp2_fma.sv) $(abspath ../fpu/tb_dot.cpp) -o VTOP
misc: $(R)/build_misc/VTOP
$(R)/build_misc/VTOP: $(PKG) $(abspath ../../rtl/fp2/fp2_misc.sv) $(abspath ../fpu/tb_fpu.cpp)
	$(VERILATOR) $(VF) -CFLAGS -DMISC --top-module fp2_misc --prefix VTOP --Mdir $(R)/build_misc $(PKG) $(abspath ../../rtl/fp2/fp2_misc.sv) $(abspath ../fpu/tb_fpu.cpp) -o VTOP
divsqrt: $(R)/build_divsqrt/VTOP
$(R)/build_divsqrt/VTOP: $(PKG) $(abspath ../../rtl/fp2/fp2_divsqrt.sv) $(abspath ../fpu/tb_fpu.cpp)
	$(VERILATOR) $(VF) -CFLAGS -DSERIAL --top-module fp2_divsqrt --prefix VTOP --Mdir $(R)/build_divsqrt $(PKG) $(abspath ../../rtl/fp2/fp2_divsqrt.sv) $(abspath ../fpu/tb_fpu.cpp) -o VTOP
