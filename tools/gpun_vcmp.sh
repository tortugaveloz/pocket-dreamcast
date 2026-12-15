#!/bin/bash
# gpun_vcmp.sh [seeds=20] [n=100] : lock-step comparison of rtl/gpun's gpu_video with the v0.2 one (sim/gpun/tb_vcmp.cpp) over the parameter matrix (POL, FD / URG, LONG, XSH), fast and slow memories.
T=$(cd "$(dirname "$0")/.." && pwd); cd $T/sim/gpun; S=${1:-20}; N=${2:-100}; fail=0
for cfg in "0 256 64 0 0" "0 1024 768 1 4" "0 1024 768 0 4" "1 256 64 1 0" "0 256 64 1 4" "0 1024 768 1 0"; do
  set -- $cfg; make vcmp POL=$1 FDV=$2 URGV=$3 LONGV=$4 XSHV=$5 > /tmp/gpun_vcmp_build.log 2>&1 || { echo "BUILD FAILED $cfg"; tail -5 /tmp/gpun_vcmp_build.log; exit 1; }
  B=build_vcmp_p$1_f$2_l$4_x$5/Vvcmp_top; tot=0; bad=0
  for sd in $(seq 1 $S); do for sl in 0 1; do tot=$((tot+1)); $B +seed=$sd +n=$N +slow=$sl | tail -1 | grep -q PASS || { bad=$((bad+1)); echo "  FAIL cfg [$cfg] seed $sd slow $sl"; }; done; done
  echo "POL=$1 FD=$2 URG=$3 LONG=$4 XSH=$5: $tot runs, $bad failed"; fail=$((fail+bad))
done
[ $fail = 0 ] && echo "ALL PASS" || echo "FAILURES: $fail"
