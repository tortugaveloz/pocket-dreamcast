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
# the package's video.json is the 320 x 240 output of the default build; the build with the macro VGA480 (docs/macros.md) is 640 x 480: VGA480=1 tools/pocket_kit.sh ...
[ -n "$VGA480$RGB480I" ] && sed -i 's/"width": 320,/"width": 640,/; s/"height": 240,/"height": 480,/' $k/Cores/tortuga.Dreamcast/video.json
# the build without the memory card (VMU_OFF in MACROS): the kit's data.json has no Memory card slot (it would only create an empty save file)
[ -n "$VMU_OFF" ] && python3 -I - $k/Cores/tortuga.Dreamcast/data.json <<'PY2'
import json, sys
d = json.load(open(sys.argv[1])); d['data']['data_slots'] = [s for s in d['data']['data_slots'] if s['name'] != 'Memory card']
open(sys.argv[1], 'w').write(json.dumps(d, indent=4) + '\n')
PY2
# the install check: the worst setup / hold slack of every analysis
python3 - $k/dreamcast.sta.log <<'PY'
import re, sys
v = [float(m.group(1)) for m in re.finditer(r'Worst-case (?:setup|hold|recovery|removal) slack is (-?[0-9.]+)', open(sys.argv[1]).read())]
print("worst slack of %d analyses: %.3f ns -> %s" % (len(v), min(v), "CLEAN" if min(v) >= 0 else "NOT CLEAN: do not install"))
PY
