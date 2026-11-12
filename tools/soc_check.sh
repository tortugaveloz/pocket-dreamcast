#!/bin/bash
# soc_check.sh [quick] : every functional check of the combined tree, unchanged from the branches it merges:
#   the CPU's regression (tools/regress.sh, FIPR_SER = 0 and 1), the GPU's block and end-to-end tests (sim/gpu: tb_isp,
#   tb_tsp, tb_tex, tb_tcache, tb_front, tb_video, tb_gpu with the commands and with the walker), and the combined design's
#   smoke test (tools/soc_smoke.sh). Exit code 0 = everything passed.
#   First of all tools/mut_patterns.py: a mutation whose pattern the RTL has left behind is a test that no longer runs.
#   full also runs the texel cache's contract check (sim/gpu/tcache_sets.cpp, exhaustive) and tb_gpu over seeds 1..240
#   in its three modes (TA, walker, interim commands), each run under a time limit: a render that never ends (the texel
#   cache's hang of 2026-11-10 showed in 2 of 240 TA seeds) is a failure, not a wait. SWEEP=n changes the 240.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
cd $T; rc=0; q=${1:-full}
S=${SCRATCH:-${DC_SCRATCH:-/tmp/pocket-dreamcast}}/check_$(echo $T | md5sum | cut -c1-8)
mkdir -p $S
echo "== mutation lists (every mutation's old text must still be in the RTL)"; python3 tools/mut_patterns.py > $S/mut.log 2>&1 || rc=1; grep -v 'mutations$' $S/mut.log
echo "== CPU regression, FIPR_SER=0";  tools/regress.sh $q > $S/cpu0.log 2>&1 || rc=1; grep -E 'FAILED|REGRESSION' $S/cpu0.log
echo "== CPU regression, FIPR_SER=1";  FIPR_SER=1 tools/regress.sh $q > $S/cpu1.log 2>&1 || rc=1; grep -E 'FAILED|REGRESSION' $S/cpu1.log
echo "== GPU tests"
if [ $q = quick ]; then GS="1 2 3"; else GS="1 2 3 4 5 6 7 8 9 10"; fi
( cd sim/gpu && make -s isp L=2 AUTOSORT=1 && make -s isp L=4 AUTOSORT=1 && make -s tsp && make -s gpu && make -s tex && make -s tcache && make -s front && make -s gput && make -s ta && make -s video && make -s video POL=0 && make -s sets ) > $S/gpu_build.log 2>&1 || { echo "sim/gpu build failed"; rc=1; }
g=0
for s in $GS; do
  sim/gpu/build_isp_L4_A1/Visp_tile +seed=$s +tiles=60 > $S/isp$s.log 2>&1 || { g=1; echo "tb_isp seed $s FAILED"; tail -2 $S/isp$s.log; }
  sim/gpu/build_isp_L4_A1/Visp_tile +seed=$s +tiles=60 +chase=1 > $S/ispc$s.log 2>&1 || { g=1; echo "tb_isp (chase) seed $s FAILED"; tail -2 $S/ispc$s.log; }
  sim/gpu/build_tsp/Vtsp_shade +seed=$s > $S/tsp$s.log 2>&1 || { g=1; echo "tb_tsp seed $s FAILED"; tail -2 $S/tsp$s.log; }
  sim/gpu/build_gpu/Vgpu_top +seed=$s +tiles=12 > $S/gpu$s.log 2>&1 || { g=1; echo "tb_gpu seed $s FAILED"; tail -2 $S/gpu$s.log; }
  sim/gpu/build_gpu/Vgpu_top +seed=$s +tiles=12 +walker=1 > $S/gpuw$s.log 2>&1 || { g=1; echo "tb_gpu (walker) seed $s FAILED"; tail -2 $S/gpuw$s.log; }
  sim/gpu/build_gput/Vgpu_top +seed=$s +ta=1 > $S/gput$s.log 2>&1 || { g=1; echo "tb_gpu (TA) seed $s FAILED"; tail -2 $S/gput$s.log; }
  sim/gpu/build_gput/Vgpu_top +seed=$s +walker=1 > $S/gputw$s.log 2>&1 || { g=1; echo "tb_gpu (as built, walker) seed $s FAILED"; tail -2 $S/gputw$s.log; }
  sim/gpu/build_tart/Vgpu_ta 25 $s 60 80 > $S/ta$s.log 2>&1 || { g=1; echo "tb_ta seed $s FAILED"; tail -2 $S/ta$s.log; }
  sim/gpu/build_front/Vtsp_front +seed=$s > $S/front$s.log 2>&1 || { g=1; echo "tb_front seed $s FAILED"; tail -2 $S/front$s.log; }
  sim/gpu/build_tcache/Vtsp_tcache +seed=$s +n=3000 > $S/tcache$s.log 2>&1 || { g=1; echo "tb_tcache seed $s FAILED"; tail -2 $S/tcache$s.log; }
  sim/gpu/build_texel/Vtsp_texel +seed=$s > $S/texel$s.log 2>&1 || { g=1; echo "tb_tex (texel) seed $s FAILED"; tail -2 $S/texel$s.log; }
  sim/gpu/build_texdec/Vtsp_texdec +seed=$s > $S/texdec$s.log 2>&1 || { g=1; echo "tb_tex (texdec) seed $s FAILED"; tail -2 $S/texdec$s.log; }
