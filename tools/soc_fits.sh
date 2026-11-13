#!/bin/bash
# soc_fits.sh [seeds="1 2"] [par=4] : Quartus fits (5CEBA4F23C8, 100 MHz, balanced) of one snapshot of the tree:
#   C_dc_fpus  dc_top FIPR_SER=1, TA_INTERIM=0 (quartus/soc.sdc)       C_cpu_fpus  sh4_top FIPR_SER=1 OBS=0 (quartus/top.sdc)
#   C_dc_fpu   dc_top FIPR_SER=0                         C_cpu_fpu   sh4_top FIPR_SER=0 OBS=0
#   C_gpu      gpu_top (quartus/gpu.sdc)
# POCKET=1: only dc_pocket (dc_sys + the video memory on the PSRAMs + the SDRAM's pins; quartus/pocket.sdc). SYS=1: only dc_sys (the console around dc_top: SDRAM controller, ext routing, Maple...), FIPR_SER=1. ONLY_SER=1: no FIPR_SER=0 fits; NO_PARTS=1: only dc_top. The snapshot has rtl/aica too (dc_top's sound block).
# The standalone CPU and GPU fits of the same snapshot give the "sum of the parts". At most $par fits at once, and a new
# one starts only while the machine has more than 5 GB available (other agents run Quartus too).
# Results: $FITROOT/C_<config>_s<seed>/summary.json; table: tools/soc_table.py
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
seeds=${1:-"1 2"}; par=${2:-4}
F=${FITROOT:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/fitsoc}
export FITROOT=$F
SNAP=$F/snap; rm -rf $SNAP; mkdir -p $SNAP; cp $T/rtl/*.sv $T/rtl/gpu/*.sv $T/rtl/aica/*.sv $T/rtl/soc/*.sv $T/rtl/mem/*.sv $SNAP/
echo "snapshot $SNAP: $(cd $T && git rev-parse --short HEAD)$(cd $T && git diff --quiet -- rtl || echo '+dirty')" | tee $F/snapshot.txt
jobs=()
for s in $seeds; do
  [ -n "$POCKET" ] && jobs+=("C_pocket:dc_pocket:FIPR_SER=1 T_INIT=20000 $PARAMS_EXTRA:pocket.sdc:$s") && continue
  [ -n "$SYS" ] && jobs+=("C_sys:dc_sys:FIPR_SER=1 OBS=0 T_INIT=20000 $PARAMS_EXTRA:soc.sdc:$s") && continue
  jobs+=("C_dc_fpus:dc_top:FIPR_SER=1 OBS=0 TA_INTERIM=0 $PARAMS_EXTRA:soc.sdc:$s")
  [ -z "$ONLY_SER" ] && jobs+=("C_dc_fpu:dc_top:FIPR_SER=0 OBS=0 TA_INTERIM=0:soc.sdc:$s")
done
if [ -z "$NO_PARTS" ]; then for s in $seeds; do
  jobs+=("C_cpu_fpus:sh4_top:FPU=1 FIPR_SER=1 OBS=0:top.sdc:$s" "C_cpu_fpu:sh4_top:FPU=1 FIPR_SER=0 OBS=0:top.sdc:$s" "C_gpu:gpu_top::gpu.sdc:$s")
done; fi
run() {
  IFS=: read -r tag top params sdc s <<< "$1"
  while [ "$(free -g | awk '/^Mem:/ {print $7}')" -lt 5 ]; do sleep 30; done
  RTL_DIR=$SNAP SDC=$T/quartus/$sdc $T/tools/fit.sh $tag $s $top "$params" balanced
}
export -f run; export T SNAP
printf '%s\n' "${jobs[@]}" | xargs -P $par -I{} bash -c 'run "{}"'
python3 $T/tools/soc_table.py
