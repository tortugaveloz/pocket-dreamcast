#!/bin/bash
# arm_mutate.sh [mutations-file] : inject a deliberate bug into a copy of rtl/aica, rebuild the ARM testbench and check
# that its tests notice. Each line of tools/arm_mutations.txt:
#   name @@ file @@ old text @@ new text @@ test       \n in the texts is a line break
#   test = rand: random programs against the simulator (tools/run_arm.sh, seeds 1-10, both kinds, both memory timings)
#          sys:  the directed tests (tools/run_arm_sys.sh)       dec: the decoder against the disassembler (tools/arm_check_decode.py)
#          chan: the channels against the model (tools/run_chan.sh, seeds 1-10), for tools/chan_mutations.txt
#          reg:  the registers against the model and the directed sequence (tools/run_reg.sh, seeds 1-10), for
#                tools/reg_mutations.txt
#          dsp:  the effects DSP against the model and the directed program (tools/run_dsp.sh, seeds 1-10), for
#                tools/dsp_mutations.txt
#          mix:  the output mixer against the model and the directed mixes (tools/run_mix.sh, seeds 1-10), for
#                tools/mix_mutations.txt
#          top:  the whole sound block against the three models, its CPUs' program and reads (tools/run_top.sh, seeds
#                1-10), for tools/top_mutations.txt
# A mutation that does not apply (its old text is not in the file any more) or does not build tests nothing: the last
# line names them, and the exit code is 0 only when every mutation of the file was run and caught.
# JOBS (default 8) mutations run at a time.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${MUTROOT:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/armmut}
mkdir -p $W/res
one() {
  local line=$1 name file old new test d tgt out
  IFS=$'\x1f' read -r name file old new test <<< "$(echo "$line" | sed 's/ @@ /\x1f/g')"
  d=$W/$name; rm -rf $d; mkdir -p $d/rtl/aica $d/sim/aica $d/t; cp $T/rtl/aica/*.sv $d/rtl/aica/; cp $T/sim/aica/*.cpp $T/sim/aica/*.h $T/sim/aica/Makefile $d/sim/aica/
  python3 - "$d/rtl/aica/$file" "$old" "$new" <<'PY' || { echo "$name: pattern not found"; rm -rf $d; return; }
import sys
p, old, new = sys.argv[1:4]
old = old.replace('\\n', '\n'); new = new.replace('\\n', '\n')
s = open(p).read()
if old not in s: sys.exit(1)
open(p, 'w').write(s.replace(old, new, 1))
PY
  tgt=arm; [ "$test" = dec ] && tgt=armdec; [ "$test" = chan ] && tgt=chan; [ "$test" = reg ] && tgt=reg; [ "$test" = dsp ] && tgt=dsp; [ "$test" = mix ] && tgt=mix; [ "$test" = top ] && tgt=top
  ( cd $d/sim/aica && make $tgt > make.log 2>&1 ) || { echo "$name: build failed"; rm -rf $d; return; }
  export WORK=$d/t SIM=$d/sim/aica/build_arm/Varm7_core
  case $test in
    rand) out=$(cd $T && timeout 900 tools/run_arm.sh 1 10 300 +maxcyc=3000000 2>&1 | grep -c -E "MISMATCH|differ|failed") ;;
    sys)  out=$(cd $T && timeout 900 tools/run_arm_sys.sh 2>&1 | grep -c FAIL) ;;
    dec)  out=$(cd $T && ARMDEC=$d/sim/aica/build_armdec/Varm7_dec python3 tools/arm_check_decode.py 2>&1 | grep -c "ARM DECODE FAIL") ;;
    chan) out=$(cd $T && SIM=$d/sim/aica/build_chan/Vaica_chan timeout 900 tools/run_chan.sh 1 10 3000 2>&1 | grep -c -E "DIFFERENCE|no sample") ;;
    reg)  out=$(cd $T && SIM=$d/sim/aica/build_reg/Vaica_reg timeout 900 tools/run_reg.sh 1 10 2>&1 | grep -c -E "DIFFERENCE|FAIL") ;;
    dsp)  out=$(cd $T && SIM=$d/sim/aica/build_dsp/Vaica_dsp timeout 900 tools/run_dsp.sh 1 10 2>&1 | grep -c -E "DIFFERENCE|FAIL") ;;
    mix)  out=$(cd $T && SIM=$d/sim/aica/build_mix/Vaica_mix timeout 900 tools/run_mix.sh 1 10 2>&1 | grep -c -E "DIFFERENCE|FAIL") ;;
    top)  out=$(cd $T && SIM=$d/sim/aica/build_top/Vaica_top timeout 900 tools/run_top.sh 1 10 2>&1 | grep -c -E "DIFFERENCE|FAIL") ;;
    *)    out=0 ;;
  esac
  if [ "$out" -gt 0 ]; then echo "$name: CAUGHT ($out)"; else echo "$name: NOT CAUGHT"; fi
  rm -rf $d
}
n=0
while IFS= read -r line; do
  [ -z "$line" ] && continue
  case "$line" in \#*) continue ;; esac
  n=$((n+1))
  one "$line" > $W/res/$(printf %03d $n) 2>&1 &
  while [ $(jobs -rp | wc -l) -ge ${JOBS:-8} ]; do wait -n; done
done < ${1:-$T/tools/arm_mutations.txt}
wait
cat $W/res/*
caught=$(cat $W/res/* | grep -c ": CAUGHT"); total=$(cat $W/res/* | grep -c -E ": (NOT )?CAUGHT")
skipped=$(cat $W/res/* | sed -n -E 's/^(.*): (pattern not found|build failed)$/\1/p' | tr '\n' ' ')
ns=$(echo $skipped | wc -w)
rm -rf $W/res
if [ $ns = 0 ]; then echo "caught $caught of $total"; else echo "caught $caught of $total; $ns NOT RUN (pattern not found or build failed): $skipped"; fi
[ $caught = $total ] && [ $ns = 0 ]
