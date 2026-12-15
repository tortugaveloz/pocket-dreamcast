#!/bin/bash
# gpu_blocks.sh [seeds="1 2"] : each block of the shipping GPU alone in the harness (tools/gpu_fit.sh, GPU_TOP=<block>, HE, 10 ns): ALM / M10K / DSP and the block's own critical path; tags blk_<block>.
#   Ports of the block are registered by the wrapper (the numbers include them: compare blocks with themselves). Waits for the machine.
T=$(cd "$(dirname "$0")/.." && pwd); seeds=${1:-"1 2"}
blk() { # block "params" macros
  while [ $(pgrep -cx quartus_fit) -gt $((8 - $(echo $seeds | wc -w))) ]; do sleep 30; done
  ( GPU_TOP=$1 GPU_PARAMS="$2" GPU_MACROS="$3" GPU_UNUSED="" $T/tools/gpu_fit.sh "$seeds" blk_$1 > /dev/null 2>&1 ) &
  sleep 30
}
blk gpu_ta     "MODVOL=1'b0"                    "TA_SPILL"
blk isp_tile   "L=1 AUTOSORT=1'b1 MODVOL=1'b0"  ""
blk tsp_front  "YUV=2"                          ""
blk tsp_shade  "HOLD=1'b0"                      ""
blk gpu_olw    "MODVOL=1'b0"                    ""
wait
