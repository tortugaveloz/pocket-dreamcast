#!/bin/bash
# gpu_src_abl.sh <prefix> <name...> : one-seed HE fits (shipping configuration) of /tmp/pocket-dreamcast/abl_<prefix>_<name>/ (sources of an ablation), tags abl_<prefix>_<name>; waits while 8 quartus_fit run.
T=$(cd "$(dirname "$0")/.." && pwd); . $T/tools/gpu_cfg.env; p=$1; shift
for n in "$@"; do
  while [ $(pgrep -cx quartus_fit) -ge 8 ]; do sleep 30; done
  ( GPU_SRC=/tmp/pocket-dreamcast/abl_${p}_$n $T/tools/gpu_fit.sh 1 abl_${p}_$n > /dev/null 2>&1 ) &
  sleep 25
done
wait
