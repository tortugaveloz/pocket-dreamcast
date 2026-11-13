#!/bin/bash
# mem_mutate.sh [mutations-file] : inject a deliberate bug into a copy of rtl/mem, rebuild the bench and check that it
# notices. Each line of tools/mem_mutations.txt:
#   name @@ file @@ old text @@ new text @@ make target @@ test command (run in the copy's sim/mem; FAIL or a non-zero
#   exit status counts as caught)
# The last line names the mutations that did not apply or build; the exit code is 0 only when all were run and caught.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${MUTROOT:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/memmut}
mkdir -p $W
caught=0; total=0; skipped=""
while IFS= read -r line; do
  [ -z "$line" ] && continue
  case "$line" in \#*) continue ;; esac
  IFS=$'\x1f' read -r name file old new tgt cmd <<< "$(echo "$line" | sed 's/ @@ /\x1f/g')"
  d=$W/$name; rm -rf $d; mkdir -p $d/rtl/mem $d/rtl/soc $d/sim/mem; cp $T/rtl/mem/*.sv $d/rtl/mem/; cp $T/rtl/soc/*.sv $d/rtl/soc/; cp $T/sim/mem/*.cpp $T/sim/mem/*.sv $T/sim/mem/*.h $T/sim/mem/Makefile $d/sim/mem/ 2>/dev/null
  python3 - "$d/rtl/mem/$file" "$old" "$new" <<'PY' || { echo "$name: pattern not found"; skipped="$skipped $name"; rm -rf $d; continue; }
import sys
p, old, new = sys.argv[1:4]
old = old.replace('\\n', '\n'); new = new.replace('\\n', '\n')
s = open(p).read()
if s.count(old) < 1: sys.exit(1)
open(p, 'w').write(s.replace(old, new, 1))
PY
  ( cd $d/sim/mem && make $tgt > make.log 2>&1 ) || { echo "$name: build failed"; skipped="$skipped $name"; rm -rf $d; continue; }
  total=$((total+1))
  out=$( cd $d/sim/mem && timeout 600 bash -c "$cmd" 2>&1 ); st=$?
  if [ $st -eq 124 ]; then echo "$name: CAUGHT (the test did not end in 600 s)"; caught=$((caught+1))
  elif [ $st -ne 0 ] || echo "$out" | grep -q FAIL; then echo "$name: CAUGHT"; caught=$((caught+1)); else echo "$name: NOT CAUGHT"; fi
  rm -rf $d
done < ${1:-$T/tools/mem_mutations.txt}
ns=$(echo $skipped | wc -w)
if [ $ns = 0 ]; then echo "caught $caught of $total"; else echo "caught $caught of $total; $ns NOT RUN (pattern not found or build failed):$skipped"; fi
[ $caught = $total ] && [ $ns = 0 ]
