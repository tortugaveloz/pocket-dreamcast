#!/bin/bash
# first_diff.sh <seed> [tb options] : first store that differs between a run without waits and a run with them
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${WORK:-/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/rand}
d=$W/r$1; shift
$T/sim/build_s/Vsh4_core $d/r.bin +v +maxcyc=400000 | grep "ST " | sed 's/^ *[0-9]* *//; s/ wait=.*//' > $d/st0.txt
$T/sim/build_s/Vsh4_core $d/r.bin +v +maxcyc=400000 "$@" | grep "ST " | sed 's/^ *[0-9]* *//; s/ wait=.*//' > $d/stw.txt
diff $d/st0.txt $d/stw.txt | head -${DL:-4}
