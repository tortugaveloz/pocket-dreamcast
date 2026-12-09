#!/bin/bash
# prof_fit.sh <tag> "<CPU macros added to nightly.env's>" <seed>... : the release fit of the JSR campaign (docs/prof-cpu.md): tools/nightly.env's recipe with NO_AUDIO=1, the CPU as the
#   netlist of tools/cpu_vqm.sh (its macros: nightly.env's CPU_MACROS plus the ones given), then tools/pocket_batch.sh with the seeds (at most 4 at once; the campaign's rule is 3 at the same time).
#   A private work area ($DC_SCRATCH, default /tmp/dc-profcpu-fit-<tag>) keeps it away from the other checkouts' runs. A seed is clean when the printed worst slack is >= 0;
#   then:  tools/pocket_kit.sh $DC_SCRATCH/pocket_<tag>_s<seed> ~/pocket-bitstreams/dreamcast-profcpu-<tag>
#   AUDIO=1: the sound block as the release has it (no NO_AUDIO; the release's cuts AICA_NOFILT / NONOISE / AUD_HOLD / NOLFO are pocket_build.sh's CUT_* defaults).
#   QSF_EXTRA=...: extra .qsf lines (an experiment's fitter options).
#   VQM_REUSE=<sh4_cpu.vqm>: use that CPU netlist (made by tools/cpu_vqm.sh from the same CPU RTL and macros) instead of synthesising it again.
#   CPU_DROP="X Y": macros of nightly.env's CPU_MACROS to leave out (e.g. ICACHE_DM32 when ICACHE_DM64 replaces it); UNSET="NOPF": variables of nightly.env to unset.
cd "$(dirname "$0")/.." || exit 1
tag=$1; extra=$2; shift 2
export DC_SCRATCH=${DC_SCRATCH:-/tmp/dc-profcpu-fit-$tag}
set -a; . tools/nightly.env; set +a
[ -n "$UNSET" ] && unset $UNSET
[ -n "$QSF_EXTRA" ] && QSF_LINES="$QSF_LINES"$'\n'"$QSF_EXTRA"      # QSF_EXTRA='set_global_assignment -name X Y': more fitter assignments (several lines: separated by newlines)
[ -n "$MACROS_DROP" ] && { m2=""; for m in $MACROS; do case " $MACROS_DROP " in *" $m "*) continue;; esac; m2="$m2 $m"; done; MACROS="$m2"; }   # MACROS_DROP="TC_BLK": whole-system macros of nightly.env to leave out
[ -n "$MACROS_ADD" ] && MACROS="$MACROS $MACROS_ADD"      # whole-system macros besides nightly.env's (e.g. MACROS_ADD="SDR_SB=1")
. tools/env.sh
cm=""; for m in $CPU_MACROS $extra; do case " $CPU_DROP " in *" $m "*) continue;; esac; cm="$cm $m"; done
export CPU_MACROS="$cm"
if [ -n "$AUDIO" ]; then unset NO_AUDIO; else export NO_AUDIO=1; fi
echo "prof_fit $tag: CPU macros:$CPU_MACROS; audio=${AUDIO:-0}; seeds $*"
mkdir -p $DC_SCRATCH/vqm
if [ -n "$VQM_REUSE" ]; then
  cp $VQM_REUSE $DC_SCRATCH/vqm/sh4_cpu.vqm; mkdir -p $DC_SCRATCH/vqm/cpu_mif; cp $(dirname $VQM_REUSE)/cpu_mif/* $DC_SCRATCH/vqm/cpu_mif/ 2>/dev/null
else
  DC_SCRATCH=$DC_SCRATCH/vqm tools/cpu_vqm.sh $DC_SCRATCH/vqm/sh4_cpu.vqm || exit 1
fi
export CPU_VQM=$DC_SCRATCH/vqm/sh4_cpu.vqm
tools/pocket_batch.sh $tag "$@"
