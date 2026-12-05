#!/bin/bash
# run.sh [seed=1] : gpu_spg (one generator, the CPU's lengthened frame as a second vertical count) against the two generators it replaced
#   (gpu_spg_old.sv: the CPU's with XSH extra lines and the picture's without), XSH = 4, 3 and 0: random modes and xs_on, every output on every clock.
cd "$(dirname "$0")" && . ../../tools/env.sh
rc=0
for x in 4 3 0; do
  verilator --cc --exe --build -j 8 -O2 -Wno-fatal -Wno-WIDTH -Wno-lint -Wno-style -GXSH=$x --top-module eq_top eq_top.sv gpu_spg_old.sv ../../rtl/gpu/gpu_spg.sv tb.cpp --Mdir build$x > build$x.log 2>&1 || { echo "build failed"; exit 1; }
  echo "XSH=$x: $(./build$x/Veq_top ${1:-1} | tail -1)"; ./build$x/Veq_top ${1:-1} | tail -1 | grep -q PASS || rc=1
done; exit $rc
