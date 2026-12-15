#!/usr/bin/env python3
# rtprof.py <retire trace> <ram.bin> : clocks (CPU clocks, clk2) per class of the retiring instruction
import sys, struct, numpy as np, collections
rt = np.fromfile(sys.argv[1], dtype=np.uint32).reshape(-1, 2)
ram = np.fromfile(sys.argv[2], dtype=np.uint16)
t = rt[:,0].astype(np.int64); pc = rt[:,1].astype(np.int64)
ok = (pc >> 24) == 0x8c
def opc(p): return int(ram[(p & 0xFFFFFF) >> 1])
def cls(op):
    h = op >> 12
    if h == 0xF:
        lo = op & 0xF
        if lo == 0x8 or lo == 0x9 or lo == 0x6: return 'fmov_ld'
        if lo == 0xA or lo == 0xB or lo == 0x7: return 'fmov_st'
        if lo == 0xC: return 'fmov_rr'
        if lo in (0, 1, 2, 0xE): return 'fadd/fmul/fmac'
        if lo == 3: return 'fdiv'
        if lo in (4, 5): return 'fcmp'
        if lo == 0xD:
            m = (op >> 4) & 0xF
            if m == 0: return 'fsts'
            if m == 1: return 'flds'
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
        return 'fp_other'
    if (op & 0xF0FF) == 0x005A or (op & 0xF0FF) == 0x006A or (op & 0xF0FF) == 0x4052 or (op & 0xF0FF) == 0x4062: return 'sts_fpul/fpscr'
    if (op & 0xF0FF) in (0x405A, 0x406A, 0x4056, 0x4066): return 'lds_fpul/fpscr'
    if h == 0x4 and (op & 0xF) in (0x2,): pass
    if h == 0x6 and (op & 0xF) in (0, 1, 2, 4, 5, 6): return 'int_load'
    if h == 0x8 and ((op >> 8) & 0xF) in (4, 5): return 'int_load'
    if h in (0x9, 0xD): return 'int_ldpc'
    if h == 0xC and ((op >> 8) & 0xF) in (4, 5, 6): return 'int_load'
    if h == 0x1 or (h == 0x2 and (op & 0xF) in (0, 1, 2, 4, 5, 6)) or (h == 0x8 and ((op >> 8) & 0xF) in (0, 1)) or (h == 0xC and ((op >> 8) & 0xF) in (0, 1, 2)): return 'int_store'
    if h in (0xA, 0xB) or (h == 0x8 and ((op >> 8) & 0xF) in (9, 0xB, 0xD, 0xF)) or (op & 0xF0FF) in (0x4003, 0x400B, 0x402B, 0x0003, 0x0023, 0x000B): return 'branch'
    if (op & 0xF0FF) in (0x400B, 0x402B): return 'branch'
    if h == 0x4 and (op & 0xF) in (0x6, 0x2, 0xA, 0xE, 0x7, 0x3, 0xB): return 'sys/ldst_l'
    return 'alu/other'
tot = collections.Counter(); cnt = collections.Counter()
prev = None
dts = np.diff(t, prepend=t[0])
# mark gaps (idle / exceptions) > 3000 as 'gap'
for i in range(len(t)):
    if not ok[i]: continue
    c = cls(opc(pc[i]))
    d = int(dts[i])
    if d > 3000: c2 = 'gap>3000'; tot[c2] += d; cnt[c2] += 1; continue
    tot[c] += d; cnt[c] += 1
T = sum(tot.values()); N = sum(cnt.values())
print('retired %d, clocks %d (CPU clocks of 5 ns), avg %.2f' % (N, T, T / N))
print('%-18s %9s %6s %10s %6s %7s' % ('class', 'instr', '%i', 'clocks', '%clk', 'clk/ins'))
for c, v in sorted(tot.items(), key=lambda x: -x[1]):
    print('%-18s %9d %5.1f%% %10d %5.1f%% %7.2f' % (c, cnt[c], 100.0 * cnt[c] / N, v, 100.0 * v / T, v / cnt[c]))
