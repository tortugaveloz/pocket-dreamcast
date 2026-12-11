#!/bin/bash
# vmu_build.sh [seed=1] [tag=vmu] : the VMU core through Quartus (the real pins: apf_top; the platform files of ../pocket/platform and the bridge / audio files of
# ../pocket/target are used as they are).  Work area $VMU_SCRATCH/vmu_<tag>_s<seed>; the result is output_files/vmu.rbf and the timing summary.
#   MAP_ONLY=1 : synthesis alone (a few minutes, ~2 GB); ELAB_ONLY=1 : elaboration alone.
# Resource rules (the machine is shared with the Dreamcast core's fits): a FIT starts only when `free -g` shows 10 GB available and at most 4 quartus_fit are running,
# and one fit at a time (VMU_FORCE=1 skips the check: not for this machine while the others run).
. "$(dirname "$0")/../../tools/env.sh"
V=$(cd "$(dirname "$0")/.." && pwd); T=$V/..
seed=${1:-1}; tag=${2:-vmu}
D=${VMU_SCRATCH:-/tmp/vmu_build}/vmu_${tag}_s${seed}
rm -rf $D; mkdir -p $D/platform/pocket $D/target $D/project/rtl
cp $T/pocket/platform/* $D/platform/pocket/
for f in core_bridge_cmd.v audio.sv sound_i2s.sv sync_fifo.sv mf_audio_pll.v mf_audio_pll.qip; do cp $T/pocket/target/$f $D/target/; done
cp -r $T/pocket/target/mf_audio_pll $D/target/
cp $V/pocket/target/core_top.sv $V/pocket/target/vmu_pll.v $V/pocket/target/core.qip $V/pocket/target/core_constraints.sdc $D/target/
cp $V/rtl/*.sv $D/project/rtl/
{ for f in $D/project/rtl/*.sv; do echo "set_global_assignment -name SYSTEMVERILOG_FILE [file join \$::quartus(qip_path) \"rtl/$(basename $f)\"]"; done; } > $D/project/rtl.qip
# the project's settings file: the pins and options of the Dreamcast core's, with this core's files
sed -e 's#\.\./platform/apf\.qip#../platform/pocket/apf.qip#' -e 's#dreamcast\.sdc#vmu.sdc#' -e "s/^set_global_assignment -name SEED .*/set_global_assignment -name SEED $seed/" \
    $T/pocket/project/dreamcast.qsf > $D/project/vmu.qsf
for m in $MACROS; do echo "set_global_assignment -name VERILOG_MACRO \"$m\"" >> $D/project/vmu.qsf; done      # MACROS="VMU_DBG=1": the diagnostic overlay (rtl/vmu_sys.sv)
cat >> $D/project/vmu.qsf <<'EOQ'
set_global_assignment -name SMART_RECOMPILE OFF
EOQ
printf 'QUARTUS_VERSION = "18.1"\nPROJECT_REVISION = "vmu"\n' > $D/project/vmu.qpf
echo "# (the core's own constraints are in target/core_constraints.sdc)" > $D/project/vmu.sdc
cd $D/project
Q=$QUARTUS_BIN
if [ -n "$ELAB_ONLY" ]; then $Q/quartus_map --analysis_and_elaboration vmu > syn.log 2>&1 && echo "$tag s$seed: elaboration ok" || { grep "Error (" syn.log | head -10; echo "$tag s$seed: ELABORATION FAILED"; }; exit 0; fi
$Q/quartus_map vmu > syn.log 2>&1 || { grep "Error (" syn.log | head -10; echo "$tag s$seed: SYNTHESIS FAILED"; exit 1; }
grep -h "Estimate of Logic utilization\|Total memory bits\|Total block memory\|DSP" syn.log | head -5
if [ -n "$MAP_ONLY" ]; then echo "$tag s$seed: synthesis only"; exit 0; fi
avail=$(free -g | awk '/^Mem:/ {print $7}'); fits=$(pgrep -fc quartus_fit)
if [ -z "$VMU_FORCE" ] && { [ "$avail" -lt 10 ] || [ "$fits" -gt 4 ]; }; then echo "not fitting now: ${avail} GB available, $fits quartus_fit running (need >= 10 GB and <= 4); the project is in $D/project"; exit 3; fi
$Q/quartus_fit vmu > fit.log 2>&1 || { grep "Error (" fit.log | head -10; echo "$tag s$seed: FIT FAILED"; exit 1; }
$Q/quartus_sta vmu > sta.log 2>&1 || true
$Q/quartus_asm vmu > asm.log 2>&1 || true
grep -h "Worst-case setup\|Worst-case hold" sta.log | head -8
grep -h "Logic utilization\|Total registers\|Total block memory\|Total DSP" output_files/vmu.fit.summary 2>/dev/null
ls -la output_files/*.rbf 2>/dev/null
