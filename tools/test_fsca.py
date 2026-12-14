#!/usr/bin/env python3
"""test_fsca.py [N] [seed]: FSCA FPUL,DRn and FSRRA FRn on the RTL core (sim/build_s). FSCA's expected values are the six fused
multiply-adds of tools/gen_trig_rom.py on float32 (bit for bit) and must also be within 1.5 x 2^-24 of the true sine and cosine;
FSRRA's are 1 / sqrt(x) as the unit does it: the square root rounded, then 1.0 divided by it, rounded (to nearest)."""
import sys, os, random, struct, subprocess, tempfile, math
import numpy as np
f32 = np.float32
T = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
N = int(sys.argv[1]) if len(sys.argv) > 1 else 60
R = random.Random(int(sys.argv[2]) if len(sys.argv) > 2 else 1)
SH4 = os.environ['HOME'] + '/local/usr/bin/sh4-linux-gnu-'
K = 2 * math.pi / 65536
sa = [f32(math.sin(i * 64 * K)) for i in range(256)]; ca = [f32(math.cos(i * 64 * K)) for i in range(256)]
sa6 = [f32(math.sin(i * 64 * K) / 6) for i in range(256)]; nca6 = [f32(-math.cos(i * 64 * K) / 6) for i in range(256)]
hh = [f32(j * K) for j in range(64)]
def fma(a, b, c): return f32(float(a) * float(b) + float(c))
def nh(x): return f32(0) if x == 0 else f32(-float(x) / 2)
def sincos(ang):
    q, r = ang >> 14, ang & 0x3FFF; i = r >> 6; h = hh[r & 63]
    u = fma(h, nca6[i], nh(sa[i])); u2 = fma(h, sa6[i], nh(ca[i]))
    v = fma(h, u, ca[i]); v2 = fma(h, u2, f32(-float(sa[i])))
    S = fma(h, v, sa[i]); C = fma(h, v2, ca[i])
    return [(S, C), (C, f32(-float(S))), (f32(-float(S)), f32(-float(C))), (f32(-float(C)), S)][q]
def trunc32_frac(num, den):       # num / den > 0 truncated (toward zero) to a float32 (normal range)
    from fractions import Fraction
    v = Fraction(num, den); ex = 0
    while v >= 2: v /= 2; ex += 1
    while v < 1: v *= 2; ex -= 1
    m = int(v * 2**23)                              # floor of the 24-bit mantissa
    return f32(m * 2.0**(ex - 23))
def rsqrt_rz(x):                  # the unit's FSRRA with FPSCR.RM = 1 (the reset value: toward zero): sqrt truncated, then 1.0 / it truncated
    from fractions import Fraction
    xf = Fraction(float(x)); k = 0
    while xf >= 4: xf /= 4; k += 1
    while xf < 1: xf *= 4; k -= 1                   # xf in [1, 4): sqrt(x) = sqrt(xf) * 2^k
    big = int(xf * 2**120)
    root = Fraction(math.isqrt(big << 0) , 2**60) * (Fraction(2)**k)      # floor at 60 bits (the 24-bit truncation below is exact)
    sq = trunc32_frac(root.numerator, root.denominator)
    return trunc32_frac(*(Fraction(1) / Fraction(float(sq))).as_integer_ratio())
def bits(x): return struct.unpack('<I', struct.pack('<f', float(x)))[0]
angles = [0, 1, 63, 64, 8191, 8192, 16383, 16384, 16385, 32767, 32768, 49152, 65535] + [R.getrandbits(16) for _ in range(N)]
xs = [f32(1.0), f32(4.0), f32(0.25), f32(2.0), f32(1e-3), f32(12345.678)] + [f32(R.uniform(1e-3, 1e4)) for _ in range(N // 2)]
L = ["\t.text\n\t.globl _start\n_start:\n\tmov.l obase,r5\n\tmov.l abase,r4\n\tbra Lcode\n\tnop\n\t.align 2\nobase: .long buf\nabase: .long avals\nLcode:"]
exp = []
for a in angles:
    L += ["\tmov.l @r4+,r1", "\tlds r1,fpul", "\tfsca fpul,dr0", "\tfmov.s fr0,@r5", "\tadd #4,r5", "\tfmov.s fr1,@r5", "\tadd #4,r5"]
    s, c = sincos(a)
    t = 2 * math.pi * a / 65536
    assert abs(float(s) - math.sin(t)) <= 1.5 * 2**-24 and abs(float(c) - math.cos(t)) <= 1.5 * 2**-24
    exp += [bits(s), bits(c)]
for x in xs:
    L += ["\tmov.l @r4+,r1", "\tlds r1,fpul", "\tfsts fpul,fr2", "\tfsrra fr2", "\tfmov.s fr2,@r5", "\tadd #4,r5"]
    exp += [bits(rsqrt_rz(x))]
src = "\n".join(L) + "\n"
src += '#include "epilogue.inc"\n\t.data\n\t.align 4\navals:\n' + "".join("\t.long 0x%08x\n" % a for a in angles) + "".join("\t.long 0x%08x\n" % bits(x) for x in xs)
if 4 * len(exp) > 4096: print("too many values for the 4 KB buffer: use a smaller N"); sys.exit(2)
d = tempfile.mkdtemp(dir=os.environ.get('WORK', '/tmp'))
open(d + '/t.S', 'w').write(src); subprocess.run(['cp', T + '/tests/asm/epilogue.inc', d])
cmd = f'cd {d} && {SH4}gcc -x assembler-with-cpp -c t.S -o r.o -m4 -I. && {SH4}ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static r.o -o r.elf && {SH4}objcopy -O binary r.elf r.bin'
env = dict(os.environ, LD_LIBRARY_PATH=f"{os.environ['HOME']}/local/usr/lib/x86_64-linux-gnu:{os.environ['HOME']}/local/usr/lib")
r = subprocess.run(['bash', '-c', cmd], capture_output=True, text=True, env=env)
if r.returncode: print(r.stderr[:2000]); sys.exit(2)
nm = subprocess.run([SH4 + 'nm', d + '/r.elf'], capture_output=True, text=True, env=env).stdout
sym = {l.split()[2]: int(l.split()[0], 16) for l in nm.splitlines() if len(l.split()) == 3}
subprocess.run([os.environ.get('SIMBIN') or f'{T}/sim/build_s{"1" if os.environ.get("FIPR_SER", "0") == "1" else ""}/Vsh4_core', d + '/r.bin', f'+dump={d}/o.dump', f"+dumpbase={sym['buf']:x}", f'+dumplen={4*len(exp)+4:x}', '+maxcyc=3000000', '+bgap=2'], capture_output=True)
got = struct.unpack('<%dI' % len(exp), open(d + '/o.dump', 'rb').read()[:4 * len(exp)])
bad = [(i, g, x) for i, (g, x) in enumerate(zip(got, exp)) if g != x]
print(f"fsca / fsrra ({len(angles)} angles, {len(xs)} reciprocal roots): {len(exp)} values, {len(bad)} wrong" + ("" if not bad else "   first: " + ", ".join("#%d got %08x want %08x" % b for b in bad[:6])))
sys.exit(1 if bad else 0)
