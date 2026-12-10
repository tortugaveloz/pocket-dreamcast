#!/usr/bin/env python3
"""test_fpu.py unit [N] [seed] : random + corner vectors through a Verilated FPU unit and the Python model.
units: fma, divsqrt, misc (FLOAT, FTRC; with FPUSHARE=1 in the environment FTRC alone), float (FLOAT on the FMA unit: FPUSHARE, make -C sim/fpu FPUSHARE=1 build_float/VTOP), ftrc (FTRC on the FMA unit: FPUSHARE_FTRC, make FPUSHARE=2 build_ftrc/VTOP), cmp (FCMP, single and double), dot (sh4_fpu_dot vs its algorithm and the manual's error bound),
       chain (sh4_fpu_fma in inner-product mode, FIPR_SER = 1, vs its algorithm and the manual's error bound)"""
import sys, os, random, struct, subprocess, tempfile
sys.path.insert(0, os.path.dirname(__file__))
import fpu_model as M
T = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIMT = os.environ.get('FPU_SIM_ROOT', T)          # where sim/fpu/build_* are (a mutated copy for tools/mutate.sh)
unit = sys.argv[1]; N = int(sys.argv[2]) if len(sys.argv) > 2 else 20000
R = random.Random(int(sys.argv[3]) if len(sys.argv) > 3 else 1)
SPECIAL = [0, 0x80000000, 0x3F800000, 0xBF800000, 0x7F7FFFFF, 0xFF7FFFFF, 0x00800000, 0x80800000, 0x00000001, 0x007FFFFF,
           0x7F800000, 0xFF800000, 0x7FBFFFFF, 0x7FC00000, 0xFFC00001, 0x40000000, 0x3F000000, 0x4B000000, 0x34000000]
def rnd_float():
    c = R.random()
    if c < 0.10: return R.choice(SPECIAL)
    if c < 0.35: return (R.getrandbits(1) << 31) | (R.randint(120, 134) << 23) | R.getrandbits(23)      # similar exponents
    if c < 0.45: return (R.getrandbits(1) << 31) | (R.randint(1, 254) << 23) | R.getrandbits(23)
    if c < 0.50: return (R.getrandbits(1) << 31) | (R.randint(1, 5) << 23) | R.getrandbits(23)        # near the bottom
    if c < 0.55: return (R.getrandbits(1) << 31) | (R.randint(250, 254) << 23) | R.getrandbits(23)    # near the top
    if c < 0.60: return (R.getrandbits(1) << 31) | R.getrandbits(23)                                   # denormals
    return R.getrandbits(32)
def near(x):                      # a value close to -x (cancellation)
    return (x ^ 0x80000000) ^ (R.getrandbits(3) if R.random() < 0.7 else R.getrandbits(23))
vec = []
for i in range(N):
    op = R.randrange(2) if unit in ('divsqrt', 'misc') else R.randrange(4)
    if unit == 'float': op = 0
    if unit == 'ftrc': op = 1
    if unit == 'misc' and os.environ.get('FPUSHARE'): op = 1                 # FPUSHARE: the unit is FTRC alone, FLOAT is unit 'float' (the FMA)
    rm = R.getrandbits(1); dn = 1 if R.random() < 0.85 else 0
    a, b, c = rnd_float(), rnd_float(), rnd_float()
    if unit == 'float' or (unit == 'misc' and op == 0):                      # FLOAT: integers of every length, the corners of the 24-bit rounding
        k = R.random()
        if k < 0.12: a = R.choice([0, 1, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF, 0x80000001, 0x01000000, 0xFF000000, 0x00FFFFFF, 0x01000001, 0xFEFFFFFF, 0x7FFFFF80, 0x7FFFFFC0, 0x80000040])
        elif k < 0.75: a = R.getrandbits(R.randint(1, 32)) if R.random() < 0.5 else (-R.getrandbits(R.randint(1, 32))) & 0xFFFFFFFF
        elif k < 0.9:  a = ((R.getrandbits(1) << 31) | (R.getrandbits(24) << R.randint(0, 7))) & 0xFFFFFFFF     # about 2^24..2^31: the rounding
        else:          a = (R.choice([1 << R.randint(0, 31), (1 << R.randint(1, 31)) - 1, (1 << R.randint(0, 31)) + 1]) * R.choice([1, -1])) & 0xFFFFFFFF
    if unit in ('misc', 'ftrc') and op == 1 and R.random() < 0.3:             # FTRC: the range corners (+- 2^31, one, the fractions just below an integer)
        a = R.choice([0x4EFFFFFF, 0x4F000000, 0xCF000000, 0xCF000001, 0x4F000001, 0x7F800000, 0xFF800000, 0x3F800000, 0xBF800000, 0x3F7FFFFF, 0xBF7FFFFF,
                      0x7F800001, 0xFFC00000, 0x4EFFFFFE, 0xCEFFFFFF, 0xCEFFFFFE, 0x3FFFFFFF, 0xBFFFFFFF, 0x4B7FFFFF, 0x4B000000]) ^ (R.getrandbits(2) if R.random() < 0.3 else 0)
    if R.random() < 0.15: b = near(a) if op < 2 else b
    if op == 3 and R.random() < 0.2:                     # fma: addend about the size of the product
        c = near(M.addsub(0, 0, 0, 0, 1)[1]) if False else c
    vec.append((op, rm, dn, a, b, c))
