VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VF = -Wno-fatal -Wno-WIDTH --cc --exe --build -O2 -CFLAGS -O2
PKG = ../../rtl/sh4_fp_pkg.sv
all: build_fma/VTOP build_divsqrt/VTOP build_misc/VTOP build_dot/VTOP build_chain/VTOP build_cmp/VTOP
build_fma/VTOP: $(PKG) ../../rtl/sh4_fpu_fma.sv tb_fpu.cpp
	$(VERILATOR) $(VF) --top-module sh4_fpu_fma --prefix VTOP --Mdir build_fma $(PKG) ../../rtl/sh4_fpu_fma.sv tb_fpu.cpp -o VTOP
build_chain/VTOP: $(PKG) ../../rtl/sh4_fpu_fma.sv tb_dot.cpp
	$(VERILATOR) $(VF) -CFLAGS -DCHAIN --top-module sh4_fpu_fma --prefix VTOP --Mdir build_chain $(PKG) ../../rtl/sh4_fpu_fma.sv tb_dot.cpp -o VTOP
build_divsqrt/VTOP: $(PKG) ../../rtl/sh4_fpu_divsqrt.sv tb_fpu.cpp
	$(VERILATOR) $(VF) -CFLAGS -DSERIAL --top-module sh4_fpu_divsqrt --prefix VTOP --Mdir build_divsqrt $(PKG) ../../rtl/sh4_fpu_divsqrt.sv tb_fpu.cpp -o VTOP
build_misc/VTOP: $(PKG) ../../rtl/sh4_fpu_misc.sv tb_fpu.cpp
	$(VERILATOR) $(VF) -CFLAGS -DMISC --top-module sh4_fpu_misc --prefix VTOP --Mdir build_misc $(PKG) ../../rtl/sh4_fpu_misc.sv tb_fpu.cpp -o VTOP
build_dot/VTOP: $(PKG) ../../rtl/sh4_fpu_dot.sv tb_dot.cpp
	$(VERILATOR) $(VF) --top-module sh4_fpu_dot --prefix VTOP --Mdir build_dot $(PKG) ../../rtl/sh4_fpu_dot.sv tb_dot.cpp -o VTOP
build_cmp/VTOP: ../../rtl/sh4_fpu_misc.sv tb_cmp.cpp
	$(VERILATOR) $(VF) --top-module sh4_fpu_cmp --prefix VTOP --Mdir build_cmp $(PKG) ../../rtl/sh4_fpu_misc.sv tb_cmp.cpp -o VTOP
