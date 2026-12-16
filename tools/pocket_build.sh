#!/bin/bash
# pocket_build.sh [seed=1] [tag=pk] : the whole Pocket core (pocket/platform + pocket/target + rtl) through Quartus: the real pins
#   (apf_top), the PLLs, the bridge, the video and sound back ends. Work area $DC_SCRATCH/pocket_<tag>_s<seed>; the result is
#   output_files/dreamcast.rbf and the reversed bitstream (core.rbf_r) the Pocket loads; the timing summary is printed.
#   Rules for the SD card: only a timing-clean bitstream goes on it (memory: mirlo-bitstream-install-rules).
. "$(dirname "$0")/env.sh"
. "$(dirname "$0")/macros.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
seed=${1:-1}; tag=${2:-pk}
# The default build is the Pocket core as released (docs/macros.md): no macro. MACROS="A B=1" adds the macros of that list (checked: a name that is not one of them stops the build),
# NO_AUDIO=1: the sound output taken out for performance work (macro NO_AUDIO), DBG_OVERLAY=1|2: an overlay of squares over the picture (1 the disc supply, 2 the profile; tools/profread.py)
[ -n "$NO_AUDIO" ] && MACROS="$MACROS NO_AUDIO=1"
[ -n "$DBG_OVERLAY" ] && MACROS="$MACROS DBG_OVERLAY=$DBG_OVERLAY"
check_macros "$MACROS" || exit 2
D=${DC_SCRATCH:-/tmp/pocket-dreamcast}/pocket_${tag}_s${seed}
rm -rf $D; mkdir -p $D/rtl; cp -r $T/pocket/platform $T/pocket/target $T/pocket/project $D/
cp $T/rtl/*.sv $T/rtl/gpu/*.sv $T/rtl/aica/*.sv $T/rtl/soc/*.sv $T/rtl/mem/*.sv $D/rtl/
# CPU200BU (macro): the 200 MHz CPU behind the 2:1 crossing (rtl/soc/dc_cpu2x.sv, docs/soc-cpu200.md): its sources rtl/bu2 + rtl/fp2 go into the project, or CPU_VQM=<netlist of tools/cpu200_vqm.sh>
case " $MACROS " in *" CPU200BU "*) [ -z "$CPU_VQM" ] && cp $T/rtl/bu2/*.sv $T/rtl/bu2/*.svh $T/rtl/fp2/*.sv $T/rtl/fp2/*.svh $D/rtl/ 2>/dev/null;; esac
# CPU_VQM=<netlist of tools/cpu_vqm.sh>: the CPU as that mapped netlist (its own synthesis), not from rtl/sh4_*.sv (with its RAM contents, cpu_mif/)
[ -n "$CPU_VQM" ] && { rm -f $D/rtl/sh4_*.sv; cp $CPU_VQM $D/rtl/sh4_cpu.vqm; mkdir -p $D/project/cpu_mif; cp $(dirname $CPU_VQM)/cpu_mif/* $D/project/cpu_mif/ 2>/dev/null; }
{
  for f in $D/rtl/*_pkg.sv; do [ -e $f ] && echo "set_global_assignment -name SYSTEMVERILOG_FILE [file join \$::quartus(qip_path) \"rtl/$(basename $f)\"]"; done
  for f in $D/rtl/*.sv; do case $f in *_pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE [file join \$::quartus(qip_path) \"rtl/$(basename $f)\"]" ;; esac; done
  [ -n "$CPU_VQM" ] && echo "set_global_assignment -name VQM_FILE [file join \$::quartus(qip_path) \"rtl/sh4_cpu.vqm\"]"
} > $D/project/rtl.qip
[ -n "$CPU_VQM" ] && echo 'set_global_assignment -name VERILOG_MACRO "CPU_VQM=1"' >> $D/project/dreamcast.qsf
mv $D/rtl $D/project/rtl
sed -i "s/^set_global_assignment -name SEED .*/set_global_assignment -name SEED $seed/" $D/project/dreamcast.qsf
for m in $MACROS; do echo "set_global_assignment -name VERILOG_MACRO \"$m\"" >> $D/project/dreamcast.qsf; done
[ -n "$EXTRA_QSF" ] && cat "$EXTRA_QSF" >> $D/project/dreamcast.qsf       # an experiment's extra assignments (a file of .qsf lines)
# CPU_QXP="core_part=<qxp> [cop_part=<qxp>]" (with CPU200BU and the CPU as RTL, no CPU_VQM): the 200 MHz CPU's core (and coprocessor) as preserved partitions: placement and routing of a closing standalone seed
#   (tools/bu2_fit.sh BU2_PART=1 BU2_EXPORT, docs/soc200.md) imported into the SoC; the rest of the CPU (wrapper, crossing) is synthesized for speed
CPU_QXP_STEPS=""
if [ -n "$CPU_QXP" ]; then
  CPUI="ic|u_dc|u_sys|u_top|u_cpu|u_cpu"
  { echo "set_instance_assignment -name PARTITION_HIERARCHY core_part -to \"$CPUI|core\" -section_id core_part"
    echo "set_instance_assignment -name PARTITION_HIERARCHY cop_part -to \"$CPUI|g_fpw.fpw\" -section_id cop_part"
    echo "set_instance_assignment -name OPTIMIZATION_TECHNIQUE SPEED -to \"ic|u_dc|u_sys|u_top|u_cpu\""
    for im in $CPU_QXP; do pn=${im%%=*}; pf=${im#*=}; cp $pf $D/project/$pn.qxp
      echo "set_global_assignment -name PARTITION_IMPORT_FILE $pn.qxp -section_id $pn"
      echo "set_global_assignment -name PARTITION_IMPORT_EXISTING_ASSIGNMENTS REPLACE_CONFLICTING -section_id $pn"
      echo "set_global_assignment -name PARTITION_IMPORT_PROMOTE_ASSIGNMENTS ON -section_id $pn"; done
  } >> $D/project/dreamcast.qsf
  CPU_QXP_STEPS=1
fi
[ -n "$CLK2_MHZ" ] && sed -i "s/\"150.000000 MHz\"/\"$CLK2_MHZ MHz\"/" $D/target/dc_pll.v         # CLK2_MHZ=166.666667: the CPU200BU clock at another frequency (the crossing is asynchronous: any ratio; 166.666667 needs PHASE_PS=7000 too)
[ -n "$PHASE2_PS" ] && sed -i "s/\.phase_shift3(\"0 ps\")/.phase_shift3(\"$PHASE2_PS ps\")/" $D/target/dc_pll.v     # PHASE2_PS=500: the CPU clock (clk2) later than clk by 500 ps (the crossing's hold: docs/soc200.md section 8)
if [ -n "$PHASE2_PS" ]; then   # with the CPU clock later than clk by PHASE2_PS the 100 -> 200 hops are captured at the NEXT clk2 edge (5 ns + shift): multicycle 2 at the capture end (the STA's closest edge is the shifted one)
  cat >> $D/target/core_constraints.sdc <<'EOS'
if {[llength $cpu200_clks] > 0} {
  set_multicycle_path -setup 2 -end -from [get_clocks {ic|u_pll|pll_sys|general[0].gpll~PLL_OUTPUT_COUNTER|divclk}] -to [get_clocks $cpu200_clks]
  set_multicycle_path -hold  1 -end -from [get_clocks {ic|u_pll|pll_sys|general[0].gpll~PLL_OUTPUT_COUNTER|divclk}] -to [get_clocks $cpu200_clks]
}
EOS
fi
[ -n "$PHASE_PS" ] && sed -i "s/\"\(7000\|6979\) ps\"/\"$PHASE_PS ps\"/" $D/target/dc_pll.v
cd $D/project
Q=$QUARTUS_BIN
if [ -n "$ELAB_ONLY" ]; then $Q/quartus_map --analysis_and_elaboration dreamcast > syn.log 2>&1 && echo "$tag s$seed: elaboration ok" || { grep "Error (" syn.log | head -10; echo "$tag s$seed: ELABORATION FAILED"; }; exit 0; fi   # ELAB_ONLY=1: parse and elaborate only (a few minutes): run it before a round
$Q/quartus_map dreamcast > syn.log 2>&1 || { grep "Error (" syn.log | head -10; echo "$tag s$seed: SYNTHESIS FAILED"; exit 1; }
if [ -n "$CPU_QXP_STEPS" ]; then   # the design partitions: merge, import the kept partitions, merge again (the import's netlist types take effect then), see tools/bu2_fit.sh
  $Q/quartus_cdb dreamcast --merge > merge.log 2>&1 || { grep "Error (" merge.log | head -5; echo "$tag s$seed: MERGE FAILED"; exit 1; }
  $Q/quartus_cdb dreamcast --incremental_compilation_import > imp.log 2>&1 || { grep "Error (" imp.log | head -5; echo "$tag s$seed: IMPORT FAILED"; exit 1; }
  $Q/quartus_cdb dreamcast --merge > merge2.log 2>&1 || { grep "Error (" merge2.log | head -5; echo "$tag s$seed: MERGE2 FAILED"; exit 1; }
fi
if [ -n "$MAP_ONLY" ]; then grep -h "Estimate of Logic utilization" syn.log; echo "$tag s$seed: synthesis only"; exit 0; fi   # MAP_ONLY=1: synthesis alone (the per-entity ALM estimates are in output_files/dreamcast.map.rpt)
$Q/quartus_fit dreamcast > fit.log 2>&1 || { grep "Error (" fit.log | head -10; echo "$tag s$seed: FIT FAILED"; exit 1; }
$Q/quartus_sta dreamcast > sta.log 2>&1 || true
$Q/quartus_asm dreamcast > asm.log 2>&1 || true
grep -h "Worst-case setup\|Worst-case hold" sta.log | head -8
grep -h "Logic utilization\|Total registers\|Total block memory\|Total DSP" output_files/dreamcast.fit.summary 2>/dev/null
ls -la output_files/*.rbf 2>/dev/null
