#!/bin/bash
# gpu_abl.sh : the feature-cost ablations of docs/gpu-new.md (one seed each, tools/gpu_fit.sh, HE mode): each variant changes the shipping configuration of tools/gpu_cfg.env
#   by one parameter / macro; the ALM difference to base_he seed 1 is the cost of the feature. Waits for the machine (<= 8 quartus_fit).
T=$(cd "$(dirname "$0")/.." && pwd); . $T/tools/gpu_cfg.env
BASEP="$GPU_PARAMS"; BASEM="$GPU_MACROS"
var() { # tag "params" "macros"
  while [ $(pgrep -cx quartus_fit) -ge $((8 - ${GPU_NPAR:-1})) ]; do sleep 30; done
  ( GPU_PARAMS="$2" GPU_MACROS="$3" $T/tools/gpu_fit.sh "${GPU_ABLSEED:-1}" abl_$1 > /dev/null 2>&1 ) &
  sleep 20
}
var taf0      "${BASEP/TAF=64/TAF=0}" "$BASEM"
var nospill   "$BASEP" ""
var vfd256    "${BASEP/VFD=1024 VURG=768/VFD=256 VURG=64}" "$BASEM"
var modvol    "${BASEP/MODVOL=1\'b0/MODVOL=1\'b1}" "$BASEM"
var yuv3      "${BASEP/YUV=2/YUV=3}" "$BASEM"
var l2        "${BASEP/L=1/L=2}" "$BASEM"
var ispcopy   "$BASEP" "$BASEM ISP_HOLD"
var noauto    "$BASEP AUTOSORT=1'b0" "$BASEM"
FULLP="${BASEP/L=1/L=2}"; FULLP="${FULLP/MODVOL=1\'b0/MODVOL=1\'b1}"; FULLP="${FULLP/YUV=2/YUV=3}"
var nocuts    "$FULLP" "$BASEM NO_CUTS"
# experiments on a copy of the sources (GPU_SRC): dead shadow datapath of tsp_shade when MODVOL = 0 (in_shd tied to 0 at gpu_top)
varsrc() { # tag dir
  while [ $(pgrep -cx quartus_fit) -ge $((8 - ${GPU_NPAR:-1})) ]; do sleep 30; done
  ( GPU_SRC="$2" GPU_PARAMS="$BASEP" GPU_MACROS="$BASEM" $T/tools/gpu_fit.sh "${GPU_ABLSEED:-1}" abl_$1 > /dev/null 2>&1 ) &
  sleep 20
}
[ -d /tmp/pocket-dreamcast/exp_shd ] && varsrc shdoff /tmp/pocket-dreamcast/exp_shd
wait
