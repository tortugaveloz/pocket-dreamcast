#!/bin/bash
# vmu_games_lockstep.sh <bios.bin> <dir with .vms> <name>... : the RTL against the model in lockstep (sim/tb_vmu bios: every register and RAM compared every machine cycle) with the real firmware
# and each named game, through the boot script and some key presses in the game (A, Right, Up, A), 50 s of VMU time.  One Verilator run at a time.
V=$(cd "$(dirname "$0")/.." && pwd); bios=$1; dir=$2; shift 2
for g in "$@"; do
  python3 $V/tools/vmu_mkcard.py /tmp/vmu_gl.vmu --game "$dir/$g" > /dev/null || continue
  r=$($V/sim/build_core/Vvmu_core bios $bios /tmp/vmu_gl.vmu 50 $($V/tools/vmu_boot_script.sh) --press 30:10:0.3 --press 32:08:0.3 --press 34:01:0.3 --press 36:10:0.3 --press 40:20:0.3 --press 42:04:0.3 2>&1 | tail -1)
  printf "%-45s %s\n" "$g" "$r"
done
