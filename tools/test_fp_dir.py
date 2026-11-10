#!/usr/bin/env python3
"""test_fp_dir.py [N] [seed]: directed FP tests with expected values from tools/fpu_model.py.
Builds an assembly program that runs many single (PR=0) and double (PR=1) operations, FIPR, FTRV, conversions and
stores result, FPSCR and FPUL after each; runs it on the RTL; compares with the model.
FIPR_SER=1 in the environment: the build with FIPR / FTRV on the FMA unit (sim/build_s1, tools/fpu_model.chain_model)."""
import sys, os, random, struct, subprocess, tempfile
sys.path.insert(0, os.path.dirname(__file__))
import fpu_model as M
from fractions import Fraction
T = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
N = int(sys.argv[1]) if len(sys.argv) > 1 else 40
SER = os.environ.get("FIPR_SER", "0") == "1"
DOT = M.chain_model if SER else M.dot_model
R = random.Random(int(sys.argv[2]) if len(sys.argv) > 2 else 1)
SH4 = os.environ['HOME'] + '/local/usr/bin/sh4-linux-gnu-'
def rf(lo=118, hi=136):
    return (R.getrandbits(1) << 31) | (R.randint(lo, hi) << 23) | R.getrandbits(23)
def dbl(single):          # exact widening of a single (as the FPU does): returns 64-bit pattern
    e = (single >> 23) & 255; f = single & 0x7FFFFF; s = single >> 31
    if e == 0: return s << 63
    return (s << 63) | ((e - 127 + 1023) << 52) | (f << 29)
def rdbl():               # a double with a single-range exponent and a full 52-bit fraction
    return (R.getrandbits(1) << 63) | ((R.randint(1023 - 8, 1023 + 8)) << 52) | R.getrandbits(52)
def d2s(d, rm):
    s = d >> 63; e = (d >> 52) & 0x7FF; f = d & ((1 << 52) - 1)
    if e == 0x7FF or e == 0: return None
    ex = e - 1023 + 127
    m24 = (1 << 23) | (f >> 29); guard = (f >> 28) & 1; sticky = 1 if f & ((1 << 28) - 1) else 0
    up = rm == 0 and guard and (sticky or (m24 & 1))
    m24 += up
    if m24 >> 24: m24 >>= 1; ex += 1
    return (s << 31) | (ex << 23) | (m24 & 0x7FFFFF), ('I' if guard or sticky else '')
def flags_to_fpscr(base, fl):
    bits = {'E': 5, 'V': 4, 'Z': 3, 'O': 2, 'U': 1, 'I': 0}
    cause = sum(1 << bits[c] for c in fl) ; flag = sum(1 << bits[c] for c in fl if c != 'E')
    return base | (cause << 12) | (flag << 2)
L = []; exp = []          # expected words in order
def e(s): L.append('\t' + s)
rm = R.getrandbits(1)
fp_single = 0x00040000 | rm; fp_double = fp_single | (1 << 19)
data = []                 # (label, value) literals / vectors in .data
def dword(v): data.append(v >> 32); data.append(v & 0xFFFFFFFF)
def ldd(regn, dpat):      # load a double into DRn through two single loads (hi then lo)
    e(f"fmov.s @r4+,fr{regn}"); e(f"fmov.s @r4+,fr{regn+1}"); dword(dpat)
def lds_(regn, v):
    e(f"fmov.s @r4+,fr{regn}"); data.append(v)
