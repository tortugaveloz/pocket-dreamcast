#!/usr/bin/env python3
"""gpu_hier.py <fit.rpt> [depth=2] : the children of the harness's gpu_top (or any entity at <depth>) from 'Fitter Resource Utilization by Entity': ALMs needed (total incl. below, self),
ALUTs, registers, M10K, DSP.  Memory inferred directly in gpu_top shows as altsyncram:* rows (summed on one line)."""
import sys, re
rpt = sys.argv[1]; depth = int(sys.argv[2]) if len(sys.argv) > 2 else 2
lines = open(rpt, errors='replace').read().split('\n')
i = [k for k, l in enumerate(lines) if l.startswith('; Fitter Resource Utilization by Entity')][0]
rows = []
for l in lines[i+4:]:
    if not l.startswith(';'): break
    c = l.split(';')
    name = c[1]; ind = (len(name) - len(name.lstrip())) // 3
    f = lambda s: float(re.match(r'\s*([\d.]+)', s).group(1))
    rows.append((ind, name.strip(), f(c[2]), float(re.search(r'\(([\d.]+)\)', c[2]).group(1)), int(f(c[7])), int(f(c[8])), int(f(c[11])), int(f(c[12]))))
print('%-34s %8s %7s %6s %6s %4s %4s' % ('entity', 'ALM tot', 'self', 'ALUT', 'REG', 'M10K', 'DSP'))
ram = 0
for ind, n, a, s, alut, reg, m, d in rows:
    if ind == depth:
        if n.startswith('altsyncram'): ram += m; continue
        print('%-34s %8.0f %7.0f %6d %6d %4d %4d' % ('  ' * (ind - 1) + n[:32], a, s, alut, reg, m, d))
    elif 0 < ind < depth:
        print('%-34s %8.0f %7.0f %6d %6d %4d %4d' % ('  ' * (ind - 1) + n[:32], a, s, alut, reg, m, d))
if ram: print('RAMs inferred directly in the top (altsyncram), M10K: %d' % ram)
