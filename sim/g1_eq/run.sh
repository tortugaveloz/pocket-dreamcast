#!/bin/bash
# run.sh [seeds="1 2 3 4 5 6"] [commands=300] : dc_g1 against the version before its area change (dc_g1_old.sv: the 32-bit progress count, the
#   ring slot's base by adders, the beat register shifted into the FIFO, the window test by two compares): the same random host, backing store and
#   disc service (tb.cpp); every output but the observation ports must match in every clock.
cd "$(dirname "$0")" && . ../../tools/env.sh
verilator --cc --exe --build -j 8 -O2 -Wno-fatal -Wno-WIDTH -Wno-lint -Wno-style --top-module eq_top eq_top.sv dc_g1_old.sv ../../rtl/soc/dc_g1.sv tb.cpp --Mdir build > build.log 2>&1 || { echo "build failed"; tail -20 build.log; exit 1; }
rc=0; for s in ${1:-1 2 3 4 5 6}; do ./build/Veq_top $s ${2:-300} | tail -1; [ ${PIPESTATUS[0]} = 0 ] || rc=1; done; exit $rc
