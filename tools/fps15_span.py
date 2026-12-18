#!/usr/bin/env python3
"""fps15_span.py log... : per picture of a tb_snap log: the CPU + TA span (first LISTINIT after a STARTRENDER to the last LISTEND before the next one: clocks),
the build (LISTINIT to the first list end), the tail (first to last list end), the V-blanks of the period (docs/fps15.md)."""
import re, sys
VBL = 1668000
def parse(fn):
    ev = []
    for l in open(fn, errors='ignore'):
        m = re.match(r'\s*(\d+) EV (\w+) (\d+)', l)
        if m: ev.append((int(m.group(1)), m.group(2), int(m.group(3))))
    return ev
tot = []
for fn in sys.argv[1:]:
    ev = parse(fn)
    st = [c for c, n, a in ev if n == 'STARTRENDER']
    out = []
    for a, b in zip(st, st[1:]):
        li = [c for c, n, x in ev if n == 'LISTINIT' and a <= c < b]
        le = [c for c, n, x in ev if n == 'LISTEND' and a <= c < b]
        if not li or not le: continue
        t0 = min(li); out.append((max(le) - t0, min(le) - t0, max(le) - min(le), (b - a) / VBL))
    print('%s: %s' % (fn.split('/')[-2] + '/' + fn.split('/')[-1], ' | '.join('span %.2f build %.2f tail %.2f M, %.2f vbl' % (s / 1e6, bl / 1e6, tl / 1e6, v) for s, bl, tl, v in out)))
    tot.append(out)
