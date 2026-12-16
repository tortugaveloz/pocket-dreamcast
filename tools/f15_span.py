#!/usr/bin/env python3
"""f15_span.py <tb_snap log>... : per picture the CPU + TA span (LISTINIT -> last list end, M clocks), build (LISTINIT -> first list end) and tail, and the V-blanks of the picture period.
docs/fps15.md: 4 V-blanks (15 pictures/s) need a span under about 6.5 M clocks, 5 under 8.2 M, 6 under 9.9 M."""
import re, sys
VBL = 1668000
for fn in sys.argv[1:]:
    ev = []
    for l in open(fn, errors='ignore'):
        m = re.match(r'\s*(\d+) EV (\w+) (\d+)', l)
        if m: ev.append((int(m.group(1)), m.group(2), int(m.group(3))))
    st = [c for c, n, a in ev if n == 'STARTRENDER']
    li = [c for c, n, a in ev if n == 'LISTINIT']
    rows = []
    for a, b in zip(st, st[1:]):
        l0 = [c for c in li if a <= c < b]
        le = [c for c, n, x in ev if n == 'LISTEND' and a <= c < b]
        if l0 and le:
            rows.append((min(l0), min(le) - min(l0), max(le) - min(l0), (b - a) / VBL))
    print(fn.split('/')[-2] + '/' + fn.split('/')[-1], ' | '.join('span %.2f (build %.2f) %.1f vbl' % (s / 1e6, bd / 1e6, v) for _, bd, s, v in rows))
