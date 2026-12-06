#!/bin/bash
# pocket_kit.sh <build dir> <kit dir> [boot ROM image] : the files for the Pocket's SD card from a pocket_build.sh project: the core's
#   package (pocket/pkg) with dreamcast.rev (the bit-reversed bitstream), the timing summary of the build (sta.log) for the install
#   check, and the boot ROM image as Assets/dreamcast/common/dc_boot.bin (a file of the user's: only ever in the kit, never in the repository).
T=$(cd "$(dirname "$0")/.." && pwd)
b=$1; k=$2; bios=$3
rm -rf $k; mkdir -p $k
cp -r $T/pocket/pkg/. $k/
python3 -I $T/tools/package_bitstream.py $b/project/output_files/dreamcast.rbf $k/Cores/tortuga.Dreamcast/dreamcast.rev
cp $b/project/sta.log $k/dreamcast.sta.log
mkdir -p $k/Assets/dreamcast/common
[ -n "$bios" ] && cp "$bios" $k/Assets/dreamcast/common/dc_boot.bin
find $k -name .gitkeep -delete
# the 240p build (VID240=1: macros CABLE_RGB VID240 ...): the Pocket's scaler takes 320 x 240 pictures
[ -n "$VID240" ] && sed -i 's/"width": 640,/"width": 320,/; s/"height": 480,/"height": 240,/' $k/Cores/tortuga.Dreamcast/video.json
# the install check: the worst setup / hold slack of every analysis
python3 - $k/dreamcast.sta.log <<'PY'
import re, sys
v = [float(m.group(1)) for m in re.finditer(r'Worst-case (?:setup|hold|recovery|removal) slack is (-?[0-9.]+)', open(sys.argv[1]).read())]
print("worst slack of %d analyses: %.3f ns -> %s" % (len(v), min(v), "CLEAN" if min(v) >= 0 else "NOT CLEAN: do not install"))
PY
