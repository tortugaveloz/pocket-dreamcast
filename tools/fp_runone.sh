#!/bin/bash
# runone.sh <src.S> [sim] : run a sys test on the wrapper sim
. $T/tools/env.sh
W=/tmp/pocket-dreamcast/fptools/w; n=$(basename $1 .S)
$SH4-gcc -x assembler-with-cpp -c $1 -o $W/$n.o -m4 -I $T/tests/asm && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static $W/$n.o -o $W/$n.elf && $SH4-objcopy -O binary $W/$n.elf $W/$n.bin
${2:-$(cd "$(dirname "$0")/.." && pwd)/sim/bu2/b_top5/Vsh4_top} $W/$n.bin +maxcyc=${MAXCYC:-100000} +bgap=2 ${@:3} | tail -${TAILN:-1}
