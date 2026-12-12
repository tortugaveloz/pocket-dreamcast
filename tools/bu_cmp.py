#!/usr/bin/env python3
"""bu_cmp.py <rtl log (tb_n +v, BU_DBG)> <iss trace (PC lines with registers)> : first instruction after which the register file of sh4n_core and the ISS differ"""
import sys, collections
rtl = open(sys.argv[1]).read().split('\n'); iss = [l for l in open(sys.argv[2]) if l.startswith('PC')]
w = collections.defaultdict(list); rets = []
for l in rtl:
    p = l.split()
    if not p: continue
    if p[0] in ('W0', 'W1'): w[int(p[1])].append((int(p[2]), int(p[3], 16), p[0]))
    elif p[0] == 'R': rets.append((int(p[1]), p[2], int(p[3])))
regs = [0] * 32
# per instruction (a retire with last = 1), the state after it
snap = []; sn_applied = -1; allsn = sorted(w)
import bisect
for sn, pc, last in rets:
    if last:
        # apply the writes of every uop up to sn (in order)
        while allsn and allsn[0] <= sn:
            s0 = allsn.pop(0)
            for idx, d, port in sorted(w[s0], key=lambda x: x[2]): regs[idx] = d
        snap.append((pc, list(regs)))
# align on the entry
k0 = next(i for i, (pc, r) in enumerate(snap) if pc.endswith('400000') or pc == '00400000')
# state before instruction k (ISS) = snapshot after instruction k-1
for k, l in enumerate(iss):
    p = l.split()
    pc = p[1]; ir = [int(x, 16) for x in p[3:19]]
    if k < 20: continue
    pcR, rr = snap[k0 + k - 1]
    rtl_r = [rr[8 + i] for i in range(8)] + [rr[16 + i] for i in range(8)]
    if rtl_r != ir:
        bad = [i for i in range(16) if rtl_r[i] != ir[i]]
        print('instruction', k, 'pc iss', iss[k-1].split()[1], '(the one before:', snap[k0 + k - 1][0], ') regs differ', bad, [('%08x' % ir[i], '%08x' % rtl_r[i]) for i in bad[:3]]); break
else: print('all', len(iss), 'instruction states equal')
