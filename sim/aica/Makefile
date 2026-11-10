# Verilator builds of the sound block's testbenches.
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2

ARM = ../../rtl/aica/aica_sdpram.sv ../../rtl/aica/arm7_core.sv
arm: build_arm/Varm7_core
build_arm/Varm7_core: $(ARM) tb_arm.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module arm7_core --Mdir build_arm $(ARM) tb_arm.cpp
# the instruction decoder alone (tools/arm_check_decode.py)
armdec: build_armdec/Varm7_dec
build_armdec/Varm7_dec: $(ARM) tb_armdec.cpp
	$(VERILATOR) $(VFLAGS) --top-module arm7_dec --Mdir build_armdec $(ARM) tb_armdec.cpp
clean:
	rm -rf build_*
