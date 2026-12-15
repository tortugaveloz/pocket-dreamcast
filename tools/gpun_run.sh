#!/bin/bash
# gpun_run.sh <ref|new> [pictures...] : runs the captured pictures (default: all in $GPUN_CAPS) on sim/gpun/build_<ref|new>/Vframe_top, VRAM dumps (after the TA and after the render) to $GPUN_OUT/<ref|new>/,
#   one RESULT line per picture in $GPUN_OUT/<ref|new>/results.txt.  The pictures run in parallel ($GPUN_JOBS, default 4).
T=$(cd "$(dirname "$0")/.." && pwd); w=$1; shift
CAPS=${GPUN_CAPS:-/tmp/pocket-dreamcast/gpun_caps}; OUT=${GPUN_OUT:-/tmp/pocket-dreamcast/gpun_out}/$w; mkdir -p $OUT
pics="$@"; [ -z "$pics" ] && pics=$(ls $CAPS/*.regs | sed 's|.*/||; s|\.regs$||')
rm -f $OUT/results.txt
run1() { p=$1; r=$($T/sim/gpun/build_$w/Vframe_top $CAPS/$p +outta=$OUT/$p.ta.vram +out=$OUT/$p.vram ${GPUN_ARGS} | grep RESULT); echo "$p $r" >> $OUT/results.txt; echo "$p $r"; }
export -f run1; export T w CAPS OUT GPUN_ARGS
printf '%s\n' $pics | xargs -P ${GPUN_JOBS:-4} -I{} bash -c 'run1 {}'
sort -o $OUT/results.txt $OUT/results.txt
