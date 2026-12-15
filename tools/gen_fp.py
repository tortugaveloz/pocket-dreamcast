#!/usr/bin/env python3
"""gen_fp.py <seed> <out.S> [nops] : random single-precision FP program (PR=0, DN=1) for qemu-sh4 and the RTL.
Operands are normal floats with moderate exponents. Both runs dump FR0-FR15, FPUL, FPSCR flags and T into the data
buffer; tools/run_fp.sh compares them (NaN patterns and denormal flushing are normalised)."""
import random, sys, struct
seed = int(sys.argv[1]); out = sys.argv[2]; nops = int(sys.argv[3]) if len(sys.argv) > 3 else 60
mix = sys.argv[4] if len(sys.argv) > 4 else ""     # "q": many quick operations (FMOV loads / stores / moves, FLDI, FNEG ...) between independent arithmetic: overlap of the FPU
# "x": the pointers r8 / r9 / r10 start at word 7 of a cache line, so the 64-bit FMOV pairs (SZ = 1) at @r9 cross a line boundary (data cache fill of the next line, hit under fill)
R = random.Random(seed)
def rf():
    e = R.randint(118, 136)
    return (R.getrandbits(1) << 31) | (e << 23) | R.getrandbits(23)
rm = R.getrandbits(1)
fpscr = 0x00040000 | rm | (0 if True else 0)         # PR=0 SZ=0 DN=1
L = []
def e(s): L.append("\t" + s)
L.append('#include "epilogue.inc"') if False else None
L.append("\t.text\n\t.globl _start\n_start:")
e("mov.l spi,r15")
for r in range(0, 15):
    if r in (8, 9, 10, 15): continue
    e(f"mov.l i{r},r{r}")
e("mov.l fpbase,r8")       # data region for FP values
e("mov.l fpbase,r9")
e("mov.l fpbase,r10")
e("clrmac")
e("mov.l fpscr_v,r1"); e("lds r1,fpscr")
e("mov.l fpdat,r2")
for i in range(16): e(f"fmov.s @r2+,fr{i}")
if "v" in mix:                    # XMTRX (the other bank) for FTRV
    e("mov.l fpdat,r2"); e("frchg")
    for i in range(16): e(f"fmov.s @r2+,fr{i}")
    e("frchg")
if "i" in mix:                    # interrupts open, a handler that does nothing: an interrupt at any clock must not change the final state
    e("mov.l vbr_lit,r1"); e("ldc r1,vbr"); e("mov.l sr_lit,r1"); e("ldc r1,sr")
e("bra Lcode"); e("nop")
L.append("\t.align 2")
L.append("spi: .long stack_top"); L.append("vbr_lit: .long vecbase" if "i" in mix else ""); L.append("sr_lit: .long 0x60000000"); L.append("fpscr_p1: .long 0x%08x" % (fpscr | 0x80000)); L.append("fpscr_fr: .long 0x%08x" % (fpscr | 0x200000)); L.append("fpbase: .long buf + %d" % (2048 + (28 if "x" in mix else 0))); L.append(f"fpscr_v: .long 0x{fpscr:08x}"); L.append("fpdat: .long fpvals")
for r in range(0, 15):
    if r in (8, 9, 10, 15): continue
    L.append(f"i{r}: .long 0x{R.getrandbits(32):08x}")
