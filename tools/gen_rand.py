#!/usr/bin/env python3
"""Random SH-4 user-level test program generator.

Produces an assembly file that (1) loads random values into the registers, (2) runs blocks of random
integer instructions (ALU, shifts, multiplies, loads/stores through reserved pointer registers, forward
and backward branches with delay slots, calls to small leaf routines, T-bit dependent instructions),
and (3) dumps all registers and the data buffer.  The same source runs on qemu-sh4 (-DQEMU) and on the
RTL testbench; the dumps are compared by tools/run_rand.sh.

Register roles:   r8  byte pointer   r9  word pointer   r10 long pointer   r11 mixed pointer / GBR source
                  r15 stack (balanced push/pop)   r7 loop counter   r12 holds a call target
                  r0-r6, r13, r14 free (random results)
"""
import random, sys

seed = int(sys.argv[1]); out = sys.argv[2]
nblocks = int(sys.argv[3]) if len(sys.argv) > 3 else 40
R = random.Random(seed)

FREE   = [0,1,2,3,4,5,6,13,14]          # destinations for ALU results
SRC    = list(range(0,7)) + [8,9,10,11,12,13,14]
lbl = [0]
def newl():
    lbl[0] += 1
    return f"L{lbl[0]}"
def fr(): return R.choice(FREE)
def sr_(): return R.choice(SRC)
def r_free_not0(): return R.choice([x for x in FREE if x != 0])

lines = []
def emit(s): lines.append("\t" + s)
def label(l): lines.append(l + ":")

# ---------------------------------------------------------------- instruction templates
def alu2():
    op = R.choice(["add","addc","addv","sub","subc","subv","and","or","xor","xtrct","mov","neg","negc","not",
                   "swap.b","swap.w","extu.b","extu.w","exts.b","exts.w","shad","shld","div1"])
    return f"{op} r{sr_()},r{fr()}"
def alu1():
    op = R.choice(["dt","rotcl","rotcr","shal","shar","shll","shlr","shll2","shll8","shll16","shlr2","shlr8","shlr16"])
    return f"{op} r{fr()}"
def cmp2():
    op = R.choice(["cmp/eq","cmp/hs","cmp/ge","cmp/hi","cmp/gt","cmp/str","tst"])
    return f"{op} r{sr_()},r{sr_()}"
def cmp1():
    return f"{R.choice(['cmp/pl','cmp/pz'])} r{sr_()}"
def immops():
    c = R.randrange(9)
    if c == 0: return f"mov #{R.randint(-128,127)},r{fr()}"
    if c == 1: return f"add #{R.randint(-128,127)},r{fr()}"
    if c == 2: return f"and #{R.randint(0,255)},r0"
    if c == 3: return f"or #{R.randint(0,255)},r0"
    if c == 4: return f"xor #{R.randint(0,255)},r0"
    if c == 5: return f"tst #{R.randint(0,255)},r0"
    if c == 6: return f"cmp/eq #{R.randint(-128,127)},r0"
    if c == 7: return R.choice(["clrt","sett","movt r%d" % fr(), "div0u", "nop"])
    return f"div0s r{sr_()},r{sr_()}"
def mults():
    c = R.randrange(8)
    if c == 0: return f"mul.l r{sr_()},r{sr_()}"
    if c == 1: return f"muls.w r{sr_()},r{sr_()}"
    if c == 2: return f"mulu.w r{sr_()},r{sr_()}"
    if c == 3: return f"dmuls.l r{sr_()},r{sr_()}"
    if c == 4: return f"dmulu.l r{sr_()},r{sr_()}"
    if c == 5: return f"sts macl,r{fr()}"
    if c == 6: return f"sts mach,r{fr()}"
    return R.choice(["clrmac", f"lds r{sr_()},macl", f"lds r{sr_()},mach"])
def macs():
    # mac.w is covered by directed tests (qemu loads its operands as aligned 32-bit words)
    return "mac.l @r10+,@r11+"
