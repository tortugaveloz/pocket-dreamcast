#!/usr/bin/env python3
"""fps15_cpi.py log... : the CPI of the build phase of each picture of a tb_snap log (LISTINIT to the first list end, clocks / retired instructions of the EV lines):
independent of the content of the picture (the game's detail depends on the timing, so spans of runs with another V-blank pattern are not comparable)."""
import re, sys
for fn in sys.argv[1:]:
    ev = []
    for l in open(fn, errors='ignore'):
        m = re.match(r'\s*(\d+) EV (\w+) (\d+).* ret=(\d+) ', l)
        if m: ev.append((int(m.group(1)), m.group(2), int(m.group(4))))
    st = [c for c, k, r in ev if k == 'STARTRENDER']
    out = []
    li_all = [(c, r) for c, k, r in ev if k == 'LISTINIT']
    for c0, r0 in li_all:
        le = [(c, r) for c, k, r in ev if k == 'LISTEND' and c > c0]
        if not le: continue
        c1, r1 = le[0]
        # skip pictures with a wait loop inside (idle=0 here: the first list end ends the build)
        out.append('build %.2f M clk %.2f M instr CPI %.3f' % ((c1 - c0) / 1e6, (r1 - r0) / 1e6, (c1 - c0) / max(r1 - r0, 1)))
    print('%s: %s' % ('/'.join(fn.split('/')[-2:]), ' | '.join(out)))