def put(regn): e(f"fmov.s fr{regn},@r5"); e("add #4,r5")
def fpscr(v): e("mov.l @r6+,r1"); e("lds r1,fpscr"); lit.append(v)
lit = []
L.append('#include "epilogue.inc"') if False else None
L.append("\t.text\n\t.globl _start\n_start:")
e("bra Lstart"); e("nop")
# general exception handler (VBR = _start): count, skip the instruction (FPU exceptions of FIPR / FTRV)
L.append("\t.org 0x100")
e("mov.l ecnt_a,r0"); e("mov.l @r0,r1"); e("add #1,r1"); e("mov.l r1,@r0")
e("stc spc,r1"); e("add #2,r1"); e("ldc r1,spc"); e("rte"); e("nop")
L.append("\t.align 2\necnt_a: .long ecnt\nLstart:")
e("mov.l vbr_a,r1"); e("ldc r1,vbr"); e("stc sr,r1"); e("mov.l blm_a,r2"); e("and r2,r1"); e("ldc r1,sr")     # SR.BL = 0
e("mov.l spi,r15"); e("mov.l dbase,r4"); e("mov.l obase,r5"); e("mov.l lbase,r6")
e("bra Lcode"); e("nop")
L.append("\t.align 2\nspi: .long stack_top\ndbase: .long dvals\nobase: .long buf\nlbase: .long lits\nvbr_a: .long _start\nblm_a: .long 0xEFFFFFFF\nLcode:")
nexc = 0
def rec_ecnt():           # store the exception count
    e("mov.l @r6+,r2"); lit.append("ecnt"); e("mov.l @r2,r2"); e("mov.l r2,@r5"); e("add #4,r5")
nrec = 0
def rec_fpscr():          # store FPSCR after the op
    e("sts fpscr,r1"); e("mov.l r1,@r5"); e("add #4,r5")
