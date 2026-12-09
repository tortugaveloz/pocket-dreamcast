#!/bin/bash
# pocket_build.sh [seed=1] [tag=pk] : the whole Pocket core (pocket/platform + pocket/target + rtl) through Quartus: the real pins
#   (apf_top), the PLLs, the bridge, the video and sound back ends. Work area $DC_SCRATCH/pocket_<tag>_s<seed>; the result is
#   output_files/dreamcast.rbf and the reversed bitstream (core.rbf_r) the Pocket loads; the timing summary is printed.
#   Rules for the SD card: only a timing-clean bitstream goes on it (memory: mirlo-bitstream-install-rules).
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
seed=${1:-1}; tag=${2:-pk}
D=${DC_SCRATCH:-/tmp/pocket-dreamcast}/pocket_${tag}_s${seed}
rm -rf $D; mkdir -p $D/rtl; cp -r $T/pocket/platform $T/pocket/target $T/pocket/project $D/
cp $T/rtl/*.sv $T/rtl/gpu/*.sv $T/rtl/aica/*.sv $T/rtl/soc/*.sv $T/rtl/mem/*.sv $D/rtl/
# CPU_VQM=<netlist of tools/cpu_vqm.sh>: the CPU as that mapped netlist (its own synthesis), not from rtl/sh4_*.sv (with its RAM contents, cpu_mif/)
# BLK_VQM="<netlist of tools/blk_vqm.sh> ...": those blocks as their netlists (macro <BLOCK>_VQM: TC_VQM for tcache), RAM contents in <block>_mif/
for v in $BLK_VQM; do cp $v $D/rtl/; mkdir -p $D/project/$(basename $v .vqm)_mif; cp $(dirname $v)/$(basename $v .vqm)_mif/* $D/project/$(basename $v .vqm)_mif/ 2>/dev/null; done
[ -n "$CPU_VQM" ] && { rm -f $D/rtl/sh4_*.sv; cp $CPU_VQM $D/rtl/sh4_cpu.vqm; mkdir -p $D/project/cpu_mif; cp $(dirname $CPU_VQM)/cpu_mif/* $D/project/cpu_mif/ 2>/dev/null; }
{
  for f in $D/rtl/*_pkg.sv; do [ -e $f ] && echo "set_global_assignment -name SYSTEMVERILOG_FILE [file join \$::quartus(qip_path) \"rtl/$(basename $f)\"]"; done
  for f in $D/rtl/*.sv; do case $f in *_pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE [file join \$::quartus(qip_path) \"rtl/$(basename $f)\"]" ;; esac; done
  for v in $BLK_VQM; do echo "set_global_assignment -name VQM_FILE [file join \$::quartus(qip_path) \"rtl/$(basename $v)\"]"; done
  [ -n "$CPU_VQM" ] && echo "set_global_assignment -name VQM_FILE [file join \$::quartus(qip_path) \"rtl/sh4_cpu.vqm\"]"
} > $D/project/rtl.qip
[ -n "$CPU_VQM" ] && echo 'set_global_assignment -name VERILOG_MACRO "CPU_VQM=1"' >> $D/project/dreamcast.qsf
for v in $BLK_VQM; do case $(basename $v .vqm) in tcache) echo 'set_global_assignment -name VERILOG_MACRO "TC_VQM=1"' ;; esac; done >> $D/project/dreamcast.qsf
mv $D/rtl $D/project/rtl
sed -i "s/^set_global_assignment -name SEED .*/set_global_assignment -name SEED $seed/" $D/project/dreamcast.qsf
# BRINGUP=<boot ROM image>: the bring-up core (dc_bringup) with that image's hash instead of the console
if [ -n "$BRINGUP" ]; then
  echo 'set_global_assignment -name VERILOG_MACRO "BRINGUP=1"' >> $D/project/dreamcast.qsf
  echo "set_global_assignment -name VERILOG_MACRO \"BIOS_HASH=$(python3 -I $T/tools/bringup_hash.py "$BRINGUP")\"" >> $D/project/dreamcast.qsf
