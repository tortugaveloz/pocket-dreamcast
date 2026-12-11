#!/usr/bin/env python3
"""The tile accelerator's micro-program (rtl/gpu/gpu_ta.sv, docs/gpu.md 5f) -> rtl/gpu/gpu_ta_pkg.sv.

One micro-operation is issued a clock; its result reaches the scratch RAM DEP clocks later, so an operation that reads
a result must be at least DEP slots after the one that writes it: this script checks it inside every program.
Usage: tools/gen_ta_ucode.py > rtl/gpu/gpu_ta_pkg.sv
"""
import sys

DEP = 9
# ---- scratch RAM addresses (symbolic, 7 bits)
X, Y, Z, U, V, BASE, OFF, ZB = range(8)
def R(role, f): return role * 8 + f            # by role (0 oldest .. 2 newest vertex of the triangle; 3: the incoming vertex)
def P(i): return 32 + i                        # parameter word i
def S(slot, f): return 96 + slot * 8 + f       # by vertex slot
TN = ['DM', 'RR', 'N1', 'N2', 'NX', 'NY', 'Q1', 'Q2', 'A1', 'B1', 'A2', 'B2', 'C1', 'C2', 'DZX', 'DZY', 'I', 'FB', 'FO', 'SB', 'SO', 'QX', 'QY']
T = {n: 64 + i for i, n in enumerate(TN)}

KIND = dict(NOP=0, OP=1, WAIT=2, EMIT=3, CHK=4)
AM = dict(INT=0, FLT=1, FLTZ=2, FHI=3, FLO=4, BYTE=5, CEN=6)
CM = dict(INT=0, ONE=1, FOUR=2, W25=3)
ACC = dict(LOAD=0, ADD=1, SUB=2, ABS=3)
POST = dict(NONE=0, NORM=1, FIX=2, FIXC=3, LOG=4, CREG=5, DIV=6, KFIN=7)
FX = dict(XY=0, U=1, V=2, COL=3, INT=4, B8=5, RAW=6, ZB=7, DZ=8, AB=9, C=10, ZD=11, UD=12)
SP = dict(NONE=0, CAPA=1, CAPB=2, CAPC=3, EZ=4, SWAP=5)
COND = dict(ALWAYS=0, NOT_T2=1, SPR1=2)
FIELDS = [('kind', 3), ('last', 1), ('lastc', 1), ('a', 7), ('b', 7), ('c', 7), ('d', 7), ('ben', 1), ('den', 1), ('am', 3), ('cm', 2),
          ('acc', 2), ('post', 3), ('fx', 4), ('w', 7), ('lane', 2), ('sp', 3), ('box', 1), ('cond', 2)]
WIDTH = sum(n for _, n in FIELDS)

rom = []        # dicts
entries = {}
errors = []

def emit(**f):
    u = {k: 0 for k, _ in FIELDS}
    u.update(f)
    rom.append(u)

class Prog:
    def __init__(self, name):
        self.name = name; self.slot = 0; self.wr = {}; entries[name] = len(rom)
    def op(self, a=None, b=None, c=None, d=None, am='INT', cm='INT', acc='LOAD', post='NONE', fx='XY', w=None, lane=0,
           sp='NONE', box=0, cond='ALWAYS', last=0, lastc=0, kind='OP'):
        for r in (a, b, c, d):
            if r is not None and r in self.wr and self.slot - self.wr[r] < DEP:
                errors.append(f'{self.name}: slot {self.slot} reads {r} written at slot {self.wr[r]}')
        if w is not None and post in ('NORM', 'FIX', 'CREG', 'DIV'): self.wr[w] = self.slot
        emit(kind=KIND[kind], last=last, lastc=lastc, a=a or 0, b=b or 0, c=c or 0, d=d or 0, ben=int(b is not None),
             den=int(d is not None), am=AM[am], cm=CM[cm], acc=ACC[acc], post=POST[post], fx=FX[fx] if isinstance(fx, str) else fx,
             w=w or 0, lane=lane, sp=SP[sp], box=box, cond=COND[cond])
        self.slot += 1
    def until(self, slot):                      # idle so that the next operation is at this slot
        n = slot - self.slot
        assert n >= 0, (self.name, self.slot, slot)
        if n == 0: return
        emit(kind=KIND['WAIT'], a=n - 1)        # the WAIT itself is a slot
        self.slot = slot
    def end(self): rom[-1]['last'] = 1