L.append("Lcode:")
lbl = [0]
def fr(): return f"fr{R.randrange(16)}"
def ops():
    c = R.random()
    if c < 0.30:
        return [f"{R.choice(['fadd','fsub','fmul'])} {fr()},{fr()}"]
    if c < 0.36: return [f"fdiv {fr()},{fr()}"]
    if c < 0.40:
        r_ = fr(); return [f"fabs {r_}", f"fsqrt {r_}"]      # (a negative operand would give a NaN: qemu converts NaN to integer differently)
    if c < 0.48: return [f"fmac fr0,{fr()},{fr()}"]
    if c < 0.54: return [f"fneg {fr()}", f"fabs {fr()}"][R.randrange(2):][:1]
    if c < 0.58: return [f"fmov {fr()},{fr()}"]
    if c < 0.62: return [R.choice(["fldi0", "fldi1"]) + f" {fr()}"]
    if c < 0.68: return [f"lds r{R.choice([0,1,2,3,4,5])},fpul", f"float fpul,{fr()}"]
    if c < 0.74: return [f"ftrc {fr()},fpul", f"sts fpul,r{R.choice([0,1,2,3,4,5,6])}"]
    if c < 0.78: return [f"flds {fr()},fpul", f"fsts fpul,{fr()}"]
    if c < 0.86:
        lbl[0] += 1; l = f"F{lbl[0]}"
        return [f"{R.choice(['fcmp/eq','fcmp/gt'])} {fr()},{fr()}", f"{R.choice(['bt','bf'])} {l}", f"fadd {fr()},{fr()}", f"{l}:"]
    if c < 0.90: return [f"fmov.s {fr()},@r9", f"fmov.s @r9,{fr()}"]
    if c < 0.94: return [f"fmov.s {fr()},@-r10", f"fmov.s @r10+,{fr()}"]
    if c < 0.97: return ["fschg", f"fmov dr{R.randrange(8)*2},@r9", f"fmov @r9,dr{R.randrange(8)*2}", "fschg"]
    return [f"add #1,r{R.choice([0,1,2])}", f"mov.l r{R.choice([0,1,2])},@r8"]
def ops_q():
    c = R.random()
    if c < 0.16: return [f"fmov.s @r10+,{fr()}"] * R.choice([1, 1, 2, 3])
    if c < 0.30: return [f"fmov.s {fr()},@-r10"] * R.choice([1, 2])
    if c < 0.36: return [f"fmov.s {fr()},@r9", f"fmov.s @r9,{fr()}"]
    if c < 0.40: return [f"fmov.s {fr()},@r9", f"add #4,r1", f"fmov.s @r9,{fr()}"]
    if c < 0.52: return [f"{R.choice(['fadd','fsub','fmul'])} {fr()},{fr()}"]
    if c < 0.57: return [f"fmac fr0,{fr()},{fr()}"]
    if c < 0.63: return [f"lds r{R.choice([0,1,2,3,4,5])},fpul", f"float fpul,{fr()}"]
    if c < 0.67: return [f"ftrc {fr()},fpul", f"sts fpul,r{R.choice([0,1,2,3,4,5,6])}"]
    if c < 0.71: return [f"ftrc {fr()},fpul", f"float fpul,{fr()}"]
    if c < 0.75: return [f"flds {fr()},fpul", f"fsts fpul,{fr()}"]
    if c < 0.80: return [R.choice(["fldi0", "fldi1", "fneg", "fabs"]) + f" {fr()}"]
    if c < 0.85: return [f"fmov {fr()},{fr()}"]
    if c < 0.87:
        lbl[0] += 1; l = f"F{lbl[0]}"
        return [f"{R.choice(['fcmp/eq','fcmp/gt'])} {fr()},{fr()}", f"{R.choice(['bt','bf'])} {l}", f"fadd {fr()},{fr()}", f"{l}:"]
    if c < 0.89: r_ = fr(); return [f"fabs {r_}", f"fsqrt {r_}"]
    if c < 0.90: return [f"fdiv {fr()},{fr()}"]
    if c < 0.93: return ["fschg", f"fmov @r9,dr{R.randrange(8)*2}", f"fmov dr{R.randrange(8)*2},@r9", "fschg"]
    if c < 0.95: return [f"lds r{R.choice([0,1,2])},fpul", f"sts fpul,r{R.choice([3,4,5])}"]
    return [f"add #1,r{R.choice([0,1,2])}", f"mov.l r{R.choice([0,1,2])},@r8", f"mov.l @r8,r{R.choice([3,4,5])}"]
