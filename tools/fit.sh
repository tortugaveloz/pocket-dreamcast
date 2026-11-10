#!/bin/bash
# fit.sh <tag> <seed> <top> <params> <mode> [files...]   standalone Quartus compile of one top level, 5CEBA4F23C8, 100 MHz.
#   params: "DUAL=1 FPU=0 ..."  (top-level generics)    mode: balanced | area | speed | aperf (aggressive performance)
#                                                       | techarea (balanced, synthesis technique: area)
#   EXTRA_QSF=<file>: extra .qsf lines for an experiment
# Work area: $FITROOT/<tag>_s<seed>/ ; prints a summary line when done.
set -e
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
tag=$1; seed=$2; top=$3; params=$4; mode=$5
D=${FITROOT:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/fit}/${tag}_s${seed}
rm -rf $D; mkdir -p $D/rtl; cp ${RTL_DIR:-$T/rtl}/*.sv $D/rtl/; cp ${SDC:-$T/quartus/core.sdc} $D/core.sdc; cd $D
{
  echo 'set_global_assignment -name FAMILY "Cyclone V"'
  echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
  echo "set_global_assignment -name TOP_LEVEL_ENTITY $top"
  echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
  echo 'set_global_assignment -name NUM_PARALLEL_PROCESSORS 2'
  echo 'set_global_assignment -name SDC_FILE core.sdc'
  # package first
  for f in rtl/*_pkg.sv; do [ -e $f ] && echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
  for f in rtl/*.sv; do case $f in *_pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
  python3 $T/tools/vpins.py $top rtl
  echo "set_global_assignment -name SEED $seed"
  for pv in $params; do echo "set_parameter -name ${pv%%=*} ${pv#*=}"; done
  case $mode in
    area) echo 'set_global_assignment -name OPTIMIZATION_MODE "AGGRESSIVE AREA"'
          echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE AREA'
          echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_COMBO_LOGIC_FOR_AREA ON'
          echo 'set_global_assignment -name MUX_RESTRUCTURE ON' ;;
    speed) echo 'set_global_assignment -name OPTIMIZATION_MODE "HIGH PERFORMANCE EFFORT"'
          echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE SPEED'
          echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_COMBO_LOGIC ON'
          echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_REGISTER_DUPLICATION ON'
          echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_REGISTER_RETIMING ON'
          echo 'set_global_assignment -name PLACEMENT_EFFORT_MULTIPLIER 3.0' ;;
    aperf) echo 'set_global_assignment -name OPTIMIZATION_MODE "AGGRESSIVE PERFORMANCE"' ;;
    techarea) echo 'set_global_assignment -name OPTIMIZATION_MODE "BALANCED"'
          echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE AREA' ;;
    *)    echo 'set_global_assignment -name OPTIMIZATION_MODE "BALANCED"' ;;
  esac
  echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
  echo "set_global_assignment -name FITTER_EFFORT \"${EFFORT:-STANDARD FIT}\""
  [ -n "$EXTRA_QSF" ] && cat "$EXTRA_QSF"             # an experiment's extra assignments (a file of .qsf lines)
} > p.qsf
echo 'PROJECT_REVISION = "p"' > p.qpf
Q=$QUARTUS_BIN
$Q/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5; echo "$tag s$seed: SYNTHESIS FAILED"; exit 1; }
$Q/quartus_fit p > fit.log 2>&1 || { grep "Error (" fit.log | head -5; echo "$tag s$seed: FIT FAILED"; exit 1; }
$Q/quartus_sta p > sta.log 2>&1 || true
python3 $T/tools/fit_summary.py $D $tag $seed
