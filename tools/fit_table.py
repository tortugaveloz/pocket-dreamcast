#!/usr/bin/env python3
"""fit_table.py [prefix] : mean / range over seeds of every <prefix>*_s<seed> fit directory."""
import glob, json, os, re, sys, collections, statistics
root = os.environ.get('FITROOT', '/tmp/claude-1000/-home-dcampora-projects/5d01fcb5-2af7-4ddc-9eea-089108b0c634/scratchpad/fit')
pre = sys.argv[1] if len(sys.argv) > 1 else ''
groups = collections.defaultdict(list)
for f in sorted(glob.glob(f'{root}/{pre}*_s*/summary.json')):
    r = json.load(open(f)); groups[re.sub(r'_s\d+$', '', os.path.basename(os.path.dirname(f)))].append(r)
def ms(v):
    v = [x for x in v if x is not None]
    if not v: return 'n/a'
    return f"{statistics.mean(v):.0f} ({min(v):.0f}-{max(v):.0f})" if max(v) > 100 else f"{statistics.mean(v):.2f} ({min(v):.2f}-{max(v):.2f})"
print(f"{'config':34s} {'n':>2s} {'ALMs':>20s} {'regs':>20s} {'M10K':>9s} {'membits':>16s} {'DSP':>5s} {'setup85':>18s} {'setup0':>18s} {'fmax85':>14s} {'worst setup':>18s} {'worst hold':>18s} closes")
for g, rs in groups.items():
    print(f"{g:34s} {len(rs):2d} {ms([r['alms'] for r in rs]):>20s} {ms([r['regs'] for r in rs]):>20s} {ms([r['m10k'] for r in rs]):>9s} "
          f"{ms([r['mem_bits'] for r in rs]):>16s} {ms([r['dsp'] for r in rs]):>5s} "
          f"{ms([r['slack']['Slow 1100mV 85C Model'] for r in rs]):>18s} {ms([r['slack']['Slow 1100mV 0C Model'] for r in rs]):>18s} {ms([r['slack']['Slow 1100mV 85C Model fmax'] for r in rs]):>14s} "
          f"{ms([r['slack'].get('worst_setup') for r in rs]):>18s} {ms([r['slack'].get('worst_hold') for r in rs]):>18s} "
          f"{sum(1 for r in rs if (r['slack'].get('worst_setup') or -1) >= 0 and (r['slack'].get('worst_hold') or -1) >= 0)}/{len(rs)}")
