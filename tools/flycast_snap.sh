#!/bin/bash
# flycast_snap.sh <tag> <total_seconds> : Sonic Adventure in the patched Flycast under Xvfb (the real boot ROM and flash image: XDG_DATA_HOME/flycast/dc_boot.bin and dc_nvmem.bin),
#   Start every 4 s until HOLD_AT (default 300) s, then the up key held; at the first TA_LIST_INIT after each time in GPT (a list of milliseconds of the console's time,
#   e.g. 60000,70000) a snapshot of the whole machine goes to $CAPTURE_ROOT/<tag>/snapN (cpu.bin, ram.bin, vram.bin, aram.bin, regs.bin), a screenshot every 4 s to shots/.
#   The Flycast is tools/flycast_trace.patch + tools/flycast_snap.patch.  tools/snap_stub.py makes the boot code from a snapshot, sim/soc `make snap` is the bench (docs/gpu-perf.md).
C=${CAPTURE_ROOT:?set CAPTURE_ROOT: a directory holding the patched Flycast checkout (fcp/build/flycast), the Sonic Adventure image (sonic/*.cue) and xdg/data/flycast/ with the boot ROM and the flash image}
D=$C/$1; mkdir -p $D/shots
Xvfb :181 -screen 0 800x600x24 >/dev/null 2>&1 & XP=$!
sleep 2
export DISPLAY=:181 SDL_AUDIODRIVER=dummy
XDG_DATA_HOME=$C/xdg/data XDG_CONFIG_HOME=$C/xdg/config GP_DUMP_T=${GPT:?set GPT} GP_DIR=$D FCT_EVERY=100000 FCT_FIRST=100000 FCT_DIR=$D \
  $C/fcp/build/flycast -config config:Dynarec.Enabled=no "$C/sonic/Sonic Adventure (USA) (En,Ja,Fr,De,Es) (Rev A).cue" > $D/run.log 2>&1 & FP=$!
t0=$(date +%s); echo $t0 > $D/t0.txt
while [ $(( $(date +%s) - t0 )) -lt $2 ]; do
  sleep 4
  if [ $(( $(date +%s) - t0 )) -lt ${HOLD_AT:-300} ]; then xdotool key --delay 150 Return; fi
  if [ $(( $(date +%s) - t0 )) -ge ${HOLD_AT:-300} ] && [ -z "$held" ]; then xdotool keydown Up; held=1; fi
  ffmpeg -loglevel error -y -f x11grab -video_size 800x600 -i :181 -frames:v 1 $D/shots/s$(printf %04d $(( $(date +%s) - t0 ))).png
done
kill $FP; sleep 1; kill $XP
