#!/bin/bash
# max_games.sh <tag> "<defines>" [cycles] : the game snapshots (JSR 5 / 9 / 13, ChuChu stage 1 snap60, Sonic Adventure snap4 / 6, Sonic Adventure 2 snap54) on the whole console of THIS worktree
#   (sim/soc build_snap_<tag>), logs /tmp/f15m/games/<tag>_*.log, captures (+cap: the video memory after each picture) /tmp/f15m/games/<tag>_*. Stubs / discs as of /tmp/f100/runsims.sh.
t=$1; DEFS=$2; CYC=${3:-30000000}
cd "$(dirname "$0")/../sim/soc" || exit 1; . ../../tools/env.sh
C=~/dc-capture; O="+cycles=$CYC +every=10000000 +idle=0"; G=/tmp/f15m/games; mkdir -p $G
make snap SB=build_snap_$t SNAPDEF="$DEFS" > /tmp/f15m/games_build_$t.log 2>&1 || { tail -5 /tmp/f15m/games_build_$t.log; exit 1; }
B=./build_snap_$t/Vsnap_top
for n in 5 9 13; do $B $C/gfly/jsr1/snap$n $C/jsr/t$n.rom +flash=$C/jsr/t$n.flash +disc=$C/jsr/jsr.dcimg $O $( [ $n = 9 ] && echo +cap=$G/${t}_jsr9 ) > $G/${t}_jsr$n.log 2>&1 & done
$B $C/gfly/chu2/snap60 $C/chuchu/chu2_t60.rom +flash=$C/chuchu/chu2_t60.flash +disc=$C/chuchu/chuchu.dcimg $O +cap=$G/${t}_chu60 > $G/${t}_chu60.log 2>&1 &
for n in 4 6; do $B $C/s2/snap$n /tmp/f100/stubs/s2_$n.rom +flash=/tmp/f100/stubs/s2_$n.flash +disc=$C/sonic.dcimg $O > $G/${t}_sa1_s$n.log 2>&1 & done
$B $C/sa2/ground/snap54 $C/sa2/ground/g54.rom +flash=$C/sa2/ground/g54.flash +disc=$C/sonic.dcimg $O +cap=$G/${t}_sa2 > $G/${t}_sa2.log 2>&1 &
wait
