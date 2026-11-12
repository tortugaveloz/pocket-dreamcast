#!/bin/bash
# run_dsp.sh <seed-first> <seed-last> [samples=2000]
#   the AICA's effects DSP (rtl/aica/aica_dsp.sv) against the model (sim/aica/aica_dsp_model.h) with random programs,
#   sends, memory latency and bus writes, and the directed program with its expectations written by hand
#   (sim/aica/tb_dsp.cpp). 16 runs at a time.
T=$(cd "$(dirname "$0")/.." && pwd)
SIM=${SIM:-$T/sim/aica/build_dsp/Vaica_dsp}
s0=$1; s1=$2; n=${3:-2000}
{ echo directed; for ((s=s0; s<=s1; s++)); do echo "$s $n"; done; } | xargs -P 16 -L 1 $SIM 2>/dev/null | grep -v "^DIFFERENCE at" > ${OUT:-/dev/stdout}
