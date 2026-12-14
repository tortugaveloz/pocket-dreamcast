#!/bin/bash
# bu2_ocbi.sh : OCBI / OCBP coherence test (sim/bu2/dir/ocbi.S): the testbench changes the memory behind the data cache (+poke), a load before the maintenance micro-op returns the stale word, after it the new one
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd); W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/bu2dir; mkdir -p $W; SIM=${SIM:-$T/sim/bu2/b_core/Vbu2_core}; rc=0
for op in ocbi ocbp; do
  $SH4-gcc -x assembler-with-cpp -DOP=$op -c $T/sim/bu2/dir/ocbi.S -o $W/$op.o -m4 -I$T/sim/bu2/dir && $SH4-ld -Ttext=0x400000 -Tdata=0x500400 -e _start -static $W/$op.o -o $W/$op.elf && $SH4-objcopy -O binary $W/$op.elf $W/$op.bin || exit 1
  out=$($SIM $W/$op.bin +base=400000 +n=3000 +maxcyc=40000 +rlat=6 +poke=3000:500400:1234 | grep "^S 005005")
  s0=$(echo "$out" | awk '$2=="00500500"{print $4}'); s1=$(echo "$out" | awk '$2=="00500504"{print $4}')
  if [ "$s0" = "00000000" ] && [ "$s1" = "00001234" ]; then echo "$op: stale $s0 fresh $s1: ok"; else echo "$op: FAILED (stale=$s0 fresh=$s1)"; rc=1; fi
done
exit $rc
