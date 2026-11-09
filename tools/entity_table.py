#!/usr/bin/env python3
"""entity_table.py <fitdir> : ALMs / registers / DSP / memory bits per entity from the fitter report (own resources, not children)."""
import re, sys
t = open(sys.argv[1] + '/out/p.fit.rpt', errors='replace').read()
i = t.index('; Fitter Resource Utilization by Entity')
sec = t[i:i + 400000]
rows = []
for l in sec.split('\n'):
    if not l.startswith(';') or '|' not in l: continue
    c = [x.strip() for x in l.strip('; \n').split(';')]
    if len(c) < 14: continue
    name = c[0]
    own = lambda s: float(re.search(r'\(([\d.]+)\)', s).group(1)) if '(' in s else float(s)
    tot = lambda s: float(re.match(r'([\d.]+)', s).group(1))
    try:
        rows.append((name, own(c[1]), tot(c[1]), own(c[7]), own(c[8]) if False else own(c[10]), own(c[11]) if len(c) > 11 else 0))
    except Exception: pass
print(f"{'entity':34s} {'ALMs(own)':>10s} {'ALMs(tree)':>10s} {'regs':>6s} {'M10K':>5s} {'DSP':>4s}")
for r in rows: print(f"{r[0]:34s} {r[1]:10.0f} {r[2]:10.0f} {r[3]:6.0f} {r[4]:5.0f} {r[5]:4.0f}")