def f2i(p, src, fx, dst, am='FLT'): p.op(a=src, am=am, cm='ONE', post='FIX', fx=fx, w=dst)

p = Prog('XY'); f2i(p, P(1), 'XY', R(3, X)); f2i(p, P(2), 'XY', R(3, Y)); p.end()
p = Prog('UVF'); f2i(p, P(4), 'U', R(3, U)); f2i(p, P(5), 'V', R(3, V)); p.end()
p = Prog('UV16'); f2i(p, P(4), 'U', R(3, U), 'FHI'); f2i(p, P(4), 'V', R(3, V), 'FLO'); p.end()

def colf(name, i, dst):                         # four floats A R G B -> a packed colour
    p = Prog(name)
    for k in range(4): p.op(a=P(i + k), am='FLT', cm='ONE', post='FIXC', fx='COL', lane=3 - k)
    p.op(post='CREG', w=dst); p.end()
colf('COLF_NT', 4, R(3, BASE)); colf('COLF_T', 8, R(3, BASE)); colf('OFFF_T', 12, R(3, OFF))
colf('FACE4', 4, T['FB']); colf('FACE8', 8, T['FB']); colf('FACEO', 12, T['FO'])

def inten(name, word, face, dst):               # the face colour times the vertex's intensity; alpha is the face's
    p = Prog(name)
    f2i(p, P(word), 'INT', T['I'])
    p.op(a=face, am='BYTE', lane=3, cm='ONE', post='FIXC', fx='RAW')
    p.until(DEP)
    for k in range(3): p.op(a=face, am='BYTE', lane=k, c=T['I'], post='FIXC', fx='B8')
    p.op(post='CREG', w=dst); p.end()
inten('INT6', 6, T['FB'], R(3, BASE)); inten('INT4', 4, T['FB'], R(3, BASE)); inten('INTO', 7, T['FO'], R(3, OFF))

p = Prog('SPRXY')
for k in range(4): f2i(p, P(1 + 3 * k), 'XY', S(k, X)); f2i(p, P(2 + 3 * k), 'XY', S(k, Y))
p.end()
p = Prog('SPRUV')
for k in range(3): f2i(p, P(13 + k), 'U', S(k, U), 'FHI'); f2i(p, P(13 + k), 'V', S(k, V), 'FLO')
p.until(4 + DEP)                                # the fourth corner: A + C - B
for f in (U, V):
    p.op(a=S(0, f), b=S(1, f), cm='ONE')
    p.op(a=S(2, f), cm='ONE', acc='ADD', post='FIX', fx='UD', w=S(3, f))
p.end()
p = Prog('MVXY')
for k in range(3): f2i(p, P(1 + 3 * k), 'XY', S(k, X)); f2i(p, P(2 + 3 * k), 'XY', S(k, Y))
p.end()

