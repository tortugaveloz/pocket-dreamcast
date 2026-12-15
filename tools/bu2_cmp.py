#!/usr/bin/env python3
"""bu2_cmp.py <tb binary> <step> <seed0> <seed1> [n instructions, default 3000] [extra tb args...]
   Random straight-line programs of the instructions the incremental core implements up to <step> (raw opcodes, no assembler), run on sim/bu2/b_core/Vbu2_core and on tools/sh4_iss.py;
   after every retired instruction the register state of the RTL (the register-write trace) is compared with the ISS, and the retire pcs with the ISS pcs."""
import sys, random, subprocess, os, tempfile, re as _re0
T = os.path.dirname(os.path.abspath(__file__))
src = open(T + '/sh4_iss.py').read().rsplit('main()', 1)[0]
ns = {}; exec(src, ns); ISS = ns['ISS']; Halt = ns['Halt']
tb, step, s0, s1 = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
N = int(sys.argv[5]) if len(sys.argv) > 5 and not sys.argv[5].startswith('+') else 3000
extra = [a for a in sys.argv[5:] if a.startswith('+')]
SLOTSER = [False]
if step == 25: step = 23; SLOTSER[0] = True       # step 25 = step 23 + serializing instructions (CLRS / SETS: SR.S written at M4, the instructions behind are squashed and refetched) in delay slots
BASE = 0x400000
PRLIM = [13]
def gen(R, n, step, pool12=False):
    pool = R.sample(range(PRLIM[0] if pool12 else 16), R.choice([3, 4, 6, min(12, PRLIM[0])] if pool12 else [3, 4, 6, 16]))          # a small pool makes dependent pairs frequent
    def rg(): return R.choice(pool)
    def r8(): return R.randrange(256)
    ops = []
    def mk(fmt): ops.append(fmt)
    kinds = ['movi', 'mov', 'add', 'addi', 'sub', 'and', 'or', 'xor', 'not', 'andi', 'ori', 'xori', 'nop']
    if step >= 3: kinds += ['neg', 'extub', 'extuw', 'extsb', 'extsw', 'swapb', 'swapw', 'xtrct']
    if step >= 4: kinds += ['addc', 'subc', 'negc', 'addv', 'subv']
    if step >= 5: kinds += ['cmpeq', 'cmphs', 'cmpge', 'cmphi', 'cmpgt', 'cmppz', 'cmppl', 'cmpstr', 'tst', 'tsti', 'cmpeqi', 'clrt', 'sett', 'movt', 'dt']
    if step >= 6: kinds += ['shll', 'shal', 'shlr', 'shar', 'rotl', 'rotr', 'rotcl', 'rotcr', 'shll2', 'shlr2', 'shll8', 'shlr8', 'shll16', 'shlr16']
    if step >= 7: kinds += ['shad', 'shld']
    code = []
    for k in range(n):
        kd = R.choice(kinds); a = rg(); b = rg()
        w = {'movi': 0xE000 | a << 8 | r8(), 'mov': 0x6003 | a << 8 | b << 4, 'add': 0x300C | a << 8 | b << 4, 'addi': 0x7000 | a << 8 | r8(), 'sub': 0x3008 | a << 8 | b << 4,
             'and': 0x2009 | a << 8 | b << 4, 'or': 0x200B | a << 8 | b << 4, 'xor': 0x200A | a << 8 | b << 4, 'not': 0x6007 | a << 8 | b << 4,
             'andi': 0xC900 | r8(), 'ori': 0xCB00 | r8(), 'xori': 0xCA00 | r8(), 'nop': 0x0009,
             'neg': 0x600B | a << 8 | b << 4, 'extub': 0x600C | a << 8 | b << 4, 'extuw': 0x600D | a << 8 | b << 4, 'extsb': 0x600E | a << 8 | b << 4, 'extsw': 0x600F | a << 8 | b << 4,
             'swapb': 0x6008 | a << 8 | b << 4, 'swapw': 0x6009 | a << 8 | b << 4, 'xtrct': 0x200D | a << 8 | b << 4, 'addc': 0x300E | a << 8 | b << 4, 'subc': 0x300A | a << 8 | b << 4,
             'negc': 0x600A | a << 8 | b << 4, 'addv': 0x300F | a << 8 | b << 4, 'subv': 0x300B | a << 8 | b << 4,
             'cmpeq': 0x3000 | a << 8 | b << 4, 'cmphs': 0x3002 | a << 8 | b << 4, 'cmpge': 0x3003 | a << 8 | b << 4, 'cmphi': 0x3006 | a << 8 | b << 4, 'cmpgt': 0x3007 | a << 8 | b << 4,
             'cmppz': 0x4011 | a << 8, 'cmppl': 0x4015 | a << 8, 'cmpstr': 0x200C | a << 8 | b << 4, 'tst': 0x2008 | a << 8 | b << 4, 'tsti': 0xC800 | r8(), 'cmpeqi': 0x8800 | r8(),
             'clrt': 0x0008, 'sett': 0x0018, 'movt': 0x0029 | a << 8, 'dt': 0x4010 | a << 8,
             'shll': 0x4000 | a << 8, 'shal': 0x4020 | a << 8, 'shlr': 0x4001 | a << 8, 'shar': 0x4021 | a << 8, 'rotl': 0x4004 | a << 8, 'rotr': 0x4005 | a << 8,
             'rotcl': 0x4024 | a << 8, 'rotcr': 0x4025 | a << 8, 'shll2': 0x4008 | a << 8, 'shlr2': 0x4009 | a << 8, 'shll8': 0x4018 | a << 8, 'shlr8': 0x4019 | a << 8,
             'shll16': 0x4028 | a << 8, 'shlr16': 0x4029 | a << 8, 'shad': 0x400C | a << 8 | b << 4, 'shld': 0x400D | a << 8 | b << 4}[kd]
        code.append(w)
    return code
