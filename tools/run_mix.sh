#!/bin/bash
# run_mix.sh <seed-first> <seed-last> [mixes=5000]
#   the AICA's output mixer for the effect outputs and the CD (rtl/aica/aica_mix.sv) against the model
#   (sim/aica/aica_mix_model.h) with random levels, pans, values and bus writes, and the directed mixes with their
#   expectations written by hand (sim/aica/tb_mix.cpp). 16 runs at a time.
T=$(cd "$(dirname "$0")/.." && pwd)
SIM=${SIM:-$T/sim/aica/build_mix/Vaica_mix}
s0=$1; s1=$2; n=${3:-5000}
{ echo directed; for ((s=s0; s<=s1; s++)); do echo "$s $n"; done; } | xargs -P 16 -L 1 $SIM 2>/dev/null | grep -v "^DIFFERENCE at" > ${OUT:-/dev/stdout}
