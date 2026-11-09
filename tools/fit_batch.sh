#!/bin/bash
# fit_batch.sh <stage> <top> "<params>" <label> [parallel=3] : seeds 1 2 3 x {balanced, area} for one configuration.
#   Results: $FITROOT/<stage>_<label>_<mode>_s<seed>/summary.json ; all are listed by tools/fit_table.py
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
stage=$1; top=$2; params=$3; label=$4; par=${5:-3}
# the sources are snapshotted once, so that edits during the batch cannot reach a later job
F=${FITROOT:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fit}
mkdir -p $F/snap_${stage}_${label}; rm -f $F/snap_${stage}_${label}/*.sv; cp $T/rtl/*.sv $F/snap_${stage}_${label}/
export RTL_DIR=$F/snap_${stage}_${label}
jobs=()
for mode in ${MODES:-balanced area}; do for seed in 1 2 3; do jobs+=("$mode $seed"); done; done
run() { set -- $1; $T/tools/fit.sh ${stage}_${label}_$1 $2 $top "$params" $1 > /dev/null 2>&1; }
export -f run; export T stage label top params RTL_DIR
printf '%s\n' "${jobs[@]}" | xargs -P $par -I{} bash -c 'run "{}"'
