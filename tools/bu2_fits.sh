#!/bin/bash
# bu2_fits.sh <top> <tag> [number of seeds, default 16] [first seed, default 1] : runs tools/bu2_fit.sh in batches of 8 seeds and prints one summary:
#   slack per seed (worst corner), ALM, and the worst path (start -> end) of every seed below +0.05
top=$1; tag=$2; n=${3:-16}; s0=${4:-1}
T=$(cd "$(dirname "$0")/.." && pwd)
SNAP=${DC_SCRATCH:-/tmp/pocket-dreamcast}/bu2/snap_$tag; rm -rf $SNAP; mkdir -p $SNAP; cp ${BU2_FROM:-$T/rtl/bu2}/*.sv $SNAP/; cp ${BU2_FROM:-$T/rtl/bu2}/*.svh $SNAP/ 2>/dev/null; [ "$top" = bu2_core ] && rm -f $SNAP/bu2_fpw.sv $SNAP/bu2_top.sv; export BU2_SRC=$SNAP     # (the sources are copied once: the working tree may change while the fits run)
B=${BU2_BATCH:-8}
for ((b=0; b<n; b+=B)); do
  seeds=""; for ((k=b; k<b+B && k<n; k++)); do seeds="$seeds $((s0+k))"; done
  $T/tools/bu2_fit.sh $top "$seeds" ${BU2_PERIOD:-5.0} ${tag}_b$((b/B)) > /dev/null 2>&1
done
python3 - "$T/study/bu2" "$tag" <<'PY'
import sys, glob, re, os
d, tag = sys.argv[1:3]
rows = []
for f in sorted(glob.glob('%s/%s_b*/s*.txt' % (d, tag))):
    t = open(f).read()
    m = re.search(r's(\d+) T=.*ALM ([\d,]+) M10K (\d+) DSP (\d+)\s+setup85 (\S+) setup0 (\S+) worst-all (\S+) hold (\S+) minpulse (\S+)', t)
    if m:
        s, alm, m10, dsp, s85, s0, w, h, mp = m.groups(); rows.append((int(s), float(w), float(s85), float(s0), alm, m10, dsp, float(h), float(mp), os.path.dirname(f)))
rows.sort()
print('%s: %d seeds, closed (>=0): %d, within -0.1: %d, worse: %d;  ALM %s M10K %s DSP %s;  min hold %.3f min pulse %.3f' % (tag, len(rows), sum(r[1] >= 0 for r in rows), sum(-0.1 <= r[1] < 0 for r in rows), sum(r[1] < -0.1 for r in rows), rows[0][4] if rows else '?', rows[0][5] if rows else '?', rows[0][6] if rows else '?', min(r[7] for r in rows), min(r[8] for r in rows)))
print('slack per seed: ' + ' '.join('s%d:%+.3f' % (r[0], r[1]) for r in rows))
for r in rows:
    if r[1] < 0.05:
        p = '%s/paths0_s%d.txt' % (r[9], r[0])
        l = [x for x in open(p) if re.match(r'^; -?\d', x)][:1]
        if l:
            q = [x.strip() for x in l[0].strip().strip(';').split(';')]
            print('  s%d %+.3f  %s -> %s' % (r[0], r[1], re.sub(r'bu2_core:u\||bu2_\w+:', '', q[1])[:48], re.sub(r'bu2_core:u\||bu2_\w+:', '', q[2])[:48]))
PY
