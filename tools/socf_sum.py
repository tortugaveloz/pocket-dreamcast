#!/usr/bin/env python3
"""socf_sum.py seed alm regs m10k sta.log pairs.txt : one summary line of a tools/socf_fit.sh seed."""
import sys, re
seed, alm, regs, m10, sta, pairs = sys.argv[1:7]
txt = open(sta, errors='replace').read()
order = ['slow85', 'slow0', 'fast85', 'fast0']; blocks = {}; cur = -1
for line in txt.splitlines():
    if 'Info: Analyzing' in line: cur += 1; continue
    mm = re.search(r'Worst-case (setup|hold|minimum pulse width) slack is (-?[\d.]+)', line)
    if mm and 0 <= cur < 4: blocks.setdefault(order[cur], {})[mm.group(1)] = float(mm.group(2))
vals = [b.get(k) for b in blocks.values() for k in ('setup', 'hold', 'minimum pulse width') if b.get(k) is not None]
sets = [b['setup'] for b in blocks.values() if 'setup' in b]
hold = min([b['hold'] for b in blocks.values() if 'hold' in b] or [float('nan')])
pul = min([b['minimum pulse width'] for b in blocks.values() if 'minimum pulse width' in b] or [float('nan')])
pr = {}
for l in open(pairs):
    w = l.split()
    if len(w) >= 6 and w[4] != 'n/a': pr[(w[0], w[1])] = (float(w[3]), float(w[5]) if w[5] != 'n/a' else float('nan'))
def g(p):
    a = pr.get(('slow85', p), (float('nan'),) * 2)[0]; b = pr.get(('slow0', p), (float('nan'),) * 2)[0]; return '%+.3f/%+.3f' % (a, b)
worst = min(vals) if vals else float('nan')
print('s%s ALM %s regs %s M10K %s | 200-200 %s 200-100 %s 100-200 %s | setup %s hold %+.3f pulse %+.3f | worst %+.3f %s' % (
    seed, alm, regs, m10, g('200->200'), g('200->100'), g('100->200'), ' '.join('%+.3f' % s for s in sets), hold, pul, worst, 'CLOSED' if (vals and worst >= 0) else 'no'))
