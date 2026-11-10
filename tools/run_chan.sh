#!/bin/bash
# run_chan.sh <seed-first> <seed-last> [samples=3000]
#   the 64 channels (rtl/aica/aica_chan.sv) against the model (sim/aica/aica_model.h), sample by sample, random
#   registers, memory and key events (sim/aica/tb_chan.cpp). The number of channels in use follows the seed
#   (64, 64, 16, 4, 64, 1, ...), so that both crowded and sparse samples are seen. 16 runs at a time.
T=$(cd "$(dirname "$0")/.." && pwd)
SIM=${SIM:-$T/sim/aica/build_chan/Vaica_chan}
s0=$1; s1=$2; n=${3:-3000}
NCH=(64 64 16 4 64 1 32 64)
for ((s=s0; s<=s1; s++)); do echo "$s $n ${NCH[s % 8]}"; done | xargs -P 16 -L 1 $SIM > ${OUT:-/dev/stdout} 2>/dev/null