for it in range(N):
    kind = R.randrange(14)
    if kind < 4:          # PR=1: binary arithmetic on doubles via single
        op = ['fadd', 'fsub', 'fmul', 'fdiv'][kind]
        a, b = rdbl(), rdbl()
        fpscr(fp_double); ldd(0, a); ldd(2, b); e(f"{op} dr2,dr0"); rec_fpscr(); put(0); put(1)
        sa, sb = d2s(a, rm), d2s(b, rm)
        m = {'fadd': lambda: M.addsub(sa[0], sb[0], 0, rm, 1), 'fsub': lambda: M.addsub(sa[0], sb[0], 1, rm, 1),
             'fmul': lambda: M.fmul(sa[0], sb[0], rm, 1), 'fdiv': lambda: M.fdiv(sa[0], sb[0], rm, 1)}[op]()
        wide = dbl(m[1]); fl = m[2] + sa[1] + sb[1]
        # d2s inexact flags of the operand conversions are or-ed into I
        fl = ''.join(sorted(set(fl)))
        exp += [flags_to_fpscr(fp_double, fl), wide >> 32, wide & 0xFFFFFFFF]
    elif kind == 4:       # PR=1: sqrt
        a = rdbl() & ~(1 << 63)
        fpscr(fp_double); ldd(0, a); e("fsqrt dr0"); rec_fpscr(); put(0); put(1)
        sa = d2s(a, rm); m = M.fsqrt(sa[0], rm, 1); wide = dbl(m[1]); fl = ''.join(sorted(set(m[2] + sa[1])))
        exp += [flags_to_fpscr(fp_double, fl), wide >> 32, wide & 0xFFFFFFFF]
    elif kind == 5:       # PR=1: compare (exact 64 bits)
        a = rdbl(); b = a if R.random() < 0.3 else rdbl()
        gt = R.getrandbits(1)
        fpscr(fp_double); ldd(0, a); ldd(2, b); e("fcmp/gt dr2,dr0" if gt else "fcmp/eq dr2,dr0"); e("movt r2"); e("mov.l r2,@r5"); e("add #4,r5")
        va = Fraction(0) if (a & ~(1 << 63)) == 0 else (-1 if a >> 63 else 1) * Fraction((1 << 52) | (a & ((1 << 52) - 1)), 1 << 52) * Fraction(2) ** (((a >> 52) & 0x7FF) - 1023)
        vb = Fraction(0) if (b & ~(1 << 63)) == 0 else (-1 if b >> 63 else 1) * Fraction((1 << 52) | (b & ((1 << 52) - 1)), 1 << 52) * Fraction(2) ** (((b >> 52) & 0x7FF) - 1023)
        exp += [1 if (va > vb if gt else va == vb) else 0]
    elif kind == 6:       # FLOAT FPUL,DRn and FTRC DRm,FPUL
        i = R.randint(-(1 << 31), (1 << 31) - 1) if R.random() < 0.5 else R.randint(-100000, 100000)
        fpscr(fp_double); e("mov.l @r4+,r2"); data.append(i & 0xFFFFFFFF); e("lds r2,fpul"); e("float fpul,dr0"); rec_fpscr(); put(0); put(1)
        m = M.float_(i & 0xFFFFFFFF, rm); wide = dbl(m[1])
        exp += [flags_to_fpscr(fp_double, m[2]), wide >> 32, wide & 0xFFFFFFFF]
        a = rdbl()
        fpscr(fp_double); ldd(0, a); e("ftrc dr0,fpul"); rec_fpscr(); e("sts fpul,r2"); e("mov.l r2,@r5"); e("add #4,r5")
        sa = d2s(a, 1 if False else rm)
        m = M.ftrc(sa[0], 1)
        exp += [flags_to_fpscr(fp_double, m[2] + sa[1]) , m[1]]
    elif kind == 7:       # FCNVSD / FCNVDS
        s = rf(); lds_(0, s)
        fpscr(fp_double); e("flds fr0,fpul"); e("fcnvsd fpul,dr2"); rec_fpscr(); put(2); put(3)
        wide = dbl(s); exp += [flags_to_fpscr(fp_double, ''), wide >> 32, wide & 0xFFFFFFFF]
        a = rdbl(); fpscr(fp_double); ldd(4, a); e("fcnvds dr4,fpul"); rec_fpscr(); e("sts fpul,r2"); e("mov.l r2,@r5"); e("add #4,r5")
        sa = d2s(a, rm); exp += [flags_to_fpscr(fp_double, sa[1]), sa[0]]
    elif kind == 8:       # single: FIPR
        xs = [rf(120, 132) for _ in range(4)]; ys = [rf(120, 132) for _ in range(4)]
        fpscr(fp_single)
        for i in range(4): lds_(4 + i, xs[i])
        for i in range(4): lds_(8 + i, ys[i])
        e("fipr fv4,fv8"); rec_fpscr(); put(11)
        m = DOT(xs, ys, rm, 1); exp += [flags_to_fpscr(fp_single, m[2]), m[1]]
    elif kind == 9:       # single: FTRV (matrix in XF via FRCHG)
        mat = [rf(120, 132) for _ in range(16)]      # mat[r + 4c] = XF[r+4c]
        vec = [rf(120, 132) for _ in range(4)]
        fpscr(fp_single)
        e("frchg")                                      # the register file now shows the other bank as FR: load the matrix into it
        for i in range(16): lds_(i, mat[i])
        e("frchg")
        for i in range(4): lds_(i, vec[i])
        e("ftrv xmtrx,fv0"); rec_fpscr()
        for i in range(4): put(i)
        res = []; fl = ''
        for r in range(4):
            m = DOT([mat[r + 4 * c] for c in range(4)], vec, rm, 1)
            res.append(m[1]); fl += m[2]
        exp += [flags_to_fpscr(fp_single, ''.join(sorted(set(fl))))] + res
    elif kind == 10:      # single fmac / fdiv with flags, fsqrt, ftrc saturation
        a, b, c = rf(), rf(), rf()
        fpscr(fp_single); lds_(0, a); lds_(1, b); lds_(2, c); e("fmac fr0,fr1,fr2"); rec_fpscr(); put(2)
        m = M.fmac(a, b, c, rm, 1); exp += [flags_to_fpscr(fp_single, m[2]), m[1]]
        x = (R.getrandbits(1) << 31) | (R.randint(150, 160) << 23) | R.getrandbits(23)      # large: FTRC saturates
        fpscr(fp_single); lds_(3, x); e("ftrc fr3,fpul"); rec_fpscr(); e("sts fpul,r2"); e("mov.l r2,@r5"); e("add #4,r5")
        m = M.ftrc(x, 1); exp += [flags_to_fpscr(fp_single, m[2]), m[1]]
    elif kind in (12, 13):  # FIPR / FTRV with exceptions possible: DN = 0 (no exception), or the I enable (exception,
        exc = kind == 13      # destination unchanged)
        fps = (fp_single | (1 << 7)) if exc else (fp_single & ~0x40000)
        if R.getrandbits(1):
            xs = [rf(120, 132) for _ in range(4)]; ys = [rf(120, 132) for _ in range(4)]
            for i in range(4): lds_(4 + i, xs[i])
            for i in range(4): lds_(8 + i, ys[i])
            fpscr(fps); e("fipr fv4,fv8"); rec_fpscr(); put(11)
            m = DOT(xs, ys, rm, 0); fl = m[2]; res = [ys[3] if exc else m[1]]
        else:
            mat = [rf(120, 132) for _ in range(16)]; vec = [rf(120, 132) for _ in range(4)]
            fpscr(fp_single); e("frchg")
            for i in range(16): lds_(i, mat[i])
            e("frchg")
            for i in range(4): lds_(i, vec[i])
            fpscr(fps); e("ftrv xmtrx,fv0"); rec_fpscr()
            for i in range(4): put(i)
            res = []; fl = ''
            for r in range(4):
                m = DOT([mat[r + 4 * c] for c in range(4)], vec, rm, 0)
                res.append(m[1]); fl += m[2]
            if exc: res = vec
        nexc += exc; rec_ecnt()
        exp += [flags_to_fpscr(fps, ''.join(sorted(set(fl))))] + res + [nexc]
    else:                 # SZ=1 pair moves and bank swap
        fpscr(fp_single); a, b = rf(), rf(); lds_(6, a); lds_(7, b)
        e("fschg"); e("fmov dr6,dr10"); e("fmov dr10,@-r5") if False else None
        e("fmov dr10,xd2"); e("fschg")
        e("frchg"); put(2); put(3); e("frchg")
        exp += [a, b]
