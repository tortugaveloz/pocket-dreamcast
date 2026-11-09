#!/bin/bash
# run_rand.sh <seed-first> <seed-last> [nblocks] [tb-options...]
#   random programs: qemu-sh4 (reference) vs the RTL testbench, single- and dual-issue.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/rand}
mkdir -p $W
s0=$1; s1=$2; nb=${3:-30}; shift 3
fail=0
for ((s=s0; s<=s1; s++)); do
  d=$W/r$s; mkdir -p $d
  python3 $T/tools/gen_rand.py $s $d/t.S $nb
  cp $T/tests/asm/epilogue.inc $d/
  ( cd $d; $SH4-gcc -x assembler-with-cpp -DQEMU -c t.S -o q.o -m4 -I. -I$T/tests/asm && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static q.o -o q.elf \
    && $SH4-gcc -x assembler-with-cpp -c t.S -o r.o -m4 -I. -I$T/tests/asm && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static r.o -o r.elf && $SH4-objcopy -O binary r.elf r.bin ) || { echo "seed $s: assemble failed"; fail=1; continue; }
  dbuf=$($SH4-nm $d/r.elf | awk '/ dbuf$/{print $1}'); dend=$($SH4-nm $d/r.elf | awk '/ dbuf_end$/{print $1}')
  len=$(( 0x$dend - 0x$dbuf ))
  timeout 20 $QEMU $d/q.elf > $d/q.dump 2>/dev/null
  python3 $T/tools/sh4_iss.py $d/r.elf $d/i.dump $dbuf $(printf '%x' $len) || { echo "seed $s: ISS halted"; fail=1; continue; }
  # qemu has known bugs (ADDV/SUBV destination, T of ROTL/ROTR): the ISS is the primary reference
  cmp -s $d/q.dump $d/i.dump || echo "seed $s: (note) qemu and ISS differ"
  for v in s; do
    ${SIM:-$T/sim/build_s/Vsh4_core} $d/r.bin +dump=$d/$v.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=400000 "$@" > $d/$v.log
    if ! cmp -s $d/i.dump $d/$v.dump; then echo "seed $s: MISMATCH ($v) $(cat $d/$v.log | tail -1)"; fail=1; fi
  done
done
[ $fail = 0 ] && echo "seeds $s0..$s1: all match"
exit $fail
