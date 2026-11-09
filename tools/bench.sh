#!/bin/bash
# bench.sh : steady-state cycles per iteration of the kernels in tests/bench on the RTL (single and dual issue),
#            from two runs of different length.  Testbench options (waits ...) can be added: tools/bench.sh +dwait=10
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/bench}
mkdir -p $W
printf "%-10s %-6s %12s %12s %10s\n" kernel issue cyc/iter instr/iter CPI
for src in $T/tests/bench/*.S; do
  n=$(basename $src .S)
  for N in 400 1200; do
    $SH4-gcc -x assembler-with-cpp -DN=$N -c $src -o $W/$n.$N.o -m4 -I$T/tests/bench && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static $W/$n.$N.o -o $W/$n.$N.elf && $SH4-objcopy -O binary $W/$n.$N.elf $W/$n.$N.bin
  done
  for v in s; do
    r1=$(${SIM:-$T/sim/build_s/Vsh4_core} $W/$n.400.bin +maxcyc=2000000 "$@" | tail -1)
    r2=$(${SIM:-$T/sim/build_s/Vsh4_core} $W/$n.1200.bin +maxcyc=2000000 "$@" | tail -1)
    python3 - "$n" "$v" "$r1" "$r2" <<'PY'
import sys, re
n, v, r1, r2 = sys.argv[1:5]
g = lambda r, k: float(re.search(k + r'=([\d.]+)', r).group(1))
c1, c2, i1, i2 = g(r1, 'cycles'), g(r2, 'cycles'), g(r1, 'retired'), g(r2, 'retired')
# N counts words for the memcpy/sumload kernels (two per iteration); report per loop iteration
iters = 1.0
per = {'memcpy': 2, 'sumload': 2}.get(n, 1)
dc = (c2 - c1) / ((1200 - 400) / per); di = (i2 - i1) / ((1200 - 400) / per)
print("%-10s %-6s %12.2f %12.2f %10.3f" % (n, 'single' if v == 's' else 'dual', dc, di, dc / di))
PY
  done
done
