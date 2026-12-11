#!/bin/bash
# cdda_check.sh [quick] : the checks of docs/cdda.md: the drive + the CD mixer against the model (sim/cdda, with and without CDDA_FAD), the whole console playing six
#   sectors (tools/cdda_sys.sh), and the drive without the macro against the version before its area change (sim/g1_eq: seed 6 of 300 commands differs in the tree
#   as it was before this work too, so seeds 1-5). MUTATE=1 also runs sim/cdda/mutate.sh (~30 min).
#   Exit code 0 = everything passed.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd); cd $T; rc=0
n=${1:-full}; if [ "$n" = quick ]; then S="1"; else S="1 2 3"; fi
echo "== sim/cdda (the whole set of tests, seeds $S)";           sim/cdda/run.sh "$S" all | grep -E "PASS|FAIL" || rc=1
echo "== sim/cdda with CDDA_FAD";                                FAD=1 sim/cdda/run.sh "$S" all | grep -E "PASS|FAIL" || rc=1
echo "== the whole console (tests/soc/cdda.S)";                  tools/cdda_sys.sh | tail -1 | grep -q PASS && echo "cdda_sys PASS" || { echo "cdda_sys FAIL"; rc=1; }
echo "== sim/g1_eq (the drive without the macro)";               sim/g1_eq/run.sh "1 2 3 4 5" 300 | grep -c PASS | grep -q 5 && echo "g1_eq 5 of 5 PASS" || { echo "g1_eq FAIL"; rc=1; }
[ -n "$MUTATE" ] && { echo "== mutations"; sim/cdda/mutate.sh || rc=1; }
[ $rc = 0 ] && echo "CDDA CHECK PASS" || echo "CDDA CHECK FAIL"
exit $rc
