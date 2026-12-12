#!/bin/bash
# bu_queue.sh <jobs file> [parallel=2]: each line "srcdir top period seed tag [extra.qsf]" is run through tools/bu_fit.sh, at most <parallel> at a time
T=$(cd "$(dirname "$0")/.." && pwd)
P=${2:-2}
grep -v '^#' $1 | xargs -P $P -L 1 bash -c "$T/tools/bu_fit.sh \"\$@\" > /dev/null 2>&1" _