if unit in ('dot', 'chain'):
    dv = []
    for i in range(N):
        rm = R.getrandbits(1); dn = 1 if R.random() < 0.85 else 0
        mode = R.random()
        if mode < 0.5:   # vectors of similar magnitude (typical graphics data), some cancellation
            base = R.randint(110, 140)
            xs = [(R.getrandbits(1) << 31) | ((base + R.randint(-4, 4)) << 23) | R.getrandbits(23) for _ in range(4)]
            ys = [(R.getrandbits(1) << 31) | ((base + R.randint(-4, 4)) << 23) | R.getrandbits(23) for _ in range(4)]
        elif mode < 0.7:  # products that (nearly) cancel in pairs, in any order: the error bound's hard cases
            base = R.randint(110, 140)
            xs = [(R.getrandbits(1) << 31) | ((base + R.randint(-2, 2)) << 23) | R.getrandbits(23) for _ in range(4)]
            ys = [(R.getrandbits(1) << 31) | ((base + R.randint(-2, 2)) << 23) | R.getrandbits(23) for _ in range(4)]
            for a, b in ((0, 1), (2, 3)) if R.random() < 0.5 else ((0, 2), (1, 3)):
                ys[b] = ys[a]; xs[b] = (xs[a] ^ 0x80000000) ^ R.getrandbits(R.choice([1, 3, 8, 16]))
            if R.random() < 0.5: xs[R.randrange(4)] = (R.getrandbits(1) << 31) | ((base + R.randint(-30, -10)) << 23) | R.getrandbits(23)
        else:
            xs = [rnd_float() for _ in range(4)]; ys = [rnd_float() for _ in range(4)]
        dv.append((rm, dn, xs, ys))
    d = tempfile.mkdtemp(dir=os.environ.get('WORK', '/tmp'))
    open(d + '/v.txt', 'w').write('\n'.join('%x %x %s %s' % (rm, dn, ' '.join('%08x' % x for x in xs), ' '.join('%08x' % y for y in ys)) for rm, dn, xs, ys in dv) + '\n')
    subprocess.run([f'{SIMT}/sim/fpu/build_{unit}/VTOP', d + '/v.txt', d + '/r.txt'], check=True)
    res = [tuple(int(x, 16) for x in l.split()) for l in open(d + '/r.txt')]
    bad = 0; far = 0
    for (rm, dn, xs, ys), (rb, rf) in zip(dv, res):
        m = M.dot_model(xs, ys, rm, dn) if unit == 'dot' else M.chain_model(xs, ys, rm, dn)
        if m[0] == 'E': eb, ef = None, 0x20
        else: eb, ef = m[1], sum(1 << i for i, ch in enumerate('IUOZVE') if ch in m[2])
        if not (rf == ef and (eb is None or rb == eb)):
            bad += 1
            if bad <= 10: print('MISMATCH rm=%d dn=%d x=%s y=%s rtl=%08x/%02x model=%s/%02x' % (rm, dn, [hex(x) for x in xs], [hex(y) for y in ys], rb, rf, ('%08x' % eb) if eb is not None else '--', ef))
        elif m[0] == 'res' and M.dot_special(xs, ys, dn) is None and ef & 0b110 == 0 and not M.dot_exact_bound(xs, ys, rb, dn):
            far += 1
            if far <= 5: print('OUT OF BOUND x=%s y=%s got=%08x' % ([hex(x) for x in xs], [hex(y) for y in ys], rb))
    print(f'{unit}: {N} vectors, {bad} mismatches against the algorithm model, {far} outside the manual error bound')
    sys.exit(1 if bad or far else 0)
