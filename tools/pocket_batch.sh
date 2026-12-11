#!/bin/bash
# pocket_batch.sh <tag> <seed>... : whole-system Pocket builds, all the seeds at once (at most 3 fits at once: the owner's limit), then one line a seed
#   with the ALMs and the worst of the 16 STA analyses (a seed is clean when that is >= 0). Router options on (EXTRA_QSF); the
#   work areas stay in $DC_SCRATCH/pocket_<tag>_s<seed> (keep the clean ones). Environment passes through (MACROS, NO_AUDIO=1, DBG_OVERLAY=2 ...).
#   Example: DBG_OVERLAY=2 tools/pocket_batch.sh prof 1 2 3
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh
export DC_SCRATCH=${DC_SCRATCH:-/tmp/pocket-dreamcast}
mkdir -p "$DC_SCRATCH"
tag=$1; shift
[ $# -le 4 ] || { echo "at most 4 seeds at once"; exit 2; }
q=$DC_SCRATCH/router.qsf
printf 'set_global_assignment -name ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM\nset_global_assignment -name ROUTER_EFFORT_MULTIPLIER 3.0\n' > $q
[ -n "$PS_OFF" ] && printf 'set_global_assignment -name PHYSICAL_SYNTHESIS_COMBO_LOGIC_FOR_AREA OFF\n' >> $q   # PS_OFF=1: no combinational physical synthesis for area (the project's qsf has it ON)
[ -n "$FIT_AGGR" ] || [ -e $DC_SCRATCH/fit_aggr ] && printf 'set_global_assignment -name OPTIMIZATION_MODE "AGGRESSIVE PERFORMANCE"\n' >> $q   # FIT_AGGR=1 (or the file fit_aggr in the work area): timing over area, for builds with room
[ -n "$QSF_LINES" ] && printf '%s\n' "$QSF_LINES" >> $q   # QSF_LINES="set_global_assignment -name ...": extra assignment lines of an experiment (several lines: separated by newlines)
for k in "$@"; do (EXTRA_QSF=$q tools/pocket_build.sh $k $tag > $DC_SCRATCH/${tag}_s$k.log 2>&1 &); done
sleep 30
while pgrep -f "pocket_build.sh [0-9]+ $tag\$" >/dev/null; do sleep 60; done
for k in "$@"; do
  d=$DC_SCRATCH/pocket_${tag}_s$k/project
  alm=$(grep -h "Logic utilization" $d/output_files/dreamcast.fit.summary 2>/dev/null | head -1 | sed 's/.*: *//')
  w=$(grep -hi "worst-case.*slack" $d/sta.log 2>/dev/null | grep -oE -- "-?[0-9]+\.[0-9]+\$" | sort -g | head -1)
  echo "$tag s$k: $alm  worst slack ${w:-none}"
done
