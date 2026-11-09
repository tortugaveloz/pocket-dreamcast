#!/bin/bash
# mutate.sh : inject a deliberate bug into a copy of the RTL, rebuild, and check that the tests notice.
#   Each line of tools/mutations.txt:  name | file | old text | new text | test (rand|sys)
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${MUTROOT:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/sh4mut}
mkdir -p $W
caught=0; total=0
while IFS='@' read -r name _ file _ old _ new _ test; do
  [ -z "$name" ] && continue
  name=$(echo $name); file=$(echo $file); old=$(echo "$old" | sed 's/^ *//; s/ *$//'); new=$(echo "$new" | sed 's/^ *//; s/ *$//'); test=$(echo $test)
  d=$W/$name; rm -rf $d; mkdir -p $d/rtl $d/sim; cp $T/rtl/*.sv $d/rtl/; cp $T/sim/tb_core.cpp $T/sim/Makefile $d/sim/
  python3 - "$d/rtl/$file" "$old" "$new" <<'PY' || { echo "$name: pattern not found"; continue; }
import sys
p, old, new = sys.argv[1:4]
s = open(p).read()
if old not in s: sys.exit(1)
open(p, 'w').write(s.replace(old, new, 1))
PY
  ( cd $d/sim && make build_d/Vsh4_core > make.log 2>&1 ) || { echo "$name: build failed"; continue; }
  total=$((total+1))
  # run the tests against the mutated model
  mkdir -p $d/t
  if [ "$test" = rand ]; then
    out=$(cd $T && sed "s|\$T/sim/build_\$v|$d/sim/build_\$v|; s|for v in s d|for v in d|; s|WORK:-[^}]*|WORK:-$d/t|" tools/run_rand.sh > $d/run_rand.sh; chmod +x $d/run_rand.sh; T=$T bash -c ". $T/tools/env.sh; cd $T; sed -i 's|^T=.*|T=$T|' $d/run_rand.sh; $d/run_rand.sh 1 40 20" 2>&1 | grep -c MISMATCH)
  else
    out=$(cd $T && sed "s|\$T/sim/build_\$v|$d/sim/build_\$v|; s|for v in s d|for v in d|; s|WORK:-[^}]*|WORK:-$d/t|" tools/run_sys.sh > $d/run_sys.sh; chmod +x $d/run_sys.sh; sed -i "s|^T=.*|T=$T|" $d/run_sys.sh; $d/run_sys.sh tests/asm/sys1.S tests/asm/irq1.S tests/asm/irq2.S tests/asm/irq3.S 2>&1 | grep -c FAIL)
  fi
  if [ "$out" -gt 0 ]; then echo "$name: CAUGHT ($out failing runs)"; caught=$((caught+1)); else echo "$name: NOT CAUGHT"; fi
done < $T/tools/mutations.txt
echo "mutations caught: $caught / $total"
