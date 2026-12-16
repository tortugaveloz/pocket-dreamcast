#!/bin/bash
# socf_fit.sh <tag> <seed>... : the "SoC flow" harness (docs/soc200.md section 9, 10): the CPU behind dc_cpu2x (the SoC crossing; both clocks as ports: `clk` 10 ns, `clk2` SOCF_CLK2_NS, default 6.667)
#   edges together) fitted ALONE with the settings of the whole-SoC fit (pocket/project/dreamcast.qsf + tools/soc200.env + the router options of tools/gpusoc_sweep.sh: BALANCED, area technique
#   for what is not the CPU netlist, no physical synthesis, OPTIMIZE_HOLD_TIMING ALL PATHS, ROUTER MAXIMUM x3.0) instead of the CPU campaign's (tools/bu2_fit.sh: HIGH PERFORMANCE, speed, physical synthesis).
#   The CPU is the mapped netlist of tools/cpu200_vqm.sh ($CPU_VQM, as in the SoC) or, without it, the RTL of this tree (speed technique).  Every dc_cpu2x port is behind / in front of a register of clk.
#   Env: CPU_VQM, SOCF_JOBS (parallel seeds, default 8), SOCF_FILL=<n> (dummy filler logic, section 9: n ALM of registers / LUT chains in a separate hierarchy), NPROC (default 2),
#        SOCF_OUT (summaries, default study/socf), DC_SCRATCH, SOCF_KEEP=1 (keep work areas), SOCF_SRC=<dir with rtl/>, SOCF_QSF=<file with extra qsf lines>, SOCF_HOLD (default "ALL PATHS").
#   Per seed a line in $SOCF_OUT/<tag>/summary.txt:  seed ALM regs M10K | setup of the pairs 200->200 200->100 100->200 (slow 85 C / 0 C) | worst setup of all 16 analyses | hold | pulse.
T=$(cd "$(dirname "$0")/.." && pwd); R=${SOCF_SRC:-$T}
. "$T/tools/env.sh"
tag=$1; shift
S=${DC_SCRATCH:-/tmp/pocket-dreamcast}/socf; OUT=${SOCF_OUT:-$T/study/socf}/$tag; mkdir -p $S $OUT
Q=${QB:-$QUARTUS_BIN}
SRC=$S/src_$tag; rm -rf $SRC; mkdir -p $SRC
if [ -n "$CPU_VQM" ]; then
  cp $CPU_VQM $SRC/sh4_cpu.vqm; mkdir -p $SRC/cpu_mif; cp $(dirname $CPU_VQM)/cpu_mif/* $SRC/cpu_mif/ 2>/dev/null
  cp $R/rtl/soc/dc_cpu2x.sv $R/rtl/soc/dc_xfifo.sv $SRC/
else
  cp $R/rtl/bu2/*.sv $R/rtl/bu2/*.svh $R/rtl/fp2/*.sv $R/rtl/fp2/*.svh $R/rtl/sh4_pkg.sv $R/rtl/sh4_fp_pkg.sv $R/rtl/sh4_fpu_trigrom.sv $R/rtl/soc/dc_cpu2x.sv $R/rtl/soc/dc_xfifo.sv $SRC/ 2>/dev/null
fi
BU_CLOCKS="clk clk2" python3 $T/tools/bu_wrap.py dc_cpu2x $SRC/dc_cpu2x.sv $SRC/dc_cpu2x_top.sv || exit 1
if [ -n "$SOCF_FILL" ]; then python3 $T/tools/socf_fill.py $SOCF_FILL > $SRC/socf_fill.sv; python3 - $SRC <<'EOF'
import sys,re
d=sys.argv[1]; p=d+'/dc_cpu2x_top.sv'; s=open(p).read()
# the filler: its own register chains clocked by clk2, observed through one output so that nothing is removed
i=s.index(');\n'); s=s[:i]+',\n  output logic fill_o'+s[i:]
s=s.replace('endmodule','  socf_fill u_fill (.clk(clk2), .clk100(clk), .seed_i(r_irq_code), .o(fill_o));\nendmodule',1)
open(p,'w').write(s)
EOF
fi
one() {
  seed=$1; D=$S/${tag}_s$seed; rm -rf $D; mkdir -p $D; cd $D; cp -r $SRC/* .
  {
    echo 'set_global_assignment -name FAMILY "Cyclone V"'; echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
    echo 'set_global_assignment -name TOP_LEVEL_ENTITY dc_cpu2x_top'; echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
    echo 'set_global_assignment -name SDC_FILE p.sdc'; echo 'set_global_assignment -name SYNTH_PROTECT_SDC_CONSTRAINT ON'
    echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
    if [ -n "$CPU_VQM" ]; then echo 'set_global_assignment -name VERILOG_MACRO "CPU_VQM=1"'; echo 'set_global_assignment -name VQM_FILE sh4_cpu.vqm'; else echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE SPEED'; fi
    for f in *pkg.sv; do [ -f $f ] && echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
    for f in *.sv; do case $f in *pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
    python3 $T/tools/vpins.py dc_cpu2x_top .
    echo "set_global_assignment -name SEED $seed"
    echo 'set_global_assignment -name ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM'; echo 'set_global_assignment -name ROUTER_EFFORT_MULTIPLIER 3.0'
    echo 'set_global_assignment -name TIMEQUEST_MULTICORNER_ANALYSIS ON'; echo "set_global_assignment -name OPTIMIZE_HOLD_TIMING \"${SOCF_HOLD:-ALL PATHS}\""
    echo "set_global_assignment -name NUM_PARALLEL_PROCESSORS ${NPROC:-2}"
    [ -z "$CPU_VQM" ] || echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE AREA'
  } > p.qsf
  [ -n "$SOCF_QSF" ] && cat $SOCF_QSF >> p.qsf
  echo 'PROJECT_REVISION = "p"' > p.qpf
  { echo "create_clock -name clk -period 10.0 [get_ports clk]"; echo "create_clock -name clk2 -period ${SOCF_CLK2_NS:-6.667} [get_ports clk2]"; echo "derive_clock_uncertainty"
    echo 'set cpu200_clks {clk2}'; sed -n '/crossing begin/,/crossing end/p' $R/pocket/target/core_constraints.sdc; } > p.sdc
  $Q/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5 > $OUT/s$seed.err; echo "$tag s$seed MAP FAILED"; return; }
  $Q/quartus_fit p $SOCF_FITOPT > fit.log 2>&1 || { grep "Error (" fit.log | head -3 > $OUT/s$seed.err; echo "$tag s$seed FIT FAILED"; return; }
  $Q/quartus_sta p > sta.log 2>&1
  $Q/quartus_sta -t $T/tools/socf_ends.tcl > ends.log 2>&1
  alm=$(grep -h "Logic utilization" out/p.fit.summary | sed 's/.*: *//; s/ .*//'); regs=$(grep -h "Total registers" out/p.fit.summary | sed 's/.*: *//')
  m10=$(grep -h "Total RAM Blocks" out/p.fit.summary | sed 's/.*: *//; s/ .*//')
  python3 $T/tools/socf_sum.py $seed "$alm" "$regs" "$m10" sta.log pairs.txt >> $OUT/summary.txt
  tail -1 $OUT/summary.txt
  cp pairs.txt $OUT/pairs_s$seed.txt; gzip -c full150_slow0.txt > $OUT/full150_s$seed.txt.gz 2>/dev/null; cp ends_slow0.txt $OUT/ends0_s$seed.txt; cp ends_slow85.txt $OUT/ends85_s$seed.txt; cp full_slow0.txt $OUT/full0_s$seed.txt 2>/dev/null
  cd /; [ -n "$SOCF_KEEP" ] || rm -rf $D
}
J=${SOCF_JOBS:-8}; n=0
for s in "$@"; do
  one $s &
  n=$((n+1)); [ $((n % J)) -eq 0 ] && wait
  sleep 2
done
wait
rm -rf $SRC
