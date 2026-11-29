#!/bin/bash
# run3.sh <secs> <period> <stop-pressing-at> <outdir> : Return every period seconds from 20 s until the stop time; screenshot every 10 s; trigger file for traces
C=${SCRATCH:-/tmp}
export DISPLAY=:86 SDL_AUDIODRIVER=dummy FC_TRACE_TRIGGER=$C/cm/trigger
Xvfb :86 -screen 0 800x600x24 >/dev/null 2>&1 & XP=$!
sleep 2
$C/cm/fc/build/flycast -config config:Dynarec.Enabled=no "$C/sonic/Sonic Adventure (USA) (En,Ja,Fr,De,Es) (Rev A).cue" > $C/cm/run3.log 2>&1 & FP=$!
t0=$(date +%s); nk=20
for t in $(seq 10 10 $1); do
  while [ $(( $(date +%s) - t0 )) -lt $t ]; do
     if [ $(( $(date +%s) - t0 )) -ge $nk ]; then
        if [ $nk -lt $3 ]; then xdotool key --delay 200 Return; fi
        nk=$((nk+$2)); fi; sleep 0.5; done
  scrot -o $4/s_$(printf %03d $t).png
  echo "wall $t $(grep EMU $C/cm/run3.log | tail -1)" >> $C/cm/run3.times
done
kill $FP; kill $XP
