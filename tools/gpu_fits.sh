#!/bin/bash
# gpu_fits.sh <top> "<params>" <label> [seeds="1 2"] [modes="balanced"] : standalone fits of a GPU block (rtl/gpu), 100 MHz,
#   quartus/gpu.sdc, two jobs at a time at most (the machine is shared). Results: $FITROOT/G_<label>_<mode>_s<seed>/summary.json
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
top=$1; params=$2; label=$3; seeds=${4:-1 2}; modes=${5:-balanced}
F=${FITROOT:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fitgpu}
export FITROOT=$F
mkdir -p $F/snap_G_${label}; rm -f $F/snap_G_${label}/*.sv; cp $T/rtl/gpu/*.sv $F/snap_G_${label}/
export RTL_DIR=$F/snap_G_${label} SDC=$T/quartus/gpu.sdc
jobs=(); for mode in $modes; do for seed in $seeds; do jobs+=("$mode $seed"); done; done
run() { set -- $1; $T/tools/fit.sh G_${label}_$1 $2 $top "$params" $1; }
export -f run; export T label top params
printf '%s\n' "${jobs[@]}" | xargs -P ${PAR:-2} -I{} bash -c 'run "{}"'
