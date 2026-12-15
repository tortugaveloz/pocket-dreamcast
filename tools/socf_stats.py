#!/usr/bin/env python3
"""socf_stats.py <summary.txt>... : seeds, mean / sd / best / worst of the 200 MHz-domain slack (worse of slow 85 C / slow 0 C), closed seeds (worst of all analyses >= 0), mean ALM."""
import sys, re, statistics as st
for f in sys.argv[1:]:
    v = []; c = 0; alm = []; allw = []
    for l in open(f):
        m = re.search(r'ALM ([\d,]+) .*200-200 (\S+)/(\S+) .*worst (\S+) (\S+)', l)
        if not m: continue
        alm.append(int(m.group(1).replace(',', ''))); v.append(min(float(m.group(2)), float(m.group(3)))); allw.append(float(m.group(4))); c += l.rstrip().endswith('CLOSED')
    if v: print('%s: %d seeds, 200-domain mean %+.3f sd %.3f best %+.3f worst %+.3f, >=0: %d, closed (all): %d, ALM %d' % (f.split('/')[-2], len(v), st.mean(v), st.pstdev(v), max(v), min(v), sum(x >= 0 for x in v), c, st.mean(alm)))
