#!/bin/bash
# area_map.sh <tag> : synthesis alone (MAP_ONLY) of the whole Pocket build with the d32a configuration (the macros of kit d32a-s55), then
#   the combinational ALUTs and registers of the whole core and of every entity with 60 ALUTs or more of its own, into
#   $DC_SCRATCH/area_<tag>.txt. Synthesis takes a few minutes; ALUTs are the measure of an area change in logic (the design is
#   ALUT bound: docs/gpu-area.md). Compare two runs with: tools/area_map.sh diff <tagA> <tagB>
#   MACROS_EXTRA="X=1 ...": macros on top of the d32a set.
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh
export DC_SCRATCH=${DC_SCRATCH:-/tmp/pocket-dreamcast}
if [ "$1" = diff ]; then
  join -j1 -a1 -a2 -e 0 -o 0,1.2,2.2 <(awk 'NR>1{print $4, $1}' $DC_SCRATCH/area_$2.txt | sort) <(awk 'NR>1{print $4, $1}' $DC_SCRATCH/area_$3.txt | sort) |
    awk '{d=$3-$2; if (d!=0) printf "%6d %6d %+6d %s\n", $2, $3, d, $1}' | sort -k3 -n
  echo "total: $(head -1 $DC_SCRATCH/area_$2.txt) -> $(head -1 $DC_SCRATCH/area_$3.txt)"
  exit 0
fi
tag=$1
MAP_ONLY=1 CUT_RCACHE=1 NOPF=1 MACROS="ICACHE_DM32 GPU_TAF ICACHE_HASH VID_XSHN=4 DCACHE_EF DCACHE32 SPG_ADAPT $MACROS_EXTRA" \
  tools/pocket_build.sh 1 am_$tag > $DC_SCRATCH/am_$tag.log 2>&1
r=$DC_SCRATCH/pocket_am_${tag}_s1/project/output_files/dreamcast.map.rpt
[ -e $r ] || { tail -5 $DC_SCRATCH/am_$tag.log; exit 1; }
n=$(grep -n "; Analysis & Synthesis Resource Utilization by Entity" $r | head -1 | cut -d: -f1)
{
  awk -v n=$n 'NR>n+4 && /^;/ {split($0,c,";"); match(c[3],/^ *([0-9]+)/,t); match(c[4],/^ *([0-9]+)/,g); print "ALUTs", t[1], "registers", g[1]; exit}' $r
  # own ALUTs, tree ALUTs, own registers, the instance path (unique)
  awk -v n=$n 'NR>n+4 && /^;/ {split($0,c,";"); h=c[9]; gsub(/^ +| +$/,"",h); match(c[3],/\(([0-9]+)\)/,o); match(c[3],/^ *([0-9]+)/,t); match(c[4],/\(([0-9]+)\)/,g);
     sub(/.*dc_top:u_top\|/,"",h); sub(/.*dc_sys:u_sys\|/,"",h); sub(/.*core_top:ic\|/,"",h); if (o[1]>=60) print o[1], t[1], g[1], h} NR>n+4 && /^\+/ {exit}' $r | sort -k1 -n -r
} > $DC_SCRATCH/area_$tag.txt
head -1 $DC_SCRATCH/area_$tag.txt
