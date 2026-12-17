#!/usr/bin/env python3
"""f15_model.py <log> <ctrace> <snapdir> <picture> [dec2.txt] : the what-if model of docs/fps15.md on the per-clock trace of tb_snap +ctrace (+ctfrom=8000000).
One record of 16 bytes a clock (pc of the issue register, pc committed in MEM, state mask, aux). The window is the build phase of the picture (LISTINIT -> first list end, from the log).
Each clock of the window is an issue slot or a stall clock with the reasons that hold it (the issue register's hazards, or the front end when it is empty); an issue slot is 'useful' when its
micro-op commits two clocks later (the others are replayed / flushed ones). A what-if takes reasons away (a stall clock with no reason left disappears) and, for the dual issue,
pairs adjacent useful slots that have no stall clock between them by the SH-4's pairing rules (groups MT EX BR LS FE CO, no register dependency inside the pair).
The span printed is the build of the what-if plus the measured tail of the picture (first to last list end); 4 V-blanks need a span under 6.5 M clocks, 5 under 8.2 M."""
import sys, re, numpy as np, collections
DEC = '/tmp/f15/dec/dec2.txt'
logf, ctf, snapdir, pic = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
if len(sys.argv) > 5: DEC = sys.argv[5]
ev = []
for l in open(logf, errors='ignore'):
    m = re.match(r'\s*(\d+) EV (\w+) (\d+)', l)
    if m: ev.append((int(m.group(1)), m.group(2), int(m.group(3))))
st = [c for c, nm, a in ev if nm == 'STARTRENDER']
li = [c for c, nm, a in ev if nm == 'LISTINIT']
pics = []
for a, b in zip(st, st[1:]):
    l0 = [c for c in li if a <= c < b]; le = [c for c, nm, x in ev if nm == 'LISTEND' and a <= c < b]
    if l0 and le: pics.append((min(l0), min(le), max(le)))
t0, tb, te = pics[pic]
tail = te - tb
ctfrom = 8000000
rec = np.memmap(ctf, dtype=np.uint32, mode='r').reshape(-1, 4)
R = np.array(rec[t0 - ctfrom:tb - ctfrom]); n = len(R)
pci, pcc, mask, aux = R[:, 0], R[:, 1], R[:, 2], R[:, 3]
ram = np.fromfile(snapdir + '/ram.bin', dtype=np.uint16)
dec = np.zeros((65536, 30), dtype=np.int32)
for l in open(DEC):
    v = l.split(); dec[int(v[0], 16)] = [int(x) for x in v[1:]]
(ILL, GRP, BR, DLY, UA, RA, UB, RB, UR0, WR0, WD0, WR1, WD1, ISLD, ISST, FP, FE, FN, FM, FPL, FPS, RDT, WRT, CRR, CRW, CR, SEQ, FOP, MUL, MOP) = range(30)
bit = lambda b: ((mask >> b) & 1).astype(bool)
iss = bit(0); ib0v = bit(1); commit = bit(16)
useful = np.zeros(n, bool)
idx = np.nonzero(iss)[0]; idx = idx[idx + 2 < n]
useful[idx] = commit[idx + 2] & (pcc[idx + 2] == pci[idx])
wasted = iss & ~useful
RS = {'fp': 1, 'replay': 2, 'ld': 4, 'misc': 8, 'cr': 16, 'mac': 32, 'ds': 64, 'xb': 128, 'blk': 256, 'redir': 512, 'fe_ic': 1024, 'fe_red': 2048, 'fe_oth': 4096, 'other': 8192}
reason = np.zeros(n, np.int32)
stl = ~iss; v = ib0v & stl
for b, k in ((3, 'fp'), (6, 'fp'), (2, 'replay'), (7, 'ld'), (8, 'misc'), (9, 'cr'), (10, 'mac'), (11, 'ds'), (4, 'xb'), (5, 'blk')): reason[v & bit(b)] |= RS[k]
reason[v & bit(12) & (reason == 0)] |= RS['redir']
reason[v & (reason == 0)] |= RS['other']
f = stl & ~ib0v
reason[f & bit(14)] |= RS['fe_ic']
reason[f & bit(12) & ~bit(14)] |= RS['fe_red']
reason[f & (reason == 0)] |= RS['fe_oth']
# wasted slots: near a replay clock = the replay's; the others = the redirects' (wrong path)
rpc = np.convolve(bit(2).astype(np.int8), np.ones(13, np.int8), 'same') > 0
w_rp = wasted & rpc; w_br = wasted & ~rpc
ops = np.zeros(n, np.int32)
ii = np.nonzero(iss)[0]
ops[ii] = ram[((pci[ii] & 0xFFFFFF) >> 1).astype(np.int64)]
GMAP = {0: 'MT', 1: 'EX', 2: 'BR', 3: 'LS', 4: 'FE', 5: 'CO'}
ALLOW = {('MT', 'MT'), ('MT', 'EX'), ('MT', 'BR'), ('MT', 'LS'), ('MT', 'FE'), ('EX', 'LS'), ('EX', 'FE'), ('BR', 'LS'), ('BR', 'FE'), ('LS', 'FE')}
ALLOW |= {(y, x) for x, y in ALLOW}
def regs(op):
    d = dec[op]; rd = set(); wr = set()
    if d[UA]: rd.add(('g', d[RA]))
    if d[UB]: rd.add(('g', d[RB]))
    if d[UR0]: rd.add(('g', 0))
    if d[WR0]: wr.add(('g', d[WD0]))
    if d[WR1]: wr.add(('g', d[WD1]))
    if d[RDT]: rd.add(('t', 0))
    if d[WRT]: wr.add(('t', 0))
    if d[FP]:
        rd.add(('f', d[FM] & 15)); rd.add(('f', d[FN] & 15))
        if d[FPL] or d[FE] or (not d[FPS] and not d[CRR] and not d[CRW]): wr.add(('f', d[FN] & 15))
        if d[FPL]: rd.discard(('f', d[FN] & 15)); rd.discard(('f', d[FM] & 15))
    if d[CRR] and d[CR] == 10: rd.add(('u', 0))
    if d[CRW] and d[CR] == 10: wr.add(('u', 0))
    return rd, wr
