#!/usr/bin/env python3
"""gen_loops.py <seed> <out.S> [nblocks] : random programs made of loops and branches for the fetch unit's BTB (docs/fps15.md): backward loops with BF / BF/S (the delay slot a random
instruction), forward BT / BF / BT/S / BF/S skips, BRA, BSR + RTS calls, with the bodies' lengths and nops chosen at random so that every branch falls on every halfword of a 64-bit window.
Same frame and epilogue as gen_rand.py (run it with tools/run_rand.sh, GEN=tools/gen_loops.py)."""
import random, sys
seed = int(sys.argv[1]); out = sys.argv[2]; nblocks = int(sys.argv[3]) if len(sys.argv) > 3 else 30
R = random.Random(seed)
L = []
def emit(s): L.append("\t" + s)
def label(n): L.append(n + ":")
ALU = ["add r{a},r{b}", "xor r{a},r{b}", "and r{a},r{b}", "or r{a},r{b}", "sub r{a},r{b}", "mov r{a},r{b}", "shll r{b}", "shlr r{b}", "not r{a},r{b}", "neg r{a},r{b}", "extu.b r{a},r{b}",
       "add #{i},r{b}", "mov #{i},r{b}", "swap.b r{a},r{b}", "cmp/eq r{a},r{b}", "cmp/hi r{a},r{b}", "tst r{a},r{b}", "rotl r{b}", "shll2 r{b}", "movt r{b}", "addc r{a},r{b}", "negc r{a},r{b}"]
MEM = ["mov.l @r8,r{b}", "mov.l r{b},@r8", "mov.w @(2,r9),r0", "mov.b r0,@(3,r10)", "mov.l @(8,r11),r{b}", "mov.l r{b},@(12,r11)", "mov.l @r10+,r{b}", "mov.l r{b},@-r9", "mov.b @r9,r{b}", "mov.w r{b},@r10"]
def op(mem=True):
    t = R.choice(ALU + (MEM if mem else [])) if R.random() < 0.8 else R.choice(ALU)
    a = R.randrange(0, 8); b = R.randrange(1, 8)
    return t.format(a=a, b=b, i=R.randrange(-100, 100))
nfun = 0
funs = []
def body(n, mem=True):
    for _ in range(n):
        emit(op(mem))
        if R.random() < 0.08: emit("nop")
cnt = 0
def blk():
    global cnt, nfun
    cnt += 1
    k = R.randrange(7)
    n = R.randrange(1, 9); c = R.randrange(3, 14)
    if R.random() < 0.3: emit(".align 2") if False else None
    for _ in range(R.randrange(0, 4)): emit("nop")
    if k == 0:                       # backward BF loop
        emit("mov #%d,r13" % c); label("L%d" % cnt); body(n); emit("dt r13"); emit("bf L%d" % cnt)
    elif k == 1:                     # backward BF/S loop, slot a random instruction
        emit("mov #%d,r13" % c); label("L%d" % cnt); body(n); emit("dt r13"); emit("bf/s L%d" % cnt); emit(op(False))
    elif k == 2:                     # forward skips inside a loop
        emit("mov #%d,r13" % c); label("L%d" % cnt); body(n)
        emit(R.choice(["cmp/eq r%d,r%d" % (R.randrange(8), R.randrange(8)), "cmp/pl r%d" % R.randrange(8), "tst r%d,r%d" % (R.randrange(8), R.randrange(8))]))
        emit(R.choice(["bt", "bf"]) + " S%d" % cnt); body(R.randrange(1, 4)); label("S%d" % cnt)
        body(R.randrange(0, 3)); emit("dt r13"); emit("bf L%d" % cnt)
    elif k == 3:                     # forward delayed skips
        emit("mov #%d,r13" % c); label("L%d" % cnt); body(n)
        emit(R.choice(["cmp/eq r%d,r%d" % (R.randrange(8), R.randrange(8)), "cmp/pl r%d" % R.randrange(8), "tst r%d,r%d" % (R.randrange(8), R.randrange(8))]))
        emit(R.choice(["bt/s", "bf/s"]) + " S%d" % cnt); emit(op(False)); body(R.randrange(1, 4)); label("S%d" % cnt)
        body(R.randrange(0, 3)); emit("dt r13"); emit("bf L%d" % cnt)
    elif k == 4:                     # BRA over code, in a loop
        emit("mov #%d,r13" % c); label("L%d" % cnt); body(n); emit("bra S%d" % cnt); emit(op(False)); body(R.randrange(1, 3)); label("S%d" % cnt)
        emit("dt r13"); emit("bf/s L%d" % cnt); emit(op(False))
    elif k == 5:                     # BSR + RTS leaf
        nfun += 1; f = "F%d" % nfun
        emit("mov #%d,r13" % c); label("L%d" % cnt); body(n, False); emit("bsr " + f); emit(op(False)); emit("dt r13"); emit("bf L%d" % cnt)
        funs.append((f, R.randrange(1, 5)))
    else:                            # two nested loops
        emit("mov #%d,r14" % R.randrange(2, 5)); label("O%d" % cnt)
        emit("mov #%d,r13" % c); label("L%d" % cnt); body(n); emit("dt r13"); emit(R.choice(["bf L%d" % cnt, "bf/s L%d" % cnt])); 
        if L[-1].strip().startswith("bf/s"): emit(op(False))
        body(R.randrange(0, 3)); emit("dt r14"); emit("bf O%d" % cnt)
L.append("\t.text\n\t.globl _start\n_start:")
emit("mov.l r15_init,r15")
for r in range(0, 15):
    if r in (8, 9, 10, 11, 15): continue
    emit("mov.l init%d,r%d" % (r, r))
for r in (8, 9, 10, 11): emit("mov.l pbase_l,r%d" % r)
emit("ldc r11,gbr"); emit("clrmac"); emit("sett"); emit("clrt")
emit("bra Linit"); emit("nop")
L.append("\t.align 2")
L.append("r15_init:   .long stack_top")
L.append("pbase_l:    .long buf + 2048")
for r in range(0, 15):
    if r in (8, 9, 10, 11, 15): continue
    L.append("init%d: .long 0x%08x" % (r, R.getrandbits(32)))
label("Linit")
for _ in range(nblocks): blk()
emit("bra Lend"); emit("nop")
for f, n in funs:
    label(f); body(n, False); emit("rts"); emit(op(False))
label("Lend")
L.append('#include "epilogue.inc"')
open(out, "w").write("\n".join(L) + "\n")