# ---- a triangle. Roles 1 and 2 are exchanged from slot 6 on when the determinant is negative.
def tri(name, dv):
    p = Prog(name)
    p.op(a=R(1, X), b=R(0, X), c=R(2, Y), d=R(0, Y), sp='CAPA')                                  # 0
    p.op(a=R(1, Y), b=R(0, Y), c=R(2, X), d=R(0, X), acc='SUB', sp='CAPB')                       # 1
    p.op(acc='ABS', post='NORM', w=T['DM'], sp='SWAP')                                           # 2  |d|; the divider starts
    p.op(a=R(2, X), b=R(1, X), c=R(2, Y), d=R(1, Y), sp='CAPC')                                  # 3
    p.op(a=R(0, Z), b=R(1, Z), c=R(2, Z), sp='EZ', cond='NOT_T2'); rom[-1]['ben'] = 0            # 4  the block exponent
    p.until(6)
    for k in range(3):                                                                           # 6..8 block-fixed 1/w; the box
        p.op(a=R(k, Z), am='FLTZ', cm='FOUR', c=R(k, X), d=R(k, Y), post='FIX', fx='ZB', w=R(k, ZB), box=1,
             cond='NOT_T2' if k else 'ALWAYS'); rom[-1]['den'] = 0
    p.op(a=R(0, X), am='CEN', c=R(2, Y), d=R(0, Y))                                              # 9
    p.op(a=R(0, Y), am='CEN', c=R(2, X), d=R(0, X), acc='SUB', post='NORM', w=T['N1'])
    p.op(a=R(0, Y), am='CEN', c=R(1, X), d=R(0, X))
    p.op(a=R(0, X), am='CEN', c=R(1, Y), d=R(0, Y), acc='SUB', post='NORM', w=T['N2'])           # 12
    p.until(14); p.op(kind='CHK', lane=0)           # nothing to draw: stop (a sprite's first half goes on to slot 22)
    def div():                                      # the reciprocal of |d| is ready at this operation's write (the divider's last step is before its stage 7)
        p.until(dv); p.op(post='DIV', w=T['RR'])
    if dv < 8 + DEP: div()
    p.until(8 + DEP)                                # 17
    p.op(a=R(1, ZB), b=R(0, ZB), c=R(2, Y), d=R(0, Y))
    p.op(a=R(2, ZB), b=R(0, ZB), c=R(1, Y), d=R(0, Y), acc='SUB', post='NORM', w=T['NX'])
    p.op(a=R(2, ZB), b=R(0, ZB), c=R(1, X), d=R(0, X))
    p.op(a=R(1, ZB), b=R(0, ZB), c=R(2, X), d=R(0, X), acc='SUB', post='NORM', w=T['NY'])        # 20
    p.op(a=S(0, ZB), b=S(1, ZB), cm='ONE', cond='SPR1')                                          # the sprite's fourth corner
    p.op(a=S(2, ZB), cm='ONE', acc='ADD', post='FIX', fx='ZD', w=S(3, ZB), cond='SPR1')          # 22
    p.op(kind='CHK', lane=1)
    if dv >= 8 + DEP: div()
    q = dv + DEP
    p.until(q)
    p.op(a=R(1, ZB), c=T['RR'], post='NORM', w=T['Q1'])
    p.op(a=R(2, ZB), c=T['RR'], post='NORM', w=T['Q2'])
    p.until(max(q + 2, 18 + DEP))                   # (NX: slot 18)
    p.op(a=T['NX'], c=T['RR'], post='FIX', fx='DZ', w=T['DZX'])
    p.until(max(q + 3, 20 + DEP))                   # (NY: slot 20)
    p.op(a=T['NY'], c=T['RR'], post='FIX', fx='DZ', w=T['DZY'])
    p.op(a=T['NX'], c=T['RR'], post='FIX', fx='AB', w=T['QX'])      # the gradient of 1/w in the scale of A, B (the level constant's other two vertices)
    p.op(a=T['NY'], c=T['RR'], post='FIX', fx='AB', w=T['QY'])
    a0 = max(q + DEP, p.slot)
    p.until(a0)
    p.op(a=R(2, Y), b=R(0, Y), c=T['Q1'], post='FIX', fx='AB', w=T['A1'])
    p.op(a=R(0, Y), b=R(1, Y), c=T['Q2'], post='FIX', fx='AB', w=T['A2'])
    p.op(a=R(0, X), b=R(2, X), c=T['Q1'], post='FIX', fx='AB', w=T['B1'])
    p.op(a=R(1, X), b=R(0, X), c=T['Q2'], post='FIX', fx='AB', w=T['B2'])
    p.op(a=T['N1'], c=T['Q1'], post='FIX', fx='C', w=T['C1'])
    p.op(a=T['N2'], c=T['Q2'], post='FIX', fx='C', w=T['C2'])
    p.op(post='KFIN', lastc=1)                      # without a texture this is all
    p.until(a0 + DEP)                               # the mip level's constants (A1, A2, B1, B2, QX, QY in the order they are read)
    # The level's constant is the derivative of the texel coordinate at a vertex, scaled to the vertex's 1/w (docs/sa2-ground.md): at vertex 0
    # it is A1 dU1 + A2 dU2 (and the same for B, V); at vertex i it is that less Q dU_i (Q the gradient of 1/w), which the accumulator
    # gets by one more operation for vertex 1 and another for vertex 2. The three vertices' maxima are lm0 .. lm2 (the lane of the LOG), the
    # level constant is the smallest of the three (KFIN).
    for f in (U, V):
        for (a1, a2, qq) in ((T['A1'], T['A2'], T['QX']), (T['B1'], T['B2'], T['QY'])):
            p.op(a=a1, c=R(1, f), d=R(0, f), cm='W25')
            p.op(a=a2, c=R(2, f), d=R(0, f), cm='W25', acc='ADD', post='LOG', lane=0)
            p.op(a=qq, c=R(1, f), d=R(0, f), cm='W25', acc='SUB', post='LOG', lane=1)
            p.op(a=qq, c=R(1, f), d=R(2, f), cm='W25', acc='ADD', post='LOG', lane=2)
    p.op(post='KFIN'); p.end()
