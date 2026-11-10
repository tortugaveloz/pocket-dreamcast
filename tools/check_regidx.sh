#!/bin/bash
# check_regidx.sh : build and run sim/decode/tb_regidx.sv (flat register-operand decode vs sh4_decode, all opcodes).
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
cd $T/sim/decode && verilator --binary -Wno-fatal -Wno-WIDTH --Mdir obj_ri --top-module tb_regidx $T/rtl/sh4_pkg.sv $T/rtl/sh4_decode.sv tb_regidx.sv > obj_ri.log 2>&1 || { echo "build failed"; exit 1; }
./obj_ri/Vtb_regidx | grep "regidx:" | tee /dev/stderr | grep -q " 0 mismatches"
