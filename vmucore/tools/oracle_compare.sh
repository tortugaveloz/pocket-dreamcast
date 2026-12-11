#!/bin/bash
# oracle_compare.sh <bios.bin> <card.vmu> [seconds=32] [dump times...] : the model (sim/iss_run) and the local oracle driver (testdata-local/oracle/oracle_run, the user-supplied
# C emulator's CPU core) run the same scripted boot (tools/vmu_boot_script.sh); the LCD text of each dump time is compared.  Prints the number of differing pixels.
V=$(cd "$(dirname "$0")/.." && pwd); bios=$1; card=$2; secs=${3:-32}; shift 3; dumps=${@:-21 25 31}
d=""; for t in $dumps; do d="$d --dump $t"; done
$V/../testdata-local/oracle/oracle_run $bios $card --seconds $secs $($V/tools/vmu_boot_script.sh) $d | grep -v '^----' > /tmp/oc_a.txt
${ISS_RUN:-$V/sim/iss_run} $bios $card --seconds $secs $($V/tools/vmu_boot_script.sh) $d | grep -v '^----\|^end' | sed 's/   display.*//' > /tmp/oc_b.txt
diff /tmp/oc_a.txt /tmp/oc_b.txt > /tmp/oc_d.txt && echo "LCD and icons identical at $dumps" || { echo "DIFFERENT: $(grep -c '^[<>]' /tmp/oc_d.txt) lines"; head -20 /tmp/oc_d.txt; }