def memops():
    c = R.randrange(26)
    d = fr()
    s = sr_()
    if c == 0:  return f"mov.b @r8,r{d}"
    if c == 1:  return f"mov.b @r8+,r{d}"
    if c == 2:  return f"mov.b r{s},@r8"
    if c == 3:  return f"mov.b r{s},@-r8"
    if c == 4:  return f"mov.w @r9,r{d}"
    if c == 5:  return f"mov.w @r9+,r{d}"
    if c == 6:  return f"mov.w r{s},@r9"
    if c == 7:  return f"mov.w r{s},@-r9"
    if c == 8:  return f"mov.l @r10,r{d}"
    if c == 9:  return f"mov.l @r10+,r{d}"
    if c == 10: return f"mov.l r{s},@r10"
    if c == 11: return f"mov.l r{s},@-r10"
    if c == 12: return f"mov.l @({R.randrange(16)*4},r10),r{d}"
    if c == 13: return f"mov.l r{s},@({R.randrange(16)*4},r10)"
    if c == 14: return f"mov.b @({R.randrange(16)},r8),r0"
    if c == 15: return f"mov.w @({R.randrange(16)*2},r9),r0"
    if c == 16: return f"mov.b r0,@({R.randrange(16)},r8)"
    if c == 17: return f"mov.w r0,@({R.randrange(16)*2},r9)"
    if c == 18: return f"mov.l @r11,r{d}"
    if c == 19: return f"mov.l r{s},@r11"
    if c == 20: return f"mov.b @r11,r{d}"
    if c == 21: return f"mov.w @r11,r{d}"
    if c == 22: return f"mov.l r0,@({R.randrange(32)*4},gbr)"
    if c == 23: return f"mov.l @({R.randrange(32)*4},gbr),r0"
    if c == 24: return f"mov.b @({R.randrange(32)},gbr),r0"
    return f"mov.w r0,@({R.randrange(32)*2},gbr)"
