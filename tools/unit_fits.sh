#!/bin/bash
# unit_fits.sh : the blocks of docs/area.md compiled alone (clock only, virtual pins), seeds 1-3, balanced.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
cd $T
F=${FITROOT:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fit}
export SDC=$T/quartus/clk_only.sdc
mkdir -p $F/snap_U; rm -f $F/snap_U/*.sv; cp $T/rtl/*.sv $F/snap_U/; export RTL_DIR=$F/snap_U
jobs=()
for s in 1 2 3; do
  for u in "fma:sh4_fpu_fma:" "divsqrt:sh4_fpu_divsqrt:" "misc:sh4_fpu_misc:" "dot:sh4_fpu_dot:" "mul:sh4_mul:" "dcache:sh4_dcache:" "icache:sh4_icache:" "fpu:sh4_fpu:FIPR_SER=0" "fpus:sh4_fpu:FIPR_SER=1"; do
    jobs+=("$s ${u}")
  done
done
run2() { s=${1%% *}; rest=${1#* }; IFS=: read -r name top par <<< "$rest"; $T/tools/fit.sh U_${name} $s $top "$par" balanced > /dev/null 2>&1; }
export -f run2; export T SDC RTL_DIR
printf '%s\n' "${jobs[@]}" | xargs -P ${PAR:-3} -I{} bash -c 'run2 "{}"'
