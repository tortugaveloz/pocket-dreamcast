#!/bin/bash
# builds the Verilator model of bu2_core: sim/bu2/b_core/Vbu2_core (reset pc = 0x400000 for the tests)
. "$(dirname "$0")/../../tools/env.sh"
T=$(cd "$(dirname "$0")/../.." && pwd)
cd $T/sim/bu2
verilator -DBU2_DBG -GRESET_PC=32\'h00400000 -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 --top-module bu2_core -Mdir b_core $T/rtl/bu2/bu2_pkg.sv $T/rtl/bu2/bu2_ram.sv $T/rtl/bu2/bu2_ifq.sv $T/rtl/bu2/bu2_dec0.sv $T/rtl/bu2/bu2_decw.sv $T/rtl/bu2/bu2_rf.sv $T/rtl/bu2/bu2_rr.sv $T/rtl/bu2/bu2_tflag.sv $T/rtl/bu2/bu2_dc.sv $T/rtl/bu2/bu2_dfill.sv $T/rtl/bu2/bu2_wb.sv $T/rtl/bu2/bu2_mulu.sv $T/rtl/bu2/bu2_shd.sv $T/rtl/bu2/bu2_x.sv $T/rtl/bu2/bu2_core.sv tb_core.cpp 2>&1 | grep -E "%Error|error:" | head -30
