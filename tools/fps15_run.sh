#!/bin/bash
# fps15_run.sh <tag> "<plusargs>" [snapshots] : the what-if FPU (sim/soc build_wi, docs/fps15.md) or any Vsnap_top (BUILD=...) on JSR snapshots, CYCLES clocks each in parallel
#   logs in /tmp/fps15fpu/<tag>/snap<N>.log, the span / V-blank report at the end
cd "$(dirname "$0")/../sim/soc" || exit 1
TAG=$1; ARGS=$2; SNAPS=${3:-"5 9 13"}; BUILD=${BUILD:-build_wi}; CYCLES=${CYCLES:-25000000}
JSR=$HOME/dc-capture/jsr; SNAPDIR=$HOME/dc-capture/gfly/jsr1; OUT=/tmp/fps15fpu/$TAG
mkdir -p $OUT
for n in $SNAPS; do
  ./$BUILD/Vsnap_top $SNAPDIR/snap$n $JSR/t$n.rom +flash=$JSR/t$n.flash +disc=$JSR/jsr.dcimg +cycles=$CYCLES +every=10000000 +idle=8c227a,8c227b,8c225b $ARGS $EXTRA > $OUT/snap$n.log 2>&1 &
done
wait
python3 ../../tools/fps15_span.py $(for n in $SNAPS; do echo $OUT/snap$n.log; done)
python3 ../../tools/jsr_report.py $(for n in $SNAPS; do echo $OUT/snap$n.log; done) | tail -1
