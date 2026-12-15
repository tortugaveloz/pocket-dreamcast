#!/bin/bash
# gpu_summary.sh <tag> : summary of the batches <tag>_b*: closed seeds (setup >= 0 in all corners AND hold >= 0 AND min pulse >= 0), slack per seed, ALM / M10K / DSP
T=$(cd "$(dirname "$0")/.." && pwd)
python3 - "$T/study/gpu-new" "$1" <<'PY'
import sys, glob, re
d, tag = sys.argv[1:3]
rows = []
for f in sorted(glob.glob('%s/%s_b*/s*.txt' % (d, tag))):
    t = open(f).read()
    m = re.search(r's(\d+) T=\S+: ALM ([\d,]+) M10K (\d+) DSP (\d+) REG (\d+)\s+setup85 (\S+) setup0 (\S+) worst-all (\S+) hold (\S+) minpulse (\S+)', t)
    if m:
        s, alm, m10, dsp, reg, s85, s0, w, h, mp = m.groups(); rows.append((int(s), float(w), int(alm.replace(',', '')), int(m10), int(dsp), int(reg), float(h), float(mp)))
rows.sort()
if not rows: print(tag, 'no results'); sys.exit()
cl = [r for r in rows if r[1] >= 0 and r[6] >= 0 and r[7] >= 0]
import statistics as st
print('%s: %d seeds, CLOSED %d (%.0f %%) [setup>=0 %d]; ALM mean %.0f (%d-%d) M10K %d DSP %d REG %.0f; worst setup mean %+.3f; min hold %+.3f min pulse %+.3f' % (tag, len(rows), len(cl), 100.*len(cl)/len(rows), sum(r[1] >= 0 for r in rows),
      st.mean(r[2] for r in rows), min(r[2] for r in rows), max(r[2] for r in rows), rows[0][3], rows[0][4], st.mean(r[5] for r in rows), st.mean(r[1] for r in rows), min(r[6] for r in rows), min(r[7] for r in rows)))
print('slack per seed: ' + ' '.join('s%d:%+.3f' % (r[0], r[1]) for r in rows))
print('closed seeds: ' + ' '.join('s%d' % r[0] for r in cl))
PY
