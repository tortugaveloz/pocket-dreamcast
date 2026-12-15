#!/bin/bash
# gpun_lock.sh <module> <new.sv ...: files of the new design (default rtl/gpun/<module>.sv)> : lock-step comparison against the v0.2 module (renamed <module>_ref) on random inputs,
#   every output on every clock (tools/gpun_lockgen.py). env: LOCK_P="NAME=VAL ..." parameters, LOCK_S="port=pct ..." one-bit ports' percent of ones, LOCK_C="port=val ..." constants, LOCK_H hook file,
#   LOCK_SEEDS (default 10), LOCK_N clocks (default 20000), LOCK_DEPS "files that both need" (default: rtl/gpu/gpu_sdpram.sv rtl/gpu/gpu_delay.sv)
mod=$1; shift; T=$(cd "$(dirname "$0")/.." && pwd); B=/tmp/pocket-dreamcast/gpun/lock_$mod; rm -rf $B; mkdir -p $B
new="$@"; [ -z "$new" ] && new=$T/rtl/gpun/$mod.sv
deps=${LOCK_DEPS:-"$T/rtl/gpu/gpu_sdpram.sv $T/rtl/gpu/gpu_delay.sv"}
args=""; for p in $LOCK_P; do args="$args -P $p"; done; for p in $LOCK_S; do args="$args -S $p"; done; for p in $LOCK_C; do args="$args -C $p"; done; [ -n "$LOCK_H" ] && args="$args -H $LOCK_H"
python3 $T/tools/gpun_lockgen.py $mod $T/rtl/gpu/$mod.sv $B $args || exit 1
# the reference: the v0.2 module and its own sub-modules renamed *_ref (only the module under test: the shared RAM wrappers stay)
sed -E "s/\b$mod\b/${mod}_ref/g" $T/rtl/gpu/$mod.sv > $B/${mod}_ref.sv
export VERILATOR_ROOT=${VERILATOR_ROOT:-$HOME/local/usr/share/verilator}
$HOME/local/usr/bin/verilator --cc --exe --build -j 8 -O2 -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT -Wno-MULTIDRIVEN -Wno-lint -Wno-style --x-assign fast --x-initial fast --top-module cmp_top --Mdir $B/obj \
    $B/${mod}_ref.sv $deps $new $B/cmp_top.sv $B/tb_cmp.cpp > $B/build.log 2>&1 || { echo BUILD FAILED; grep -E '%Error' $B/build.log | head; exit 1; }
fail=0; for sd in $(seq 1 ${LOCK_SEEDS:-10}); do $B/obj/Vcmp_top +seed=$sd +n=${LOCK_N:-20000} | tail -3 | grep -q PASS || { fail=$((fail+1)); $B/obj/Vcmp_top +seed=$sd +n=${LOCK_N:-20000} | head -5; }; done
[ $fail = 0 ] && echo "$mod: lock-step PASS (${LOCK_SEEDS:-10} seeds x ${LOCK_N:-20000} clocks)" || echo "$mod: lock-step FAIL ($fail seeds)"
