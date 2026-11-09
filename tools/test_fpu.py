#!/usr/bin/env python3
"""test_fpu.py fma [N] : random + corner vectors through the Verilated FPU unit and the Python model."""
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
    op = R.randrange(2) if unit == 'divsqrt' else R.randrange(4); rm = R.getrandbits(1); dn = 1 if R.random() < 0.85 else 0
    a, b, c = rnd_float(), rnd_float(), rnd_float()
    if R.random() < 0.15: b = near(a) if op < 2 else b
    if op == 3 and R.random() < 0.2:                     # fma: addend about the size of the product
        c = near(M.addsub(0, 0, 0, 0, 1)[1]) if False else c
    vec.append((op, rm, dn, a, b, c))
if unit == 'dot':
    dv = []
    for i in range(N):
        rm = R.getrandbits(1); dn = 1 if R.random() < 0.85 else 0
        mode = R.random()
        if mode < 0.5:   # vectors of similar magnitude (typical graphics data), some cancellation
            base = R.randint(110, 140)
            xs = [(R.getrandbits(1) << 31) | ((base + R.randint(-4, 4)) << 23) | R.getrandbits(23) for _ in range(4)]
            ys = [(R.getrandbits(1) << 31) | ((base + R.randint(-4, 4)) << 23) | R.getrandbits(23) for _ in range(4)]
        else:
            xs = [rnd_float() for _ in range(4)]; ys = [rnd_float() for _ in range(4)]
        dv.append((rm, dn, xs, ys))
    d = tempfile.mkdtemp(dir=os.environ.get('WORK', '/tmp'))
    open(d + '/v.txt', 'w').write('\n'.join('%x %x %s %s' % (rm, dn, ' '.join('%08x' % x for x in xs), ' '.join('%08x' % y for y in ys)) for rm, dn, xs, ys in dv) + '\n')
    subprocess.run([f'{SIMT}/sim/fpu/build_dot/VTOP', d + '/v.txt', d + '/r.txt'], check=True)
    res = [tuple(int(x, 16) for x in l.split()) for l in open(d + '/r.txt')]
    bad = 0; far = 0
    for (rm, dn, xs, ys), (rb, rf) in zip(dv, res):
        m = M.dot_model(xs, ys, rm, dn)
        if m[0] == 'E': eb, ef = None, 0x20
        else: eb, ef = m[1], sum(1 << i for i, ch in enumerate('IUOZVE') if ch in m[2])
        if not (rf == ef and (eb is None or rb == eb)):
            bad += 1
            if bad <= 10: print('MISMATCH rm=%d dn=%d x=%s y=%s rtl=%08x/%02x model=%s/%02x' % (rm, dn, [hex(x) for x in xs], [hex(y) for y in ys], rb, rf, ('%08x' % eb) if eb is not None else '--', ef))
        elif m[0] == 'res' and M.dot_special(xs, ys, dn) is None and ef & 0b110 == 0 and not M.dot_exact_bound(xs, ys, rb, dn):
            far += 1
            if far <= 5: print('OUT OF BOUND x=%s y=%s got=%08x' % ([hex(x) for x in xs], [hex(y) for y in ys], rb))
    print(f'dot: {N} vectors, {bad} mismatches against the algorithm model, {far} outside the manual error bound')
    sys.exit(1 if bad or far else 0)
d = tempfile.mkdtemp(dir=os.environ.get('WORK', '/tmp'))
open(d + '/v.txt', 'w').write('\n'.join('%x %x %x %08x %08x %08x' % v for v in vec) + '\n')
exe = {'fma': 'build_fma', 'divsqrt': 'build_divsqrt', 'misc': 'build_misc'}[unit]
subprocess.run([f'{SIMT}/sim/fpu/{exe}/VTOP', d + '/v.txt', d + '/r.txt'], check=True)
res = [tuple(int(x, 16) for x in l.split()) for l in open(d + '/r.txt')]
if unit == 'misc': res = [(r[0], r[1], r[2]) for r in res]
bad = 0
for (op, rm, dn, a, b, c), rr in zip(vec, res):
    rb, rf = rr[0], rr[1]
    if unit == 'misc':
        op = op & 3
        if op == 0: m = M.float_(a, rm)
        elif op == 1: m = M.ftrc(a, dn)
        else:
            t, fl = M.fcmp(a, b, op == 3)
            m = ('res', 0, fl)
            if rr[2] != t:
                bad += 1
                if bad <= 12: print('MISMATCH fcmp op=%d a=%08x b=%08x rtl_t=%d model_t=%d' % (op, a, b, rr[2], t))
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
