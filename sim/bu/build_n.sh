#!/bin/bash
# builds the Verilator model of the bottom-up core: sim/bu/b_n/Vsh4n_core
. "$(dirname "$0")/../../tools/env.sh"
T=$(cd "$(dirname "$0")/../.." && pwd)
cd $T/sim/bu
verilator $VX -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 --top-module sh4n_core -Mdir b_n $T/rtl/sh4_pkg.sv $T/rtl/sh4_decode.sv $T/rtl/sh4_regfile.sv $T/rtl/sh4_mul.sv $T/rtl/bu/bu_ram.sv $T/rtl/bu/bu_ifq.sv $T/rtl/bu/bu_x.sv $T/rtl/bu/sh4n_core.sv tb_n.cpp 2>&1 | grep -E "%Error|error:" | head -30
