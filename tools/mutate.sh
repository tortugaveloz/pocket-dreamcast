#!/bin/bash
# mutate.sh [mutations-file] : inject a deliberate bug into a copy of the RTL, rebuild, and check that the tests notice.
#   Each line of tools/mutations.txt:  name @@ file @@ old text @@ new text @@ test      test = rand | sys | fp | fpd | cache | cacherand
#   cacherand: random integer programs on core + caches (+cache, with latencies);
#   unit: the FPU unit tests of the file's unit (tools/test_fpu.py);  rand: random integer programs vs the ISS (seeds 1-40, with waits);  sys: self-checking system tests;
#   fp: random FP programs vs qemu;  cache: the cache test on the core + caches build.
# A mutation that does not apply (its old text is not in the file any more) or does not build tests nothing: the last
# line names them, and the exit code is 0 only when every mutation of the file was run and caught.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${MUTROOT:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/sh4mut}
mkdir -p $W
caught=0; total=0; skipped=""
while IFS='@' read -r name _ file _ old _ new _ test; do
  [ -z "$name" ] && continue
  name=$(echo $name); file=$(echo $file); old=$(echo "$old" | sed 's/^ *//; s/ *$//'); new=$(echo "$new" | sed 's/^ *//; s/ *$//'); test=$(echo $test)
  d=$W/$name; rm -rf $d; mkdir -p $d/rtl $d/sim $d/t; cp $T/rtl/*.sv $d/rtl/; cp $T/sim/*.cpp $T/sim/Makefile $d/sim/
  python3 - "$d/rtl/$file" "$old" "$new" <<'PY' || { echo "$name: pattern not found"; skipped="$skipped $name"; continue; }
import sys
p, old, new = sys.argv[1:4]
s = open(p).read()
if old not in s: sys.exit(1)
open(p, 'w').write(s.replace(old, new, 1))
PY
  tgt=build_s/Vsh4_core; { [ "$test" = cache ] || [ "$test" = cacherand ]; } && tgt=build_t/Vsh4_top
  unit=${file#sh4_fpu_}; unit=${unit%.sv}
  if [ "$test" = unit ]; then mkdir -p $d/sim/fpu; cp $T/sim/fpu/* $d/sim/fpu/ 2>/dev/null; sed -i 's|\.\./\.\./rtl|'$d'/rtl|g' $d/sim/fpu/Makefile
    ( cd $d/sim/fpu && make build_$unit/VTOP > make.log 2>&1 ) || { echo "$name: build failed"; skipped="$skipped $name"; continue; }
  else
    ( cd $d/sim && make $tgt > make.log 2>&1 ) || { echo "$name: build failed"; skipped="$skipped $name"; continue; }
  fi
  total=$((total+1))
  export SIM=$d/sim/$tgt WORK=$d/t
  case $test in
    rand)  out=$(cd $T && tools/run_rand.sh 1 40 20 +dwait=30 +ilat=2 2>&1 | grep -c "MISMATCH") ;;
    fp)    out=$(cd $T && tools/run_fp.sh 1 30 60 2>&1 | grep -c "MISMATCH") ;;
    fpd)   out=$(cd $T && OLDSIM=${FPD_REF:?set FPD_REF to the reference build of the unchanged FPU} FPMIX=qf tools/diff_fp.sh 1 40 80 2>&1 | grep -c "DIFFERENT") ;;   # (overlapped FPU: results identical to the reference build, timing may differ)
    cache) out=$(cd $T && tools/run_sys.sh $(grep -l "TBARGS: +cache" tests/asm/*.S) 2>&1 | grep -c "FAIL") ;;
    cacherand) out=$(cd $T && tools/run_rand.sh 2001 2100 30 +cache +dwait=30 +ilat=3 2>&1 | grep -c "MISMATCH") ;;
    unit)  out=$(cd $T && FPU_SIM_ROOT=$d python3 tools/test_fpu.py $unit 20000 2>&1 | grep -c "MISMATCH") ;;
    *)     out=$(cd $T && tools/run_sys.sh $(grep -L 'TBARGS: +cache' tests/asm/*.S) 2>&1 | grep -c FAIL) ;;
  esac
  unset SIM WORK
  if [ "$out" -gt 0 ]; then echo "$name: CAUGHT ($out failing runs)"; caught=$((caught+1)); else echo "$name: NOT CAUGHT"; fi
done < ${1:-$T/tools/mutations.txt}
ns=$(echo $skipped | wc -w)
if [ $ns = 0 ]; then echo "mutations caught: $caught / $total"; else echo "mutations caught: $caught / $total; $ns NOT RUN (pattern not found or build failed):$skipped"; fi
[ $caught = $total ] && [ $ns = 0 ]
