#!/bin/bash
# nightly.sh [<out dir>]: the core from the sources as they are, as the zip a user unpacks onto the Pocket's SD card.
#
# No seed is searched for: the CPU is synthesized (tools/cpu_vqm.sh) and the console fitted with the one fit recorded in tools/nightly.env,
# and the zip is made only if that fit closes timing in every analysis. If it does not -- the sources have changed since the record --
# this fails, and a seed sweep is due (tools/pocket_batch.sh).
#
# Needs Quartus (QUARTUS_BIN: its bin directory) and Python 3.   -> <out dir>/tortuga.Dreamcast_nightly_<date>_<commit>.zip  (default: ./nightly)
set -eo pipefail
W=$(cd "$(dirname "$0")/.." && pwd)
cd "$W"
OUT=$(mkdir -p "${1:-$W/nightly}" && cd "${1:-$W/nightly}" && pwd)
export DC_SCRATCH=${DC_SCRATCH:-/tmp/pocket-dreamcast-nightly}
set -a; . tools/nightly.env; set +a
. tools/env.sh

echo "nightly: the CPU netlist ($CPU_MACROS)"
mkdir -p "$DC_SCRATCH/vqm"
DC_SCRATCH="$DC_SCRATCH/vqm" tools/cpu_vqm.sh "$DC_SCRATCH/vqm/sh4_cpu.vqm"
export CPU_VQM="$DC_SCRATCH/vqm/sh4_cpu.vqm"

echo "nightly: the console, fitter seed $SEED"
tools/pocket_batch.sh nightly "$SEED"
B="$DC_SCRATCH/pocket_nightly_s$SEED"
if [ ! -s "$B/project/output_files/dreamcast.rbf" ]; then
    echo "nightly: the compile failed ($DC_SCRATCH/nightly_s$SEED.log)"; tail -20 "$DC_SCRATCH/nightly_s$SEED.log"; exit 1
fi
grep -h "Logic utilization" "$B/project/output_files/dreamcast.fit.summary"
worst=$(grep -h "Worst-case.*slack" "$B/project/sta.log" | grep -oE -- "-?[0-9]+\.[0-9]+$" | sort -g | head -1)
echo "nightly: worst slack of the analyses: $worst ns"
if ! awk -v w="$worst" 'BEGIN { exit !(w != "" && w >= 0) }'; then
    echo "nightly: seed $SEED does not close timing with these sources: no zip. A seed sweep is due."
    exit 1
fi

day=$(date +%Y-%m-%d)
commit=$(git rev-parse --short HEAD)
name=tortuga.Dreamcast_nightly_${day//-/}_$commit
K="$DC_SCRATCH/kit"
tools/pocket_kit.sh "$B" "$K" > /dev/null
sed -i "s/\"version\": \"[^\"]*\"/\"version\": \"nightly ${day//-/} $commit\"/; s/\"date_release\": \"[^\"]*\"/\"date_release\": \"$day\"/" "$K/Cores/tortuga.Dreamcast/core.json"
rm -f "$OUT/$name.zip"
(cd "$K" && python3 -c "
import sys, zipfile, os
z = zipfile.ZipFile(sys.argv[1], 'w', zipfile.ZIP_DEFLATED)
for top in ('Cores', 'Platforms'):
    for d, _, fs in os.walk(top):
        for f in sorted(fs): z.write(os.path.join(d, f))
z.close()" "$OUT/$name.zip")
echo "nightly: $OUT/$name.zip"
