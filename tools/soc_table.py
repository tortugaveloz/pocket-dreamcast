#!/usr/bin/env python3
"""soc_table.py : the combined-fit table of docs/soc.md from $FITROOT/C_*_s<seed> (tools/soc_fits.sh): per seed ALMs,
registers, DSP, M10K, memory bits, LABs, worst setup / hold over all corners, Fmax (slow 85 C); the per-entity split of
dc_top (ALMs of each subtree); the combined numbers against the standalone CPU + GPU of the same snapshot."""
import glob, json, os, re, statistics, collections
root = os.environ.get('FITROOT', '/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fitsoc')
def labs(d):
    t = open(f'{d}/out/p.fit.rpt', errors='replace').read()
    m = re.search(r';\s*Total LABs:\s*partially or completely used\s*;\s*([\d,]+)', t)
    return int(m.group(1).replace(',', '')) if m else None
def entities(d):
    """ALMs (subtree), registers, M10K, DSP for each instance path of interest."""
    t = open(f'{d}/out/p.fit.rpt', errors='replace').read()
    i = t.index('; Fitter Resource Utilization by Entity'); sec = t[i:i + 600000]
    hdr = None; out = {}
    for l in sec.split('\n'):
        if not l.startswith(';'): continue
        c = [x.strip() for x in l.strip('; \n').split(';')]
        if hdr is None and c and c[0].startswith('Compilation Hierarchy Node'): hdr = c; continue
        if hdr is None or len(c) != len(hdr): continue
        row = dict(zip(hdr, c))
        path = row.get('Full Hierarchy Name', '')
        num = lambda s: float(re.match(r'([\d.]+)', s).group(1)) if s and re.match(r'[\d.]', s) else 0.0
        own = lambda s: float(re.search(r'\(([\d.]+)\)', s).group(1)) if s and '(' in s else num(s)
        out[path] = dict(alm=num(row.get('ALMs needed [=A-B+C]', '0')), alm_own=own(row.get('ALMs needed [=A-B+C]', '0')),
                         regs=num(row.get('Dedicated Logic Registers', '0')), m10k=num(row.get('M10Ks', '0')),
                         dsp=num(row.get('DSP Blocks', '0')))
    return out
recs = collections.defaultdict(list)
for f in sorted(glob.glob(f'{root}/C_*_s*/summary.json')):
    d = os.path.dirname(f); r = json.load(open(f)); r['labs'] = labs(d); r['dir'] = d
    recs[re.sub(r'_s\d+$', '', os.path.basename(d))].append(r)
def ok(r): return (r['slack'].get('worst_setup') or -1) >= 0 and (r['slack'].get('worst_hold') or -1) >= 0
print('| config | seed | ALMs | registers | DSP | M10K | memory bits | LABs | worst setup (ns) | worst hold (ns) | Fmax 85 C (MHz) | closes |')
print('|---|---|---|---|---|---|---|---|---|---|---|---|')
for g, rs in recs.items():
    for r in rs:
        s = r['slack']
        print(f"| {g} | {r['seed']} | {r['alms']:,} | {r['regs']:,} | {r['dsp']} | {r['m10k']} | {r['mem_bits']:,} | {r['labs']:,} | "
              f"{s.get('worst_setup')} | {s.get('worst_hold')} | {s.get('Slow 1100mV 85C Model fmax')} | {'yes' if ok(r) else 'no'} |")
mean = lambda v: statistics.mean(v) if v else float('nan')
print()
for cfg, cpu in (('C_dc_fpus', 'C_cpu_fpus'), ('C_dc_fpu', 'C_cpu_fpu')):
    if cfg not in recs: continue
    a = {k: mean([r[k] for r in recs[cfg]]) for k in ('alms', 'regs', 'dsp', 'm10k', 'labs')}
    p = {k: mean([r[k] for r in recs.get(cpu, [])]) + mean([r[k] for r in recs.get('C_gpu', [])]) for k in ('alms', 'regs', 'dsp', 'm10k', 'labs')}
    print(f"{cfg}: combined mean ALMs {a['alms']:.0f} regs {a['regs']:.0f} DSP {a['dsp']:.0f} M10K {a['m10k']:.0f} LABs {a['labs']:.0f} | "
          f"{cpu} + C_gpu: ALMs {p['alms']:.0f} regs {p['regs']:.0f} DSP {p['dsp']:.0f} M10K {p['m10k']:.0f} LABs {p['labs']:.0f} | "
          f"difference ALMs {a['alms'] - p['alms']:+.0f}")
print()
keys = [('dc_top (total)', '|'), ('sh4_top', '|dc_top|sh4_top:u_cpu'), ('  sh4_core', '|dc_top|sh4_top:u_cpu|sh4_core:core'),
        ('    sh4_fpu', '|dc_top|sh4_top:u_cpu|sh4_core:core|sh4_fpu:'), ('  sh4_dcache', '|dc_top|sh4_top:u_cpu|sh4_dcache:dc'),
        ('  sh4_icache', '|dc_top|sh4_top:u_cpu|sh4_icache:ic'), ('gpu_top', '|dc_top|gpu_top:u_gpu'),
        ('  isp_tile', '|dc_top|gpu_top:u_gpu|isp_tile:u_isp'), ('  tsp_shade', '|dc_top|gpu_top:u_gpu|tsp_shade:u_tsp'),
        ('dc_vram_arb', '|dc_top|dc_vram_arb:u_arb'), ('dc_sb', '|dc_top|dc_sb:u_sb')]
for cfg in ('C_dc_fpus', 'C_dc_fpu'):
    for r in recs.get(cfg, []):
        e = entities(r['dir'])
        print(f"{cfg} s{r['seed']} per entity (ALMs of the subtree / registers / M10K / DSP):")
        for name, path in keys:
            if path == '|':
                m = [v for k, v in e.items() if k == '|dc_top']
            else:
                m = [v for k, v in e.items() if k.startswith(path) and k.count('|') == path.count('|')]
            if m: v = m[0]; print(f"   {name:16s} {v['alm']:8.1f} {v['regs']:7.0f} {v['m10k']:4.0f} {v['dsp']:3.0f}")
        top = [v for k, v in e.items() if k == '|dc_top']
        if top: print(f"   {'glue (dc_top own)':16s} {top[0]['alm_own']:8.1f}")
