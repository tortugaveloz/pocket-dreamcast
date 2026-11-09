#!/bin/bash
# sh4asm.sh <src.S> <out> [base]  -> out.elf, out.bin (flat image linked at base, default 0x00400000)
# little-endian SH-4 (the Dreamcast's mode); set ENDIAN=-mb for big endian.
set -e
. "$(dirname "$0")/env.sh"
src=$1; out=$2; base=${3:-0x00400000}
$SH4-gcc -x assembler-with-cpp -c $src -o $out.o -m4 ${ENDIAN:-} ${CPPFLAGS:-}
$SH4-ld -Ttext=$base -e _start -static $out.o -o $out.elf ${LDFLAGS:-}
$SH4-objcopy -O binary $out.elf $out.bin
