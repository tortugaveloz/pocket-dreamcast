#!/bin/bash
# run_arm_sys.sh [test.S...] : the directed ARM tests (tests/arm/*.S). Each is a bare image from address 0 that ends by
# a write to the halt port; lines of the test:
#   @ fiq=N,N..  @ irq=N,N..   the interrupt lines go high once that many instructions have run (0: from reset)
#   @ expect <name>=<value>    a line of the register dump (r0..r14, pc, cpsr, r8_fiq.., r13_irq.., spsr_svc..), by hand
# A test passes when tools/arm_iss.py gives every expected value and the RTL ends with the simulator's registers and
# memory, with a synchronous RAM and with one that answers 0 to 3 clocks later. Exit code 0 = all pass.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/arm}/sys
A=arm-none-eabi
SIM=${SIM:-$T/sim/aica/build_arm/Varm7_core}
mkdir -p $W; rc=0
[ $# = 0 ] && set -- $T/tests/arm/*.S
for src in "$@"; do
  src=$(readlink -f $src); n=$(basename $src .S); d=$W/$n; mkdir -p $d; why=
  ( cd $d && $A-as -march=armv3 -I $T/tests/arm -o t.o $src 2>as.log && $A-ld -Ttext=0 -e 0 t.o -o t.elf 2>ld.log && $A-objcopy -O binary t.elf t.bin ) || { echo "$n: FAIL (assemble)"; rc=1; continue; }
  fiq=$(sed -n 's/^@ fiq=//p' $src); irq=$(sed -n 's/^@ irq=//p' $src)
  python3 $T/tools/arm_iss.py $d/t.bin $d/i ${fiq:+--fiq $fiq} ${irq:+--irq $irq} --max 100000 > $d/i.log || why="simulator: $(cat $d/i.log)"
  if [ -z "$why" ]; then
    while read -r _ _ e; do
      grep -qx "${e%%=*} ${e#*=}" $d/i.reg || why="$why ${e%%=*} is $(sed -n "s/^${e%%=*} //p" $d/i.reg), expected ${e#*=};"
    done < <(grep '^@ expect ' $src)
    for w in 0 3; do
      $SIM $d/t.bin +dump=$d/v$w ${fiq:+"+fiq=$fiq"} ${irq:+"+irq=$irq"} +wait=$w +lat=$((w ? 0 : 1)) +pace=$((w ? -1 : 0)) +maxcyc=1000000 > $d/v$w.log
      cmp -s $d/i.reg $d/v$w.reg && cmp -s $d/i.mem $d/v$w.mem && ! grep -q DIFFERENT $d/v$w.log || why="$why RTL differs from the simulator (wait $w): $(diff $d/i.reg $d/v$w.reg | grep '^>' | head -3 | tr '\n' ' ');"
    done
  fi
  if [ -z "$why" ]; then echo "$n: pass"; else echo "$n: FAIL ($why)"; rc=1; fi
done
exit $rc
