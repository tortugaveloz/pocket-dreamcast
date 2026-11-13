#!/bin/bash
# sys_smoke.sh [seeds="1 2 3 4 5"] : tests/soc/smoke.S on dc_sys (sim/soc, `make sys`): main RAM, sound RAM and the boot ROM
# image behind the SDRAM controller and a chip model (rtl/mem), the images loaded through the loader port. Exit 0 = all pass.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-${DC_SCRATCH:-/tmp/pocket-dreamcast}}/sys_$(echo $T | md5sum | cut -c1-8)
mkdir -p $W; rc=0
( cd $W && $SH4-gcc -x assembler-with-cpp -c $T/tests/soc/smoke.S -o smoke.o -m4 -I$T/tests/asm && \
  $SH4-ld -Ttext=0x8C010000 -e _start -static smoke.o -o smoke.elf && $SH4-objcopy -O binary smoke.elf smoke.bin ) \
  || { echo "smoke.S: assemble failed"; exit 1; }
( cd $T/sim/soc && make -s sys FIPR_SER=1 > $W/build.log 2>&1 ) || { echo "sim/soc make sys failed"; exit 1; }
for s in ${1:-1 2 3 4 5}; do
  out=$($T/sim/soc/build_sys_s1/Vdc_sys $W/smoke.bin +seed=$s ${SOCARGS:-} 2>&1 | tail -1)
  echo "$out" | cut -c1-60,200-; echo "$out" | grep -q ': PASS' || rc=1
done
[ $rc = 0 ] && echo "SYS SMOKE PASS" || echo "SYS SMOKE FAIL"
exit $rc
