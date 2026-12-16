#!/usr/bin/env python3
"""socf_fam.py <tag> [thr=-0.10] [excl-regex] : families of near-critical endpoints of a SoC flow set (study/socf/<tag>/ends0_s*.txt, slow 0 C).
   Family = (start group -> end group) with indices, copies and tool suffixes removed. Prints per family: seeds with a path below thr, worst, mean of per-seed worst.
   With excl-regex (matched against 'start -> end'): per seed, the worst slack of all paths NOT in the excluded families, and its mean (the closure that removing those families would give at most)."""
import sys, glob, re, collections, statistics as st
tag = sys.argv[1]; thr = float(sys.argv[2]) if len(sys.argv) > 2 else -0.10; excl = re.compile(sys.argv[3]) if len(sys.argv) > 3 else None
def norm(n):
    n = re.sub(r'dc_cpu2x:u\||bu2_cpu:u_cpu\||bu2_top:u_cpu\||bu2_core:core\||bu2_\w+:\w+\||fp2_\w+:\w+\||\w+:\w+\|', '', n)
    n = re.sub(r'~DUPLICATE|_OTERM\d+|~\d+|\[\d+\]|_\d+(?=\W|$)|\d+|\.\w*$', '', n)
    return n.strip('| ')
fam = collections.defaultdict(dict); per = []; pere = []
for f in sorted(glob.glob('study/socf/%s/ends0_s*.txt' % tag)):
    seed = f.split('_s')[-1][:-4]; w = None; we = None
    for l in open(f):
        m = re.match(r'^; (-?\d+\.\d+) +; (\S+) +; (\S+)', l)
        if not m: continue
        sl = float(m.group(1)); k = norm(m.group(2)) + ' -> ' + norm(m.group(3))
        w = sl if w is None else min(w, sl)
        if excl and not excl.search(k): we = sl if we is None else min(we, sl)
        if sl <= thr: fam[k][seed] = min(fam[k].get(seed, 9), sl)
    per.append(w); pere.append(we)
fl = sorted(fam.items(), key=lambda kv: (-len(kv[1]), min(kv[1].values())))
for k, d in fl[:45]: print('%2d seeds  worst %+.3f  mean %+.3f  %s' % (len(d), min(d.values()), st.mean(d.values()), k[:150]))
print('seeds %d: mean worst %+.3f' % (len(per), st.mean([p for p in per if p is not None])))
if excl: print('without excluded families: mean worst %+.3f  (per seed: %s)' % (st.mean([p for p in pere if p is not None]), ' '.join('%+.2f' % p for p in pere if p is not None)))
