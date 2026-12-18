#!/bin/bash
# max_check.sh [quick] : the functional checks of tools/regress.sh on the 'max package' builds (all CPU macros of docs/fps15.md 'max package'; FIPR_SER = 1):
#   sim/build_sb (core alone with the BTB), sim/build_x (core + caches, XDEF = $MAXDEF), both built here; and the FP programs / random programs compared with the shipping CPU
#   (sim/build_s1 / build_t1: no macro) byte for byte (tools/diff_fp.sh: results must be identical, only the timing differs).
#   MAXDEF = "+define+DIV4 +define+PREF +define+FPUOV +define+FPUSHARE +define+IC_EF +define+FSCHG_SPEC +define+D64K +define+BTB +define+FPU_FWD ..." (default: tools/max.def)
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
cd $T
n=${1:-full}
if [ "$n" = quick ]; then R=40; FR=30; else R=150; FR=100; fi
MAXDEF=${MAXDEF:-$(cat tools/max.def)}
export FIPR_SER=1
SS=$T/sim/build_sb/Vsh4_core; ST=$T/sim/build_x/Vsh4_top; RS=$T/sim/build_s1/Vsh4_core; RT=$T/sim/build_t1/Vsh4_top
rc=0
S=${SCRATCH:-${DC_SCRATCH:-/tmp/pocket-dreamcast}}/max_$(echo $T | md5sum | cut -c1-8)
mkdir -p $S; k=0
step() { k=$((k + 1)); echo "== $*"; mkdir -p $S/w$k; WORK=$S/w$k "$@" > $S/step$k.log 2>&1 || { rc=1; echo "FAILED: $*"; grep -v pass $S/step$k.log | tail -15; }; tail -1 $S/step$k.log; }
( cd sim && make -s -j2 build_sb/Vsh4_core build_x/Vsh4_top build_s1/Vsh4_core build_t1/Vsh4_top XDEF="$MAXDEF" > $S/build.log 2>&1 ) || { echo "sim build failed"; tail $S/build.log; exit 1; }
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
for mix in "" q p v; do   # the shipping CPU against the package, byte for byte
  FPMIX=$mix OLDSIM=$RS SIM=$SS step tools/diff_fp.sh 1 $FR 80
  FPMIX=$mix OLDSIM=$RT SIM=$ST step tools/diff_fp.sh 2001 $((2000 + FR / 2)) 80 +cache +dwait=20 +ilat=2
done
step tools/check_regidx.sh
step python3 tools/test_fp_dir.py
step python3 tools/test_fp_dir.py 250 2
[ $rc = 0 ] && echo "MAX CHECK PASS" || echo "MAX CHECK FAIL"
exit $rc
