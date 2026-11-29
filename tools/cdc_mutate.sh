#!/bin/bash
# cdc_mutate.sh : mutations of rtl/sh4_cdc.sv (tools/cdc_mutations.txt: name @@ old @@ new) against the random bench of sim/mem (tb_cdc.cpp):
#   each is rebuilt in a copy and run at three clock ratios; caught = any run fails.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${MUTROOT:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/cdcmut}; mkdir -p $W
caught=0; total=0
while IFS='@' read -r name _ old _ new _; do
  [ -z "$name" ] && continue
  name=$(echo $name); old=$(echo "$old" | sed 's/^ *//; s/ *$//'); new=$(echo "$new" | sed 's/^ *//; s/ *$//')
  d=$W/$name; rm -rf $d; mkdir -p $d; cp $T/rtl/sh4_cdc.sv $T/sim/mem/cdc_top.sv $T/sim/mem/tb_cdc.cpp $d/
  python3 - "$d/sh4_cdc.sv" "$old" "$new" <<'PY' || { echo "$name: pattern not found"; continue; }
import sys
p, old, new = sys.argv[1:4]
s = open(p).read()
if old not in s: sys.exit(1)
open(p, 'w').write(s.replace(old, new, 1))
PY
  ( cd $d && $VERILATOR_ROOT/../../bin/verilator -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2 -Wno-MULTIDRIVEN --top-module cdc_top --Mdir b sh4_cdc.sv cdc_top.sv tb_cdc.cpp > make.log 2>&1 ) || { echo "$name: build failed"; continue; }
  total=$((total+1)); bad=0
  for r in "9000 10000 1" "8000 10000 2" "10000 10000 3"; do set -- $r; $d/b/Vcdc_top +cper=$1 +sper=$2 +seed=$3 +n=3000 > $d/run.log 2>&1 || bad=$((bad+1)); done
  if [ $bad -gt 0 ]; then echo "$name: CAUGHT ($bad of 3 runs fail)"; caught=$((caught+1)); else echo "$name: NOT CAUGHT"; fi
done < ${1:-$T/tools/cdc_mutations.txt}
echo "cdc mutations caught: $caught / $total"
[ $caught = $total ]
