#!/bin/bash
# run_sys.sh <test.S>... : self-checking system tests on the RTL (single and dual issue); exit code 0 = pass.
#   Optional line in the test:  /* TBARGS: +irq=... */  extra testbench options.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/sys}
mkdir -p $W; rc=0
for src in "$@"; do
  src=$(readlink -f $src); n=$(basename $src .S); d=$W/$n; mkdir -p $d
  args=$(grep -o 'TBARGS:.*\*/' $src | sed 's/TBARGS: *//; s/ *\*\/$//')
  ( cd $d; $SH4-gcc -x assembler-with-cpp -c $src -o t.o -m4 -I$T/tests/asm ${ENDIAN:-} && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static t.o -o t.elf && $SH4-objcopy -O binary t.elf t.bin ) || { echo "$n: assemble failed"; rc=1; continue; }
  for v in s; do
    out=$(${SIM:-$T/sim/build_s/Vsh4_core} $d/t.bin $args "${@:0:0}" +maxcyc=${MAXCYC:-200000} ${TBOPT:-} 2>&1 | tail -1)
    if echo "$out" | grep -q "done=1 exit=0"; then echo "$n ($v): pass  $out"; else echo "$n ($v): FAIL  $out"; rc=1; fi
  done
done
exit $rc
