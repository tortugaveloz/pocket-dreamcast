#!/bin/bash
# bu2_uc.sh : uncached (P2) load test (sim/bu2/dir/uc.S): the testbench changes the memory behind the cache (+poke); a P2 load returns the new value, (a P2 access may drop the cached line of its index: the P0 value is not checked);
# the number of single bus reads (testbench U lines) must equal the number of P2 loads
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd); W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/bu2dir; mkdir -p $W; SIM=${SIM:-$T/sim/bu2/b_core/Vbu2_core}
$SH4-gcc -x assembler-with-cpp -c $T/sim/bu2/dir/uc.S -o $W/uc.o -m4 -I$T/sim/bu2/dir && $SH4-ld -Ttext=0x400000 -Tdata=0x500400 -e _start -static $W/uc.o -o $W/uc.elf && $SH4-objcopy -O binary $W/uc.elf $W/uc.bin || exit 1
for rl in 3 6 20; do
out=$($SIM $W/uc.bin +base=400000 +n=3000 +maxcyc=40000 +rlat=$rl +poke=900:500400:1234)
v=$(echo "$out" | awk '$2=="00500500"{print $4}'); o=$(echo "$out" | awk '$2=="00500504"{print $4}'); c=$(echo "$out" | awk '$2=="00500508"{print $4}'); u=$(echo "$out" | grep -c '^U ')
cd=$((16#$c))
if [ "$v" = "00001234" ] && [ "$u" = "$cd" ]; then echo "rlat $rl: P2 $v P0 $o loads $cd single reads $u: ok"; else echo "rlat $rl: FAILED (P2=$v P0=$o loads=$cd reads=$u)"; rc=1; fi
done; exit ${rc:-0}
