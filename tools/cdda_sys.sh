#!/bin/bash
# cdda_sys.sh [FIPR_SER=0] [+lat=N ...] : CD-DA through the whole console: tests/soc/cdda.S on dc_sys (sim/soc make cdsys, macro CDDA), the disc's six sectors
#   against the samples the sound block puts out (docs/cdda.md). Exit code 0 = pass.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-${DC_SCRATCH:-/tmp/pocket-dreamcast}}/cdsys_$(echo $T | md5sum | cut -c1-8)
mkdir -p $W
( cd $W && $SH4-gcc -x assembler-with-cpp -c $T/tests/soc/cdda.S -o cdda.o -m4 -I$T/tests/asm && \
  $SH4-ld -Ttext=0x8C010000 -e _start -static cdda.o -o cdda.elf && $SH4-objcopy -O binary cdda.elf cdda.bin ) || { echo "cdda.S: assemble failed"; exit 1; }
fs=${FIPR_SER:-0}
( cd $T/sim/soc && make -s cdsys FIPR_SER=$fs > $W/build.log 2>&1 ) || { echo "sim/soc cdsys build failed"; tail -20 $W/build.log; exit 1; }
b=build_cdsys; [ $fs = 1 ] && b=build_cdsys_s1
$T/sim/soc/$b/Vdc_sys $W/cdda.bin "$@"