# (TRI4: the program for a divider with two bits a clock, 13 clocks sooner: the divider has one, so it is not entered)
tri('TRI', 29); tri('TRI4', 16)

# ---- the record's beats (fx = the beat)
p = Prog('EMIT')
E = lambda n, **k: p.op(kind='EMIT', fx=n, **k)
E(0, a=R(0, X), b=R(0, Y), c=R(1, X), d=R(1, Y))
E(1, a=R(1, Y), b=R(2, X), c=R(2, Y))
E(2, a=R(0, ZB), b=T['DZX'])
E(3, a=T['DZX'], b=T['DZY'], lastc=1)           # a modifier volume's record ends here
E(4)
E(5, a=T['C1'], b=T['A1'], c=R(0, X))
E(6, a=T['B1'], b=T['C2'], d=R(0, Y))
E(7, a=T['A2'], b=T['B2'], c=R(0, X), d=R(0, Y))
E(8, a=R(0, U), b=R(1, U))
E(9, a=R(0, U), b=R(2, U), c=R(0, V))
E(10, a=R(0, V), b=R(1, V), c=R(2, V), d=R(0, V))
E(11, a=R(0, BASE), b=R(0, OFF))
E(12, a=R(0, BASE), b=R(1, BASE))
E(13, a=R(0, BASE), b=R(2, BASE))
E(14, a=R(0, OFF), b=R(1, OFF))
E(15, a=R(0, OFF), b=R(2, OFF))
p.end()

if errors:
    print('\n'.join(errors), file=sys.stderr); sys.exit(1)
o = ['// generated by tools/gen_ta_ucode.py -- do not edit', f'localparam int TA_DEP = {DEP};', f'localparam int UW = {WIDTH};',
     'typedef struct packed {']
o += [f'    logic [{n - 1}:0] {k};' if n > 1 else f'    logic {k};' for k, n in FIELDS]
o += ['} uop_t;']
for grp, pre in ((KIND, 'UK'), (AM, 'AM'), (CM, 'CM'), (ACC, 'AC'), (POST, 'PO'), (FX, 'FX'), (SP, 'SP'), (COND, 'CO')):
    o += [f'localparam int {pre}_{k} = {v};' for k, v in grp.items()]
o += [f'localparam logic [7:0] PG_{k} = 8\'d{v};' for k, v in entries.items()]
o += [f'localparam logic [6:0] SR_{k} = 7\'d{v};' for k, v in T.items()]
o += ['function automatic logic [UW-1:0] ta_rom(input logic [7:0] pc);', '    case (pc)']
for i, u in enumerate(rom):
    v = 0
    for k, n in FIELDS:
        assert 0 <= u[k] < (1 << n), (k, u[k])
        v = (v << n) | u[k]
    o.append(f"        8'd{i}: ta_rom = {WIDTH}'h{v:x};")
o += ["        default: ta_rom = '0;", '    endcase', 'endfunction']
print('package gpu_ta_pkg;\n' + '\n'.join(o) + '\nendpackage')
print(f'{len(rom)} micro-operations, {WIDTH} bits', file=sys.stderr)
