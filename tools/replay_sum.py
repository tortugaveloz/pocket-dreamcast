#!/usr/bin/env python3
"""replay_sum.py <wNNN.out>... : add up the accounting of several tb_replay windows (CAUSE lines) and the per-class table (from the .pcs files next to them).
Only windows that did not diverge from the Flycast trace are used unless --all.  Output: the cycle budget by cause and by instruction class."""
import sys, re, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sh4_class import classify, GROUPS
args = [a for a in sys.argv[1:] if not a.startswith('--')]
allw = '--all' in sys.argv
noidle = '--noidle' in sys.argv
minret = 150000
CN = {}
tot = [0] * 30; cyc = 0; ret = 0; used = []
cls = {}
for f in args:
    t = open(f).read().splitlines()
    m = re.search(r'statistics from retired (\d+): cycles=(\d+) retired=(\d+)', t[0])
    if not m: continue
    if 'diverged' in t[0] and not allw and '+stopdiv' not in t[0]: pass
    if int(m.group(3)) < minret: continue
    if noidle:
        mb = re.search(r'bus reads d=(\d+) i=(\d+)', t[0])
        if mb and int(mb.group(1)) + int(mb.group(2)) < 1000: continue
        tr = idl = 0
        for l in open(f[:-4] + '.pcs'):
            q = l.split(); pc = int(q[0], 16); n = int(q[2]); tr += n
            if (pc >> 8) in (0x8c6420, 0x8c6416): idl += n
        if tr and idl / tr > 0.5: continue
    cyc += int(m.group(2)); ret += int(m.group(3)); used.append(f)
    for l in t:
        if l.startswith('CAUSE'):
            mm = re.match(r'CAUSE\s+(\d+)\s+(\d+)\s+[\d.]+%\s+(.*)', l); tot[int(mm.group(1))] += int(mm.group(2)); CN[int(mm.group(1))] = mm.group(3)
    pf = f[:-4] + '.pcs'
    for l in open(pf):
        q = l.split(); ir = int(q[1], 16); g, _ = classify(ir)
        c = cls.setdefault(g, [0, [0] * 30]); c[0] += int(q[2])
        for i, v in enumerate(q[3:]): c[1][i] += int(v)
print('windows used: %d  cycles %d  instructions %d  CPI %.3f' % (len(used), cyc, ret, cyc / max(ret, 1)))
names = CN
print('\n%-58s %12s %7s %8s' % ('cause', 'cycles', '%', 'per instr'))
for i in range(23):
    if tot[i]: print('%-58s %12d %6.2f%% %8.3f' % (names.get(i, str(i)), tot[i], 100.0 * tot[i] / cyc, tot[i] / ret))
print('\n%-8s %10s %7s %8s   (cycles with the instruction at the head of the issue stage, by cause; bubbles with an empty issue stage are not here)' % ('class', 'instr', '%', 'cyc/ins'))
for g in GROUPS:
    if g not in cls: continue
    n, cy = cls[g]; s = sum(cy)
    parts = ' '.join('%s=%.2f' % (names.get(i, str(i)).split(':')[-1].split('(')[0].strip()[:14], cy[i] / max(n, 1)) for i in sorted(range(23), key=lambda i: -cy[i]) if cy[i] and i > 0 and cy[i] / max(n, 1) >= 0.03)
    print('%-8s %10d %6.2f%% %8.2f   %s' % (g, n, 100.0 * n / ret, s / max(n, 1), parts))
