#!/bin/bash
# soc_mutate.sh [mutations-file] (SYS=1: dc_sys, tools/sys_mutations.txt, files relative to rtl/soc, ../mem/x.sv for rtl/mem) : inject a deliberate bug into a copy of rtl/soc, rebuild sim/soc (FIPR_SER = 1) and
# check that the smoke test notices (tests/soc/smoke.S on seeds 1..8: walker and tile accelerator, renders to a texture
# among them). Each line of tools/soc_mutations.txt:
#   name @@ file (in rtl/soc) @@ old text @@ new text ; \n in the texts is a line break
# A mutation that does not apply (its old text is not in the file any more) or does not build tests nothing: the last
# line names them, and the exit code is 0 only when every mutation of the file was run and caught.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${MUTROOT:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/socmut}
mkdir -p $W
( cd $W && $SH4-gcc -x assembler-with-cpp -c $T/tests/soc/smoke.S -o smoke.o -m4 -I$T/tests/asm && \
  $SH4-ld -Ttext=0x8C010000 -e _start -static smoke.o -o smoke.elf && $SH4-objcopy -O binary smoke.elf smoke.bin ) \
  || { echo "smoke.S: assemble failed"; exit 1; }
caught=0; total=0; skipped=""
while IFS= read -r line; do
  [ -z "$line" ] && continue
  case "$line" in \#*) continue ;; esac
  IFS=$'\x1f' read -r name file old new <<< "$(echo "$line" | sed 's/ @@ /\x1f/g')"
  d=$W/$name; rm -rf $d; mkdir -p $d/rtl/gpu $d/rtl/soc $d/rtl/aica $d/rtl/mem $d/sim/gpu $d/sim/soc $d/sim/mem
  cp $T/rtl/*.sv $d/rtl/; cp $T/rtl/gpu/*.sv $d/rtl/gpu/; cp $T/rtl/soc/*.sv $d/rtl/soc/; cp $T/rtl/aica/*.sv $d/rtl/aica/
  cp $T/rtl/mem/*.sv $d/rtl/mem/; cp $T/sim/mem/*.h $d/sim/mem/
  cp $T/sim/gpu/*.h $d/sim/gpu/; cp $T/sim/soc/tb_soc.cpp $T/sim/soc/Makefile $d/sim/soc/
  python3 - "$d/rtl/soc/$file" "$old" "$new" <<'PY' || { echo "$name: pattern not found"; skipped="$skipped $name"; rm -rf $d; continue; }
import sys
p, old, new = sys.argv[1:4]
old = old.replace('\\n', '\n'); new = new.replace('\\n', '\n')
s = open(p).read()
if old not in s: sys.exit(1)
open(p, 'w').write(s.replace(old, new, 1))
PY
  ( cd $d/sim/soc && make $([ -n "$SYS" ] && echo sys) FIPR_SER=1 > make.log 2>&1 ) || { echo "$name: build failed"; skipped="$skipped $name"; rm -rf $d; continue; }
  total=$((total+1)); hit=0
  for s in 1 2 3 4 5 6 7 8; do
    out=$( timeout 600 $d/sim/soc/$([ -n "$SYS" ] && echo build_sys_s1/Vdc_sys || echo build_s1/Vdc_top) $W/smoke.bin +seed=$s +tiles=8 2>&1 | tail -1 )
    echo "$out" | grep -q ': PASS' || { hit=1; break; }
  done
  if [ $hit = 1 ]; then echo "$name: CAUGHT (seed $s)"; caught=$((caught+1)); else echo "$name: NOT CAUGHT"; fi
  rm -rf $d
done < ${1:-$T/tools/$([ -n "$SYS" ] && echo sys_mutations.txt || echo soc_mutations.txt)}
ns=$(echo $skipped | wc -w)
if [ $ns = 0 ]; then echo "caught $caught of $total"; else echo "caught $caught of $total; $ns NOT RUN (pattern not found or build failed):$skipped"; fi
[ $caught = $total ] && [ $ns = 0 ]
