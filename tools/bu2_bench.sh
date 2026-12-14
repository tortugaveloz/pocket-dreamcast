#!/bin/bash
# bu2_bench.sh [tb args] : cycles per iteration of the kernels in sim/bu2/bench/*.S (cache-resident loops) on sim/bu2/b_core/Vbu2_core (difference of two runs of different retired counts)
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/bu2bench; mkdir -p $W
SIM=${SIM:-$T/sim/bu2/b_core/Vbu2_core}
declare -A IPI=( [alu_dep]=7 [alu_ind]=7 [loop]=3 [memcpy_s]=7 [sumload_s]=5 [calls_s]=8 [calls_b]=9 [calls_i]=9 )
printf "%-10s %10s %8s %8s\n" kernel cyc/iter instr/it CPI
for src in $T/sim/bu2/bench/*.S; do
  n=$(basename $src .S); [ $n = inc ] && continue
  $SH4-gcc -x assembler-with-cpp -c $src -o $W/$n.o -m4 -I$T/sim/bu2/bench && $SH4-ld -Ttext=0x400000 -Tdata=0x500400 -e _start -static $W/$n.o -o $W/$n.elf && $SH4-objcopy -O binary $W/$n.elf $W/$n.bin
  r1=$($SIM $W/$n.bin +base=400000 +n=${N1:-5000} +maxcyc=20000000 "$@" | tail -1)
  r2=$($SIM $W/$n.bin +base=400000 +n=${N2:-15000} +maxcyc=20000000 "$@" | tail -1)
  python3 - "$n" "$r1" "$r2" "${IPI[$n]:-1}" <<'PY'
import sys, re
n, r1, r2, ipi = sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4])
g = lambda r, k: float(re.search(k + r'=([\d.]+)', r).group(1))
dc = g(r2,'cycles') - g(r1,'cycles'); di = g(r2,'retired') - g(r1,'retired')
print("%-10s %10.2f %8.1f %8.3f" % (n, dc / di * ipi, ipi, dc / di))
PY
done
