#!/bin/bash
# frame_match.sh <bios.bin> <game.vms> [t=45] : does the model's LCD at time t appear among the oracle's LCDs sampled every 0.1 s in t +- 3 s?  (animated games run at slightly
# different phases in two emulators; an equal frame within a few seconds means the same game state sequence.)  Prints the offset of the first match or NONE.
V=$(cd "$(dirname "$0")/.." && pwd); bios=$1; game=$2; t=${3:-45}
python3 $V/tools/vmu_mkcard.py /tmp/vmu_fm.vmu --game "$game" > /dev/null
${ISS_RUN:-$V/sim/iss_run} $bios /tmp/vmu_fm.vmu --seconds $t $($V/tools/vmu_boot_script.sh) --dump $t | grep '^[#.]' > /tmp/fm_iss.txt
d=""; for i in $(seq 0 60); do d="$d --dump $(python3 -c "print($t-3+$i*0.1)")"; done
$V/../testdata-local/oracle/oracle_run $bios /tmp/vmu_fm.vmu --seconds $((t+4)) $($V/tools/vmu_boot_script.sh) $d 2>/dev/null | python3 -c "
import sys
ref=open('/tmp/fm_iss.txt').read().split()
cur=[]; frames=[]; hdr=None
for l in sys.stdin:
    l=l.strip()
    if l.startswith('----'):
        hdr=l; cur=[]; frames.append([hdr,cur])
    elif l and l[0] in '#.': cur.append(l)
for h,rows in frames:
    if rows==ref: print('MATCH at', h); sys.exit(0)
print('NONE of', len(frames), 'frames')
"
