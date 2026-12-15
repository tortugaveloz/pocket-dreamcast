#!/bin/bash
# (FP performance tools of docs/soc-cpu200.md section 11: see the header of each script; BTOP=<sim/bu2 build dir> selects the wrapper build)
T=$(cd "$(dirname "$0")/.." && pwd); cd $T
SIM=${SIM:-$T/sim/bu2/${BTOP:-b_top4}/Vsh4_top}
for t in tests/asm/*.S; do n=$(basename $t .S); [ $n = epilogue ] && continue; case $n in *common*|sys.inc) continue;; esac
  SIM=$SIM TBOPT="+bgap=2" MAXCYC=400000 tools/run_sys.sh $t 2>&1 | tail -1 | cut -c1-30
done | sort | awk '{print}' > /tmp/pocket-dreamcast/alltests.$$; grep -c pass /tmp/pocket-dreamcast/alltests.$$; grep FAIL /tmp/pocket-dreamcast/alltests.$$ | tr '\n' ' '
