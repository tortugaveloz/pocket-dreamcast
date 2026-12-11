#!/bin/bash
# vmu_mutate.sh : mutation test of the RTL: every line of tools/mutations.txt is applied to a copy of rtl/vmu_core.sv, the lockstep bench (sim/tb_vmu) is built on it and
# run on 6 random seeds and the self-test; a mutation is caught when any of them fails.  Takes ~40 s a mutation (one Verilator build at a time).
. "$(dirname "$0")/../../tools/env.sh"
V=$(cd "$(dirname "$0")/.." && pwd); W=${VMU_SCRATCH:-/tmp/vmu_mut}; mkdir -p $W
python3 $V/tools/lc86asm.py $V/tests/selftest.s $W/selftest.bin > /dev/null; python3 $V/tools/lc86asm.py $V/tests/selftest_flash.s $W/selftest_flash.bin --size 0x20000 --fill 0xff > /dev/null
caught=0; total=0
while IFS= read -r line; do
  case "$line" in '#'*|'') continue;; esac
  total=$((total+1)); rm -rf $W/m; mkdir -p $W/m; cp $V/rtl/*.sv $W/m/
  python3 - "$line" $W/m/vmu_core.sv <<'PY' || { echo "mutation $total: PATTERN NOT FOUND: $line"; continue; }
import sys
old, new = sys.argv[1].split('|||'); p = sys.argv[2]; s = open(p).read()
if s.count(old) != 1: sys.exit(1)
open(p, 'w').write(s.replace(old, new))
PY
  (cd $W/m && $VERILATOR_ROOT/../../bin/verilator --version >/dev/null 2>&1; verilator -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2 -CFLAGS -std=c++17 --public-flat-rw --top-module vmu_core --Mdir b vmu_dec.sv vmu_core.sv $V/sim/tb_vmu.cpp -CFLAGS -I$V/sim > build.log 2>&1) || { echo "mutation $total: does not build: $line"; continue; }
  res=caught
  if $W/m/b/Vvmu_core selftest $W/selftest.bin $W/selftest_flash.bin > /dev/null 2>&1; then
    res=SURVIVED
    for s in 1 2 3 4 5 6; do $W/m/b/Vvmu_core random $s 150000 > /dev/null 2>&1 || { res=caught; break; }; done
  fi
  [ $res = caught ] && caught=$((caught+1))
  echo "mutation $total: $res: ${line%%|||*}"
done < ${MUT_FILE:-$V/tools/mutations.txt}
echo "mutations caught: $caught of $total"
rm -rf $W/m
