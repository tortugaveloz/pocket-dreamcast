#!/bin/bash
# sys_smoke.sh [seeds="1 2 3 4 5"] : tests/soc/smoke.S on dc_sys (sim/soc, `make sys`): main RAM, sound RAM and the boot ROM
# image behind the SDRAM controller and a chip model (rtl/mem), the images loaded through the loader port. Exit 0 = all pass.
#   The test compares the pictures with the full GPU's model, so it builds with NO_CUTS and VGA480 (build_sys_full_s1); SMOKE_SHIPPED=1 builds the Pocket's configuration (no macro) instead:
#   its pictures differ from the model (no modifier volumes, no 888 packed mode ...: "FAIL (N bytes differ)" is its normal result); use it to compare two trees.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-${DC_SCRATCH:-/tmp/pocket-dreamcast}}/sys_$(echo $T | md5sum | cut -c1-8)
mkdir -p $W; rc=0
( cd $W && $SH4-gcc -x assembler-with-cpp -c $T/tests/soc/smoke.S -o smoke.o -m4 -I$T/tests/asm && \
  $SH4-ld -Ttext=0x8C010000 -e _start -static smoke.o -o smoke.elf && $SH4-objcopy -O binary smoke.elf smoke.bin ) \
  || { echo "smoke.S: assemble failed"; exit 1; }
if [ -n "$SMOKE_SHIPPED" ]; then BD=build_sys_s1; EX=""; else BD=build_sys_full_s1; EX="+define+NO_CUTS +define+VGA480"; fi
( cd $T/sim/soc && make -s sys FIPR_SER=1 BS=$BD VEXTRA="$EX $VEXTRA" > $W/build.log 2>&1 ) || { echo "sim/soc make sys failed"; exit 1; }
for s in ${1:-1 2 3 4 5}; do
  out=$($T/sim/soc/$BD/Vdc_sys $W/smoke.bin +seed=$s ${SOCARGS:-} 2>&1 | tail -1)
  echo "$out" | cut -c1-60,200-; echo "$out" | grep -q ': PASS' || rc=1
done
[ $rc = 0 ] && echo "SYS SMOKE PASS" || echo "SYS SMOKE FAIL"
exit $rc
