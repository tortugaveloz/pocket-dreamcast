#!/bin/bash
# gpun_fits.sh <tag> [number of seeds, default 16] [first seed, default 1] : tools/gpu_fit.sh in batches of $GPU_BATCH (default 8) seeds on a snapshot of the sources, then one summary
#   (same env as gpu_fit.sh; GPU_OVERLAY=1: fit rtl/gpu with rtl/gpun's files laid over it). Waits while more than $GPU_MAXFIT (default 8) quartus_fit processes of the machine are running.
tag=$1; n=${2:-16}; s0=${3:-1}
T=$(cd "$(dirname "$0")/.." && pwd)
SNAP=${DC_SCRATCH:-/tmp/pocket-dreamcast}/gpun/snap_$tag; rm -rf $SNAP; mkdir -p $SNAP; cp ${GPU_FROM:-$T/rtl/gpu}/*.sv $SNAP/; cp ${GPU_FROM:-$T/rtl/gpu}/*.svh $SNAP/ 2>/dev/null
[ -n "$GPU_OVERLAY" ] && cp $T/rtl/gpun/*.sv $SNAP/      # GPU_OVERLAY=1: the new modules of rtl/gpun replace the files of the same name (a slice is a drop-in) and add their own
export GPU_SRC=$SNAP
B=${GPU_BATCH:-8}
for ((b=0; b<n; b+=B)); do
  seeds=""; for ((k=b; k<b+B && k<n; k++)); do seeds="$seeds $((s0+k))"; done
  while [ $(pgrep -cx quartus_fit) -gt $(( ${GPU_MAXFIT:-8} - B )) ]; do sleep 60; done
  $T/tools/gpu_fit.sh "$seeds" ${tag}_b$((b/B)) ${GPU_PERIOD:-10.0} > /dev/null 2>&1
done
$T/tools/gpu_summary.sh $tag
