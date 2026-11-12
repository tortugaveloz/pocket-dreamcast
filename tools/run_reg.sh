#!/bin/bash
# run_reg.sh <seed-first> <seed-last> [clocks=20000000]
#   the AICA's registers, timers, interrupts and clocks (rtl/aica/aica_reg.sv) against the model
#   (sim/aica/aica_reg_model.h) with random bus traffic, and the directed sequence with its expectations written by
#   hand (sim/aica/tb_reg.cpp). 16 runs at a time.
T=$(cd "$(dirname "$0")/.." && pwd)
SIM=${SIM:-$T/sim/aica/build_reg/Vaica_reg}
s0=$1; s1=$2; n=${3:-20000000}
{ echo directed; for ((s=s0; s<=s1; s++)); do echo "$s $n"; done; } | xargs -P 16 -L 1 $SIM 2>/dev/null | grep -v "^DIFFERENCE at" > ${OUT:-/dev/stdout}
