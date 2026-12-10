#!/bin/bash
# prof_fit.sh <tag> "<CPU macros>" <seed>... : the release fit: the CPU as the netlist of tools/cpu_vqm.sh (its macros: tools/nightly.env's CPU_MACROS plus the ones given: DIV4 PREF FPUOV),
#   then tools/pocket_batch.sh with the seeds (at most 4 at once; the campaign's rule is 3 at the same time). With no macro this is the Pocket core as released (docs/macros.md).
#   A private work area ($DC_SCRATCH, default /tmp/dc-profcpu-fit-<tag>) keeps it away from the other checkouts' runs. A seed is clean when the printed worst slack is >= 0;
#   then:  tools/pocket_kit.sh $DC_SCRATCH/pocket_<tag>_s<seed> ~/pocket-bitstreams/dreamcast-<name>
#   NO_AUDIO=1: the profile build (macro NO_AUDIO: no channels / DSP / mixer / resampler).  QSF_EXTRA=...: extra .qsf lines (an experiment's fitter options).
#   VQM_REUSE=<sh4_cpu.vqm>: use that CPU netlist (made by tools/cpu_vqm.sh from the same CPU RTL and macros) instead of synthesising it again.
#   MACROS_ADD="X Y": whole-system macros of docs/macros.md on top of nightly.env's (e.g. "TC_BLK"); MACROS_DROP="X": nightly.env's to leave out; CPU_DROP="X": the same for the CPU's.
cd "$(dirname "$0")/.." || exit 1
tag=$1; extra=$2; shift 2
export DC_SCRATCH=${DC_SCRATCH:-/tmp/dc-profcpu-fit-$tag}
set -a; . tools/nightly.env; set +a
[ -n "$QSF_EXTRA" ] && QSF_LINES="$QSF_LINES"$'\n'"$QSF_EXTRA"      # QSF_EXTRA='set_global_assignment -name X Y': more fitter assignments (several lines: separated by newlines)
[ -n "$MACROS_DROP" ] && { m2=""; for m in $MACROS; do case " $MACROS_DROP " in *" $m "*) continue;; esac; m2="$m2 $m"; done; MACROS="$m2"; }
[ -n "$MACROS_ADD" ] && MACROS="$MACROS $MACROS_ADD"
. tools/env.sh
. tools/macros.sh
cm=""; for m in $CPU_MACROS $extra; do case " $CPU_DROP " in *" $m "*) continue;; esac; cm="$cm $m"; done
export CPU_MACROS="$cm"
check_macros "$MACROS $CPU_MACROS" || exit 2
[ -n "$DBG_OVERLAY" ] && export CPU_PCOUT=1      # the overlays need the CPU netlist with the retiring pc
echo "prof_fit $tag: CPU macros:$CPU_MACROS; macros:$MACROS; no audio=${NO_AUDIO:-0}; seeds $*"
mkdir -p $DC_SCRATCH/vqm
if [ -n "$VQM_REUSE" ]; then
  cp $VQM_REUSE $DC_SCRATCH/vqm/sh4_cpu.vqm; mkdir -p $DC_SCRATCH/vqm/cpu_mif; cp $(dirname $VQM_REUSE)/cpu_mif/* $DC_SCRATCH/vqm/cpu_mif/ 2>/dev/null
else
  DC_SCRATCH=$DC_SCRATCH/vqm tools/cpu_vqm.sh $DC_SCRATCH/vqm/sh4_cpu.vqm || exit 1
fi
export CPU_VQM=$DC_SCRATCH/vqm/sh4_cpu.vqm
tools/pocket_batch.sh $tag "$@"
