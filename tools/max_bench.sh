#!/bin/bash
# max_bench.sh TAG "extra +define+ flags" [snaps] [cycles] : the snap sim (JSR attract mode, tools/jsr_bench.sh) of THIS worktree with the lean + TA-levers SoC configuration
#   (tools/fps100ta.env: NO_AUDIO, TA levers) and the CPU macros of $CPU_DEFS (default: the lean build's FPUSHARE FPUOV PREF DIV4) plus the extra defines of the call.
#   Prints the picture rates, the spans and the build-phase CPI (tools/f15_span.py, tools/fps15_cpi.py). Logs in /tmp/f15m/<TAG>.
cd "$(dirname "$0")/.." || exit 1
TAG=$1; EXTRA=$2; SNAPS=${3:-"5 9 13"}; CYC=${4:-22000000}
CPU_DEFS=${CPU_DEFS:-"+define+FPUSHARE=1 +define+FPUOV=1 +define+PREF=1 +define+DIV4=1"}
BASE="$CPU_DEFS +define+NO_AUDIO=1 +define+TA_SPILL=1 +define+TA_STREAM=1 +define+TA_BINOV=1 +define+TA_NOMIPK=1 +define+TA_EMDLY=3 +define+TA_INTCV=1 +define+TA_MVSKIP=1"
OUT=/tmp/f15m/$TAG; mkdir -p $OUT
DEFS="$BASE $EXTRA" TAG=m_$TAG OUT=$OUT SNAPS="$SNAPS" CYCLES=$CYC IDLE=8c227a,8c227b,8c225b tools/jsr_bench.sh
python3 tools/f15_span.py $(for n in $SNAPS; do echo $OUT/snap$n.log; done)
python3 tools/fps15_cpi.py $(for n in $SNAPS; do echo $OUT/snap$n.log; done)
