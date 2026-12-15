#!/bin/bash
# fpcmp.sh <first> <last> <simdir-for-new-top> : mixes "", q, v, qf, vf, f: reference core vs the wrapper (dumps identical)
T=$(cd "$(dirname "$0")/.." && pwd); cd $T; . tools/env.sh
export DC_SCRATCH=/tmp/pocket-dreamcast
NEW=${3:-$PWD/sim/bu2/${BTOP:-b_top4}/Vsh4_top}; bad=0
for mix in "" q v qf vf f p pf x qx; do
  case $mix in p|pf) REF=$PWD/sim/build_s1l/Vsh4_core;; *) REF=$PWD/sim/build_s1/Vsh4_core;; esac
  FPMIX=$mix SIM=$REF WORK=/tmp/pocket-dreamcast/fpref_$mix bash tools/run_fp.sh $1 $2 60 > /dev/null 2>&1
  FPMIX=$mix SIM=$NEW WORK=/tmp/pocket-dreamcast/fpnew_$mix bash tools/run_fp.sh $1 $2 60 +bgap=2 > /dev/null 2>&1
  n=0; d=""
  for ((s=$1; s<=$2; s++)); do
    dbuf=$($SH4-nm /tmp/pocket-dreamcast/fpnew_$mix/r$s/r.elf | awk '/ dbuf$/{print $1}'); dend=$($SH4-nm /tmp/pocket-dreamcast/fpnew_$mix/r$s/r.elf | awk '/ dbuf_end$/{print $1}')
    if ! python3 tools/cmp_fp.py /tmp/pocket-dreamcast/fpref_$mix/r$s/s.dump /tmp/pocket-dreamcast/fpnew_$mix/r$s/s.dump $dbuf $dend > /dev/null 2>&1; then n=$((n+1)); d="$d $s"; fi
  done
  echo "mix '$mix': $n differ:$d"
done