if 4 * len(exp) > 4096: print("test_fp_dir: %d values do not fit the 4 KB buffer of epilogue.inc: use a smaller N" % len(exp)); sys.exit(2)
src = "\n".join(L) + "\n"
src += "\tmov.l obase2,r0\n\tbra Lend\n\tnop\n\t.align 2\nobase2: .long 0\nLend:\n"
src += '#include "epilogue.inc"\n'
src += "\t.data\n\t.align 4\ndvals:\n" + "".join(f"\t.long 0x{v:08x}\n" for v in data)
src += "lits:\n" + "".join((f"\t.long {v}\n" if isinstance(v, str) else f"\t.long 0x{v:08x}\n") for v in lit)
src += "\t.align 2\necnt: .long 0\n"
d = tempfile.mkdtemp(dir=os.environ.get('WORK', '/tmp'))
open(d + '/t.S', 'w').write(src)
subprocess.run(['cp', T + '/tests/asm/epilogue.inc', d])
cmd = f'cd {d} && {SH4}gcc -x assembler-with-cpp -c t.S -o r.o -m4 -I. && {SH4}ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static r.o -o r.elf && {SH4}objcopy -O binary r.elf r.bin'
env = dict(os.environ, LD_LIBRARY_PATH=f"{os.environ['HOME']}/local/usr/lib/x86_64-linux-gnu:{os.environ['HOME']}/local/usr/lib")
r = subprocess.run(['bash', '-c', cmd], capture_output=True, text=True, env=env)
if r.returncode: print(r.stderr[:2000]); sys.exit(2)
nm = subprocess.run([SH4 + 'nm', d + '/r.elf'], capture_output=True, text=True, env=env).stdout
sym = {l.split()[2]: int(l.split()[0], 16) for l in nm.splitlines() if len(l.split()) == 3}
bad_any = 0
for v in ('s',):
    subprocess.run([f'{T}/sim/build_{v}{"1" if SER else ""}/Vsh4_core', d + '/r.bin', f'+dump={d}/o.dump', f"+dumpbase={sym['buf']:x}", f'+dumplen={4*len(exp)+4:x}', '+maxcyc=2000000'], capture_output=True, env=env)
    got = struct.unpack('<%dI' % len(exp), open(d + '/o.dump', 'rb').read()[:4 * len(exp)])
    bad = [(i, g, x) for i, (g, x) in enumerate(zip(got, exp)) if g != x]
    print(f"fp directed ({v}): {len(exp)} values, {len(bad)} wrong" + ("" if not bad else "   first: " + ", ".join("#%d got %08x want %08x" % b for b in bad[:6])))
    bad_any |= bool(bad)
sys.exit(1 if bad_any else 0)
