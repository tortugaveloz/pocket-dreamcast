#!/bin/bash
# area_snap.sh <tag> [snapshot=9] [cycles=20000000] : the whole console on a Jet Set Radio snapshot (the Pocket's release configuration of tools/jsr_bench.sh) for the checks of an area change that must not
#   change a clock: the TA's beat stream (+talog) and the printed counters of the run are the reference's. Build sim/soc/build_jsr_<tag>, logs in $OUT (default /tmp/area_<tag>): snap<N>.log, ta<N>.log.
#   DEFS="+define+X=1": extra defines (the audio variant is DEFS="+define+SDR_SB=1", the no-audio one adds +define+NO_AUDIO=1); DROP as in jsr_bench.sh.
#   Compare two runs' TA beat streams:  tools/area_snap.sh cmp <tagA> <tagB> [snapshot]   (identical = the same payloads over the beats both have; the clocks may differ)
cd "$(dirname "$0")/.." || exit 1
if [ "$1" = cmp ]; then
  # the TA's beats (the payloads: the cycle and pc stamps of the log are timing) over the beats both runs have
  n=${4:-9}; a=${OUTROOT:-/tmp}/area_$2; b=${OUTROOT:-/tmp}/area_$3
  for t in $a $b; do awk '$1=="B"{print $3,$4,$5}' $t/ta$n.log > $t/ta$n.payload; awk '$1=="W"{print $3,$4,$5,$6,$7}' $t/ta$n.log > $t/ta$n.wpayload; done
  for k in payload wpayload; do
    m=$(( $(wc -l < $a/ta$n.$k) < $(wc -l < $b/ta$n.$k) ? $(wc -l < $a/ta$n.$k) : $(wc -l < $b/ta$n.$k) ))
    if cmp -s <(head -n $m $a/ta$n.$k) <(head -n $m $b/ta$n.$k); then echo "TA $k: identical over $m beats"; else echo "TA $k: DIFFERENT"; fi
  done
  exit 0
fi
tag=$1; n=${2:-9}; cyc=${3:-20000000}
cd sim/soc
. ../../tools/env.sh
JSR=${JSR:-$HOME/dc-capture/jsr}; SNAPDIR=${SNAPDIR:-$HOME/dc-capture/gfly/jsr1}; OUT=${OUT:-/tmp/area_$tag}
REL="ICACHE_DM32 ICACHE_HASH DCACHE_EF DCACHE32 NOPF BHT1 GPU_TAF VID_XSHN=4 SPG_ADAPT RSCALE TC_BLK TP16 ISP_L1 GPU_NOMODVOL GPU_NOYUV GPU_NO888P GPU_NORCACHE AICA_NOFILT AICA_NONOISE AUD_HOLD AICA_NOLFO CABLE_RGB"
D=""; for m in $REL; do case " $DROP " in *" $m "*) continue;; esac; D="$D +define+$m"; done
B=build_jsr_$tag
[ -x $B/Vsnap_top ] && [ -z "$REBUILD" ] || make snap SB=$B SNAPDEF="$D $DEFS" > /tmp/area_build_$tag.log 2>&1 || { tail -5 /tmp/area_build_$tag.log; exit 1; }
mkdir -p $OUT
./$B/Vsnap_top $SNAPDIR/snap$n $JSR/t$n.rom +flash=$JSR/t$n.flash +disc=$JSR/jsr.dcimg +cycles=$cyc +every=10000000 +idle=${IDLE:-8c227a,8c227b,8c225b} +talog=$OUT/ta$n.log $PROF > $OUT/snap$n.log 2>&1
tail -3 $OUT/snap$n.log