done
for p in 0 1; do for s in 1 2; do
  timeout 1200 sim/gpu/build_video_p$p/Vgpu_video +seed=$s > $S/video${p}_$s.log 2>&1 || { g=1; echo "tb_video POL=$p seed $s FAILED"; tail -2 $S/video${p}_$s.log; }
done; done
if [ $q != quick ]; then
  sim/gpu/build_ta/tcache_sets > $S/sets.log 2>&1 || { g=1; echo "tcache_sets FAILED"; tail -2 $S/sets.log; }
  N=${SWEEP:-240}; mkdir -p $S/sweep
  sweep() {   # name, binary, arguments: seeds 1..N, eight at a time, 300 s each
    seq 1 $N | xargs -P 8 -I{} bash -c "timeout 300 $2 +seed={} $3 > $S/sweep/$1_{}.log 2>&1; echo \$? >> $S/sweep/$1_{}.log"
    local bad=0
    for s in $(seq 1 $N); do
      if ! grep -q ': PASS' $S/sweep/$1_$s.log || [ "$(tail -1 $S/sweep/$1_$s.log)" != 0 ]; then bad=$((bad+1)); echo "tb_gpu sweep ($1) seed $s FAILED or timed out"; fi
    done
    [ $bad = 0 ] && echo "tb_gpu sweep ($1): $N seeds PASS" || g=1
  }
  sweep ta $T/sim/gpu/build_gput/Vgpu_top "+ta=1"
  sweep walker $T/sim/gpu/build_gput/Vgpu_top "+walker=1"
  sweep interim $T/sim/gpu/build_gpu/Vgpu_top "+tiles=12"
fi
[ $g = 0 ] && echo "GPU tests PASS (tb_isp, tb_tsp, tb_tex, tb_tcache, tb_front, tb_video, tb_gpu in every mode; seeds $GS)" || rc=1
echo "== dc_top smoke test"
if [ $q = quick ]; then SOCARGS= tools/soc_smoke.sh "1 2 3" > $S/soc.log 2>&1 || rc=1
else SOCARGS="+tiles=20 +lat=12" tools/soc_smoke.sh "1 2 3 4 5 6 7 8 9 10" > $S/soc.log 2>&1 || rc=1; fi
grep -E 'FAIL|SOC SMOKE' $S/soc.log
[ $rc = 0 ] && echo "SOC CHECK PASS" || echo "SOC CHECK FAIL"
exit $rc
