#!/usr/bin/env python3
"""gpu_maphier.py <map.rpt> [depth=2] : the children of the harness's gpu_top from the synthesis report 'Analysis & Synthesis Resource Utilization by Entity'
(quartus_map only: GPU_MAPONLY=1 tools/gpu_fit.sh): ALUTs (total incl. below, self), registers (self), M10K, DSP.  The deterministic measures of a slice (no placement noise)."""
import sys, re
rpt = sys.argv[1]; depth = int(sys.argv[2]) if len(sys.argv) > 2 else 2
lines = open(rpt, errors='replace').read().split('\n')
i = [k for k, l in enumerate(lines) if l.startswith('; Analysis & Synthesis Resource Utilization by Entity')][0]
hdr = [c.strip() for c in lines[i+2].split(';')]
col = lambda n: [k for k, c in enumerate(hdr) if c.startswith(n)][0]
cA, cR, cM, cD = col('Combinational ALUTs'), col('Dedicated Logic Registers'), col('Block Memory Bits'), col('DSP')
rows = []
for l in lines[i+4:]:
    if not l.startswith(';'): break
    c = l.split(';'); name = c[1]; ind = (len(name) - len(name.lstrip())) // 3
    f = lambda s: float(re.match(r'\s*([\d.]+)', s).group(1)) if re.match(r'\s*[\d.]+', s) else 0
    own = lambda s: (f(s), float(re.search(r'\(([\d.]+)\)', s).group(1)) if '(' in s else f(s))
    rows.append((ind, name.strip(), own(c[cA]), own(c[cR]), int(f(c[cM])) // 1024, int(f(c[cD]))))
print('%-34s %10s %9s %10s %9s %4s %4s' % ('entity', 'ALUT tot', 'self', 'REG tot', 'self', 'Kbit', 'DSP'))
for ind, n, a, r, m, d in rows:
    if 0 < ind <= depth and not n.startswith('altsyncram'):
        print('%-34s %10.0f %9.0f %10.0f %9.0f %4d %4d' % ('  ' * (ind - 1) + n[:32], a[0], a[1], r[0], r[1], m, d))
