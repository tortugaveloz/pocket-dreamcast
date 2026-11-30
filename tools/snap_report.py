#!/usr/bin/env python3
"""snap_report.py <log> [...] : the per-window and per-picture figures of a tb_snap run (sim/soc/tb_snap.cpp) as percentages and milliseconds (10 ns clocks)."""
import re, sys
KEYS = ['wait-render', 'wait-TA', 'wait-other', 'exec', 'TA-beat-stall', 'store-wait', 'fpu', 'dmem', 'front', 'rest']
def bk(l):
    return [int(re.search(r'%s (\d+)' % k, l).group(1)) if re.search(r'%s (\d+)' % k, l) else 0 for k in KEYS]
for fn in sys.argv[1:]:
    print('==', fn)
    tot = [0] * 10; n = 0
    pics = []
    for l in open(fn, errors='ignore'):
        if ' BK ' in l:
            v = bk(l); s = sum(v) or 1
            tot = [a + b for a, b in zip(tot, v)]; n += 1
            print('window %s: ' % l.split()[0] + ' '.join('%s %.0f%%' % (k, 100.0 * x / s) for k, x in zip(KEYS, v)))
        elif ' PIC ' in l:
            m = re.search(r'PIC (\d+) clocks (\d+):', l)
            v = bk(l); ren = re.search(r'render busy (\d+)', l); ta = re.search(r'TA beats (\d+)', l); ret = re.search(r'retired (\d+)', l)
            rest = l.split('render busy')[1] if 'render busy' in l else ''
            print('picture %s: %.1f ms; ' % (m.group(1), int(m.group(2)) / 1e5) + ' '.join('%s %.1f' % (k, x / 1e5) for k, x in zip(KEYS, v)) + ' (ms); retired %.2f M, TA beats %s, render busy %.1f ms %s' % (int(ret.group(1)) / 1e6, ta.group(1), int(ren.group(1)) / 1e5, rest.strip()[:200]))
        elif 'render took' in l:
            print('  render', l.split()[0], 'took', int(l.split('took')[1].split()[0]) / 1e5, 'ms')
    if n:
        s = sum(tot)
        print('total over %d windows: ' % n + ' '.join('%s %.1f%%' % (k, 100.0 * x / s) for k, x in zip(KEYS, tot)))
