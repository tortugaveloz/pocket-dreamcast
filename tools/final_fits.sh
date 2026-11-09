#!/bin/bash
# final_fits.sh [seeds] [parallel] : the configurations of docs/area.md, balanced, on one snapshot of rtl/ (taken now).
#   X_F_nofpu   integer core alone                     sh4_core FPU=0              quartus/core.sdc
#   X_F_fpu     core + FPU, parallel dot unit          sh4_core FPU=1 FIPR_SER=0
#   X_F_fpus    core + FPU, FIPR / FTRV on the FMA     sh4_core FPU=1 FIPR_SER=1
#   X_T_nofpu   core + caches (integer side)           sh4_top  FPU=0 OBS=0        quartus/top.sdc
#   X_T_fpu     core + FPU + caches (the CPU)          sh4_top  FPU=1 FIPR_SER=0 OBS=0
#   X_T_fpus    the same with FIPR / FTRV on the FMA   sh4_top  FPU=1 FIPR_SER=1 OBS=0
# OBS=0 drops the testbench observation outputs (retire count, PCs) of sh4_top; the bus ports stay virtual pins.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
seeds=${1:-"1 2 3"}; par=${2:-4}
F=${FITROOT:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fit}
SNAP=$F/snap_final_$(date +%H%M%S); mkdir -p "$SNAP"; cp $T/rtl/*.sv "$SNAP/"
echo "snapshot $SNAP ($(cd $T && git rev-parse --short HEAD)$(cd $T && git diff --quiet -- rtl || echo '+dirty'))"
jobs=()
for s in $seeds; do
  jobs+=("X_F_nofpu:sh4_core:FPU=0:core.sdc:$s" "X_F_fpu:sh4_core:FPU=1 FIPR_SER=0:core.sdc:$s" "X_F_fpus:sh4_core:FPU=1 FIPR_SER=1:core.sdc:$s"
         "X_T_nofpu:sh4_top:FPU=0 OBS=0:top.sdc:$s" "X_T_fpu:sh4_top:FPU=1 FIPR_SER=0 OBS=0:top.sdc:$s" "X_T_fpus:sh4_top:FPU=1 FIPR_SER=1 OBS=0:top.sdc:$s")
done
run() { IFS=: read -r tag top params sdc s <<< "$1"; RTL_DIR=$SNAP SDC=$T/quartus/$sdc $T/tools/fit.sh $tag $s $top "$params" balanced; }
export -f run; export T SNAP
printf '%s\n' "${jobs[@]}" | xargs -P $par -I{} bash -c 'run "{}"'
python3 $T/tools/fit_table.py X_F_
python3 $T/tools/fit_table.py X_T_
