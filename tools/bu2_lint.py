#!/usr/bin/env python3
"""bu2_lint.py <core.vqm> [min depth to list, default 3] [max fan-out, default 20] : structural timing lint of a synthesized netlist (tools/bu2_vqm.sh).
   Depth of an endpoint = the number of lcell_comb (ALM) levels between registers / RAM / DSP outputs and the endpoint (a carry chain counts as one level at its entry).
   Lists the endpoints at depth >= N grouped by register name, and the nets with more than <max fan-out> loads. Placement-free: the same answer on every run."""
import re, sys, collections
f = sys.argv[1]; MIND = int(sys.argv[2]) if len(sys.argv) > 2 else 3; MAXF = int(sys.argv[3]) if len(sys.argv) > 3 else 20
txt = open(f).read()
alias = {}
for m in re.finditer(r'^assign\s+(\S+)\s*=\s*~?\s*(\S+?)\s*;', txt, re.M): alias[m.group(1).strip()] = m.group(2).strip()
def canon(s):
    s = s.strip(); seen = 0
    while s in alias and seen < 20: s = alias[s]; seen += 1
    return s
cells = []
for m in re.finditer(r'^(cyclonev_\w+|dffeas)\s+(\S+)\s*\((.*?)\);', txt, re.M | re.S):
    typ, name, body = m.groups()
    ports = {}
    for pm in re.finditer(r'\.(\w+)\s*\(\s*(.*?)\s*\)\s*(?:,|$)', body, re.S):
        ports.setdefault(pm.group(1), []).append(pm.group(2))
    cells.append((typ, name, ports))
def sigs(s):
    return [canon(x) for x in re.findall(r'\\\S+|[A-Za-z_][\w\[\]\.:]*', s)]
drv = {}; comb = {}
for typ, name, ports in cells:
    if typ == 'cyclonev_lcell_comb':
        ins = []; outs = []; cins = []
        for p, v in ports.items():
            for s in v:
                if p in ('combout', 'sumout', 'cout', 'shareout'): outs += sigs(s)
                elif p in ('cin', 'sharein'): cins += sigs(s)
                elif p not in ('lut_mask',): ins += sigs(s)
        for o in outs: comb[o] = (name, ins, cins)
    else:
        for p, v in ports.items():
            if p in ('q', 'portbout', 'portaout', 'dataout', 'resulta', 'ofl') or p.startswith('result') or p.endswith('out') or p == 'q':
                for s in v: 
                    for o in sigs(s): drv[o] = name
depth = {}
sys.setrecursionlimit(100000)
def D(s):
    if s in depth: return depth[s]
    if s in comb:
        depth[s] = 0                       # (cycle guard)
        nm, ins, cins = comb[s]
        d = 0
        for i in ins:
            di = D(i)
            if di > d: d = di
        d += 1
        for i in cins:                      # a carry / share input: no extra level (the chain is one level wide)
            di = D(i)
            if di > d: d = di
        depth[s] = d
    else: depth[s] = 0
    return depth[s]
end = []        # (depth, endpoint name, kind)
fan = collections.Counter()
for typ, name, ports in cells:
    if typ == 'cyclonev_lcell_comb':
        for p, v in ports.items():
            if p.startswith('data') or p in ('cin', 'sharein'):
                for s in v:
                    for x in sigs(s): fan[x] += 1
    elif typ == 'dffeas':
        for p, v in ports.items():
            if p == 'clk': continue
            for s in v:
                for x in sigs(s):
                    fan[x] += 1
                    if p in ('d', 'ena', 'clrn', 'sclr', 'sload', 'asdata', 'aload'): end.append((D(x), name + ':' + p, 'ff'))
    else:
        for p, v in ports.items():
            if p.startswith('clk') or p.startswith('ena') and False: continue
            for s in v:
                for x in sigs(s):
                    fan[x] += 1
                    if p.startswith(('portaaddr', 'portbaddr', 'portadatain', 'portawe', 'portbwe', 'dataa', 'datab', 'datac', 'ena0', 'ena1')): end.append((D(x), name + ':' + p, 'ram'))
hist = collections.Counter(d for d, n, k in end)
print('endpoints by depth:', ' '.join('%d:%d' % (d, hist[d]) for d in sorted(hist)))
def grp(n):
    n = re.sub(r'bu2_core:u\||bu2_\w+:|^\\', '', n); n = re.sub(r'\[\d+\]', '', n); n = re.sub(r'~.*?:', ':', n); n = re.sub(r'altsyncram.*?:', 'ram:', n); return n[:60]
g = collections.defaultdict(lambda: [0, 0])
for d, n, k in end:
    if d >= MIND: x = g[grp(n)]; x[0] += 1; x[1] = max(x[1], d)
print('endpoints at depth >= %d: %d groups' % (MIND, len(g)))
for k, (c, d) in sorted(g.items(), key=lambda kv: (-kv[1][1], -kv[1][0])): print('  depth %d  x%-3d %s' % (d, c, k))
big = [(n, c) for n, c in fan.items() if c > MAXF and not n.startswith(('clk', '\\clk'))]
print('nets with fan-out > %d: %d' % (MAXF, len(big)))
for n, c in sorted(big, key=lambda x: -x[1])[:60]: print('  fan-out %-4d %s' % (c, re.sub(r'bu2_core:u\||bu2_\w+:|^\\', '', n)))