EXMODE = [0]
UCP = [0.0]
def UC_SEQ(rn):      # the base register gets the P2 alias (0xA0000000 | address): uncached loads, the same data
    return [('w', 0xE000 | 14 << 8 | 0x0A), ('w', 0x4028 | 14 << 8), ('w', 0x4018 | 14 << 8), ('w', 0x4008 | 14 << 8), ('w', 0x4008 | 14 << 8), ('w', 0x200B | rn << 8 | 14 << 4)]
def gen7(R, n, step):
    """straight-line ALU code with forward / backward branches: items resolved to opcodes after layout. Reserved: R13 (jump address), R14 (scratch), R15 (loop counter)."""
    if step >= 8: PRLIM[0] = 8
    items = []     # ('w', word) | ('lab', name) | ('br', base, label, kind) | ('addr', reg, label)
    cnt = [0]
    def lab(): cnt[0] += 1; return 'L%d' % cnt[0]
    def alu(k=1):
        sub = gen(R, k, 7 if step >= 14 else min(step, 6), pool12=True)
        return [('w', w) for w in sub]
    def cmpop():
        a, b = R.randrange(13), R.randrange(13)
        return [('w', R.choice([0x3000, 0x3002, 0x3003, 0x3006, 0x3007, 0x2008, 0x200C]) | a << 8 | b << 4)]
    subs = []
    def basereset(i):
        rn = 8 + i
        return [('w', 0xE000 | rn << 8 | 0x40), ('w', 0x4028 | rn << 8), ('w', 0xE000 | 14 << 8 | 0x28), ('w', 0x4018 | 14 << 8), ('w', 0x300C | rn << 8 | 14 << 4), ('w', 0x7000 | rn << 8 | 0x40), ('w', 0x7000 | rn << 8 | 0x40), ('w', 0x7000 | rn << 8 | (i * 0x20))] + (UC_SEQ(rn) if R.random() < UCP[0] else [])
    if step >= 20:
        items += [('w', 0xE000 | 14 << 8 | 0x40), ('w', 0x4028 | 14 << 8), ('w', 0xE000 | 13 << 8 | 0x7F), ('w', 0x4018 | 13 << 8), ('w', 0x300C | 14 << 8 | 13 << 4), ('w', 0x402E | 14 << 8)]      # VBR = 0x407F00: the handler is at 0x408000
    if step >= 8:
        for i in range(4): items += basereset(i)
    def slot():
        if EXMODE[0] == 2 and R.random() < 0.35: return [('w', 0x0001)]               # an illegal instruction in a delay slot (slot illegal exception)
        if SLOTSER[0] and R.random() < 0.3: return [('w', R.choice([0x0048, 0x0058]))]   # CLRS / SETS in the slot: serializing (the refetch behind the slot must go where the branch goes)
        if step >= 24 and not os.environ.get('BU2_NOMACSLOT') and R.random() < 0.2: return [('w', R.choice([0x000F, 0x400F]) | (8 + R.randrange(4)) << 8 | (8 + R.randrange(4)) << 4)]      # MAC.L / MAC.W @Rm+,@Rn+ (bases) in the slot
        if (step >= 23 or os.environ.get('BU2_SLOTLD')) and os.environ.get('BU2_SLOTLD', '1') != '0' and R.random() < 0.3: return [('w', R.choice([0x6002, 0x6001, 0x6000] if os.environ.get('BU2_SLOTLD') == '2' else [0x6002, 0x6006, 0x6001, 0x6000]) | R.randrange(8) << 8 | (8 + R.randrange(4)) << 4)]      # a load (pointer update: two micro-ops) in the slot (experiment)
        return alu(1)
    def modop():
        sz = R.choice([0, 1, 2, 2, 2]); bn = 8 + R.randrange(4); dm = R.randrange(8)
        op = [('w', 0x6004 | sz | dm << 8 | bn << 4)] if R.random() < 0.5 else [('w', 0x2004 | sz | bn << 8 | dm << 4)]
        return op + (basereset(bn - 8) if sz < 2 else [])
    def storeop():
        sz = R.randrange(3); bn = 8 + R.randrange(4); dm = R.randrange(8)
        k = R.choice(['p', 'p', 'r0', 'd'])
        if k == 'p': return [('w', 0x2000 | bn << 8 | dm << 4 | sz)]
        if k == 'r0': return [('w', 0xE000 | R.randrange(16) * 4), ('w', 0x0004 | sz | bn << 8 | dm << 4)]
        if sz == 2: return [('w', 0x1000 | bn << 8 | dm << 4 | R.randrange(16))]
        return [('w', 0x8000 | (sz << 8) | bn << 4 | R.randrange(16 >> sz))]
    def loadop():
        sz = R.randrange(3); bm = 8 + R.randrange(4); dn = R.randrange(8)
        k = R.choice(['p', 'p', 'r0', 'd'])
        if k == 'p': return [('w', 0x6000 | dn << 8 | bm << 4 | sz)]
        if k == 'r0': return [('w', 0xE000 | R.randrange(16) * 4), ('w', 0x000C | sz | dn << 8 | bm << 4)]
        if sz == 2: return [('w', 0x5000 | dn << 8 | bm << 4 | R.randrange(16))]
        return [('w', 0x8400 | (sz << 8) | bm << 4 | R.randrange(16 >> sz))]
    def pcop():
        k = R.randrange(3); dn = R.randrange(8); d = R.randrange(24)
        return [('w', [0xD000, 0x9000, 0xC700][k] | (dn << 8 if k < 2 else 0) | d)]
    def sysop():
        k = R.randrange(6); d = R.randrange(8); bn = 8 + R.randrange(4); sz = R.randrange(3)
        if k == 0: return [('w', 0x002A | d << 8)]                                                   # STS PR,Rd
        if k == 1: return [('w', 0x0012 | d << 8)]                                                   # STC GBR,Rd
        if k == 2: return [('w', 0x401E | bn << 8)] + [('w', 0xC400 | (sz << 8) | R.randrange(16))]  # LDC Rb,GBR ; MOV.x @(disp,GBR),R0
        if k == 3: return [('w', 0x401E | bn << 8)] + [('w', 0xC000 | (sz << 8) | R.randrange(16))]  # LDC Rb,GBR ; MOV.x R0,@(disp,GBR)
        if k == 4: return [('w', 0x4013 | bn << 8)] + basereset(bn - 8)                               # STC.L GBR,@-Rb
        return [('w', 0x402A | R.randrange(8) << 8 | 0), ('w', 0x4022 | bn << 8)] + basereset(bn - 8) if False else [('w', 0x002A | 14 << 8), ('w', 0x402A | d << 8), ('w', 0x002A | R.randrange(8) << 8), ('w', 0x402A | 14 << 8)]   # save PR, LDS Rd,PR, STS PR,Rx, restore
    def srop():
        d = R.randrange(8); n_ = R.randrange(8); bn = 8 + R.randrange(4); k = R.randrange(9); bk = R.randrange(8)
        def mksr(hi, shl8):        # Rn = hi << 24 | low bits: MD stays 1 (privileged code)
            ops = [('w', 0xE000 | n_ << 8 | hi), ('w', 0x4028 | n_ << 8), ('w', 0x4018 | n_ << 8), ('w', 0xE000 | 14 << 8 | R.randrange(0x80))]
            if shl8: ops.append(('w', 0x4018 | 14 << 8))
            return ops + [('w', 0x200B | n_ << 8 | 14 << 4), ('w', 0x400E | n_ << 8)]            # OR R14,Rn ; LDC Rn,SR
        if k == 0: return mksr(0x40, True)
        if k == 1: return mksr(0x40, False)
        if k == 2: return [('w', 0x0002 | d << 8)]                                                                 # STC SR,Rd
        if k == 3: return [('w', 0x0048 if R.random() < 0.5 else 0x0058)]                                          # CLRS / SETS
        if k == 4: return [('w', 0x0002 | d << 8), ('w', 0x4003 | bn << 8)] + basereset(bn - 8) + [('w', 0x0002 | R.randrange(8) << 8)]     # STC SR,Rd ; STC.L SR,@-Rb
        if k == 5: return [('w', 0x400E | 0x80 | n_ << 8 | bk << 4)] + [('w', 0x0002 | 0x80 | d << 8 | bk << 4)]                               # LDC Rn,Rb_BANK ; STC Rb_BANK,Rd
        if k == 6: return mksr(0x60, False)                                                                         # bank 1 on (MD = 1, RB = 1)
        if k == 7: return mksr(0x40, False)                                                                         # bank 0
        return [('w', 0x4087 | bn << 8 | bk << 4)] + basereset(bn - 8)                          # LDC.L @Rb+,Rn_BANK
    def sys2op():
        lo = R.choice([0x3, 0x4] if step >= 20 else [0x3, 0x4, 0x2]); bn = 8 + R.randrange(4); d = R.randrange(8); k = R.randrange(5)
        if k == 0: return [('w', 0x400E | lo << 4 | d << 8)]                                    # LDC Rm,xxx
        if k == 1: return [('w', 0x0002 | lo << 4 | d << 8)]                                    # STC xxx,Rn
        if k == 2: return [('w', 0x4003 | lo << 4 | bn << 8)] + basereset(bn - 8)               # STC.L xxx,@-Rb
        if k == 3: return [('w', 0x0002 | lo << 4 | d << 8), ('w', 0x2000 | 8 + R.randrange(4) << 8 | d << 4)] if False else [('w', 0x400E | lo << 4 | d << 8), ('w', 0x0002 | lo << 4 | R.randrange(8) << 8)]
        return [('w', 0x4003 | lo << 4 | bn << 8)] + basereset(bn - 8) + [('w', 0x4007 | lo << 4 | bn << 8)] + basereset(bn - 8)
    def copop():
        bn = 8 + R.randrange(4); k = R.choice(['mov', 'pref', 'ocbp', 'ocbwb', 'ocbi', 'ocbi', 'ocbp'])
        return [('w', {'mov': 0x00C3, 'pref': 0x0083, 'ocbp': 0x00A3, 'ocbwb': 0x00B3, 'ocbi': 0x0093}[k] | bn << 8)]
    def adrop():
        bn = 8 + R.randrange(4); dn = R.randrange(8); odd = R.choice([1, 2, 3]); sz = R.choice([1, 2]); k = R.choice(['ld', 'st'])
        acc = [('w', 0x6000 | dn << 8 | bn << 4 | sz)] if k == 'ld' else [('w', 0x2000 | bn << 8 | dn << 4 | sz)]       # MOV.W / MOV.L @Rb,Rd or Rd,@Rb
        if sz == 1: odd = 1
        return [('w', 0x7000 | bn << 8 | odd)] + acc + basereset(bn - 8)
    def mac2op():
        bn = 8 + R.randrange(4); k = R.randrange(6); lo = R.choice([0x0, 0x1])
        if k == 0: return [('w', 0x4002 | lo << 4 | bn << 8)] + basereset(bn - 8)                                    # STS.L MACH / MACL,@-Rb
        if k == 1: return [('w', 0x4006 | lo << 4 | bn << 8)] + basereset(bn - 8)                                    # LDS.L @Rb+,MACH / MACL
        if k == 2: return [('w', 0x0028)]                                                                          # CLRMAC
        if k == 3: return [('w', 0x0028), ('w', 0x001A | R.randrange(8) << 8), ('w', 0x000A | R.randrange(8) << 8)]
        return [('w', 0x4002 | lo << 4 | bn << 8)] + basereset(bn - 8) + [('w', 0x4006 | (1 - lo) << 4 | bn << 8)] + basereset(bn - 8)
    def rmwop():
        if R.random() < 0.3:         # TAS.B @Rn (Rn = a base register pointing into the data area), then MOVT to see T
            bn = 8 + R.randrange(4); dn = R.randrange(8)
            return [('w', 0x401B | bn << 8), ('w', 0x0029 | dn << 8)]
        bn = 8 + R.randrange(4); op = R.choice([0xCD00, 0xCF00, 0xCE00, 0xCC00])       # AND.B OR.B XOR.B TST.B #imm,@(R0,GBR)
        return [('w', 0x401E | bn << 8), ('w', 0xE000 | R.randrange(0, 60)), ('w', op | R.randrange(256))] + ([('w', 0x0029 | R.randrange(8) << 8)] if op == 0xCC00 else [])
    def divop():
        n_, m_ = R.randrange(8), R.randrange(8)
        k = R.choice(['u', 's', '1', '1', '1', 'seq'])
        if k == 'u': return [('w', 0x0019)]
        if k == 's': return [('w', 0x2007 | n_ << 8 | m_ << 4)]
        if k == '1': return [('w', 0x3004 | n_ << 8 | m_ << 4)]
        return [('w', 0x0019)] + [('w', 0x4024 | n_ << 8), ('w', 0x3004 | n_ << 8 | m_ << 4)] * R.randrange(1, 5)       # DIV0U; (ROTCL Rn; DIV1 Rm,Rn)*
    def macop():
        n_, m_, d_ = R.randrange(8), R.randrange(8), R.randrange(8)
        k = R.choice(['mull', 'mulsw', 'muluw', 'dmuls', 'dmulu', 'stsl', 'stsh', 'ldsl', 'ldsh', 'mix'])
        w = {'mull': 0x0007 | n_ << 8 | m_ << 4, 'mulsw': 0x200F | n_ << 8 | m_ << 4, 'muluw': 0x200E | n_ << 8 | m_ << 4, 'dmuls': 0x300D | n_ << 8 | m_ << 4, 'dmulu': 0x3005 | n_ << 8 | m_ << 4,
             'stsl': 0x001A | d_ << 8, 'stsh': 0x000A | d_ << 8, 'ldsl': 0x401A | n_ << 8, 'ldsh': 0x400A | n_ << 8}
        if k == 'mix':
            return [('w', R.choice([0x300D, 0x3005, 0x0007, 0x200F]) | n_ << 8 | m_ << 4), ('w', 0x001A | d_ << 8), ('w', 0x000A | R.randrange(8) << 8)]
        return [('w', w[k])]
    def bigc(d):          # Rd = a constant of every magnitude (sign extended byte, shifted)
        ops = [('w', 0xE000 | d << 8 | R.choice([0, 1, 2, 3, 0x7F, 0x80, 0xFF, 0xFE, R.randrange(256)]))]
        for _ in range(R.randrange(0, 4)): ops.append(('w', R.choice([0x4028, 0x4018, 0x4008, 0x4021, 0x4001, 0x4000]) | d << 8))      # SHLL16 SHLL8 SHLL2 SHAR SHLR SHLL
        return ops
    def macop3():
        out = []
        bm, bn = 8 + R.randrange(4), 8 + R.randrange(4)
        if R.random() < 0.15: bn = bm                                                                    # Rm == Rn
        mw = R.random() < 0.5
        out += basereset(bm - 8) + (basereset(bn - 8) if bn != bm else [])
        if R.random() < 0.25: out += UC_SEQ(R.choice([bm, bn]))                                          # one pointer in the uncached area, the other not
        for k in range(R.randrange(1, 4)):                                                               # the operands in memory: extreme and ordinary values
            for b in (bm, bn):
                d = R.randrange(8); out += bigc(d) + [('w', 0x2002 | b << 8 | d << 4)] if False else bigc(d) + [('w', 0x1000 | b << 8 | d << 4 | R.randrange(4))]
        out += [('w', R.choice([0x0048, 0x0058]))] if R.random() < 0.7 else []                           # CLRS / SETS
        if R.random() < 0.6:                                                                             # the accumulator: LDS Rd,MACH / MACL
            for lo in (0x0A, 0x1A):
                if R.random() < 0.7: d = R.randrange(8); out += bigc(d) + [('w', 0x4000 | lo | d << 8)]
        for k in range(R.randrange(1, 4)):
            opk = R.random()
            if opk < 0.15 and k == 0:                                                                    # the pointer comes from the instruction in front of the MAC (hazard)
                pr = R.randrange(8); out += [('w', 0x6003 | pr << 8 | bm << 4)]
                out += [('w', (0x400F if mw else 0x000F) | pr << 8 | bn << 4 if False else (0x400F if mw else 0x000F) | bn << 8 | pr << 4)]
            else:
                out += [('w', (0x400F if mw else 0x000F) | bn << 8 | bm << 4)]
            if R.random() < 0.5: out += [('w', 0x001A | R.randrange(8) << 8)]
            if R.random() < 0.5: out += [('w', 0x000A | R.randrange(8) << 8)]
            if R.random() < 0.3 and not mw: mw = True
        out += [('w', 0x001A | R.randrange(8) << 8), ('w', 0x000A | R.randrange(8) << 8)]
        return out + basereset(bm - 8) + (basereset(bn - 8) if bn != bm else [])      # (a MAC.W leaves the pointers at odd halfword addresses: a later long access would be an address error)
    SATC = [[(0xE0FF,), (0x4001,)], [(0xE080,), (0x4028,), (0x4018,)], [(0xE0FF,)], [(0xE001,)], [(0xE0FF,), (0x4029,), (0x4001,)], [(0xE080,), (0x4018,)], [(0xE0FF,), (0x4029,), (0x4001,), (0x4028,)],
            [(0xE0FF,), (0x4028,)], [(0xE001,), (0x4028,)], [(0xE0FF,), (0x4029,)], [(0xE000,)], [(0xE07F,)], [(0xE080,)], [(0xE0FF,), (0x4001,), (0x4028,)]]
    def satc(d): return [('w', (w[0] & 0xF0FF) | d << 8) for w in R.choice(SATC)]      # a constant at the edges of the 32 / 48 bit ranges (rows: MOV #imm,Rd then shifts)
    def macsat():          # saturation corners: extreme operands and accumulators, S random
        out = []
        bm, bn = 8 + R.randrange(4), 8 + R.randrange(4)
        if R.random() < 0.15: bn = bm
        mw = R.random() < 0.4
        out += basereset(bm - 8) + (basereset(bn - 8) if bn != bm else [])
        if R.random() < 0.3: out += UC_SEQ(R.choice([bm, bn]))
        for off in (0, 1):
            for b in (bm, bn):
                d = R.randrange(8); out += satc(d) + [('w', 0x1000 | b << 8 | d << 4 | off * 2)]       # MOV.L Rd,@(0 / 8,Rb): both words of the two operand pairs
        out += [('w', R.choice([0x0048, 0x0058, 0x0058]))]
        for lo in (0x0A, 0x1A):
            d = R.randrange(8); out += satc(d) + [('w', 0x4000 | lo | d << 8)]                             # LDS Rd,MACH / MACL
        for k in range(R.randrange(1, 4)):
            out += [('w', (0x400F if mw else 0x000F) | bn << 8 | bm << 4), ('w', 0x001A | R.randrange(8) << 8), ('w', 0x000A | R.randrange(8) << 8)]
            if k == 0 and R.random() < 0.5:
                out += basereset(bm - 8) + (basereset(bn - 8) if bn != bm else [])
        return out + basereset(bm - 8) + (basereset(bn - 8) if bn != bm else [])
    def macadr():          # MAC whose second operand is misaligned (address error: no register / MAC update)
        bm, bn = 8 + R.randrange(4), 8 + R.randrange(4)
        if bm == bn: bn = 8 + (bn - 8 + 1) % 4
        mw = R.random() < 0.5; odd = 1 if mw else R.choice([1, 2, 3])
        first = R.random() < 0.5
        out = basereset(bm - 8) + basereset(bn - 8) + [('w', 0x7000 | (bm if first else bn) << 8 | odd)]
        return out + [('w', (0x400F if mw else 0x000F) | bn << 8 | bm << 4)] + [('w', 0x001A | R.randrange(8) << 8), ('w', 0x000A | R.randrange(8) << 8)] + basereset(bm - 8) + basereset(bn - 8)
    while sum(1 for it in items if it[0] != 'lab') < n:
        k = R.choice(os.environ['BU2_KINDS'].split(',') if os.environ.get('BU2_KINDS') else ['alu'] * 6 + (['st'] * 4 if step >= 8 else []) + (['ld'] * 4 if step >= 9 else []) + (['pc'] * 3 if step >= 10 else []) + (['mod'] * 4 + ['reset'] if step >= 11 else []) + (['sys'] * 4 if step >= 12 else []) + (['mac'] * 6 if step >= 13 else []) + (['div'] * 5 if step >= 15 else []) + (['rmw'] * 4 if step >= 16 else []) + (['mac2'] * 4 if step >= 21 else []) + (['macc'] * 6 + ['macsat'] * 4 + (['macadr'] * 2 if EXMODE[0] == 0 else []) if step >= 24 else []) + (['ill'] * 3 + ['adr'] * 3 if step >= 20 and EXMODE[0] == 0 else []) + (['trapa'] * 3 if step >= 20 and EXMODE[0] == 1 else []) + (['cop'] * 3 if step >= 17 else []) + (['sys2'] * 4 if step >= 18 else []) + (['pops'] * 4 if SLOTSER[0] else []) + (['sr'] * 5 if step >= 19 else []) + ['fwd', 'fwdd', 'bra', 'sub', 'loop', 'jmp', 'call', 'jcall', 'braf', 'bsrf'])
        if k == 'alu': items += alu(R.randrange(1, 6))
        elif k == 'st': items += storeop()
        elif k == 'ld': items += loadop()
        elif k == 'pc': items += pcop()
        elif k == 'mod': items += modop()
        elif k == 'sys': items += sysop()
        elif k == 'mac': items += macop()
        elif k == 'div': items += divop()
        elif k == 'rmw': items += rmwop()
        elif k == 'mac2': items += mac2op()
        elif k == 'macc': items += macop3()
        elif k == 'macadr': items += macadr()
        elif k == 'macsat': items += macsat()
        elif k == 'ill': items += [('w', 0x0001)]
        elif k == 'adr': items += adrop()
        elif k == 'trapa': items += [('w', 0xC300 | R.randrange(256))]
        elif k == 'cop': items += copop()
        elif k == 'sys2': items += sys2op()
        elif k == 'sr': items += srop()
        elif k == 'reset': items += basereset(R.randrange(4))
        elif k == 'pops':      # a chain of pointer-update loads through one base register (an interrupt epilogue: MOV.L @R15+,Rn many times in a row; the data cache fills a new line in the middle)
            bn = R.randrange(4); items += basereset(bn) + [('w', 0x6006 | R.randrange(8) << 8 | (8 + bn) << 4) for _ in range(R.randrange(6, 15))]
        elif k == 'fwd':
            L = lab(); items += cmpop() + [('br', R.choice([0x8900, 0x8B00]), L, 'cc')] + alu(R.randrange(1, 5)) + [('lab', L)]
        elif k == 'fwdd':
            L = lab(); items += cmpop() + [('br', R.choice([0x8D00, 0x8F00]), L, 'dl')] + slot() + alu(R.randrange(0, 5)) + [('lab', L)]
        elif k == 'bra':
            L = lab(); items += [('br', 0xA000, L, 'dl')] + slot() + alu(R.randrange(0, 5)) + [('lab', L)]
        elif k == 'sub':       # BRA over; sub: body; RTS; slot; over:
            S, O = lab(), lab(); subs.append(S)
            items += [('br', 0xA000, O, 'dl')] + alu(1) + [('lab', S)] + alu(R.randrange(1, 5)) + [('w', 0x000B)] + alu(1) + [('lab', O)]
        elif k == 'call' and subs:
            items += [('br', 0xB000, R.choice(subs[-12:]), 'dl')] + alu(1)
        elif k == 'loop':
            L = lab(); items += [('w', 0xE000 | 15 << 8 | R.randrange(1, 6))] + [('lab', L)] + alu(R.randrange(1, 4)) + [('w', 0x4010 | 15 << 8)]
            if R.random() < 0.5: items += [('br', 0x8B00, L, 'cc')]
            else:  items += [('br', 0x8F00, L, 'dl')] + slot()
        elif k == 'jmp':
            L = lab(); items += [('addr', 13, L), ('w', 0x402B | 13 << 8)] + alu(1) + alu(R.randrange(0, 4)) + [('lab', L)]
        elif k == 'jcall' and subs:
            items += [('addr', 13, R.choice(subs[-12:])), ('w', 0x400B | 13 << 8)] + alu(1)
        elif k == 'braf':
            L = lab(); items += [('addrr', 13, L), ('w', 0x0023 | 13 << 8)] + alu(1) + alu(R.randrange(0, 4)) + [('lab', L)]
        elif k == 'bsrf' and subs:
            items += [('addrr', 13, R.choice(subs[-12:])), ('w', 0x0003 | 13 << 8)] + alu(1)
    # layout
    pos = {}; i = 0
    for it in items:
        if it[0] == 'lab': pos[it[1]] = i
        elif it[0] in ('addr', 'addrr'): i += 6
        else: i += 1
    code = []; i = 0
    for it in items:
        if it[0] == 'w': code.append(it[1]); i += 1
        elif it[0] == 'br':
            d = pos[it[2]] - i - 2
            lim = 0x800 if it[1] >= 0xA000 else 0x80
            assert -lim <= d < lim, 'branch out of range'
            code.append(it[1] | (d & (0xFFF if it[1] >= 0xA000 else 0xFF))); i += 1
        elif it[0] in ('addr', 'addrr'):
            v = 2 * pos[it[2]] if it[0] == 'addr' else 2 * pos[it[2]] - 2 * (i + 6) - 4; a, b = divmod(v, 256)
            if b >= 128: a += 1; b -= 256
            rn = it[1]
            if it[0] == 'addrr':
                assert -128 <= a < 128
                code += [0xE000 | rn << 8 | (a & 255), 0x4018 | rn << 8, 0x7000 | rn << 8 | (b & 255), 0x0009, 0x0009, 0x0009]; i += 6; continue
            code += [0xE000 | rn << 8 | 0x40, 0x4028 | rn << 8, 0xE000 | 14 << 8 | a, 0x4018 | 14 << 8, 0x300C | rn << 8 | 14 << 4, 0x7000 | rn << 8 | (b & 255)]; i += 6
    return code
