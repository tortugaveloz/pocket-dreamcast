#!/bin/bash
# area_prof.sh <tag> : synthesis alone (MAP_ONLY) of the whole Pocket build with the release recipe (tools/nightly.env, as tools/prof_fit.sh) and the per-entity ALUTs / registers
#   into $DC_SCRATCH/area_<tag>.txt (the lines of tools/area_map.sh: whole totals first, then own ALUTs, tree ALUTs, own registers, instance for every entity with 60 own ALUTs or more).
#   AUDIO=1: the sound block (default: NO_AUDIO=1); MACROS_ADD="SDR_SB=1 ..." whole-system macros; CPU_VQM=<netlist>: the CPU as that netlist (default: from the sources, which
#   shows its entities); UNSET="X": variables of nightly.env to unset; CPU_MACROS_ADD="X": more macros.
#   Compare two runs with: tools/area_map.sh diff <tagA> <tagB>
cd "$(dirname "$0")/.." || exit 1
tag=$1
export DC_SCRATCH=${DC_SCRATCH:-/tmp/dc-area-map}
mkdir -p $DC_SCRATCH
set -a; . tools/nightly.env; set +a
[ -n "$UNSET" ] && unset $UNSET
. tools/env.sh
MACROS="$MACROS $MACROS_ADD $CPU_MACROS_ADD"
m2=""; for m in $MACROS; do case " $MACROS_DROP " in *" $m "*) continue;; esac; m2="$m2 $m"; done; MACROS="$m2"      # MACROS_DROP="X Y": macros of nightly.env to leave out
if [ -n "$AUDIO" ]; then unset NO_AUDIO; else export NO_AUDIO=1; fi
export MACROS
MAP_ONLY=1 tools/pocket_build.sh 1 am_$tag > $DC_SCRATCH/am_$tag.log 2>&1
r=$DC_SCRATCH/pocket_am_${tag}_s1/project/output_files/dreamcast.map.rpt
[ -e $r ] || { tail -5 $DC_SCRATCH/am_$tag.log; exit 1; }
n=$(grep -n "; Analysis & Synthesis Resource Utilization by Entity" $r | head -1 | cut -d: -f1)
{
  awk -v n=$n 'NR>n+4 && /^;/ {split($0,c,";"); match(c[3],/^ *([0-9]+)/,t); match(c[4],/^ *([0-9]+)/,g); print "ALUTs", t[1], "registers", g[1]; exit}' $r
  awk -v n=$n 'NR>n+4 && /^;/ {split($0,c,";"); h=c[9]; gsub(/^ +| +$/,"",h); match(c[3],/\(([0-9]+)\)/,o); match(c[3],/^ *([0-9]+)/,t); match(c[4],/\(([0-9]+)\)/,g);
     sub(/.*dc_top:u_top\|/,"",h); sub(/.*dc_sys:u_sys\|/,"",h); sub(/.*core_top:ic\|/,"",h); if (o[1]>=60) print o[1], t[1], g[1], h} NR>n+4 && /^\+/ {exit}' $r | sort -k1 -n -r
} > $DC_SCRATCH/area_$tag.txt
head -1 $DC_SCRATCH/area_$tag.txt
grep -h "Estimate of Logic utilization" $DC_SCRATCH/am_$tag.log
