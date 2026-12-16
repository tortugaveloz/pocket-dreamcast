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
    li = [c for c, n, a in ev if n == 'LISTINIT']
    st = [c for c, n, a in ev if n == 'STARTRENDER']
    rows = []
    for a, b in zip(li, li[1:] + [1 << 60]):
        le = [c for c, n, x in ev if n == 'LISTEND' and a <= c < b]
        if len(le) < 5: continue                       # the picture's lists are not all in (a run cut short)
        s2 = [c for c in st if a <= c < b]
        nxt = [c for c in st if c > a]
        vb = ((s2[0] if s2 else (nxt[0] if nxt else 0)) and 0)
        rows.append((a, min(le) - a, max(le) - a, 0))
    # V-blanks of the picture's period: from the STARTRENDER events
    per = [(b - a) / VBL for a, b in zip(st, st[1:])]
    print(fn.split('/')[-2] + '/' + fn.split('/')[-1], ' | '.join('span %.2f (build %.2f)' % (s / 1e6, bd / 1e6) for _, bd, s, v in rows), '  periods(vbl):', ' '.join('%.0f' % p for p in per))
