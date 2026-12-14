#!/usr/bin/env python3
"""bu2_pack.py <core.vqm> [min flops, default 2] : registers that share their last LUT.
   In the fitter an ALM packs a register with the LUT in front of it only for ONE register per LUT; the others take the data through the ALM's `asdata` input,
   which costs about +1.0 ns on the path (measured on R9f: interconnect 0.53 + asdata setup 0.80 against 0.32 for a packed register).
   Lists the LUT outputs (combout) that feed the D input of >= N registers, grouped by the names of the registers; run on the VQM of tools/bu2_vqm.sh."""
import re, sys, collections
f = sys.argv[1]; MINF = int(sys.argv[2]) if len(sys.argv) > 2 else 2
txt = open(f).read()
alias = {}
for m in re.finditer(r'^assign\s+(\S+)\s*=\s*(\S+?)\s*;', txt, re.M): alias[m.group(1).strip()] = m.group(2).strip()
def canon(s):
    s = s.strip(); n = 0
    while s in alias and n < 20: s = alias[s]; n += 1
    return s
comb_out = {}                                   # signal -> lcell name
for m in re.finditer(r'^cyclonev_lcell_comb\s+(\S+)\s*\((.*?)\);', txt, re.M | re.S):
    name, body = m.groups()
    for pm in re.finditer(r'\.(combout|sumout)\s*\(\s*(.*?)\s*\)', body): comb_out[canon(pm.group(2))] = name
loads = collections.defaultdict(list)           # signal -> register names that take it on d
for m in re.finditer(r'^dffeas\s+(\S+)\s*\((.*?)\);', txt, re.M | re.S):
    name, body = m.groups()
    dm = re.search(r'\.d\s*\(\s*(.*?)\s*\)', body)
    if dm:
        s = canon(dm.group(1))
        if s in comb_out: loads[s].append(name)
def grp(n):
    n = re.sub(r'bu2_core:u\||bu2_\w+:|^\\', '', n); n = re.sub(r'\[\d+\]', '', n); n = re.sub(r'~.*', '', n); return n.strip()
g = collections.defaultdict(lambda: [0, 0])
tot = 0
for s, regs in loads.items():
    if len(regs) >= MINF:
        key = ' + '.join(sorted(set(grp(r) for r in regs)))[:90]
        g[key][0] += 1; g[key][1] += len(regs); tot += len(regs) - 1
print('LUTs that feed >= %d registers: %d, registers without a private LUT: %d' % (MINF, sum(v[0] for v in g.values()), tot))
for k, (c, r) in sorted(g.items(), key=lambda kv: -kv[1][1]): print('  x%-3d LUTs %-4d regs  %s' % (c, r, k))
