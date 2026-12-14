#!/bin/bash
# bu2_vqm.sh <out.vqm> [source dir, default rtl/bu2] : the register-harnessed bu2_core synthesized (quartus_map, SPEED, as the fit script does) and written as a mapped netlist (VQM); ~1 minute. Input of tools/bu2_lint.py.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
out=$(readlink -f $1); src=${2:-$T/rtl/bu2}
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/bu2vqm_$$; rm -rf $W; mkdir -p $W; cp $src/*.sv $W/; cd $W
export LM_LICENSE_FILE=${LM_LICENSE_FILE:-$HOME/LR-217485_License.dat}
Q=${QB:-$HOME/altera_std/quartus/bin}
python3 $T/tools/bu_wrap.py bu2_core bu2_core.sv bu2_core_top.sv || exit 1
{
  echo 'set_global_assignment -name FAMILY "Cyclone V"'; echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
  echo 'set_global_assignment -name TOP_LEVEL_ENTITY bu2_core_top'; echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
  echo 'set_global_assignment -name SDC_FILE p.sdc'; echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'; echo 'set_global_assignment -name SYNTH_PROTECT_SDC_CONSTRAINT ON'
  for f in *pkg.sv; do [ -f $f ] && echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
  for f in *.sv; do case $f in *pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
  python3 $T/tools/vpins.py bu2_core_top .
  echo 'set_global_assignment -name OPTIMIZATION_MODE "HIGH PERFORMANCE EFFORT"'; echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE SPEED'
  echo 'set_global_assignment -name AUTO_SHIFT_REGISTER_RECOGNITION OFF'
} > p.qsf
echo 'PROJECT_REVISION = "p"' > p.qpf; printf "create_clock -name clk -period 5.0 [get_ports clk]\n" > p.sdc
$Q/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head; exit 1; }
$Q/quartus_cdb p --vqm=$out > vqm.log 2>&1 || { grep Error vqm.log | head; exit 1; }
grep -h "Total logic elements\|Total combinational\|Total registers" syn.log | head -3
cd /; rm -rf $W
