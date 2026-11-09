#!/bin/bash
# soc_check.sh [quick] : every functional check of the combined tree, unchanged from the branches it merges:
#   the CPU's regression (tools/regress.sh, FIPR_SER = 0 and 1), the GPU's block and end-to-end tests (sim/gpu: tb_isp,
#   tb_tsp, tb_gpu), and the combined design's smoke test (tools/soc_smoke.sh). Exit code 0 = everything passed.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
cd $T; rc=0; q=${1:-full}
S=${SCRATCH:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad}/check_$(echo $T | md5sum | cut -c1-8)
mkdir -p $S
echo "== CPU regression, FIPR_SER=0";  tools/regress.sh $q > $S/cpu0.log 2>&1 || rc=1; grep -E 'FAILED|REGRESSION' $S/cpu0.log
echo "== CPU regression, FIPR_SER=1";  FIPR_SER=1 tools/regress.sh $q > $S/cpu1.log 2>&1 || rc=1; grep -E 'FAILED|REGRESSION' $S/cpu1.log
echo "== GPU tests"
if [ $q = quick ]; then GS="1 2 3"; else GS="1 2 3 4 5 6 7 8 9 10"; fi
( cd sim/gpu && make -s isp L=4 AUTOSORT=1 && make -s tsp && make -s gpu ) > $S/gpu_build.log 2>&1 || { echo "sim/gpu build failed"; rc=1; }
g=0
for s in $GS; do
  sim/gpu/build_isp_L4_A1/Visp_tile +seed=$s +tiles=60 > $S/isp$s.log 2>&1 || { g=1; echo "tb_isp seed $s FAILED"; tail -2 $S/isp$s.log; }
  sim/gpu/build_tsp/Vtsp_shade +seed=$s > $S/tsp$s.log 2>&1 || { g=1; echo "tb_tsp seed $s FAILED"; tail -2 $S/tsp$s.log; }
  sim/gpu/build_gpu/Vgpu_top +seed=$s +tiles=12 > $S/gpu$s.log 2>&1 || { g=1; echo "tb_gpu seed $s FAILED"; tail -2 $S/gpu$s.log; }
done
[ $g = 0 ] && echo "GPU tests PASS (tb_isp, tb_tsp, tb_gpu; seeds $GS)" || rc=1
echo "== dc_top smoke test"
if [ $q = quick ]; then SOCARGS= tools/soc_smoke.sh "1 2 3" > $S/soc.log 2>&1 || rc=1
else SOCARGS="+tiles=20 +lat=12" tools/soc_smoke.sh "1 2 3 4 5 6 7 8 9 10" > $S/soc.log 2>&1 || rc=1; fi
grep -E 'FAIL|SOC SMOKE' $S/soc.log
[ $rc = 0 ] && echo "SOC CHECK PASS" || echo "SOC CHECK FAIL"
exit $rc