cache = {}
def info(op):
    if op not in cache:
        d = dec[op]; g = GMAP[d[GRP]]
        if d[SEQ] or d[MUL] or d[ILL] or (d[FP] and d[FOP] in (11, 12)): g = 'CO'
        rd, wr = regs(op); cache[op] = (g, rd, wr)
    return cache[op]
pcache = {}
def pairable(a, b, mode):
    key = (a, b, mode)
    if key in pcache: return pcache[key]
    ga, ra_, wa = info(a); gb, rb_, wb = info(b)
    if mode == 'sh4': ok = (ga, gb) in ALLOW
    elif mode == 'ls2': ok = (ga, gb) in ALLOW or (ga == 'LS' and gb == 'LS')
    else: ok = ga != 'CO' and gb != 'CO'                    # any two (no unit limits)
    if ok and (wa & rb_ or wa & wb): ok = False
    pcache[key] = ok
    return ok
U = np.nonzero(useful)[0]
def run(removed, wrm=False, wbr=False, dual=None):
    keep = np.ones(n, bool)
    keep[stl & (reason != 0) & ((reason & ~np.int32(removed)) == 0)] = False
    if wrm: keep[w_rp] = False
    if wbr: keep[w_br] = False
    total = int(keep.sum())
    if not dual: return total
    kc = np.cumsum(keep); pairs = 0; prev = -1; pp = True
    for u in U:
        if not pp and kc[u - 1] - kc[prev] == 0 and pci[u] != pci[prev] and pairable(ops[prev], ops[u], dual): pairs += 1; pp = True
        else: pp = False
        prev = u
    return total - pairs
FPm, REPm, LDm = RS['fp'], RS['replay'], RS['ld']
FEm = RS['fe_ic'] | RS['fe_red'] | RS['fe_oth']; REDm = RS['redir'] | RS['ds']
MISCm = RS['misc'] | RS['cr'] | RS['mac'] | RS['blk'] | RS['xb'] | RS['other']
ALLm = sum(RS.values())
C = [('base (as measured)', 0, 0, 0), ('ideal FPU (no FP stalls)', FPm, 0, 0), ('ideal D misses / replays', REPm, 1, 0), ('no load-use stall', LDm, 0, 0), ('no front-end bubbles', FEm | REDm, 0, 1),
     ('no I-fill bubbles only', RS['fe_ic'], 0, 0), ('no store-path / misc hazards', MISCm, 0, 0),
     ('FPU + front end', FPm | FEm | REDm, 0, 1), ('FPU + replay', FPm | REPm, 1, 0), ('FPU + replay + front end', FPm | REPm | FEm | REDm, 1, 1),
     ('FPU + replay + front end + load-use', FPm | REPm | FEm | REDm | LDm, 1, 1), ('all stalls removed (issue slots only)', ALLm, 1, 1)]
print('%s picture %d: build %d clocks (LISTINIT %d), tail %d; issue slots %d (useful %d, wasted %d = replay %d + redirect %d)' % (logf.split('/')[-2] + '/' + logf.split('/')[-1], pic, n, t0, tail, iss.sum(), useful.sum(), wasted.sum(), w_rp.sum(), w_br.sum()))
tot = {k: int(((reason & vv) != 0).sum()) for k, vv in RS.items()}
print('stall clocks by reason:', tot)
modes = sys.argv[6].split(',') if len(sys.argv) > 6 else ['sh4', 'any']
hdr = '%-40s %8s' % ('what-if', 'single') + ''.join(' %8s' % ('dual-' + m) for m in modes) + ' | span (single / ' + ' / '.join(modes) + ') M clocks'
print(hdr)
for name, m, wr, wb in C:
    s = run(m, wr, wb); ds = [run(m, wr, wb, md) for md in modes]
    print('%-40s %8d' % (name, s) + ''.join(' %8d' % d for d in ds) + ' | %.2f / ' % ((s + tail) / 1e6) + ' / '.join('%.2f' % ((d + tail) / 1e6) for d in ds))
