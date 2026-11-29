#!/bin/bash
# run2.sh <tag> <total_seconds> : like run1.sh, shots every 4 s (wall), after 300 s the up key is held down (Sonic runs)
C=/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad
D=$C/cpupipe/$1; mkdir -p $D/shots
Xvfb :174 -screen 0 800x600x24 >/dev/null 2>&1 & XP=$!
sleep 2
export DISPLAY=:174 SDL_AUDIODRIVER=dummy
FCT_SKIPIDLE=1 FCT_EVERY=${FCT_EVERY:-400} FCT_LEN=${FCT_LEN:-1500} FCT_DIR=$D FCT_FIRST=${FCT_FIRST:-0} $C/cpupipe/fcp/build/flycast -config config:Dynarec.Enabled=no "$C/sonic/Sonic Adventure (USA) (En,Ja,Fr,De,Es) (Rev A).cue" > $D/run.log 2>&1 & FP=$!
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
