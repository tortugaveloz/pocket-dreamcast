#!/bin/bash
# arm_first_diff.sh <dir of a run_arm.sh program> [wait]: the first instruction where the RTL and the ISS part ways
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
d=$1; w=${2:-0}
fiq=$(sed -n 's/^@ fiq=//p' $d/t.S); irq=$(sed -n 's/^@ irq=//p' $d/t.S)
python3 $T/tools/arm_iss.py $d/r.bin $d/i ${fiq:+--fiq $fiq} ${irq:+--irq $irq} --trace $d/i.trace > /dev/null
${SIM:-$T/sim/aica/build_arm/Varm7_core} $d/r.bin ${fiq:+"+fiq=$fiq"} ${irq:+"+irq=$irq"} +wait=$w +trace=$d/v.trace +maxcyc=20000000 > /dev/null
n=$(cmp $d/i.trace $d/v.trace | sed 's/.*line //')
[ -z "$n" ] && { echo "traces agree"; diff $d/i.reg $d/v$w.reg; exit 0; }
echo "first difference at instruction $n (ISS above, RTL below; the line shows the state BEFORE the instruction at its pc)"
sed -n "$((n-2)),$((n))p" $d/i.trace; echo; sed -n "$((n-2)),$((n))p" $d/v.trace
pc=$(sed -n "$((n-1))p" $d/i.trace | cut -d' ' -f1)
arm-none-eabi-objdump -d $d/r.elf | grep -i -B2 -A1 "^ *$(echo $pc | sed 's/^0*//'):"
