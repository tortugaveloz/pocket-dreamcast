#!/bin/bash
# irq_fp.sh <first> <last> [nops] : random FP programs (FPMIX=qi: quick operations, interrupts open, a handler that does nothing); each runs without an interrupt and with a level-15
#   interrupt raised at several clocks: the final FR / FPUL / T dump must be the same every time (state of operations in flight is not lost or doubled by the exception entry).
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/fpirq}
mkdir -p $W; fail=0; s0=$1; s1=$2; nops=${3:-100}
for ((s=s0; s<=s1; s++)); do
  d=$W/r$s; mkdir -p $d
  python3 $T/tools/gen_fp.py $s $d/t.S $nops ${FPMIX:-qi}; cp $T/tests/asm/epilogue.inc $d/
  ( cd $d; $SH4-gcc -x assembler-with-cpp -c t.S -o r.o -m4 -I. && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static r.o -o r.elf && $SH4-objcopy -O binary r.elf r.bin ) || { echo "seed $s: assemble failed"; fail=1; continue; }
  dbuf=$($SH4-nm $d/r.elf | awk '/ dbuf$/{print $1}'); dend=$($SH4-nm $d/r.elf | awk '/ dbuf_end$/{print $1}'); len=$(( 0x$dend - 0x$dbuf ))
  ${SIM:-$T/sim/build_s/Vsh4_core} $d/r.bin +dump=$d/ref.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=300000 "${@:4}" > $d/ref.log
  for c in 60 97 131 170 213 250 291 340 377 420; do
    ${SIM:-$T/sim/build_s/Vsh4_core} $d/r.bin +dump=$d/i$c.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=300000 +irq=$c,15,2A0 "${@:4}" > $d/i$c.log
    if ! cmp -s $d/ref.dump $d/i$c.dump || ! grep -q "done=1" $d/i$c.log; then echo "seed $s irq@$c: DIFFERENT"; fail=1; fi
  done
done
[ $fail = 0 ] && echo "FP irq seeds $s0..$s1: the interrupt changes nothing"
exit $fail