def ops_v():                      # FIPR / FTRV with loads, FLDIs and every other kind of FP operation around them, registers drawn so that they often collide (diff_fp.sh: between two builds only)
    def fv(): return f"fv{4 * R.randrange(4)}"
    def one():
        c = R.random()
        if c < 0.30: return [f"fmov.s @r10+,{fr()}"]
        if c < 0.45: return [R.choice(["fldi0", "fldi1"]) + f" {fr()}"]
        if c < 0.52: return [f"fmov.s {fr()},@-r10"]
        if c < 0.58: return [f"fmov {fr()},{fr()}"]
        if c < 0.70: return [f"{R.choice(['fadd','fsub','fmul'])} {fr()},{fr()}"]
        if c < 0.74: return [f"fmac fr0,{fr()},{fr()}"]
        if c < 0.78: return [f"fdiv {fr()},{fr()}"]
        if c < 0.82: return [f"fneg {fr()}"]
        if c < 0.86: return [f"lds r{R.choice([0,1,2])},fpul", f"float fpul,{fr()}"]
        if c < 0.90: return [f"ftrc {fr()},fpul", f"sts fpul,r{R.choice([3,4,5])}"]
        if c < 0.94: return [f"fmov.s {fr()},@r9", f"fmov.s @r9,{fr()}"]
        if c < 0.97: return ["fschg", f"fmov @r9,dr{R.randrange(8)*2}", f"fmov dr{R.randrange(8)*2},@r9", "fschg"]
        return [f"add #1,r{R.choice([0,1,2])}", f"mov.l r{R.choice([0,1,2])},@r8"]
    out = []
    for _ in range(R.randrange(0, 4)): out += one()
    out += [f"ftrv xmtrx,{fv()}"] if R.random() < 0.5 else [f"fipr {fv()},{fv()}"]
    for _ in range(R.randrange(1, 7)): out += one()
    if R.random() < 0.5: out += [f"ftrv xmtrx,{fv()}"] if R.random() < 0.5 else [f"fipr {fv()},{fv()}"]
    if R.random() < 0.3: out += [f"fcmp/gt {fr()},{fr()}", "bt 3f", f"fadd {fr()},{fr()}", "3:"]
    return out
def setfp(v):                     # FPSCR = v through an inline literal (the pool at the top of the program is out of reach)
    return ["mov.l 1f,r1", "bra 2f", "nop", ".align 2", "1: .long 0x%08x" % v, "2: lds r1,fpscr"]
def ops_p():                      # q plus PR = 1 (double) sections and FR bank switches: only meaningful between two builds of the RTL (diff_fp.sh)
    c = R.random()
    if c < 0.06:
        a, b = R.randrange(8) * 2, R.randrange(8) * 2
        return setfp(fpscr | 0x80000) + [f"{R.choice(['fadd','fsub','fmul'])} dr{a},dr{b}", f"fcmp/gt dr{b},dr{a}", f"fmov dr{b},dr{a}"] + setfp(fpscr)
    if c < 0.11:
        return ["frchg"] + [x for _ in range(R.randrange(1, 4)) for x in ops_q()[:2] if not x.endswith(":") and not x.startswith(("bt", "bf", "fcmp", "fschg"))] + ["frchg"]
    if c < 0.14:
        return setfp(fpscr | 0x200000) + [f"fadd {fr()},{fr()}", f"fmov.s @r10+,{fr()}"] + setfp(fpscr)
    return ops_q()
for _ in range(nops):
    for s in (ops_v() if "v" in mix else ops_p() if "p" in mix else ops_q() if "q" in mix else ops()): (L.append(s) if s.endswith(":") or s.startswith((".align", "1:")) else e(s))
# dump FR0-FR15 and FPUL, T, FPSCR flags
e("mov.l fpbase2,r8")
e("bra Ldump"); e("nop")
L.append("\t.align 2"); L.append("fpbase2: .long buf + 2048 - 64"); L.append("Ldump:")
for i in range(16): e(f"fmov.s fr{i},@r8"); e("add #4,r8")
e("sts fpul,r1"); e("mov.l r1,@r8"); e("add #4,r8")
e("movt r1"); e("mov.l r1,@r8"); e("add #4,r8")
e("mov.l r2,@r8")
if "f" in mix: e("add #4,r8"); e("sts fpscr,r1"); e("mov.l r1,@r8")      # (the accumulated flags and the cause: for the comparison of two builds, not for qemu)
if "i" in mix: L.append("\t.pushsection .vec,\"ax\"\n\t.balign 4096\nvecbase:\n\t.space 0x600\n\trte\n\tnop\n\t.popsection")
L.append("#include \"epilogue.inc\"")
L.append("\t.data\n\t.align 4\nfpvals:")
for i in range(16): L.append(f"\t.long 0x{rf():08x}")
open(out, "w").write("\n".join(L) + "\n")