if unit == 'cmp':
    from fractions import Fraction
    def dval(x):
        s_, e_, f_ = x >> 63, (x >> 52) & 0x7FF, x & ((1 << 52) - 1)
        if e_ == 0: v_ = Fraction(f_, 1 << 52) * Fraction(2) ** -1022
        else: v_ = Fraction((1 << 52) | f_, 1 << 52) * Fraction(2) ** (e_ - 1023)
        return -v_ if s_ else v_
    def dcmp(a, b, gt):
        na = ((a >> 52) & 0x7FF) == 0x7FF and a & ((1 << 52) - 1); nb = ((b >> 52) & 0x7FF) == 0x7FF and b & ((1 << 52) - 1)
        v = (na and (a >> 51) & 1) or (nb and (b >> 51) & 1)
        if na or nb: return 0, 1 if v else 0
        inf = lambda x: ((x >> 52) & 0x7FF) == 0x7FF
        ka = (float('-inf') if a >> 63 else float('inf')) if inf(a) else dval(a)
        kb = (float('-inf') if b >> 63 else float('inf')) if inf(b) else dval(b)
        return (1 if (ka > kb if gt else ka == kb) else 0), 0
    def rdbl():
        c_ = R.random()
        if c_ < 0.3: x = R.getrandbits(64)
        elif c_ < 0.5: x = (R.getrandbits(1) << 63) | (R.choice([0, 0x7FF, 1, 0x7FE, 1023]) << 52) | (R.getrandbits(52) if R.random() < 0.6 else 0) | (R.getrandbits(1) << 51)
        else: x = (R.getrandbits(1) << 63) | (R.randint(1015, 1030) << 52) | R.getrandbits(52)
        return x
    cv = []
    for i in range(N):
        gt = R.getrandbits(1); dbl = R.getrandbits(1)
        if dbl:
            a = rdbl(); r_ = R.random()
            b = a if r_ < 0.2 else (a ^ (1 << 63) if r_ < 0.3 else (a ^ R.getrandbits(3) if r_ < 0.5 else rdbl()))
            if (a & ~(1 << 63)) == 0 and R.random() < 0.5: b = R.getrandbits(1) << 63
            cv.append((gt, dbl, a, b))
        else:
            a = rnd_float(); r_ = R.random()
            b = a if r_ < 0.2 else (a ^ 0x80000000 if r_ < 0.3 else (near(a) ^ 0x80000000 if r_ < 0.5 else rnd_float()))
            cv.append((gt, dbl, a << 32, b << 32))
    d = tempfile.mkdtemp(dir=os.environ.get('WORK', '/tmp'))
    open(d + '/v.txt', 'w').write('\n'.join('%x %x %08x %08x %08x %08x' % (g, db, a >> 32, a & 0xFFFFFFFF, b >> 32, b & 0xFFFFFFFF) for g, db, a, b in cv) + '\n')
    subprocess.run([f'{SIMT}/sim/fpu/build_cmp/VTOP', d + '/v.txt', d + '/r.txt'], check=True)
    res = [tuple(int(x, 16) for x in l.split()) for l in open(d + '/r.txt')]
    bad = 0
    for (g, db, a, b), (t, v) in zip(cv, res):
        if db: et, ev = dcmp(a, b, g)
        else:
            et, fl = M.fcmp(a >> 32, b >> 32, g); ev = 1 if 'V' in fl else 0
        if (t, v) != (et, ev):
            bad += 1
            if bad <= 12: print('MISMATCH gt=%d dbl=%d a=%016x b=%016x rtl=%d/%d model=%d/%d' % (g, db, a, b, t, v, et, ev))
    print(f'cmp: {N} vectors, {bad} mismatches'); sys.exit(1 if bad else 0)
d = tempfile.mkdtemp(dir=os.environ.get('WORK', '/tmp'))
open(d + '/v.txt', 'w').write('\n'.join('%x %x %x %08x %08x %08x' % v for v in vec) + '\n')
exe = {'fma': 'build_fma', 'divsqrt': 'build_divsqrt', 'misc': 'build_misc', 'float': 'build_float', 'ftrc': 'build_ftrc'}[unit]
subprocess.run([f'{SIMT}/sim/fpu/{exe}/VTOP', d + '/v.txt', d + '/r.txt'], check=True)
res = [tuple(int(x, 16) for x in l.split()) for l in open(d + '/r.txt')]
bad = 0
for (op, rm, dn, a, b, c), rr in zip(vec, res):
    rb, rf = rr[0], rr[1]
    if unit in ('misc', 'float', 'ftrc'):
        m = M.float_(a, rm) if op == 0 else M.ftrc(a, dn)
    elif unit == 'divsqrt':
        m = M.fsqrt(a, rm, dn) if op else M.fdiv(a, b, rm, dn)
    elif unit == 'fma':
        if op == 0: m = M.addsub(a, b, 0, rm, dn)
        elif op == 1: m = M.addsub(a, b, 1, rm, dn)
        elif op == 2: m = M.fmul(a, b, rm, dn)
        else: m = M.fmac(a, b, c, rm, dn)      # a = FR0, b = FRm, c = FRn
    if m[0] == 'E': eb, ef = None, 0x20
    else: eb, ef = m[1], sum(1 << i for i, ch in enumerate('IUOZVE') if ch in m[2])
    ok = (rf == ef) and (eb is None or rb == eb)
    if not ok:
        bad += 1
        if bad <= 12: print('MISMATCH op=%d rm=%d dn=%d a=%08x b=%08x c=%08x  rtl=%08x/%02x model=%s/%02x' % (op, rm, dn, a, b, c, rb, rf, ('%08x' % eb) if eb is not None else '--', ef))
print(f'{unit}: {N} vectors, {bad} mismatches')
sys.exit(1 if bad else 0)