def idxmem():
    # (r0 + base) addressing: set r0 small first
    off = R.randrange(0, 64)
    sz = R.choice(["b","w","l"]); mul = {"b":1,"w":2,"l":4}[sz]
    off = (off // mul) * mul
    base = {"b":"r8","w":"r9","l":"r10"}[sz]
    if R.random() < 0.5:
        return [f"mov #{off},r0", f"mov.{sz} @(r0,{base}),r{r_free_not0()}"]
    else:
        return [f"mov #{off},r0", f"mov.{sz} r{R.choice([1,2,3,4,5,6,13,14])},@(r0,{base})"]
def gbrrmw():
    off = R.randrange(0, 64)
    return [f"mov #{off},r0", R.choice([f"and.b #{R.randint(0,255)},@(r0,gbr)", f"or.b #{R.randint(0,255)},@(r0,gbr)",
                                          f"xor.b #{R.randint(0,255)},@(r0,gbr)", f"tst.b #{R.randint(0,255)},@(r0,gbr)"])]
def misc():
    c = R.randrange(8)
    if c == 0: return ["tas.b @r8"]
    if c == 1: return ["movca.l r0,@r10"]
    if c == 2: return [R.choice(["ocbi @r10","ocbp @r10","ocbwb @r10","pref @r10"])]
    if c == 3: return [f"sts.l macl,@-r15", f"lds.l @r15+,mach"]
    if c == 4: return [f"sts.l mach,@-r15", f"lds.l @r15+,macl"]
    if c == 5: return [f"sts pr,r{fr()}"]
    if c == 6: return [f"stc gbr,r{fr()}"]
    return [f"mova {pool_label()},r0"]
lits = []          # (label, expression) literals of the current block, flushed at its end
def lit(expr):
    l = newl() + "p"
    lits.append((l, expr))
    return l
def pool_label():
    return lit(f"0x{R.getrandbits(32):08x}")
bn = [0]           # current block number (for the local leaf routines)

def simple():
    c = R.random()
    if c < 0.30: return [alu2()]
    if c < 0.42: return [alu1()]
    if c < 0.54: return [cmp2()] if R.random() < 0.7 else [cmp1()]
    if c < 0.64: return [immops()]
    if c < 0.70: return [mults()]
    if c < 0.73: return [macs()]
    if c < 0.88: return [memops()]
    if c < 0.92: return idxmem()
    if c < 0.94: return gbrrmw()
    return misc()
def ds_ok():
    # delay-slot candidate: simple non-branch, no pc-relative
    while True:
        s = simple()
        if any(x.startswith("mova") for x in s): continue
        if len(s) == 1: return s[0]

def block():
    bn[0] += 1
    lits.clear()
    # re-seat the pointers
    for r, l in ((8, "pbase_b"), (9, "pbase_w"), (10, "pbase_l"), (11, "pbase_l")):
        emit(f"mov.l {lit('buf + 2048')},r{r}")
    if R.random() < 0.3: emit("ldc r11,gbr")
    n = R.randint(6, 28)
    i = 0
    while i < n:
        c = R.random()
        if c < 0.10:
            # forward conditional branch
            l = newl()
            kind = R.choice(["bt","bf","bt/s","bf/s"])
            emit(f"{kind} {l}")
            if kind.endswith("/s"): emit(ds_ok())
            for _ in range(R.randint(0, 3)):
                for s in simple(): emit(s)
            label(l); i += 3
        elif c < 0.14:
            l = newl()
            emit(f"bra {l}"); emit(ds_ok())
            for _ in range(R.randint(0, 2)):
                for s in simple(): emit(s)
            label(l); i += 3
        elif c < 0.19:
            # call a leaf routine
            k = R.randint(1, 3)
            if R.random() < 0.5:
                emit(f"bsr S{bn[0]}_{k}"); emit(ds_ok())
            else:
                emit(f"mov.l {lit(f'S{bn[0]}_{k}')},r12"); emit("jsr @r12"); emit(ds_ok())
            i += 3
        elif c < 0.22:
            # braf / bsrf
            l = newl(); lb = newl()
            reg = 13
            emit(f"mov.l {lit(f'{l} - {lb} - 4')},r{reg}")
            label(lb)
            emit(f"{R.choice(['braf','bsrf'])} r{reg}"); emit(ds_ok())
            for _ in range(R.randint(0, 2)):
                for s in simple(): emit(s)
            label(l)
            i += 4
        elif c < 0.28:
            # counted backward loop
            l = newl()
            emit(f"mov #{R.randint(1,4)},r7")
            label(l)
            for _ in range(R.randint(1, 4)):
                for s in simple(): emit(s)
            emit("dt r7")
            emit(f"{R.choice(['bf','bf/s'])} {l}" if False else f"bf {l}")
            i += 5
        elif c < 0.31:
            l = newl()
            emit("dt r7" if False else "cmp/eq #0,r0")
            emit(f"bf/s {l}"); emit(ds_ok())
            for s in simple(): emit(s)
            label(l); i += 4
        else:
            for s in simple(): emit(s)
            i += 1
    # end of block: skip over the literals and the leaf routines
    b = bn[0]; lend = f"E{b}"
    emit(f"bra {lend}"); emit("nop")
    lines.append("\t.align 2")
    for l, e in lits: lines.append(f"{l}: .long {e}")
    lines.append(f"S{b}_1:\tadd #1,r1\n\trts\n\tnop")
    lines.append(f"S{b}_2:\trts\n\tadd #3,r2")
    lines.append(f"S{b}_3:\tmov.l r1,@-r15\n\tadd r2,r1\n\tmov.l @r15+,r2\n\trts\n\txor r2,r13")
    label(lend)

def build():
    L = []
    L.append("\t.text\n\t.globl _start\n_start:")
    lines.clear(); lits.clear()
    inits = []
    emit("mov.l r15_init,r15")
    for r in range(0, 15):
        if r in (8,9,10,11,15): continue
        emit(f"mov.l init{r},r{r}")
    for r in (8, 9, 10, 11): emit(f"mov.l pbase_l,r{r}")
    emit("ldc r11,gbr"); emit("clrmac"); emit("sett"); emit("clrt")
    emit("bra Linit"); emit("nop")
    lines.append("\t.align 2")
    lines.append("r15_init:   .long stack_top")
    lines.append("pbase_l:    .long buf + 2048")
    for r in range(0, 15):
        if r in (8,9,10,11,15): continue
        lines.append(f"init{r}: .long 0x{R.getrandbits(32):08x}")
    label("Linit")
    for _ in range(nblocks): block()
    body = "\n".join(lines)
    L.append(body)
    L.append('#include "epilogue.inc"')
    return "\n".join(L)

src = build()
open(out, "w").write(src)
