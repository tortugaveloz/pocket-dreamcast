#!/usr/bin/env python3
"""gpusoc_table.py <summary.tsv> : the sweep's per-seed table as markdown plus the statistics (tools/gpusoc_sweep.sh writes the tsv)."""
import sys, re, statistics as st
rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
rows.sort(key=lambda r: int(r[0]))
print('| seed | ALM | M10K | DSP | regs | setup slow85 | setup slow0 | hold min (4 corners) | min pulse | worst of all | closed |')
print('|---|---|---|---|---|---|---|---|---|---|---|')
w = []; alm = []; nclosed = 0; ws = []
for r in rows:
    seed, a, m, d, rg, cols, worst, ok = r[:8]
    c = {x.split(':')[0]: [float(v) for v in x.split(':')[1].split('/')] for x in cols.split()}
    hold = min(c[k][1] for k in c); pulse = min(c[k][2] for k in c)
    s85 = c['slow85'][0]; s0 = c['slow0'][0]
    wv = float(worst.split()[1])
    print(f'| {seed} | {a} | {m} | {d} | {rg} | {s85:+.3f} | {s0:+.3f} | {hold:+.3f} | {pulse:+.3f} | {wv:+.3f} | {"**yes**" if ok == "CLOSED" else "no"} |')
    alm.append(int(a)); w.append(wv); nclosed += ok == 'CLOSED'
n = len(rows)
print(f'\n{n} seeds, {nclosed} closed ({100*nclosed/n:.1f} %); ALM mean {st.mean(alm):.0f} (min {min(alm)}, max {max(alm)}); worst slack mean {st.mean(w):+.3f}, median {st.median(w):+.3f}, best {max(w):+.3f}, sd {st.pstdev(w):.3f}')
