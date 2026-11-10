#!/bin/bash
# gpu_mutate.sh [mutations-file] : inject a deliberate bug into a copy of rtl/gpu, rebuild the named sim/gpu target and
# check that its test notices. Each line of tools/gpu_mutations.txt:
#   name @@ file @@ old text @@ new text @@ make target @@ test command (run in the copy's sim/gpu; FAIL or a non-zero
#   exit status counts as caught; a test that runs into the 600 s limit is caught too, and says so); \n in the texts
#   is a line break
# A mutation that does not apply (its old text is not in the file any more) or does not build tests nothing: the last
# line names them, and the exit code is 0 only when every mutation of the file was run and caught.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${MUTROOT:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/gpumut}
mkdir -p $W
caught=0; total=0; skipped=""
while IFS= read -r line; do
  [ -z "$line" ] && continue
  case "$line" in \#*) continue ;; esac
  IFS=$'\x1f' read -r name file old new tgt cmd <<< "$(echo "$line" | sed 's/ @@ /\x1f/g')"
  d=$W/$name; rm -rf $d; mkdir -p $d/rtl/gpu $d/sim/gpu; cp $T/rtl/gpu/*.sv $d/rtl/gpu/; cp $T/sim/gpu/*.cpp $T/sim/gpu/*.h $T/sim/gpu/Makefile $d/sim/gpu/
  python3 - "$d/rtl/gpu/$file" "$old" "$new" <<'PY' || { echo "$name: pattern not found"; skipped="$skipped $name"; rm -rf $d; continue; }
import sys
p, old, new = sys.argv[1:4]
old = old.replace('\\n', '\n'); new = new.replace('\\n', '\n')
s = open(p).read()
if old not in s: sys.exit(1)
open(p, 'w').write(s.replace(old, new, 1))
PY
  ( cd $d/sim/gpu && make $tgt > make.log 2>&1 ) || { echo "$name: build failed"; skipped="$skipped $name"; rm -rf $d; continue; }
  total=$((total+1))
  out=$( cd $d/sim/gpu && timeout 600 bash -c "$cmd" 2>&1 ); st=$?
  if [ $st -eq 124 ]; then echo "$name: CAUGHT (the test did not end in 600 s)"; caught=$((caught+1))
  elif [ $st -ne 0 ] || echo "$out" | grep -q FAIL; then echo "$name: CAUGHT"; caught=$((caught+1)); else echo "$name: NOT CAUGHT"; fi
  rm -rf $d                                    # a copy with its build is about 100 MB: do not keep them
done < ${1:-$T/tools/gpu_mutations.txt}
ns=$(echo $skipped | wc -w)
if [ $ns = 0 ]; then echo "caught $caught of $total"; else echo "caught $caught of $total; $ns NOT RUN (pattern not found or build failed):$skipped"; fi
[ $caught = $total ] && [ $ns = 0 ]
