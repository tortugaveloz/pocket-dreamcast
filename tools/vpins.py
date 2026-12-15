#!/usr/bin/env python3
"""vpins.py <top> <rtl dir> : print VIRTUAL_PIN assignments for every port of <top> except the clocks (clk, clkp, clk_dram, clk_74a) and the chips' clock outputs, which are real pins (a DDR output cannot drive a virtual one)."""
import re, sys, glob
top, d = sys.argv[1], sys.argv[2]
src = ''.join(open(f).read() for f in sorted(glob.glob(d + '/*.sv')))
src = re.sub(r'//[^\n]*', '', src); src = re.sub(r'import\s+\w+::\*\s*;', '', src)
m = re.search(r'module\s+' + top + r'\b', src)
i = m.end()
# skip parameter block
j = src.index('(', i)
if src[i:j].strip().startswith('#'):
    depth = 0
    while True:
        if src[j] == '(': depth += 1
        elif src[j] == ')':
            depth -= 1
            if depth == 0: break
        j += 1
    j = src.index('(', j)
depth = 0; k = j
while True:
    if src[k] == '(': depth += 1
    elif src[k] == ')':
        depth -= 1
        if depth == 0: break
    k += 1
hdr = src[j+1:k]
names = []
for decl in re.split(r',(?=\s*(?:input|output|inout))', hdr):
    decl = decl.strip()
    mm = re.match(r'(?:input|output|inout)\s+(?:logic|wire|reg)?\s*(?:\[[^\]]*\])?\s*(\w+(?:\s*,\s*\w+)*)', decl)
    if mm:
        for nm in re.split(r'\s*,\s*', mm.group(1)): names.append(nm)
for nm in names:
    if nm not in ('clk', 'clk2', 'clkp', 'clk_dram', 'clk_74a', 'dram_clk', 'cram0_clk', 'cram1_clk'): print(f'set_instance_assignment -name VIRTUAL_PIN ON -to {nm}')
