#!/usr/bin/env python3
"""bu2_families.py <tag...> [threshold, default 0.10] : families of near-critical endpoints over all seeds of the fit sets: (start group -> end group) with indices / DUPLICATE / OTERM removed;
   per family: number of seeds that have a path of it below the threshold, worst slack, mean of the worst slack per seed."""
import sys, glob, re, collections
tags = [a for a in sys.argv[1:] if not re.match(r'^-?[\d.]+$', a)]
thr = float([a for a in sys.argv[1:] if re.match(r'^-?[\d.]+$', a)][0]) if any(re.match(r'^-?[\d.]+$', a) for a in sys.argv[1:]) else 0.10
def norm(n):
    n = re.sub(r'bu2_core:u\||bu2_\w+:|\|g\|', '|', n)
    n = re.sub(r'~DUPLICATE|_OTERM\d+|~\d+|\[\d+\]|_\d+(?=\W|$)|\d+', '', n)
    return n.strip('| ')
fam = collections.defaultdict(dict); nseeds = 0
for t in tags:
    for f in glob.glob('study/bu2/%s_b*/paths0_s*.txt' % t):
        seed = t + f.split('_s')[-1]; nseeds += 1
        for l in open(f):
            m = re.match(r'^; (-?\d+\.\d+) +; (\S+) +; (\S+) +;', l)
            if not m: continue
            sl = float(m.group(1))
            if sl > thr: continue
            k = norm(m.group(2)) + ' -> ' + norm(m.group(3))
            if seed not in fam[k] or sl < fam[k][seed]: fam[k][seed] = sl
rows = sorted(fam.items(), key=lambda kv: (-len(kv[1]), sum(kv[1].values()) / len(kv[1])))
print('seeds %d, threshold %.2f' % (nseeds, thr))
for k, d in rows[:40]: print('%3d seeds  worst %+.3f  mean %+.3f  %s' % (len(d), min(d.values()), sum(d.values()) / len(d), k))
