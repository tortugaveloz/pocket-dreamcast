#!/bin/bash
# run_top.sh <seed-first> <seed-last> [samples=250]
#   the whole sound block (rtl/aica/aica_top.sv) against the channels', the DSP's and the output mixer's models put
#   together, with the sound CPU running a program and the main CPU's side reading and writing (sim/aica/tb_top.cpp).
#   16 runs at a time.
T=$(cd "$(dirname "$0")/.." && pwd)
SIM=${SIM:-$T/sim/aica/build_top/Vaica_top}
s0=$1; s1=$2; n=${3:-250}
for ((s=s0; s<=s1; s++)); do echo "$s $n"; done | xargs -P 16 -L 1 $SIM 2>/dev/null | grep -v "^DIFFERENCE at" > ${OUT:-/dev/stdout}
