#!/bin/bash
# builds the Verilator model of the SoC wrapper bu2_top with the testbench of sh4_top (sim/tb_top.cpp): sim/bu2/b_top/Vsh4_top (same options as tests/asm run with tools/run_sys.sh: SIM=sim/bu2/b_top/Vsh4_top)
. "$(dirname "$0")/../../tools/env.sh"
T=$(cd "$(dirname "$0")/../.." && pwd)
cd $T/sim/bu2
verilator -DBU2_DBG $BU2_VFLAGS -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 --top-module bu2_top --prefix Vsh4_top -Mdir b_top $T/rtl/bu2/bu2_pkg.sv $T/rtl/bu2/bu2_ram.sv $T/rtl/bu2/bu2_ifq.sv $T/rtl/bu2/bu2_dec0.sv $T/rtl/bu2/bu2_decw.sv $T/rtl/bu2/bu2_rf.sv $T/rtl/bu2/bu2_rr.sv $T/rtl/bu2/bu2_tflag.sv $T/rtl/bu2/bu2_dc.sv $T/rtl/bu2/bu2_dfill.sv $T/rtl/bu2/bu2_wb.sv $T/rtl/bu2/bu2_mulu.sv $T/rtl/bu2/bu2_shd.sv $T/rtl/bu2/bu2_x.sv $T/rtl/bu2/bu2_core.sv $T/rtl/bu2/bu2_top.sv $T/sim/tb_top.cpp 2>&1 | grep -E "%Error|error:" | head -30
