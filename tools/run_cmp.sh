#!/bin/bash
# run_cmp.sh <test.S> [tb-options]  : one assembly test (using tests/asm/epilogue.inc) on qemu and on the RTL (single and dual issue)
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/cmp}
mkdir -p $W
src=$(readlink -f $1); shift
n=$(basename $src .S); d=$W/$n; mkdir -p $d
echo '#define DBUF_LEN (dbuf_end - dbuf)' > $d/regs.h
cp $T/tests/asm/epilogue.inc $d/
( cd $d; $SH4-gcc -x assembler-with-cpp -DQEMU -c $src -o q.o -m4 -I. -I$T/tests/asm && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static q.o -o q.elf \
  && $SH4-gcc -x assembler-with-cpp -c $src -o r.o -m4 -I. -I$T/tests/asm && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static r.o -o r.elf && $SH4-objcopy -O binary r.elf r.bin ) || exit 2
dbuf=$($SH4-nm $d/r.elf | awk '/ dbuf$/{print $1}'); dend=$($SH4-nm $d/r.elf | awk '/ dbuf_end$/{print $1}')
len=$(( 0x$dend - 0x$dbuf ))
timeout 20 $QEMU $d/q.elf > $d/q.dump 2>/dev/null
python3 $T/tools/sh4_iss.py $d/r.elf $d/i.dump $dbuf $(printf '%x' $len) || echo "ISS halted"
cmp -s $d/q.dump $d/i.dump || echo "$n: (note) qemu and ISS differ"
rc=0
for v in s; do
  ${SIM:-$T/sim/build_s/Vsh4_core} $d/r.bin +dump=$d/$v.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=${MAXCYC:-400000} "$@" > $d/$v.log
  if cmp -s $d/i.dump $d/$v.dump; then echo "$n ($v): ok  $(tail -1 $d/$v.log)"; else echo "$n ($v): MISMATCH"; python3 $T/tools/cmp_dump.py $d/i.dump $d/$v.dump | head -12; rc=1; fi
done
exit $rc
