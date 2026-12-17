#!/bin/bash
# fp_stress.sh <first> <last> [nops] : the shipping CPU (sim/build_t1) against sim/build_xv (core + caches, XDEF of the experiment) on random FP programs of the four mixes and three
#   memory behaviours, byte for byte (tools/diff_fp.sh), and the interrupt test (tools/irq_fp.sh). Prints one line per mix / memory behaviour and 'FP STRESS PASS' / 'FAIL'.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
export FIPR_SER=1
rc=0
W=${WORK:-/tmp/pocket-dreamcast/fpstress_$$}
for mix in "" q p v; do
  for a in "+cache +dwait=20 +ilat=2" "+cache +dwait=8 +ilat=1" "+dwait=0"; do
    r=$(FPMIX=$mix OLDSIM=$T/sim/build_t1/Vsh4_top SIM=${XSIM:-$T/sim/build_xv/Vsh4_top} WORK=$W/m_${mix}_$(echo $a | tr -d ' +=') $T/tools/diff_fp.sh $1 $2 ${3:-80} $a 2>&1 | tail -2)
    echo "mix='$mix' $a: $r" | head -c 300; echo
    echo "$r" | grep -q identical || rc=1
  done
done
r=$(SIM=${XSIM:-$T/sim/build_xv/Vsh4_top} WORK=$W/irq $T/tools/irq_fp.sh $1 $((($2-$1)/2+$1)) ${3:-80} +cache +dwait=20 +ilat=2 2>&1 | tail -1); echo "irq: $r"; echo "$r" | grep -q 'changes nothing' || rc=1
[ $rc = 0 ] && echo "FP STRESS PASS" || echo "FP STRESS FAIL"
exit $rc
