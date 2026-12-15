#!/usr/bin/env python3
"""bu_wrap.py <module> <file.sv> <out top.sv> [param=val ...] : a fit harness `<module>_top` with a register behind every input and in front of every output of <module>
(clk is not registered). Ports are read from the module header (ifdef'd ports with macros undefined are skipped)."""
import re, sys, os
CLKS = os.environ.get('BU_CLOCKS', 'clk').split()    # BU_CLOCKS='clk clk2': more clock ports (not registered)
mod, f, out = sys.argv[1:4]
src = open(f).read()
# drop ifdef blocks (all macros undefined)
lines = []; depth = 0; skip = []
for l in src.split('\n'):
    s = l.strip()
    if s.startswith('`ifdef') or s.startswith('`ifndef'): skip.append(s.startswith('`ifdef')); continue
    if s.startswith('`else'): skip[-1] = not skip[-1]; continue
    if s.startswith('`endif'): skip.pop(); continue
    if s.startswith('`'): continue
    if any(skip): continue
    lines.append(re.sub(r'//.*', '', l))
src = '\n'.join(lines)
m = re.search(r'module\s+' + mod + r'\b', src)
j = src.index('(', m.end())
if src[m.end():j].strip().startswith('import') or '#' in src[m.end():j]:
    # skip an import and a parameter block
    k = m.end()
    while True:
        k2 = src.index('(', k)
        if src[m.end():k2].count('#') and not src[m.end():k2].rstrip().endswith('#'): pass
        break
    t = src[m.end():]
    if '#(' in t[:t.index(');')+2] and t.index('#(') < t.index('(\n') if '(\n' in t else False:
        d = 0; p = m.end() + t.index('#('); 
        while True:
            if src[p] == '(': d += 1
            elif src[p] == ')':
                d -= 1
                if d == 0: break
            p += 1
        j = src.index('(', p)
    else:
        j = src.index('(', m.end() + t.index(';') if False else m.end())
        # after import
        imp = src.index(';', m.end()); 
        j = src.index('(', imp)
d = 0; k = j
while True:
    if src[k] == '(': d += 1
    elif src[k] == ')':
        d -= 1
        if d == 0: break
    k += 1
hdr = src[j+1:k]
ports = []
for decl in re.split(r',(?=\s*(?:input|output))', hdr):
    decl = ' '.join(decl.split())
    mm = re.match(r'(input|output)\s+(?:logic|wire)?\s*(\[[^\]]*\])?\s*(.*)', decl)
    if mm:
        for nm in mm.group(3).split(','):
            nm = nm.strip()
            if nm: ports.append((mm.group(1), mm.group(2) or '', nm))
o = [f'module {mod}_top (']
o.append('  input logic ' + ', '.join(CLKS) + ''.join(f',\n  {d} logic {w} {n}' for d, w, n in ports if n not in CLKS) + ');')
for d, w, n in ports:
    if n in CLKS: continue
    o.append(f'  logic {w} r_{n};')
for d, w, n in ports:
    if n in CLKS: continue
    o.append(f'  logic {w} q_{n};')
o.append('  always_ff @(posedge clk) begin')
for d, w, n in ports:
    if n in CLKS: continue
    if d == 'input': o.append(f'    r_{n} <= {n};')
    else: o.append(f'    {n} <= q_{n};')
o.append('  end')
conn = ', '.join(f'.{n}({n})' if n in CLKS else (f'.{n}(r_{n})' if d == 'input' else f'.{n}(q_{n})') for d, w, n in ports)
o.append(f'  {mod} u ({conn});')
o.append('endmodule')
open(out, 'w').write('\n'.join(o) + '\n')
