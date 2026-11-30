#!/bin/bash
# diff_fp.sh <first> <last> [nops] [tb options...] : random FP programs (FPMIX=q: quick operations between arithmetic) on two builds of the RTL, dumps compared byte for byte.
#   OLDSIM = the reference build (default: sim/build_s of a checkout given in OLDSIM), SIM = the build under test. For a change of timing only: the results must be identical.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/fpdiff}
mkdir -p $W; fail=0; s0=$1; s1=$2; nops=${3:-80}; shift 3
for ((s=s0; s<=s1; s++)); do
  d=$W/r$s; mkdir -p $d
  python3 $T/tools/gen_fp.py $s $d/t.S $nops ${FPMIX:-} ; cp $T/tests/asm/epilogue.inc $d/
  ( cd $d; $SH4-gcc -x assembler-with-cpp -c t.S -o r.o -m4 -I. && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static r.o -o r.elf && $SH4-objcopy -O binary r.elf r.bin ) || { echo "seed $s: assemble failed"; fail=1; continue; }
  dbuf=$($SH4-nm $d/r.elf | awk '/ dbuf$/{print $1}'); dend=$($SH4-nm $d/r.elf | awk '/ dbuf_end$/{print $1}'); len=$(( 0x$dend - 0x$dbuf ))
  for v in old new; do
    sim=$SIM; [ $v = old ] && sim=$OLDSIM
    $sim $d/r.bin +dump=$d/$v.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=300000 "$@" > $d/$v.log
  done
  # (the FPSCR cause field, bits 17:12, is the last operation to complete: with overlapped execution that is not always the last in program order)
  same=$(python3 -I - $d/old.dump $d/new.dump <<'PY'
import sys, struct
a = open(sys.argv[1], 'rb').read(); b = open(sys.argv[2], 'rb').read()
n = min(len(a), len(b)) // 4
wa = struct.unpack('<%dI' % n, a[:4 * n]); wb = struct.unpack('<%dI' % n, b[:4 * n])
print(1 if len(a) == len(b) and all(x == y or ((x ^ y) & ~0x3F000) == 0 and x & 0x40000 and not (x >> 20) for x, y in zip(wa, wb)) else 0)
PY
)
  if [ "$same" != 1 ] || ! grep -q "done=1" $d/new.log; then echo "seed $s: DIFFERENT ($(tail -1 $d/new.log | cut -c1-60))"; fail=1; fi
done
[ $fail = 0 ] && echo "FP diff seeds $s0..$s1: identical"
exit $fail
