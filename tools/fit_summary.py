#!/usr/bin/env python3
"""fit_summary.py <fitdir> <tag> <seed> : one-line summary + JSON record of a finished Quartus run."""
import sys, re, json, os
d, tag, seed = sys.argv[1], sys.argv[2], sys.argv[3]
fit = open(f'{d}/out/p.fit.rpt', errors='replace').read()
def field(label):
    m = re.search(r'^;\s*' + re.escape(label) + r'\s*;\s*([^;]+?)\s*;', fit, re.M)
    return m.group(1) if m else None
alms = field('Logic utilization (in ALMs)') or field('Logic utilization (ALMs needed / total ALMs on device)')
def num(s):
    if s is None: return None
    m = re.match(r'([\d,]+)', s); return int(m.group(1).replace(',', '')) if m else None
alm = num(alms)
regs = num(field('Total registers'))
mem_bits = num(field('Total block memory bits'))
m10k = num(field('M10K blocks'))
dsp = num(field('Total DSP Blocks'))
mlab = None
sta = open(f'{d}/out/p.sta.rpt', errors='replace').read() if os.path.exists(f'{d}/out/p.sta.rpt') else ''
slack = {}
for corner in ('Slow 1100mV 85C Model', 'Slow 1100mV 0C Model'):
    m = re.search(r';\s*' + re.escape(corner) + r' Setup Summary.*?;\s*clk\s*;\s*([-\d.]+)\s*;', sta, re.S)
    slack[corner] = float(m.group(1)) if m else None
    m = re.search(r';\s*' + re.escape(corner) + r' Fmax Summary.*?;\s*([\d.]+) MHz\s*;\s*([\d.]+) MHz', sta, re.S)
    slack[corner + ' fmax'] = float(m.group(1)) if m else None
# worst setup and hold slack over every corner and clock (the closure criterion: no negative value anywhere)
worst = {}
for kind in ('Setup', 'Hold'):
    vals = []
    for m in re.finditer(r';\s*((?:Slow|Fast) 1100mV \w+ Model) ' + kind + r' Summary\s*;\s*\n(.*?)\n\n', sta, re.S):
        for mm in re.finditer(r'^;\s*(\w+)\s*;\s*([-\d.]+)\s*;', m.group(2), re.M):
            vals.append(float(mm.group(2)))
    worst[kind.lower()] = min(vals) if vals else None
slack['worst_setup'] = worst['setup']; slack['worst_hold'] = worst['hold']
# hold slack in all four corners (worst over clocks)
hold = {}
for corner in ('Slow 1100mV 85C Model', 'Slow 1100mV 0C Model', 'Fast 1100mV 85C Model', 'Fast 1100mV 0C Model'):
    m = re.search(r';\s*' + re.escape(corner) + r' Hold Summary\s*;(.*?)\n\n', sta, re.S)
    v = [float(x) for x in re.findall(r';\s*\S+\s*;\s*(-?\d+\.\d+)\s*;', m.group(1))] if m else []
    hold[corner] = min(v) if v else None
    m = re.search(r';\s*' + re.escape(corner) + r' Setup Summary\s*;(.*?)\n\n', sta, re.S)
    v = [float(x) for x in re.findall(r';\s*\S+\s*;\s*(-?\d+\.\d+)\s*;', m.group(1))] if m else []
    slack['setup ' + corner] = min(v) if v else None
rec = dict(tag=tag, seed=int(seed), alms=alm, regs=regs, mem_bits=mem_bits, m10k=m10k, dsp=dsp, slack=slack, hold=hold)
json.dump(rec, open(f'{d}/summary.json', 'w'))
print(f"{tag} s{seed}: ALMs {alm} regs {regs} M10K {m10k} membits {mem_bits} DSP {dsp} setup85 {slack['Slow 1100mV 85C Model']} setup0 {slack['Slow 1100mV 0C Model']} fmax85 {slack['Slow 1100mV 85C Model fmax']} worst setup {worst['setup']} hold {worst['hold']}")
