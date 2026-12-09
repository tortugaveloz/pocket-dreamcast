#!/bin/bash
# jsr_bench.sh [snapshots] : the picture rate of Jet Set Radio's attract mode (the title screen with PRESS START and the camera flying over the city) in the
#   RTL simulation of the whole console with the Pocket's configuration (tools/nightly.env), docs/profile-jsr.md.
#   One line is printed at the end:   JSR attract: N.NN pictures/s (...)        (the Pocket measures 9.2)
#   Environment:  SNAPS="5 7 9 11 13"   which Flycast snapshots (5 s apart from guest second 30: 5 = 55 s ... 13 = 95 s; the title flyover is 55-100 s)
#                 CYCLES=50000000       clocks run for each (a picture is 8-12 M clocks; the first STARTRENDER comes 9-11 M clocks in)
#                 DEFS="+define+X=1"    extra Verilator defines (a change under test: e.g. +define+NO_AUDIO=1, or the macro of an RTL option)
#                 TAG=base              the build directory sim/soc/build_jsr_<TAG> and the logs in $OUT
#                 OUT=/tmp/jsr_<TAG>    logs (<OUT>/snap<N>.log)
#                 IDLE=8c227a,8c227b,8c225b   256-byte blocks of the game's wait loops (their clocks are left out of the issue-slot / front-end accounting)
#                 DROP="NOPF"   release macros to leave out (here: the next-line prefetch of the operand cache on)
#                 PROF="+prof=/path"    per-block clock profile (10 times slower: only for one snapshot at a time)
#   Runs: one process a snapshot, all at once (about 60 K clocks a second each when the machine is idle: 50 M clocks = 15 minutes).
#   Needs the capture directory $JSR (default ~/dc-capture/jsr: stubs t<N>.rom/.flash made by tools/snap_stub.py with SKIP_ADST=1 from the Flycast snapshots of
#   ~/dc-capture/gfly/jsr1/snap<N>, and jsr.dcimg made by tools/make_disc_image.py): see docs/profile-jsr.md 2 for how to make them.
cd "$(dirname "$0")/../sim/soc" || exit 1
. ../../tools/env.sh
JSR=${JSR:-$HOME/dc-capture/jsr}; SNAPS=${SNAPS:-"5 7 9 11 13"}; CYCLES=${CYCLES:-50000000}; TAG=${TAG:-base}; OUT=${OUT:-/tmp/jsr_$TAG}
SNAPDIR=${SNAPDIR:-$HOME/dc-capture/gfly/jsr1}
# the Pocket's release configuration (tools/nightly.env: MACROS, CUT_*)
REL="ICACHE_DM32 ICACHE_HASH DCACHE_EF DCACHE32 NOPF BHT1 GPU_TAF VID_XSHN=4 SPG_ADAPT RSCALE TC_BLK TP16 ISP_L1 GPU_NOMODVOL GPU_NOYUV GPU_NO888P GPU_NORCACHE AICA_NOFILT AICA_NONOISE AUD_HOLD AICA_NOLFO CABLE_RGB"
D=""; for m in $REL; do case " $DROP " in *" $m "*) continue;; esac; D="$D +define+$m"; done
B=build_jsr_$TAG
make snap SB=$B SNAPDEF="$D $DEFS" > /tmp/jsr_build_$TAG.log 2>&1 || { tail -5 /tmp/jsr_build_$TAG.log; exit 1; }
mkdir -p $OUT
for n in $SNAPS; do
  ./$B/Vsnap_top $SNAPDIR/snap$n $JSR/t$n.rom +flash=$JSR/t$n.flash +disc=$JSR/jsr.dcimg +cycles=$CYCLES +every=10000000 +idle=${IDLE:-0} $PROF > $OUT/snap$n.log 2>&1 &
done
wait
python3 ../../tools/jsr_report.py $(for n in $SNAPS; do echo $OUT/snap$n.log; done)
