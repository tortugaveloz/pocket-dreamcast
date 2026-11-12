#!/bin/bash
# run_arm.sh <seed-first> <seed-last> [items] [tb-options...]
#   random ARM programs (tools/gen_arm.py), two for each seed:
#     full: the bare image with exceptions, modes and interrupts: tools/arm_iss.py against the RTL testbench
#           (with a synchronous RAM and no brake, and with a RAM that answers 0 to 3 clocks later at random and the
#           original's cycles arriving at random; both also count the cycles charged against the data sheet's table);
#     user: the user-mode subset, also against qemu-arm (a second opinion on the simulator's reading of the architecture).
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/arm}
A=arm-none-eabi
SIM=${SIM:-$T/sim/aica/build_arm/Varm7_core}
mkdir -p $W
s0=$1; s1=$2; n=${3:-300}; shift 3
fail=0
for ((s=s0; s<=s1; s++)); do
  for kind in full user; do
    d=$W/$kind$s; mkdir -p $d
    python3 $T/tools/gen_arm.py $s $d/t.S $n $([ $kind = user ] && echo --user) || { echo "seed $s $kind: generator failed"; fail=1; continue; }
    ( cd $d && $A-as -march=armv3 -o r.o t.S && $A-ld --section-start=.vec=0 -Ttext=0x10000 -Tdata=0x20000 -e 0 r.o -o r.elf 2>ld.log \
      && $A-objcopy -O binary r.elf r.bin ) || { echo "seed $s $kind: assemble failed"; fail=1; continue; }
    if [ $kind = user ]; then
      # the bare image needs a start: a branch to the body at the reset vector
      python3 - $d/r.bin <<'PY'
import sys
b = open(sys.argv[1], 'rb').read()
img = bytearray(0x10000) + b
img[0:4] = (0xEA000000 | (0x10000 - 8) // 4).to_bytes(4, 'little')
open(sys.argv[1], 'wb').write(img)
PY
      ( cd $d && $A-as -march=armv3 --defsym QEMU=1 -o q.o t.S && $A-ld -Ttext=0x10000 -Tdata=0x20000 -e _start q.o -o q.elf 2>>ld.log ) || { echo "seed $s user: qemu build failed"; fail=1; continue; }
      timeout 20 qemu-arm $d/q.elf > $d/q.dump 2>$d/q.err
      fiq=; irq=
    else
      fiq=$(sed -n 's/^@ fiq=//p' $d/t.S); irq=$(sed -n 's/^@ irq=//p' $d/t.S)
    fi
    python3 $T/tools/arm_iss.py $d/r.bin $d/i ${fiq:+--fiq $fiq} ${irq:+--irq $irq} > $d/i.log || { echo "seed $s $kind: $(cat $d/i.log)"; fail=1; continue; }
    if [ $kind = user ]; then
      dd if=$d/i.mem bs=256 skip=$((0x200)) count=$((0x21)) 2>/dev/null | cmp -s - $d/q.dump || { echo "seed $s user: ISS and qemu differ"; fail=1; }
    fi
    for w in 0 3; do
      $SIM $d/r.bin +dump=$d/v$w ${fiq:+"+fiq=$fiq"} ${irq:+"+irq=$irq"} +wait=$w +lat=$((w ? 0 : 1)) +pace=$((w ? -1 : 0)) +seed=$s +maxcyc=20000000 "$@" > $d/v$w.log
      if ! cmp -s $d/i.reg $d/v$w.reg || ! cmp -s $d/i.mem $d/v$w.mem || grep -q DIFFERENT $d/v$w.log; then echo "seed $s $kind: MISMATCH (wait $w) $(tail -1 $d/v$w.log)"; fail=1; fi
    done
  done
done
[ $fail = 0 ] && echo "seeds $s0..$s1: all match"
exit $fail
