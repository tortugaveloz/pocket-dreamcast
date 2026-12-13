#!/usr/bin/env python3
"""bu2_cmp.py <tb binary> <step> <seed0> <seed1> [n instructions, default 3000] [extra tb args...]
   Random straight-line programs of the instructions the incremental core implements up to <step> (raw opcodes, no assembler), run on sim/bu2/b_core/Vbu2_core and on tools/sh4_iss.py;
   after every retired instruction the register state of the RTL (the register-write trace) is compared with the ISS, and the retire pcs with the ISS pcs."""
import sys, random, subprocess, os, tempfile
T = os.path.dirname(os.path.abspath(__file__))
src = open(T + '/sh4_iss.py').read().rsplit('main()', 1)[0]
ns = {}; exec(src, ns); ISS = ns['ISS']; Halt = ns['Halt']
tb, step, s0, s1 = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
N = int(sys.argv[5]) if len(sys.argv) > 5 and not sys.argv[5].startswith('+') else 3000
extra = [a for a in sys.argv[5:] if a.startswith('+')]
BASE = 0x400000
def gen(R, n, step):
    pool = R.sample(range(16), R.choice([3, 4, 6, 16]))          # a small pool makes dependent pairs frequent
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
def phys2arch(i): return i - 8 if 8 <= i < 16 else i - 8 if 16 <= i < 24 else None   # bank 1: R0-R7 = 8..15, R8-R15 = 16..23
fails = 0
for seed in range(s0, s1 + 1):
    R = random.Random(seed)
    code = gen(R, N, step)
    d = tempfile.mkdtemp(prefix='bu2_', dir=os.environ.get('DC_SCRATCH', '/tmp'))
    binf = d + '/p.bin'
    open(binf, 'wb').write(b''.join(c.to_bytes(2, 'little') for c in code) + b'\x09\x00' * 64)
    iss = ISS(); iss.mem[BASE:BASE + len(code) * 2 + 128] = open(binf, 'rb').read(); iss.pc = BASE
    exp = []
    try:
        for k in range(N):
            pc = iss.pc; iss.step(); exp.append((pc, list(iss.r), iss.T))
    except Halt as h:
        print('seed', seed, 'ISS halted', h); fails += 1; continue
    p = subprocess.run([tb, binf, '+base=%x' % BASE, '+n=%d' % N] + extra, capture_output=True, text=True)
    regs = [0] * 32; k = 0; bad = None
    for l in p.stdout.split('\n'):
        t = l.split()
        if not t: continue
        if t[0] == 'W': regs[int(t[1])] = int(t[2], 16)
        elif t[0] == 'R':
            if k >= N: break
            pc = int(t[1], 16); epc, er, et = exp[k]
            arch = [regs[8 + i] for i in range(8)] + [regs[16 + i] for i in range(8)]
            if pc != epc or arch != er:
                bad = (k, pc, epc, [(i, '%08x' % arch[i], '%08x' % er[i]) for i in range(16) if arch[i] != er[i]][:3], '%04x' % code[k]); break
            k += 1
    if bad is None and k == N: pass
    elif bad is None: bad = ('only %d of %d retired' % (k, N), p.stdout.split('\n')[-3:])
    if bad: print('seed', seed, 'MISMATCH', bad); fails += 1
    else: os.system('rm -rf ' + d)
print('seeds %d..%d: %s' % (s0, s1, 'all match' if not fails else '%d FAILED' % fails))
sys.exit(1 if fails else 0)
