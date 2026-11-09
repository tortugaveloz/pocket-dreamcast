#!/bin/bash
# regress.sh [quick] : rebuild the simulators and run every functional check that does not need Quartus.
#   system tests (core alone; the cache tests on core + caches), random integer programs (ISS / qemu) on the core with
#   misses and on core + caches, random FP programs vs qemu (plain, with waits, with caches), FP directed tests.
#   Exit code 0 = everything passed.  'quick' runs fewer random seeds.
#   FIPR_SER=1 tools/regress.sh : the same on the build with FIPR / FTRV on the FMA unit (sim/build_s1, build_t1).
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
cd $T
n=${1:-full}
if [ "$n" = quick ]; then R=40; FR=30; else R=150; FR=100; fi
if [ "${FIPR_SER:-0}" = 1 ]; then V=1; MK=ser; else V=; MK=all; fi
export FIPR_SER=${FIPR_SER:-0}
SS=$T/sim/build_s$V/Vsh4_core; ST=$T/sim/build_t$V/Vsh4_top
rc=0
# work areas per checkout (and variant), so that two worktrees can run the suite at the same time
S=${SCRATCH:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad}/reg_$(echo $T | md5sum | cut -c1-8)$V
mkdir -p $S; k=0
step() { k=$((k + 1)); echo "== $*"; mkdir -p $S/w$k; WORK=$S/w$k "$@" > $S/step$k.log 2>&1 || { rc=1; echo "FAILED: $*"; grep -v pass $S/step$k.log | tail -15; }; tail -1 $S/step$k.log; }
( cd sim && make -s -j2 $MK > /dev/null 2>&1 ) || { echo "sim build failed"; exit 1; }
cache=$(grep -l 'TBARGS: +cache' tests/asm/*.S); plain=$(grep -L 'TBARGS: +cache' tests/asm/*.S)
SIM=$SS step tools/run_sys.sh $plain
SIM=$ST step tools/run_sys.sh $cache
SIM=$ST step tools/run_sys.sh $plain
SIM=$SS step tools/run_rand.sh 1 $R 30
SIM=$SS step tools/run_rand.sh 1001 $((1000 + R)) 30 +dwait=35 +ilat=3
SIM=$ST step tools/run_rand.sh 2001 $((2000 + R)) 30 +cache +dwait=30 +ilat=3
SIM=$ST step tools/run_rand.sh 3001 $((3000 + R / 2)) 30 +dwait=20 +ilat=2
SIM=$SS step tools/run_fp.sh 1 $FR 60
SIM=$SS step tools/run_fp.sh 501 $((500 + FR / 2)) 60 +dwait=25 +ilat=3
SIM=$ST step tools/run_fp.sh 801 $((800 + FR / 2)) 60 +cache +dwait=20 +ilat=2
step tools/check_regidx.sh
step python3 tools/test_fp_dir.py
step python3 tools/test_fp_dir.py 250 2
[ $rc = 0 ] && echo "REGRESSION PASS" || echo "REGRESSION FAIL"
exit $rc
