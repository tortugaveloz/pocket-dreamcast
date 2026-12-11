#!/bin/bash
# vmu_survey.sh <bios.bin> <dir with .vms> [seconds=45] [limit] : every .vms of the directory on a card (tools/vmu_mkcard.py), run on the model (sim/iss_run) and on the local oracle
# (testdata-local/oracle) through the scripted boot of tools/vmu_boot_script.sh, and the LCD at the end compared.  One line a game: pixels that differ between the two,
# and what the model shows (ON = some pixels lit; the game's own flash mode: ext=flash).
V=$(cd "$(dirname "$0")/.." && pwd); bios=$1; dir=$2; secs=${3:-45}; lim=${4:-1000}; n=0
ISS=${ISS_RUN:-$V/sim/iss_run}
for f in "$dir"/*.vms "$dir"/*.VMS; do
  [ -f "$f" ] || continue; n=$((n+1)); [ $n -gt $lim ] && break
  python3 $V/tools/vmu_mkcard.py /tmp/vmu_sv.vmu --game "$f" > /dev/null 2>&1 || { echo "$(basename "$f"): the card could not be built"; continue; }
  a=$($V/../testdata-local/oracle/oracle_run $bios /tmp/vmu_sv.vmu --seconds $secs $($V/tools/vmu_boot_script.sh) --dump $secs 2>/dev/null | grep '^[#.]' )
  m=$($ISS $bios /tmp/vmu_sv.vmu --seconds $secs $($V/tools/vmu_boot_script.sh) --dump $secs 2>&1)
  b=$(echo "$m" | grep '^[#.]')
  ext=$(echo "$m" | grep -o 'ext=[A-Za-z]*' | head -1)
  diffpx=$(paste -d' ' <(echo "$a" | fold -w1) <(echo "$b" | fold -w1) | awk '$1!=$2 {c++} END {print c+0}')
  lit=$(echo "$b" | tr -cd '#' | wc -c)
  printf "%-62s %-9s lit %4d  differ %4d\n" "$(basename "$f")" "$ext" "$lit" "$diffpx"
done
