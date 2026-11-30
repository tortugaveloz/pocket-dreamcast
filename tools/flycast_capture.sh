#!/bin/bash
# flycast_capture.sh <tag> <total_seconds> : Sonic Adventure in the patched Flycast under Xvfb, Start every 4 s, a screenshot every 4 s, after HOLD_AT (default 300) s the up key is held down;
#   windows (snapshot + trace) as described in docs/cpu-perf.md 1: FCT_EVERY (million instructions), FCT_LEN (thousand), FCT_FIRST, FCT_SKIPIDLE
#   tools/replay_run.sh <tag-dir> then replays them on the RTL
C=${CAPTURE_ROOT:?set CAPTURE_ROOT: a directory holding the patched Flycast checkout (fcp/build/flycast, tools/flycast_trace.patch applied) and the Sonic Adventure image (sonic/*.cue)}
D=$C/$1; mkdir -p $D/shots
Xvfb :174 -screen 0 800x600x24 >/dev/null 2>&1 & XP=$!
sleep 2
export DISPLAY=:174 SDL_AUDIODRIVER=dummy
FCT_SKIPIDLE=1 FCT_EVERY=${FCT_EVERY:-400} FCT_LEN=${FCT_LEN:-1500} FCT_DIR=$D FCT_FIRST=${FCT_FIRST:-0} $C/fcp/build/flycast -config config:Dynarec.Enabled=no "$C/sonic/Sonic Adventure (USA) (En,Ja,Fr,De,Es) (Rev A).cue" > $D/run.log 2>&1 & FP=$!
t0=$(date +%s); echo $t0 > $D/t0.txt
n=0
while [ $(( $(date +%s) - t0 )) -lt $2 ]; do
  sleep 4
  if [ $(( $(date +%s) - t0 )) -lt ${HOLD_AT:-300} ]; then xdotool key --delay 150 Return; fi
  if [ $(( $(date +%s) - t0 )) -ge ${HOLD_AT:-300} ] && [ -z "$held" ]; then xdotool keydown Up; held=1; fi
  n=$((n+1))
  ffmpeg -loglevel error -y -f x11grab -video_size 800x600 -i :174 -frames:v 1 $D/shots/s$(printf %04d $(( $(date +%s) - t0 ))).png
done
kill $FP; sleep 1; kill $XP