fi
[ -n "$AICA_NULL" ] && echo 'set_global_assignment -name VERILOG_MACRO "AICA_NULL=1"' >> $D/project/dreamcast.qsf       # the console without the sound block (docs/apf.md)
# the cuts that make room for the real sound block (docs/audio-cuts.md): each one on unless its CUT_* is 0; the build with AICA_NULL has no sound block and none of them
if [ -z "$AICA_NULL" ]; then
  [ "${CUT_FILT:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "AICA_NOFILT=1"' >> $D/project/dreamcast.qsf       # no low-pass filter in the channels
  [ "${CUT_NOISE:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "AICA_NONOISE=1"' >> $D/project/dreamcast.qsf       # no noise voices
  [ "${CUT_888P:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "GPU_NO888P=1"' >> $D/project/dreamcast.qsf          # no 888 packed read-out
  [ "${CUT_HOLD:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "AUD_HOLD=1"' >> $D/project/dreamcast.qsf            # the resampler holds the sample (no interpolation)
  [ "${CUT_LFO:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "AICA_NOLFO=1"' >> $D/project/dreamcast.qsf         # no pitch / amplitude LFO
  [ "${CUT_YUV:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "GPU_NOYUV=1"' >> $D/project/dreamcast.qsf          # no YUV conversion in the texel decoders
  [ "${CUT_ISPL1:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "ISP_L1=1"' >> $D/project/dreamcast.qsf           # the ISP at one pixel a clock
  [ "${CUT_MODVOL:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "GPU_NOMODVOL=1"' >> $D/project/dreamcast.qsf    # no modifier volumes
fi
# area / speed options of the merged CPU + GPU build (docs/perf-merge.md): MACROS="A=1 B=1" adds any of them, CUT_RCACHE=1 drops the walker's record cache
# NO_AUDIO=1|2 (docs/profile-jsr.md): the sound output taken out for performance work: 1 = no channels / DSP / mixer / resampler (sound RAM, registers, ARM7 kept), 2 = also no ARM7
[ -n "$NO_AUDIO" ] && echo 'set_global_assignment -name VERILOG_MACRO "NO_AUDIO=1"' >> $D/project/dreamcast.qsf
[ "$NO_AUDIO" = 2 ] && echo 'set_global_assignment -name VERILOG_MACRO "NO_AUDIO_ARM=1"' >> $D/project/dreamcast.qsf
[ -n "$AICA_STUBCH" ] && echo 'set_global_assignment -name VERILOG_MACRO "AICA_STUBCH=1"' >> $D/project/dreamcast.qsf   # (experiment) the sound CPU without the channel engine: every voice ends at once, no sound
[ "${CUT_RCACHE:-0}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "GPU_NORCACHE=1"' >> $D/project/dreamcast.qsf
for m in $MACROS; do echo "set_global_assignment -name VERILOG_MACRO \"$m\"" >> $D/project/dreamcast.qsf; done
[ -n "$ICACHE16" ] && echo 'set_global_assignment -name VERILOG_MACRO "ICACHE16=1"' >> $D/project/dreamcast.qsf   # a 16 KiB 2-way instruction cache (default 8 KiB 2-way)
[ -n "$NOPF" ] && echo 'set_global_assignment -name VERILOG_MACRO "NOPF=1"' >> $D/project/dreamcast.qsf   # no next-line prefetch in the operand cache
[ -n "$DBG_AUD" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_AUD=1"' >> $D/project/dreamcast.qsf   # eight flags of the sound block as squares over the picture
[ -n "$DBG_AUDPC" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_AUDPC=1"' >> $D/project/dreamcast.qsf   # the sound block flags and two samples of the PC as squares over the picture
[ -n "$PRSP" ] && echo 'set_global_assignment -name VERILOG_MACRO "PRSP=1"' >> $D/project/dreamcast.qsf   # (with DBG_AUDPC) the PRS probe of the SH4 core
[ -n "$PRSK" ] && echo 'set_global_assignment -name VERILOG_MACRO "PRSK=1"' >> $D/project/dreamcast.qsf   # (with DBG_AUDPC) keep the PRS probe's figures of the call that writes 0x0C920000 as well as the last call's
[ -n "$DBG_PC" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_PC=1"' >> $D/project/dreamcast.qsf   # the smallest look inside: the PC (two samples) and the interrupt status as squares over the picture
[ -n "$VBL_NOX" ] && echo 'set_global_assignment -name VERILOG_MACRO "VBL_NOX=1"' >> $D/project/dreamcast.qsf   # no extra lines of vertical blanking: the frame has the SPG_LOAD lines (525: 59.94 Hz), the slower CPU gets no extra time
[ -n "$NOOC" ] && echo 'set_global_assignment -name VERILOG_MACRO "NOOC=1"' >> $D/project/dreamcast.qsf   # (experiment) the SH-4 operand cache never caches: every P1/P0 access goes to the bus
[ -n "$DBG_FEED" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_FEED=1"' >> $D/project/dreamcast.qsf   # the disc supply's state as 32 squares over the picture (core_top; no pad mapping)
[ -n "$DBG_OVERLAY" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_OVERLAY=1"' >> $D/project/dreamcast.qsf   # the CPU's PC and the interrupt status as squares over the picture
[ -n "$DBG_RBK" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_RBK=1"' >> $D/project/dreamcast.qsf   # (with DBG_AUDPC) the RAM read-back probe of dc_g1
[ -n "$DBG_VID" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_VID=1"' >> $D/project/dreamcast.qsf   # (with DBG_AUDPC) the video read-out observation (late pixels, waits) in place of the read-back figures
[ -n "$DBG_PROF" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_PROF=1"' >> $D/project/dreamcast.qsf   # where the time goes on the Pocket (docs/profile-jsr.md): 16 fields of 8 bits as 4 rows of squares (tools/profread.py)
[ -n "$DBG_PERF" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_PERF=1"' >> $D/project/dreamcast.qsf   # (with DBG_AUDPC DBG_VID) where the time goes: renders, render busy, instructions, TA stalls, video memory use
[ -n "$NOCONCEAL" ] && echo 'set_global_assignment -name VERILOG_MACRO "NOCONCEAL=1"' >> $D/project/dreamcast.qsf   # (experiment) the read-out does not repeat the previous line when a line is late
[ -n "$DBG_BW" ] && echo 'set_global_assignment -name VERILOG_MACRO "DBG_BW=1"' >> $D/project/dreamcast.qsf   # (with DBG_AUDPC DBG_VID) the video memory traffic by kind in place of the read-out observation
[ -n "$VID_TEST" ] && echo 'set_global_assignment -name VERILOG_MACRO "VID_TEST=1"' >> $D/project/dreamcast.qsf   # (experiment) colour bars in place of the picture, through the output path
[ -n "$EXTRA_QSF" ] && cat "$EXTRA_QSF" >> $D/project/dreamcast.qsf       # an experiment's extra assignments (a file of .qsf lines)
[ -n "$PHASE_PS" ] && sed -i "s/\"7000 ps\"/\"$PHASE_PS ps\"/" $D/target/dc_pll.v
cd $D/project
Q=$QUARTUS_BIN
if [ -n "$ELAB_ONLY" ]; then $Q/quartus_map --analysis_and_elaboration dreamcast > syn.log 2>&1 && echo "$tag s$seed: elaboration ok" || { grep "Error (" syn.log | head -10; echo "$tag s$seed: ELABORATION FAILED"; }; exit 0; fi   # ELAB_ONLY=1: parse and elaborate only (a few minutes): run it before a round
$Q/quartus_map dreamcast > syn.log 2>&1 || { grep "Error (" syn.log | head -10; echo "$tag s$seed: SYNTHESIS FAILED"; exit 1; }
if [ -n "$MAP_ONLY" ]; then grep -h "Estimate of Logic utilization" syn.log; echo "$tag s$seed: synthesis only"; exit 0; fi   # MAP_ONLY=1: synthesis alone (the per-entity ALM estimates are in output_files/dreamcast.map.rpt)
$Q/quartus_fit dreamcast > fit.log 2>&1 || { grep "Error (" fit.log | head -10; echo "$tag s$seed: FIT FAILED"; exit 1; }
$Q/quartus_sta dreamcast > sta.log 2>&1 || true
$Q/quartus_asm dreamcast > asm.log 2>&1 || true
grep -h "Worst-case setup\|Worst-case hold" sta.log | head -8
grep -h "Logic utilization\|Total registers\|Total block memory\|Total DSP" output_files/dreamcast.fit.summary 2>/dev/null
ls -la output_files/*.rbf 2>/dev/null
