#!/bin/bash
# replay_run.sh <dir-with-wNNN.snap/.trc> [tb options...] : run tb_replay on every window of a Flycast capture (tools/replay.md), 8 in parallel.
#   writes <dir>/rp/wNNN.out (summary + accounting) and wNNN.pcs (per-PC table).  Example: tools/replay_run.sh $D +rlat=20 +skip=300000 +maxret=1200000
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
D=$1; shift
BIN=${SIM:-$T/sim/build_r/Vsh4_top}
TAG=${TAG:-rp}
mkdir -p $D/$TAG
one() {
  w=$1; shift
  b=$(basename $w .snap)
  [ -f $D/$TAG/$b.stub ] || python3 $T/tools/replay_stub.py $w $D/$TAG/$b.stub > /dev/null
  $BIN $w $D/$TAG/$b.stub +trc=$D/$b.trc +pcs=$D/$TAG/$b.pcs "$@" > $D/$TAG/$b.out 2>&1
}
export -f one; export D T BIN TAG
ls $D/w*.snap | xargs -P ${JOBS:-8} -I{} bash -c "one {} $*"
for f in $D/$TAG/w*.out; do echo "$(basename $f .out): $(head -1 $f | cut -c1-260)"; done
