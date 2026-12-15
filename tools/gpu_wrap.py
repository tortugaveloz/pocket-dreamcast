#!/usr/bin/env python3
"""gpu_wrap.py <module> <out.sv> <src.sv...> [-P NAME=VAL ...] [-N wrapper name] [-X unused output ...] : the GPU-alone fit harness: a wrapper `<module>_h`
(or -N) with a register behind every input and in front of every output of <module> (clk is not registered), parameters overridden by -P.
Ports are read from the module header (comments stripped); the wrapper has the same port list, so tools/vpins.py makes virtual pins of it."""
import re, sys
args = sys.argv[1:]
mod, out = args[0], args[1]
files = []; params = []; wname = None; drop = set()
i = 2
while i < len(args):
    if args[i] == '-P': params.append(args[i+1]); i += 2
    elif args[i] == '-N': wname = args[i+1]; i += 2
    elif args[i] == '-X': drop.add(args[i+1]); i += 2
    else: files.append(args[i]); i += 1
wname = wname or mod + '_h'
src = None
for f in files:
    s = open(f).read()
    s = re.sub(r'//[^\n]*', '', s); s = re.sub(r'/\*.*?\*/', '', s, flags=re.S)
    if re.search(r'\bmodule\s+' + mod + r'\b', s): src = s; break
if src is None: sys.exit('module %s not found' % mod)
m = re.search(r'\bmodule\s+' + mod + r'\b', src)
j = m.end()
def match(s, k):
    d = 0
    while True:
        if s[k] == '(': d += 1
        elif s[k] == ')':
            d -= 1
            if d == 0: return k
        k += 1
rest = src[j:]
mi = re.match(r'\s*import\s+[\w:*]+\s*;', rest)
if mi: j += mi.end(); rest = src[j:]
mparams = []
if rest.lstrip().startswith('#'):
    k = j + rest.index('(')
    k2 = match(src, k)
    for pd in re.split(r',(?=\s*parameter)', src[k+1:k2]):
        pm = re.match(r'\s*parameter\s+(?:int|bit|logic|integer|real)?\s*(?:\[[^\]]*\])?\s*(\w+)\s*=\s*(.*)', ' '.join(pd.split()))
        if pm: mparams.append((pm.group(1), pm.group(2).strip()))
    k = k2 + 1
    j = k
p0 = src.index('(', j); p1 = match(src, p0)
hdr = src[p0+1:p1]
ports = []
for decl in re.split(r',(?=\s*(?:input|output))', hdr):
    decl = ' '.join(decl.split())
    mm = re.match(r'(input|output)\s+(?:logic|wire|reg)?\s*(?:signed\s+)?(\[[^\]]*\])?\s*(.*)', decl)
    if mm:
        for nm in mm.group(3).split(','):
            nm = nm.strip()
            if nm:
                dm = re.match(r'(\w+)\s*((?:\[[^\]]*\]\s*)*)$', nm)
                ports.append((mm.group(1), mm.group(2) or '', dm.group(1), dm.group(2).strip()))
dports = [p for p in ports if p[2] in drop and p[0] == 'output']
ports = [p for p in ports if not (p[2] in drop and p[0] == 'output')]
ov = dict(x.split('=', 1) for x in params)
wp = ('#(' + ', '.join('parameter %s = %s' % (n, ov.get(n, d)) for n, d in mparams) + ') ') if mparams else ''
o = ['module %s %s(' % (wname, wp)]
o.append('  input logic clk' + ''.join(',\n  %s logic %s %s %s' % (d, w, n, a) for d, w, n, a in ports if n != 'clk') + ');')
for d, w, n, a in ports:
    if n != 'clk': o.append('  logic %s r_%s %s;' % (w, n, a))
o.append('  always_ff @(posedge clk) begin')
for d, w, n, a in ports:
    if n == 'clk': continue
    if d == 'input': o.append('    r_%s <= %s;' % (n, n))
    else: o.append('    %s <= r_%s;' % (n, n))
o.append('  end')
conn = ', '.join(['.clk(clk)' if n == 'clk' else '.%s(r_%s)' % (n, n) for d, w, n, a in ports] + ['.%s()' % n for d, w, n, a in dports])
pp = ('#(' + ', '.join('.%s(%s)' % (n, n) for n, d in mparams) + ') ') if mparams else ''
o.append('  %s %su (%s);' % (mod, pp, conn))
o.append('endmodule')
open(out, 'w').write('\n'.join(o) + '\n')
