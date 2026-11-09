#!/usr/bin/env python3
"""area_row.py <fit tag prefix>... : markdown table rows (mean (min-max) over the seeds found) for docs/area.md.
   columns: ALMs | ALUTs | registers | M10K | memory bits | DSP | setup slack 85 C | setup slack 0 C | Fmax 85 C | worst setup (all corners) | worst hold | seeds closing"""
import glob, json, os, re, statistics, sys
root = os.environ.get('FITROOT', '/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fit')
def alut(d):
    try:
        t = open(d + '/out/p.fit.rpt', errors='replace').read()
        m = re.search(r'Combinational ALUT usage for logic\s*;\s*([\d,]+)', t)
        return int(m.group(1).replace(',', ''))
    except Exception: return None
def fmt(v, p=0):
    v = [x for x in v if x is not None]
    if not v: return '-'
    f = (lambda x: f'{x:.{p}f}')
    m = statistics.mean(v)
    return f(m) if min(v) == max(v) else f'{f(m)} ({f(min(v))}-{f(max(v))})'
for tag in sys.argv[1:]:
    rows = []
    for d in sorted(glob.glob(f'{root}/{tag}_s[0-9]*')):
        if re.search(r'_s\d+$', d) and os.path.exists(d + '/summary.json'):
            s = json.load(open(d + '/summary.json')); s['alut'] = alut(d); rows.append(s)
    if not rows: print(tag, 'no data'); continue
    g = lambda k: [r[k] for r in rows]
    sl = lambda k: [r['slack'][k] for r in rows]
    print('| %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s |' % (tag, fmt(g('alms')), fmt(g('alut')), fmt(g('regs')), fmt(g('m10k')), fmt(g('mem_bits')), fmt(g('dsp')),
          fmt(sl('Slow 1100mV 85C Model'), 2), fmt(sl('Slow 1100mV 0C Model'), 2), fmt(sl('Slow 1100mV 85C Model fmax'), 1), fmt([r['slack'].get('worst_setup') for r in rows], 2), fmt([r['slack'].get('worst_hold') for r in rows], 3),
          '%d/%d' % (sum(1 for r in rows if (r['slack'].get('worst_setup') if r['slack'].get('worst_setup') is not None else -1) >= 0 and (r['slack'].get('worst_hold') if r['slack'].get('worst_hold') is not None else -1) >= 0), len(rows))))