def phys2arch(i): return i - 8 if 8 <= i < 16 else i - 8 if 16 <= i < 24 else None   # bank 1: R0-R7 = 8..15, R8-R15 = 16..23
fails = 0
for seed in range(s0, s1 + 1):
    R = random.Random(seed); UCP[0] = 1.0 if seed % 4 in (1, 2) else 0.0; EXMODE[0] = seed % 3 if step >= 20 else 0
    try: code = gen7(R, N, step) if step >= 7 else gen(R, N, step)
    except AssertionError: continue                        # (a generated branch out of range: this seed is skipped)
    d = tempfile.mkdtemp(prefix='bu2_', dir=os.environ.get('DC_SCRATCH', '/tmp'))
    binf = d + '/p.bin'
    pad = b'\x09\x00' * 700
    if step >= 20:
        add = {0: 0x7002, 1: 0x0009, 2: 0x7004}[EXMODE[0]]
        hand = b''.join(c.to_bytes(2, 'little') for c in (0x0042, add, 0x404E, 0x002B, 0x0009))
        blob = b''.join(c.to_bytes(2, 'little') for c in code) + pad; assert len(blob) < 0x8000
        hand2 = b''.join(c.to_bytes(2, 'little') for c in (0x002B, 0x0009))                         # interrupt handler at VBR + 0x600: RTE (SPC unchanged: the interrupted instruction is executed again)
        pad = pad + b'\x00' * (0x8000 - len(blob)) + hand + b'\x09\x00' * 200
        o2 = 0x8500 - len(code) * 2; pad = pad.ljust(o2 + 8, b'\x00'); pad = pad[:o2] + hand2 + pad[o2 + 4:]
    open(binf, 'wb').write(b''.join(c.to_bytes(2, 'little') for c in code) + pad)
    iss = ISS(); bb = open(binf, 'rb').read(); iss.mem[BASE:BASE + len(bb)] = bb; iss.pc = BASE
    _r0, _w0 = iss.rd, iss.wr; iss.rd = lambda a, n, _f=_r0: _f(a & ~0x1C000000, n); iss.wr = lambda a, n, v, _f=_w0: _f(a & ~0x1C000000, n, v)      # (the testbench memory is 64 MB and wraps: a wild pointer reads the same in both)
    nreal = N
    irq_at = -1; p = None
    bb_ = open(binf, 'rb').read()
    if step >= 22:        # the interrupt is taken where the RTL says (a retired-instruction count): the RTL runs first
        extra_i = extra + ['+irq=%d:15:%x' % (300 + (seed * 37) % 1500, 0x200)]
        env0 = dict(os.environ, DUMP=d + '/mem.bin')
        p = subprocess.run([tb, binf, '+base=%x' % BASE, '+n=%d' % N] + extra_i, capture_output=True, text=True, env=env0)
        m_ = _re0.search(r'^IRQ (\d+)', p.stdout, _re0.M); irq_at = int(m_.group(1)) if m_ else -1
        if m_:        # the retire count of the interrupt without the repeated retires of a delayed branch whose slot (a load that missed) was replayed
            cnt = 0; lastpc = None
            for l_ in p.stdout.split('\n'):
                t_ = l_.split()
                if not t_: continue
                if t_[0] == 'IRQ': break
                if t_[0] == 'R':
                    if t_[1] != lastpc: cnt += 1
                    lastpc = t_[1]
            if lastpc is not None:       # the interrupt was taken at the replay of a delayed branch whose slot (a load that missed) did not complete: for the ISS it comes before the branch
                _o = int.from_bytes(bb_[int(lastpc, 16) - BASE:int(lastpc, 16) - BASE + 2], 'little') if int(lastpc, 16) - BASE + 2 <= len(bb_) else 0
                if (_o & 0xF000) in (0xA000, 0xB000) or (_o & 0xFF00) in (0x8D00, 0x8F00) or (_o & 0xF0FF) in (0x402B, 0x400B, 0x0023, 0x0003) or _o in (0x000B, 0x002B):
                    cnt -= 1; _ls = p.stdout.split('\n'); _ii = next(i for i, l_ in enumerate(_ls) if l_.startswith('IRQ'))
                    _rm = [i for i in range(_ii) if _ls[i].startswith('R ') and _ls[i].split()[1] == lastpc]; _rm = [i for i in _rm if i > max(j for j in range(_ii) if _ls[j].startswith('R ') and _ls[j].split()[1] != lastpc)]
                    p.stdout = '\n'.join(l_ for i, l_ in enumerate(_ls) if i not in _rm)      # (the branch did not retire: the interrupt came at one of its replays)
            irq_at = cnt
    exp = []; wlog = []
    _wr = iss.wr
    def _wr2(a, n, v): _wr(a, n, v); wlog.append((len(exp), a, n, v))
    iss.wr = _wr2
    ucl = []; _rd = iss.rd
    def _rd2(a, n):
        v = _rd(a, n)
        if (a & 0xFFFFFFFF) >> 29 in (5, 7) and (a & 0xFFFFFFFF) < 0xFF000000: ucl.append((len(exp), a & 0xFFFFFFFF))
        return v
    iss.rd = _rd2
    try:
        while len(exp) < N + 600:
            if len(exp) == irq_at:
                if (iss.sr_hi & 0x10000000) or ((iss.sr_hi >> 4) & 15) >= 15: print('seed', seed, 'ISS: interrupt not acceptable', hex(iss.sr_hi)); fails += 1; bad_irq = True; break
                iss.take_int(iss.pc); irq_at = -2
            pc = iss.pc; op = iss.rd(pc, 2); iss.pc = (pc + 2) & 0xFFFFFFFF
            dly = iss.exec(op, pc)
            if iss.faulted: iss.faulted = False; continue                   # the faulting instruction is not retired
            exp.append((pc, list(iss.r), iss.T, (iss.sr_hi >> 29) & (iss.sr_hi >> 30) & 1))
            if dly is not None:
                sp = iss.pc; op2 = iss.rd(sp, 2); iss.pc = (sp + 2) & 0xFFFFFFFF; iss.bpc = pc
                iss.exec(op2, sp, in_slot=True)
                if iss.faulted: iss.faulted = False; iss.rte_pending = False; continue
                exp.append((sp, list(iss.r), iss.T, (iss.sr_hi >> 29) & (iss.sr_hi >> 30) & 1)); iss.pc = dly
                if iss.rte_pending: iss.rte_pending = False; iss.sr_set(iss.ssr)
    except Halt as h:
        print('seed', seed, 'ISS halted', h); fails += 1; continue
    if irq_at == -2 and False: pass
    env = dict(os.environ, DUMP=d + '/mem.bin')
    Ne = N
    if p is None: p = subprocess.run([tb, binf, '+base=%x' % BASE, '+n=%d' % Ne] + extra, capture_output=True, text=True, env=env)
    import re as _re
    mm = _re.search(r'retired=(\d+)', p.stdout)
    Ne = N
    exp = exp[:Ne]
    nret = int(mm.group(1)) if mm else Ne; ucn = sum(1 for x in ucl if x[0] < nret); ucr = p.stdout.count('\nU ') + (1 if p.stdout.startswith('U ') else 0)
    if os.environ.get("UCDBG"): open("/tmp/uc_dbg.txt","w").write("\n".join(l for l in p.stdout.split("\n") if l.startswith("U ") or l.startswith("EVT")) + "\nISS " + " ".join("%x" % x[1] for x in ucl))
    if step < 22 and abs(ucn - ucr) > 2: print('seed', seed, 'uncached reads: ISS', ucn, 'RTL single reads', ucr); fails += 1; continue
    regs = [0] * 32; k = 0; bad = None; pend = []; rpcs = []
    for l in p.stdout.split('\n'):
        t = l.split()
        if not t: continue
        if t[0] == 'W': pend.append((int(t[3]), int(t[1]), int(t[2], 16)))
        elif t[0] == 'R':
            sn = int(t[2])
            while pend and pend[0][0] <= sn: _, wi, wv = pend.pop(0); regs[wi] = wv
            if k >= Ne: break
            pc = int(t[1], 16); epc, er, et, erb = exp[k]
            if rpcs and pc == rpcs[-1]: continue      # a delayed branch retires again when its delay slot (a load that missed: MAC.W / MAC.L / MOV) is replayed
            rpcs.append(pc)
            arch = [regs[(0 if erb else 8) + i] for i in range(8)] + [regs[16 + i] for i in range(8)]
            if pc != epc or arch != er:
                bad = (k, '%x' % pc, '%x' % epc, [(i, '%08x' % arch[i], '%08x' % er[i]) for i in range(16) if arch[i] != er[i]][:3]); break
            k += 1
    if bad is None and step >= 8:
        rs = [(int(t[1], 16) & 0x1FFFFFFF, int(t[2]), int(t[3], 16)) for t in (l.split() for l in p.stdout.split('\n')) if t and t[0] == 'S']
        es = [(a & 0x1FFFFFFF, n, v & ((1 << (8 * n)) - 1)) for (wi, a, n, v) in wlog if (a & 0x1FFFFFFF) != 0x1FFF0000]
        if rs != es[:len(rs)]: bad = ('store trace differs at', next(i for i in range(len(rs)) if rs[i] != es[i]), rs[:0])
    if False and bad is None and k == Ne and step >= 8:
        exp_mem = bytearray(0x400)
        for (wi, wa, wn, wv) in wlog:
            if wi < Ne and 0x402800 <= (wa & 0x1FFFFFFF) < 0x402C00:
                for q in range(wn): exp_mem[(wa & 0x1FFFFFFF) - 0x402800 + q] = (wv >> (8 * q)) & 255
        exp_mem = bytes(exp_mem); got = open(d + '/mem.bin', 'rb').read()
        if exp_mem != got: bad = ('memory differs at', [hex(i) for i in range(0x400) if exp_mem[i] != got[i]][:4])
    if bad is None and k == Ne: pass
    elif bad is None: bad = ('only %d of %d retired' % (k, Ne), p.stdout.split('\n')[-3:])
    if bad:
        print('seed', seed, 'MISMATCH', bad); fails += 1
        if os.environ.get('CMPDBG'): print('  RTL pcs', ' '.join('%x' % x for x in rpcs[-8:]), '| ISS pcs', ' '.join('%x' % e[0] for e in exp[max(0, k - 8):k + 3]), '| dir', d)
    else: os.system('rm -rf ' + d)
print('seeds %d..%d: %s' % (s0, s1, 'all match' if not fails else '%d FAILED' % fails))
sys.exit(1 if fails else 0)
