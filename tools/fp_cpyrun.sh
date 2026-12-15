#!/bin/bash
# cpyrun.sh <src.S> [sim] : clocks per loop iteration (N=100 vs 300)
. $T/tools/env.sh
W=/tmp/pocket-dreamcast/fptools/w; mkdir -p $W
SIM=${2:-$(cd "$(dirname "$0")/.." && pwd)/sim/bu2/b_top4/Vsh4_top}
n=$(basename $1 .S)
for N in 100 300; do
  $SH4-gcc -x assembler-with-cpp -DN=$N -c $1 -o $W/$n.$N.o -m4 && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static $W/$n.$N.o -o $W/$n.$N.elf && $SH4-objcopy -O binary $W/$n.$N.elf $W/$n.$N.bin
  eval c$N=$($SIM $W/$n.$N.bin +maxcyc=4000000 +bgap=2 | tail -1 | sed 's/.*cycles=\([0-9]*\).*/\1/')
done
echo "$n: $(( (c300 - c100) / 200 )) clocks / iteration"
