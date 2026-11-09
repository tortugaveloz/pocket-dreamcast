#!/bin/bash
# qfit.sh <tag> <top> "<params>" <sdc> <seeds...> : snapshot rtl/ now (or use $SNAP), then run the fits one after the
# other (one Quartus at a time).  Results in $FITROOT/<tag>_s<seed>/summary.json.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
tag=$1; top=$2; params=$3; sdc=$4; shift 4
F=${FITROOT:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fit}
if [ -z "$SNAP" ]; then SNAP=$F/snap_$tag; mkdir -p "$SNAP"; cp $T/rtl/*.sv "$SNAP/"; fi
for s in "$@"; do RTL_DIR=$SNAP SDC=$T/quartus/$sdc $T/tools/fit.sh $tag $s $top "$params" balanced; done
