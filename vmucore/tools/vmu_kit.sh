#!/bin/bash
# vmu_kit.sh <build dir of vmu_build.sh> <kit dir> : the files for the Pocket's SD card: the package (vmucore/pkg) with vmu.rev (the bit-reversed bitstream) and the timing summary of the
# build for the install check.  The firmware is NOT in the kit (docs/vmucore.md 2); nothing is installed anywhere by this script.
V=$(cd "$(dirname "$0")/.." && pwd); b=$1; k=$2
rm -rf $k; mkdir -p $k; cp -r $V/pkg/. $k/
python3 -I $V/../tools/package_bitstream.py $b/project/output_files/vmu.rbf $k/Cores/tortuga.DreamcastVMU/vmu.rev
cp $b/project/sta.log $k/vmu.sta.log
mkdir -p $k/Assets/dreamcast/common $k/Assets/dreamcast/tortuga.DreamcastVMU
touch $k/Assets/dreamcast/common/.gitkeep; find $k -name .gitkeep -delete
python3 - $k/vmu.sta.log <<'PY'
import re, sys
v = [float(m.group(1)) for m in re.finditer(r'Worst-case (?:setup|hold|recovery|removal) slack is (-?[0-9.]+)', open(sys.argv[1]).read())]
print("worst slack of %d analyses: %.3f ns -> %s" % (len(v), min(v), "CLEAN" if min(v) >= 0 else "NOT CLEAN: do not install"))
PY
