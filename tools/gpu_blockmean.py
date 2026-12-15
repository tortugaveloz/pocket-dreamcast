#!/usr/bin/env python3
"""gpu_blockmean.py <tag-prefix> ... : mean over the seeds of the fit reports <prefix>_b*/fit_s*.rpt of every block's ALMs (self, incl. below), ALUTs, registers; one column per tag prefix."""
import sys, glob, re, statistics as st
def load(pref):
    res = {}
    for f in sorted(glob.glob('study/gpu-new/%s_b*/fit_s*.rpt' % pref)):
        lines = open(f, errors='replace').read().split('\n')
        try: i = [k for k, l in enumerate(lines) if l.startswith('; Fitter Resource Utilization by Entity')][0]
        except IndexError: continue
        for l in lines[i+4:]:
            if not l.startswith(';'): break
            c = l.split(';'); name = c[1]; ind = (len(name) - len(name.lstrip())) // 3
            if ind > 2: continue
            n = name.strip()
            if n.startswith('altsyncram'): continue
            m = re.match(r'\s*([\d.]+)', c[2]); a = float(m.group(1)); s = float(re.search(r'\(([\d.]+)\)', c[2]).group(1))
            al = float(re.match(r'\s*([\d.]+)', c[7]).group(1)); rg = float(re.match(r'\s*([\d.]+)', c[8]).group(1))
            res.setdefault(n.split(':')[0] + ('/' + n.split(':')[1] if ':' in n else ''), {'tot': [], 'self': [], 'alut': [], 'reg': []})
            r = res[n.split(':')[0] + ('/' + n.split(':')[1] if ':' in n else '')]
            r['tot'].append(a); r['self'].append(s); r['alut'].append(al); r['reg'].append(rg)
    return res
tabs = [(p, load(p)) for p in sys.argv[1:]]
names = []
for p, t in tabs:
    for n in t:
        if n not in names: names.append(n)
print('%-30s' % 'block (mean ALM tot/self, ALUT, REG)' + ''.join('| %-34s' % ('%s (%d seeds)' % (p, len(next(iter(t.values()))['tot']) if t else 0)) for p, t in tabs))
for n in names:
    row = '%-30s' % n[:30]
    for p, t in tabs:
        if n in t: r = t[n]; row += '| %6.0f %6.0f %6.0f %6.0f      ' % (st.mean(r['tot']), st.mean(r['self']), st.mean(r['alut']), st.mean(r['reg']))
        else: row += '| ' + ' ' * 34
    print(row)
