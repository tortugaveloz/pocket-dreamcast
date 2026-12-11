#!/bin/bash
# spill_check.sh [capture ...] : TA_SPILL (docs/ta-spill.md) end to end on the frame bench (sim/soc tb_frame, the GPU alone with the Pocket's video-memory timing:
#   dc_vram_arb, dc_vmem, the two PSRAM models): each capture (tb_snap +cap= prefix; default ChuChu puzzle 1P stage 1 worst picture, stage 8 "Lots of mice") is
#   replayed three times (the TA stream, then the render): with the records and lists moved to free video memory and no limit at all (tools/ta_nolimit.py: the
#   reference), as the tree is without TA_SPILL (the graceful overflow only), and with TA_SPILL. Prints the pixels of the 320 x 240 picture that differ from the reference.
#   Environment: W=/tmp/dir (work area; default $DC_SCRATCH/spill_check), CAPDIR=~/dc-capture/chuchu, PASSES=4 (the graceful overflow's level adapts a picture at a time),
#   MUT="rtl/gpu/file.sv|old text|new text" : the build of the TA_SPILL run is from a copy of the tree with that one text replaced (a mutation: the pixels must differ).
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh
T=$(pwd)
W=${W:-${DC_SCRATCH:-/tmp/pocket-dreamcast}/spill_check}; CAPDIR=${CAPDIR:-$HOME/dc-capture/chuchu}; PASSES=${PASSES:-4}
CAPS=${*:-"chu2_cap88 chu4_cap25"}
mkdir -p $W/src; rm -rf $W/src/*; tar cf - --exclude='build*' --exclude='fb_*' rtl sim | tar xf - -C $W/src
if [ -n "$MUT" ]; then
  python3 -I - "$W/src" "$MUT" <<'PY' || exit 2
import sys
d, m = sys.argv[1:3]; f, old, new = m.split('|', 2)
p = d + '/' + f; s = open(p).read()
if old not in s: print('mutation: text not found in', f); sys.exit(1)
open(p, 'w').write(s.replace(old, new, 1))
PY
fi
build() {   # build <dir> <extra verilator args>
  ( cd $W/src/sim/soc && make frame FB=$1 FRAMEDEF="-GISP_L=1 -GMODVOL=0 -GYUV=2 $2" > $W/build_$1.log 2>&1 ) || { tail -5 $W/build_$1.log; exit 1; }
}
build fb_off ""; build fb_on "+define+TA_SPILL"
cmp_fb() {  # cmp_fb <reference dump> <dump>: pixels of the 320 x 240 picture (FB_W_SOF1 0x200000, 640 pixels a row) that differ
  python3 -I - "$1" "$2" <<'PY'
import sys
a = open(sys.argv[1], 'rb').read(); b = open(sys.argv[2], 'rb').read()
n = 0
for y in range(240):
    o = 0x200000 + y * 1280
    ra, rb = a[o:o + 640], b[o:o + 640]
    if ra != rb: n += sum(1 for x in range(0, 640, 2) if ra[x:x + 2] != rb[x:x + 2])
print(n)
PY
}
for c in $CAPS; do
  p=$CAPDIR/$c.pic1
  python3 -I tools/ta_nolimit.py $p $W/nl_$c > /dev/null
  F=$W/src/sim/soc
  ( cd $W; PASSES=$PASSES $F/fb_off/Vframe_top nl_$c +mode=3 +png=nl_$c.vram > nl_$c.log 2>&1 ) &
  ( cd $W; PASSES=$PASSES $F/fb_off/Vframe_top $p +mode=3 +png=off_$c.vram > off_$c.log 2>&1 ) &
  ( cd $W; PASSES=$PASSES $F/fb_on/Vframe_top $p +mode=3 +png=on_$c.vram > on_$c.log 2>&1 ) &
  wait
  for v in off on; do
    echo "$c $v: $(grep 'CNT triangles' $W/${v}_$c.log | tail -1 | sed 's/nb_fail.*//'), pixels differing from the no-limit picture: $(cmp_fb $W/nl_$c.vram $W/${v}_$c.vram) of 76800"
  done
done
