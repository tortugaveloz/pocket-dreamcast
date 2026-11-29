#!/usr/bin/env python3
"""replay_table.py <capture-dir> <tag-dir> : one line per window: instructions replayed, CPI, FP-wait share, hottest 256-byte page, nearest screenshot"""
import sys, re, glob, os, collections
D, TAG = sys.argv[1], sys.argv[2]
wall = {}
for l in open(D + '/run.log', errors='replace'):
    m = re.match(r'FCT window (\d+) opened at (\d+) instr pc=(\w+) wall=(\d+)', l)
    if m: wall[int(m.group(1))] = (int(m.group(4)), m.group(3))
t0 = int(open(D + '/t0.txt').read()) if os.path.exists(D + '/t0.txt') else 0
shots = sorted(glob.glob(D + '/shots/s*.png'))
for f in sorted(glob.glob(D + '/%s/w*.out' % TAG)):
    k = int(os.path.basename(f)[1:4]); t = open(f).read().splitlines()
    m = re.search(r'statistics from retired (\d+): cycles=(\d+) retired=(\d+)', t[0])
    if not m: continue
    cyc, ret = int(m.group(2)), int(m.group(3))
    cs = {}
    for l in t:
        mm = re.match(r'CAUSE\s+(\d+)\s+(\d+)', l)
        if mm: cs[int(mm.group(1))] = int(mm.group(2))
    pages = collections.Counter()
    for l in open(f[:-4] + '.pcs'):
        q = l.split(); pages[int(q[0], 16) >> 8] += int(q[2])
    top = pages.most_common(1)[0] if pages else (0, 0)
    w = wall.get(k, (0, '?'))
    sh = min(shots, key=lambda s: abs(int(s[-8:-4]) - (w[0] - t0))) [-8:-4] if shots and t0 else '?'
    print('w%03d guest-pc=%s shot=%s instr=%8d cpi=%5.2f fpwait=%4.1f%% dmiss=%4.1f%% top=%06x00 (%2d%%)' % (k, w[1], sh, ret, cyc / max(ret, 1), 100.0 * cs.get(5, 0) / max(cyc, 1), 100.0 * cs.get(17, 0) / max(cyc, 1), top[0], 100 * top[1] / max(ret, 1)))
