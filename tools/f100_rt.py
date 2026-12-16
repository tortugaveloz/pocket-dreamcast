#!/usr/bin/env python3
"""f100_rt.py <retire trace> <ram.bin> [from to] [--blocks N] : where the clocks of a window of the JSR build phase go.
The trace (tb_snap +rtrace=<file> +rtfrom= +rtto=) has one record (clock, pc | ret_n << 24) per retiring clock.
Every clock between two retirements is charged to the instruction that retires next (the stall in front of it), by its class and by 256-byte block.
Gaps above 3000 clocks are 'gap'. Prints classes, the hottest blocks, and the share of the wait loops 0x8c227a2e..0x8c227ab0 / 0x8c225b50."""
import sys, numpy as np, collections
a = [x for x in sys.argv[1:] if not x.startswith('--')]
rt = np.fromfile(a[0], dtype=np.uint32).reshape(-1, 2)
ram = np.fromfile(a[1], dtype=np.uint16)
t0 = int(a[2]) if len(a) > 3 else 0
t1 = int(a[3]) if len(a) > 3 else 1 << 40
nb = 25
t = rt[:, 0].astype(np.int64)
sel = (t >= t0) & (t < t1)
t = t[sel]; pc = (rt[sel, 1] & 0xffffff).astype(np.int64) | 0x8c000000; rn = (rt[sel, 1] >> 24).astype(np.int64)
dt = np.diff(t, prepend=t[0])


def opc(p):
    return int(ram[(p & 0xFFFFFF) >> 1]) if (p & 0xFFFFFF) < 0x1000000 else 0


def cls(op):
    h = op >> 12
    if h == 0xF:
        lo = op & 0xF
        if lo in (8, 9, 6): return 'fmov_ld'
        if lo in (0xA, 0xB, 7): return 'fmov_st'
        if lo == 0xC: return 'fmov_rr'
        if lo in (0, 1, 2, 0xE): return 'fadd/fmul/fmac'
        if lo == 3: return 'fdiv'
        if lo in (4, 5): return 'fcmp'
        if lo == 0xD:
            m = (op >> 4) & 0xF
            if m in (0, 1): return 'fsts/flds'
            if m in (2, 3): return 'float/ftrc'
            if m in (4, 5): return 'fneg/fabs'
            if m == 6: return 'fsqrt'
            if m in (8, 9): return 'fldi'
            if m == 0xE: return 'fipr'
            if m == 0xF:
                if (op >> 8) & 0xF == 3: return 'fschg'
                if ((op >> 8) & 3) == 1: return 'ftrv'
                return 'fsca/frchg'
        return 'fp_other'
    if (op & 0xF0FF) in (0x005A, 0x006A, 0x4052, 0x4062, 0x405A, 0x406A, 0x4056, 0x4066): return 'lds/sts_fpul'
    if h == 0x6 and (op & 0xF) in (0, 1, 2, 4, 5, 6): return 'int_load'
    if h == 0x5: return 'int_load'
    if h == 0x8 and ((op >> 8) & 0xF) in (4, 5): return 'int_load'
    if h in (0x9, 0xD): return 'int_ldpc'
    if h == 0xC and ((op >> 8) & 0xF) in (4, 5, 6): return 'int_load'
    if h == 0x1 or (h == 0x2 and (op & 0xF) in (0, 1, 2, 4, 5, 6)) or (h == 0x8 and ((op >> 8) & 0xF) in (0, 1)) or (h == 0xC and ((op >> 8) & 0xF) in (0, 1, 2)): return 'int_store'
    if h in (0xA, 0xB) or (h == 0x8 and ((op >> 8) & 0xF) in (9, 0xB, 0xD, 0xF)) or (op & 0xF0FF) in (0x4003, 0x400B, 0x402B, 0x0003, 0x0023, 0x000B, 0x0003): return 'branch'
    if (op & 0xF0FF) == 0x0083 or (op & 0xF0FF) == 0x00A3: return 'pref/ocbi'
    return 'alu/other'


cl = collections.Counter(); cn = collections.Counter(); blk = collections.Counter(); bn = collections.Counter()
WAIT = lambda p: 0x8c227a2e <= p < 0x8c227ab0 or 0x8c225b50 <= p < 0x8c225b58
wc = 0; wn = 0
for i in range(len(t)):
    d = int(dt[i]); p = int(pc[i])
    if d > 3000: cl['gap>3000'] += d; continue
    c = 'WAITLOOP' if WAIT(p) else cls(opc(p))
    cl[c] += d; cn[c] += int(rn[i]); blk[p >> 8] += d; bn[p >> 8] += int(rn[i])
T = sum(cl.values()); N = sum(cn.values())
print('window %d..%d: %d retire clocks, %d instructions, %d clocks (CPI %.2f)' % (t[0], t[-1], len(t), N, T, T / max(N, 1)))
print('%-16s %9s %6s %10s %6s %7s' % ('class', 'instr', '%i', 'clocks', '%clk', 'clk/ins'))
for c, v in sorted(cl.items(), key=lambda x: -x[1]):
    print('%-16s %9d %5.1f%% %10d %5.1f%% %7.2f' % (c, cn[c], 100.0 * cn[c] / max(N, 1), v, 100.0 * v / T, v / max(cn[c], 1)))
print('hottest 256-byte blocks:')
for b, v in sorted(blk.items(), key=lambda x: -x[1])[:nb]:
    print('%08x %9d %5.1f%% instr %8d clk/ins %.2f' % (b << 8, v, 100.0 * v / T, bn[b], v / max(bn[b], 1)))
