#!/bin/bash
# bu2_fit.sh <top module> <seed list, e.g. "1 2 3 4"> [period ns, default 5.0] [tag] : fits the register-harnessed <top> (rtl/bu2/*.sv + $BU2_EXTRA files) with Quartus (Cyclone V 5CEBA4F23C8 -8, HIGH PERFORMANCE EFFORT)
#   for every seed in parallel in a FRESH COPY of the sources (the work area is deleted after the analysis; the summary and the worst-path report are kept in $BU2_OUT/<tag>/).
#   Per seed: ALM / M10K / DSP, worst setup slack slow-85C and slow-0C (and the fast corners), worst hold slack, min pulse width slack, and the classes of the worst setup paths.
top=$1; seeds=$2; per=${3:-5.0}; tag=${4:-$top}
T=$(cd "$(dirname "$0")/.." && pwd)
S=${DC_SCRATCH:-/tmp/pocket-dreamcast}/bu2; OUT=${BU2_OUT:-$T/study/bu2}/$tag; mkdir -p $S $OUT
export LM_LICENSE_FILE=${LM_LICENSE_FILE:-$HOME/LR-217485_License.dat}
Q=${QB:-$HOME/altera_std/quartus/bin}
SRCDIR=$S/src_$tag; rm -rf $SRCDIR; mkdir -p $SRCDIR
cp ${BU2_SRC:-$T/rtl/bu2}/*.sv $SRCDIR/; cp ${BU2_SRC:-$T/rtl/bu2}/*.svh $SRCDIR/ 2>/dev/null; for f in $BU2_EXTRA; do cp $f $SRCDIR/; done
modf=$(grep -l "^module $top\b" $SRCDIR/*.sv | head -1)
python3 $T/tools/bu_wrap.py $top $modf $SRCDIR/${top}_top.sv || exit 1
tp=${top}_top
one() {
  seed=$1; D=$S/${tag}_s$seed; rm -rf $D; mkdir -p $D; cd $D; cp $SRCDIR/*.sv .; cp $SRCDIR/*.svh . 2>/dev/null
  {
    echo 'set_global_assignment -name FAMILY "Cyclone V"'; echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
    echo "set_global_assignment -name TOP_LEVEL_ENTITY $tp"; echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
    echo 'set_global_assignment -name SDC_FILE p.sdc'; echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
    echo 'set_global_assignment -name SYNTH_PROTECT_SDC_CONSTRAINT ON'
    for f in *pkg.sv; do [ -f $f ] && echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
    for f in *.sv; do case $f in *pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
    python3 $T/tools/vpins.py $tp . 
    echo 'set_global_assignment -name OPTIMIZATION_MODE "HIGH PERFORMANCE EFFORT"'; echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE SPEED'; echo "set_global_assignment -name SEED $seed"
    echo 'set_global_assignment -name FITTER_EFFORT "STANDARD FIT"'; echo 'set_global_assignment -name ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM'
    echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_COMBO_LOGIC ON'; echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_REGISTER_DUPLICATION ON'
    echo 'set_global_assignment -name PHYSICAL_SYNTHESIS_REGISTER_RETIMING ON'; echo 'set_global_assignment -name FINAL_PLACEMENT_OPTIMIZATION ALWAYS'
    echo 'set_global_assignment -name TIMEQUEST_MULTICORNER_ANALYSIS ON'; echo "set_global_assignment -name OPTIMIZE_HOLD_TIMING \"${BU2_HOLD:-IO PATHS AND MINIMUM TPD PATHS}\""; echo 'set_global_assignment -name AUTO_SHIFT_REGISTER_RECOGNITION OFF'; echo "set_global_assignment -name NUM_PARALLEL_PROCESSORS ${NPROC:-4}"
  } > p.qsf
  [ -n "$BU2_QSF" ] && cat $BU2_QSF >> p.qsf
  # BU2_PART=1: design partitions core_part (u|core) and cop_part (u|g_fpw.g_cop2.fpw) of the whole design (bu2_top); BU2_IMPORT="core_part=<qxp> cop_part=<qxp>": imported (placement and routing kept);
  # BU2_EXPORT="core_part cop_part": the partitions' post-fit netlists go to $QXPDIR/<tag>_s<seed>_<partition>.qxp (a later fit can import them)
  if [ -n "$BU2_PART" ]; then
    echo 'set_instance_assignment -name PARTITION_HIERARCHY core_part -to "u|core" -section_id core_part' >> p.qsf
    echo 'set_instance_assignment -name PARTITION_HIERARCHY cop_part -to "u|g_fpw.g_cop2.fpw" -section_id cop_part' >> p.qsf
    for im in $BU2_IMPORT; do pn=${im%%=*}; pf=${im#*=}; cp $pf ./$pn.qxp; echo "set_global_assignment -name PARTITION_IMPORT_FILE $pn.qxp -section_id $pn" >> p.qsf
      echo "set_global_assignment -name PARTITION_IMPORT_EXISTING_ASSIGNMENTS REPLACE_CONFLICTING -section_id $pn" >> p.qsf; echo "set_global_assignment -name PARTITION_IMPORT_PROMOTE_ASSIGNMENTS ON -section_id $pn" >> p.qsf; done
  fi
  echo 'PROJECT_REVISION = "p"' > p.qpf
  printf "create_clock -name clk -period ${BU2_FIT_PERIOD:-$per} [get_ports clk]\n" > p.sdc; [ -n "$BU2_SDC" ] && cat $BU2_SDC >> p.sdc; printf "derive_clock_uncertainty\n" >> p.sdc     # (BU2_SDC: extra constraints, e.g. a generated clock)
  # (BU2_FIT_PERIOD: the clock the fitter works against; the analysis below is done with $per: an over-constrained fit)
  $Q/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5 > $OUT/s$seed.err; echo "$tag s$seed MAP FAILED"; return; }
  if [ -n "$BU2_PART" ]; then
    $Q/quartus_cdb p --merge > merge.log 2>&1 || { grep "Error (" merge.log | head -3 > $OUT/s$seed.err; echo "$tag s$seed MERGE FAILED"; return; }
    if [ -n "$BU2_IMPORT" ]; then
      $Q/quartus_cdb p --incremental_compilation_import > imp.log 2>&1 || { grep "Error (" imp.log | head -3 > $OUT/s$seed.err; echo "$tag s$seed IMPORT FAILED"; return; }
      $Q/quartus_cdb p --merge > merge2.log 2>&1 || { echo "$tag s$seed MERGE2 FAILED"; return; }     # (the netlist types the import sets only take effect after a second merge)
    fi
  fi
  $Q/quartus_fit p $BU2_FITOPT > fit.log 2>&1 || { grep "Error (" fit.log | head -3 > $OUT/s$seed.err; echo "$tag s$seed FIT FAILED"; return; }
  if [ -n "$BU2_FIT_PERIOD" ]; then printf "create_clock -name clk -period $per [get_ports clk]\n" > p.sdc; [ -n "$BU2_SDC" ] && cat $BU2_SDC >> p.sdc; printf "derive_clock_uncertainty\n" >> p.sdc; fi
  cat > rep.tcl <<'EOT'
project_open p
foreach m {slow fast} {
  create_timing_netlist -model $m
  read_sdc
  update_timing_netlist
  foreach c [get_available_operating_conditions] {
    set_operating_conditions $c
    update_timing_netlist
    set s [get_timing_paths -setup -npaths 1 -nworst 1]
    set h [get_timing_paths -hold -npaths 1 -nworst 1]
    set ss "n/a"; set hs "n/a"
    foreach_in_collection p $s { set ss [get_path_info $p -slack] }
    foreach_in_collection p $h { set hs [get_path_info $p -slack] }
    puts "COND $c setup $ss hold $hs"
    if {$hs != "n/a" && $hs < 0.05} { report_timing -hold -npaths 4 -nworst 1 -detail summary -panel_name "h$m" -file hold_${m}_[string map {" " _} $c].txt }
    if {$m == "slow" && [info exists ::env(BU2_PART)] && $::env(BU2_PART) != ""} {
      foreach {nm pat} {core *bu2_core:core|* cop *fp2_cop*} {
        set pp [get_timing_paths -setup -npaths 1 -from [get_registers $pat] -to [get_registers $pat]]
        foreach_in_collection q $pp { puts "PART $c $nm [get_path_info $q -slack]" }
      }
    }
    if {$m == "slow" && [string match "*slow*85c*" $c]} {
      report_timing -setup -npaths 3000 -nworst 1 -detail summary -panel_name "s85" -file paths85.txt
    }
    if {$m == "slow" && [string match "*slow*_0c" $c]} {
      report_timing -setup -npaths 3000 -nworst 1 -detail summary -panel_name "s0" -file paths0.txt
      report_timing -setup -npaths 6 -nworst 1 -detail full_path -panel_name "f0" -file full0.txt
    }
  }
  delete_timing_netlist
}
EOT
  $Q/quartus_sta -t rep.tcl > sta.log 2>&1
  $Q/quartus_sta p > sta2.log 2>&1
  pcore=$(grep '^PART .* core ' sta.log | awk '{print $4}' | sort -g | head -1); pcop=$(grep '^PART .* cop ' sta.log | awk '{print $4}' | sort -g | head -1)
  if [ -n "$BU2_EXPORT" ]; then mkdir -p ${QXPDIR:-$S/qxp}; for pn in $BU2_EXPORT; do $Q/quartus_cdb p --incremental_compilation_export=${QXPDIR:-$S/qxp}/${tag}_s${seed}_$pn.qxp --incremental_compilation_export_partition_name=$pn --incremental_compilation_export_post_fit=on --incremental_compilation_export_routing=on > exp_$pn.log 2>&1; done; fi
  alm=$(grep -h "Logic utilization" out/p.fit.summary | sed 's/.*: *//; s/ .*//'); m10=$(grep -h "Total RAM Blocks" out/p.fit.summary | sed 's/.*: *//; s/ .*//'); dsp=$(grep -h "Total DSP Blocks" out/p.fit.summary | sed 's/.*: *//; s/ .*//')
  mp=$(grep -hi "worst-case minimum pulse width slack" sta2.log | grep -oE -- "-?[0-9]+\.[0-9]+$" | sort -g | head -1)
  s85=$(grep "^COND .*slow_1100mv_85c" sta.log | awk '{print $4}' | head -1); s0=$(grep "^COND .*slow_1100mv_0c" sta.log | awk '{print $4}' | head -1)
  hs=$(grep "^COND" sta.log | awk '{print $6}' | sort -g | head -1); fs=$(grep "^COND" sta.log | awk '{print $4}' | sort -g | head -1)
  echo "$tag s$seed T=$per: ALM $alm M10K $m10 DSP $dsp  setup85 $s85 setup0 $s0 worst-all $fs hold $hs minpulse $mp ${pcore:+core $pcore cop $pcop}" | tee -a $S/results.txt > $OUT/s$seed.txt
  for hf in hold_*.txt; do [ -f $hf ] && head -14 $hf > $OUT/${hf%.txt}_s$seed.txt; done 2>/dev/null
  cp full0.txt $OUT/full0_s$seed.txt 2>/dev/null; head -80 paths85.txt > $OUT/paths85_s$seed.txt 2>/dev/null; head -80 paths0.txt > $OUT/paths0_s$seed.txt 2>/dev/null; grep -E '^COND' sta.log > $OUT/sta_s$seed.log
  cat $OUT/s$seed.txt
  cd /; [ -n "$BU2_KEEP" ] || rm -rf $D
}
for s in $seeds; do one $s & done
wait
rm -rf $SRCDIR
