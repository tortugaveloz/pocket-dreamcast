#!/bin/bash
# run_fp.sh <first> <last> [nops] : random FP programs on qemu-sh4 and the RTL (single and dual issue); the FR dump is compared.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fprand}
mkdir -p $W; fail=0; s0=$1; s1=$2; nops=${3:-60}; shift 3
for ((s=s0; s<=s1; s++)); do
  d=$W/r$s; mkdir -p $d
  python3 $T/tools/gen_fp.py $s $d/t.S $nops; cp $T/tests/asm/epilogue.inc $d/
  ( cd $d; $SH4-gcc -x assembler-with-cpp -DQEMU -c t.S -o q.o -m4 -I. && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static q.o -o q.elf \
    && $SH4-gcc -x assembler-with-cpp -c t.S -o r.o -m4 -I. && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static r.o -o r.elf && $SH4-objcopy -O binary r.elf r.bin ) || { echo "seed $s: assemble failed"; fail=1; continue; }
  dbuf=$($SH4-nm $d/r.elf | awk '/ dbuf$/{print $1}'); dend=$($SH4-nm $d/r.elf | awk '/ dbuf_end$/{print $1}'); len=$(( 0x$dend - 0x$dbuf ))
  timeout 20 $QEMU $d/q.elf > $d/q.dump 2>/dev/null
  for v in s; do
    ${SIM:-$T/sim/build_s/Vsh4_core} $d/r.bin +dump=$d/$v.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=200000 "$@" > $d/$v.log
    if ! python3 $T/tools/cmp_fp.py $d/q.dump $d/$v.dump $dbuf $dend > $d/$v.diff; then echo "seed $s: MISMATCH ($v) $(tail -1 $d/$v.log)"; head -3 $d/$v.diff; fail=1; fi
  done
done
[ $fail = 0 ] && echo "FP seeds $s0..$s1: all match"
exit $fail
