#!/bin/bash
# run.sh [seeds="1 2 3 4"] : dc_maple against the version before its area change (dc_maple_old.sv: device info as logic, the condition and the
#   parameter word in registers): the same random descriptor lists (device info, condition, acknowledge, unknown commands and functions, absent
#   ports, GUN descriptors) through two memory ports with random waits; the answers (address, data, byte enables, in order) and the interrupts must match.
cd "$(dirname "$0")" && . ../../tools/env.sh
verilator --cc --exe --build -j 8 -O2 -Wno-fatal -Wno-WIDTH -Wno-lint -Wno-style --top-module eq_top eq_top.sv dc_maple_old.sv ../../rtl/soc/dc_maple.sv tb.cpp --Mdir build > build.log 2>&1 || { echo "build failed"; exit 1; }
rc=0; for s in ${1:-1 2 3 4}; do ./build/Veq_top $s | tail -1; ./build/Veq_top $s | tail -1 | grep -q PASS || rc=1; done; exit $rc
