#!/bin/bash
# ta_regress.sh [seeds=40] : the tile accelerator against ta_model.h (sim/gpu tb_ta): builds `ta` (modifier volumes), `tan` (MODVOL = 0, as the Pocket builds it) and `tasp` (spill pool),
#   with the macros of $TADEF (e.g. "+define+TA_STREAM"), and runs them over seeds and ready / valid probabilities (random video-memory ready, random gaps in the stream).
#   Prints one line per build and FAIL / PASS; the exit code is 0 only when all pass.
T=$(cd "$(dirname "$0")/.." && pwd); cd $T/sim/gpu || exit 1; S=${1:-40}; fail=0
. ../../tools/env.sh 2>/dev/null
D=${TADEF:-}
for b in ta tan tasp; do
  case $b in ta) dir=build_tart;; tan) dir=build_tan;; tasp) dir=build_tasp3;; esac
  rm -rf $dir; make $b VFLAGS="-Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2 $D" > /tmp/ta_regress_$b.log 2>&1 || { echo "BUILD FAILED $b"; tail -5 /tmp/ta_regress_$b.log; exit 1; }
  n=0; bad=0
  for seed in $(seq 1 $S); do
    for cfg in "70 80" "100 100" "30 100" "100 20" "50 50"; do
      set -- $cfg
      out=$(./$dir/Vgpu_ta 8 $seed $1 $2 2>&1 | tail -1); n=$((n+1))
      echo "$out" | grep -q PASS || { bad=$((bad+1)); [ $bad -le 3 ] && echo "$b seed $seed ready $1 valid $2: $out"; }
    done
  done
  echo "$b: $n runs, $bad failed"; [ $bad = 0 ] || fail=1
done
[ $fail = 0 ] && echo "TA REGRESS PASS" || echo "TA REGRESS FAIL"; exit $fail
