#!/bin/bash
# soc_smoke.sh [seeds="1 2 3 4 5"] : assemble tests/soc/smoke.S and run it on dc_top (sim/soc) for both FIPR_SER builds.
#   Exit code 0 = every run passed. Builds with NO_CUTS and VGA480 (the full GPU, full-size pictures the test's model has: build_full, build_full_s1); SMOKE_SHIPPED=1: the Pocket's configuration (it fails the pictures' comparison).
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-${DC_SCRATCH:-/tmp/pocket-dreamcast}}/soc_$(echo $T | md5sum | cut -c1-8)
mkdir -p $W; rc=0
( cd $W && $SH4-gcc -x assembler-with-cpp -c $T/tests/soc/smoke.S -o smoke.o -m4 -I$T/tests/asm && \
  $SH4-ld -Ttext=0x8C010000 -e _start -static smoke.o -o smoke.elf && $SH4-objcopy -O binary smoke.elf smoke.bin ) \
  || { echo "smoke.S: assemble failed"; exit 1; }
for fs in 0 1; do
  b=build_full; [ $fs = 1 ] && b=build_full_s1; ex="+define+NO_CUTS +define+VGA480"
  [ -n "$SMOKE_SHIPPED" ] && { b=build; [ $fs = 1 ] && b=build_s1; ex=""; }
  ( cd $T/sim/soc && make -s FIPR_SER=$fs B=$b VEXTRA="$ex $VEXTRA" > $W/build$fs.log 2>&1 ) || { echo "sim/soc build FIPR_SER=$fs failed"; exit 1; }
  for s in ${1:-1 2 3 4 5}; do
    out=$($T/sim/soc/$b/Vdc_top $W/smoke.bin +seed=$s ${SOCARGS:-} 2>&1 | tail -1)
    echo "FIPR_SER=$fs $out"; echo "$out" | grep -q ': PASS' || rc=1
  done
done
[ $rc = 0 ] && echo "SOC SMOKE PASS" || echo "SOC SMOKE FAIL"
exit $rc
