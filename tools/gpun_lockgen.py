#!/usr/bin/env python3
"""gpun_lockgen.py <module> <src.sv> <outdir> [-P NAME=VAL ...] [-S port=pct ...] [-C port=val ...] [-H hook.inc]
Writes the lock-step comparison of a module with itself renamed (<module>_ref, the v0.2 source) in <outdir>: cmp_top.sv (both instances on the same inputs; their outputs r_* / n_*) and tb_cmp.cpp
(random inputs every clock, one-bit ports at -S port=pct percent ones, -C port=val constants, every output of the two compared every clock; a mismatch is printed with the clock).
Ports are read from the module's header (simple 'input/output logic [w:0] a, b' lines; parameters substituted from -P).  Run: Vcmp_top +seed=N +n=clocks."""
import sys, re
mod, src, out = sys.argv[1:4]
params = {}; spct = {}; consts = {}; hook = None
a = sys.argv[4:]
while a:
    k = a.pop(0)
    if k == '-P': n, v = a.pop(0).split('='); params[n] = v
    elif k == '-S': n, v = a.pop(0).split('='); spct[n] = int(v)
    elif k == '-C': n, v = a.pop(0).split('='); consts[n] = int(v, 0)
    elif k == '-H': hook = a.pop(0)
t = open(src).read()
m = re.search(r'module\s+%s\b(.*?)\)\s*;' % mod, t, re.S)
hdr = m.group(1)
# header: optional '#( ... )' then '( ports'
pm = re.match(r'\s*#\((.*?)\)\s*\(', hdr, re.S)
ports_txt = hdr[pm.end():] if pm else hdr[hdr.index('(') + 1:]
pdecl = []
if pm:
    for l in pm.group(1).split('\n'):
        l = re.sub(r'//.*', '', l)
        mm = re.search(r'parameter\s+(?:int|bit|real|logic(?:\s*\[[^\]]*\])?)?\s*(\w+)\s*=\s*([^,]+)', l)
        if mm: pdecl.append((mm.group(1), mm.group(2).strip()))
penv = {n: v for n, v in pdecl}; penv.update(params)
def ev0(e, env):
    e = str(e).replace("1'b1", '1').replace("1'b0", '0')
    return int(eval(e, {'clog2': lambda x: (x - 1).bit_length()}, env))
nenv = {}
for k, v in penv.items():
    try: nenv[k] = ev0(v, nenv)
    except Exception: pass
ev = lambda e: ev0(e, nenv)
ports = []
for l in ports_txt.split('\n'):
    l = re.sub(r'//.*', '', l).strip()
    mm = re.match(r'(input|output)\s+(?:logic|wire)?\s*(\[[^\]]+\])?\s*(.*)', l)
    if not mm: continue
    d, w, names = mm.groups()
    wd = 1
    if w:
        hi, lo = w.strip('[]').split(':'); wd = ev(hi) - ev(lo) + 1
    for n in [x.strip() for x in names.rstrip(',').split(',') if x.strip()]:
        if '[' in n: raise SystemExit('unpacked array port %s: not supported' % n)
        ports.append((d, n, wd))
ins = [p for p in ports if p[0] == 'input' and p[1] not in ('clk',)]
outs = [p for p in ports if p[0] == 'output']
psv = ''.join(', .%s(%s)' % (n, v) for n, v in params.items())
pdecl_top = ', '.join('parameter %s = %s' % (n, v) for n, v in penv.items()) if penv else ''
sv = 'module cmp_top #(%s) (\n    input logic clk' % pdecl_top
for d, n, w in ins:
    if n != 'clk': sv += ',\n    input logic [%d:0] %s' % (w - 1, n)
for d, n, w in outs: sv += ',\n    output logic [%d:0] r_%s, n_%s' % (w - 1, n, n)
sv += '\n);\n'
pp = '#(' + ', '.join('.%s(%s)' % (n, n) for n in penv) + ')' if penv else ''
conn = lambda pre: ', '.join(['.clk(clk)'] + ['.%s(%s)' % (n, n) for d, n, w in ins] + ['.%s(%s%s)' % (n, pre, n) for d, n, w in outs])
sv += '    %s_ref %s u_ref (%s);\n    %s %s u_new (%s);\nendmodule\n' % (mod, pp, conn('r_'), mod, pp, conn('n_'))
open(out + '/cmp_top.sv', 'w').write(sv)
def ctype(w): return 'CData' if w <= 8 else 'SData' if w <= 16 else 'IData' if w <= 32 else 'QData' if w <= 64 else None
cc = '#include "Vcmp_top.h"\n#include "verilated.h"\n#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n#include <random>\n'
cc += 'static std::mt19937_64 rng;\nstatic uint64_t clocks = 0, errors = 0;\n'
cc += 'int main(int argc, char **argv) {\n    Verilated::commandArgs(argc, argv); int seed = 1; long n = 10000;\n'
cc += '    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+n=%ld", &n); }\n    rng.seed(seed);\n'
cc += '    Vcmp_top *d = new Vcmp_top; d->clk = 0;\n'
if hook: cc += '    #include "%s"\n' % hook
cc += '    for (long c = 0; c < n + 8; c++) {\n'
for dd, nm, w in ins:
    if nm in consts: cc += '        d->%s = %d;\n' % (nm, consts[nm]); continue
    if nm == 'rst': cc += '        d->rst = c < 4;\n'; continue
    if w == 1:
        cc += '        d->%s = (rng() %% 100) < %d;\n' % (nm, spct.get(nm, 50))
    elif ctype(w):
        cc += '        d->%s = rng() & ((1ull << %d) - 1);\n' % (nm, w) if w < 64 else '        d->%s = rng();\n' % nm
    else:
        cc += '        for (int k = 0; k < %d; k++) d->%s[k] = rng();\n' % ((w + 31) // 32, nm)
if hook: cc += '        HOOK(c);\n'
cc += '        d->eval();\n'
for dd, nm, w in outs:
    if ctype(w): cc += '        if (c >= 4 && d->r_%s != d->n_%s) { if (errors < 20) printf("MISMATCH clock %%llu: %s ref %%llx new %%llx\\n", (unsigned long long)c, (unsigned long long)d->r_%s, (unsigned long long)d->n_%s); errors++; }\n' % (nm, nm, nm, nm, nm)
    else: cc += '        if (c >= 4) for (int k = 0; k < %d; k++) if (d->r_%s[k] != d->n_%s[k]) { if (errors < 20) printf("MISMATCH clock %%llu: %s word %%d\\n", (unsigned long long)c, k); errors++; }\n' % ((w + 31) // 32, nm, nm, nm)
cc += '        d->clk = 1; d->eval(); d->clk = 0; d->eval(); clocks++;\n    }\n'
cc += '    printf("%s lock-step seed %d: %llu clocks, %llu mismatches: %s\\n", "' + mod + '", seed, (unsigned long long)clocks, (unsigned long long)errors, errors ? "FAIL" : "PASS");\n    delete d; return errors != 0;\n}\n'
open(out + '/tb_cmp.cpp', 'w').write(cc)
