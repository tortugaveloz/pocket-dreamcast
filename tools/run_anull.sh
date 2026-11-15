#!/bin/bash
# run_anull.sh : the real-time clock of rtl/aica/aica_null.sv (reads, the enable protocol, a second every 100 M clocks), bench sim/aica/tb_anull.cpp
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/anull; rm -rf $W; mkdir -p $W
verilator -Wno-fatal -Wno-WIDTH --cc --exe --build -O2 --top-module aica_null --Mdir $W $T/rtl/aica/aica_null.sv $T/sim/aica/tb_anull.cpp > $W/build.log 2>&1 || { echo "build failed"; exit 1; }
$W/Vaica_null | tail -3
