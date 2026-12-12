#!/bin/bash
# bu_fit.sh <srcdir> <top> <period ns> <seed> [tag] [extra qsf] : fit the module <top> (all *.sv of <srcdir> + $BU_EXTRA files, packages first) alone, virtual pins,
#   Cyclone V 5CEBA4F23C8 -8, Quartus Standard, HIGH PERFORMANCE EFFORT. Prints ALMs / M10K / DSP, worst setup slack over all corners, slow-85C Fmax, min pulse width slack.
#   KEEP=1 keeps the run directory ($S/bu/<tag>_s<seed>) for tools/cpu_paths.sh; otherwise it is deleted.
src=$(cd $1 && pwd); top=$2; per=$3; seed=$4; tag=${5:-$top}; extra=$6
S=${DC_SCRATCH:-/tmp/pocket-dreamcast}
export LM_LICENSE_FILE=${LM_LICENSE_FILE:-$HOME/LR-217485_License.dat}
Q=${QB:-$HOME/altera_std/quartus/bin}
T=$(cd "$(dirname "$0")/.." && pwd)
D=$S/bu/${tag}_s$seed; rm -rf $D; mkdir -p $D; cd $D
cp $src/*.sv . ; for f in $BU_EXTRA; do cp $f .; done
{
  echo 'set_global_assignment -name FAMILY "Cyclone V"'
  echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
  echo "set_global_assignment -name TOP_LEVEL_ENTITY $top"
  echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
  echo 'set_global_assignment -name SDC_FILE p.sdc'
  echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
  echo 'set_global_assignment -name SYNTH_PROTECT_SDC_CONSTRAINT ON'
  for f in *pkg.sv; do [ -f $f ] && echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
  for f in *.sv; do case $f in *pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
  python3 $T/tools/vpins.py $top . 
  echo 'set_global_assignment -name OPTIMIZATION_MODE "HIGH PERFORMANCE EFFORT"'
  echo "set_global_assignment -name SEED $seed"
  echo 'set_global_assignment -name FITTER_EFFORT "STANDARD FIT"'
  echo 'set_global_assignment -name ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM'
  echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_COMBO_LOGIC ON'
  echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_REGISTER_DUPLICATION ON'
  echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_REGISTER_RETIMING ON'
  echo 'set_global_assignment -name FINAL_PLACEMENT_OPTIMIZATION ALWAYS'
  echo 'set_global_assignment -name TIMEQUEST_MULTICORNER_ANALYSIS ON'
} > p.qsf
echo 'PROJECT_REVISION = "p"' > p.qpf
printf "create_clock -name clk -period $per [get_ports clk]\nderive_clock_uncertainty\n" > p.sdc
[ -n "$extra" ] && cat $extra >> p.qsf
$Q/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5; echo "$tag s$seed MAP FAILED"; exit 1; }
$Q/quartus_fit p > fit.log 2>&1 || { grep "Error (" fit.log | head -3; echo "$tag s$seed FIT FAILED"; exit 1; }
$Q/quartus_sta p > sta.log 2>&1
alm=$(grep -h "Logic utilization" out/p.fit.summary | sed 's/.*: *//; s/ .*//')
m10=$(grep -h "Total RAM Blocks" out/p.fit.summary | sed 's/.*: *//; s/ .*//'); dsp=$(grep -h "Total DSP Blocks" out/p.fit.summary | sed 's/.*: *//; s/ .*//')
w=$(grep -hi "worst-case setup slack" sta.log | grep -oE -- "-?[0-9]+\.[0-9]+$" | sort -g | head -1)
mp=$(grep -hi "worst-case minimum pulse width slack" sta.log | grep -oE -- "-?[0-9]+\.[0-9]+$" | sort -g | head -1)
fm=$(grep -A6 "Slow 1100mV 85C Model Fmax Summary" sta.log | grep -oE "[0-9.]+ MHz" | head -1)
echo "$tag s$seed T=$per: ALM $alm M10K $m10 DSP $dsp  worst setup $w  pulsewidth $mp  Fmax(85C) $fm"  | tee -a $S/bu/results.txt
[ -n "$KEEP" ] || { cd /; rm -rf $D; }
