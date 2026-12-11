#!/usr/bin/env python3
"""lc86asm.py <in.s> <out.bin> [--size N] [--list] : a small assembler for the LC86 (VMU CPU) instruction set, written from the public
instruction-set tables (docs/vmucore.md 2); it exists for this core's own test programs, and as the encoder of the random program generator (lc86_gen.py).

Syntax (one statement a line, ';' starts a comment):
    label:              a label (also 'name equ expr')
    .org expr           the next byte goes to address expr (the image is padded with 0x00, or --fill)
    .db expr, ...       bytes (strings in "" allowed)       .dw expr, ...   16-bit little endian words
    .ds n               n zero bytes
    op operands         the mnemonics of the LC86 manual: ld, st, mov, add, addc, sub, subc, and, or, xor, xch, inc, dec, push, pop, rol,
                        rolc, ror, rorc, ldc, ldf, stf, mul, div, nop, br, brf, bz, bnz, be, bne, dbnz, bp, bpc, bn, jmp, jmpf, call,
                        callf, callr, ret, reti, set1, clr1, not1
    operands            #imm  (immediate)      @R0..@R3 (indirect)      expr (direct: 0..0x1FF, or a label for branches)
    SFR names           acc psw b c trl trh sp pcon ie ip ext ocr t0con ... (see SFR below)
    Expressions         numbers (decimal, 0x.., $.., %..), symbols, + - * / & | ^ << >> ~ and ( )   low(x)  high(x)
"""
import re, sys

SFR = dict(acc=0x100, psw=0x101, b=0x102, c=0x103, trl=0x104, trh=0x105, sp=0x106, pcon=0x107, ie=0x108, ip=0x109, ext=0x10D, ocr=0x10E,
           t0con=0x110, t0prr=0x111, t0l=0x112, t0lr=0x113, t0h=0x114, t0hr=0x115, t1cnt=0x118, t1lc=0x11A, t1l=0x11B, t1lr=0x11B,
           t1hc=0x11C, t1h=0x11D, t1hr=0x11D, mcr=0x120, stad=0x122, cnr=0x123, tdr=0x124, xbnk=0x125, vccr=0x127,
           scon0=0x130, sbuf0=0x131, sbr=0x132, scon1=0x134, sbuf1=0x135, p1=0x144, p1ddr=0x145, p1fcr=0x146, p3=0x14C, p3ddr=0x14D,
           p3int=0x14E, fpr=0x154, p7=0x15C, i01cr=0x15D, i23cr=0x15E, isl=0x15F, vsel=0x163, vrmad1=0x164, vrmad2=0x165, vtrbf=0x166,
           vlreg=0x167, btcr=0x17F, xram=0x180)

# opcode tables: (mnemonic -> list of (operand pattern, encoder))
ALU = dict(add=0x80, addc=0x90, sub=0xA0, subc=0xB0, and_=0xE0, or_=0xD0, xor=0xF0)     # +1 #imm, +2/3 d9, +4..7 @Ri
LDST = dict(ld=0x00, st=0x10)                                                            # +2/3 d9, +4..7 @Ri
BIT = dict(set1=0xE8, clr1=0xC8, not1=0xA8)                                              # d9,b3 : op | d8<<4 | b3
BBIT = dict(bp=0x68, bpc=0x48, bn=0x88)                                                  # d9,b3,r8
ONE = dict(nop=0x00, mul=0x30, div=0x40, ret=0xA0, reti=0xB0, ror=0xC0, rorc=0xD0, rol=0xE0, rolc=0xF0, ldc=0xC1, ldf=0x50, stf=0x51)

class Err(Exception): pass

def tokens_expr(s, sym, pc, final):
    s = s.strip()
    def num(m):
        t = m.group(0)
        if t.startswith('$'): return str(int(t[1:], 16))
        if t.lower().startswith('0x'): return str(int(t, 16))
        if t.startswith('%'): return str(int(t[1:], 2))
        return t
    def name(m):
        t = m.group(0); k = t.lower()
        if t == '$': return str(pc)
        if k in ('low', 'high'): return k
        if t in sym: return str(sym[t])
        if k in SFR: return str(SFR[k])
        if final: raise Err('undefined symbol ' + t)
        return '0'
    e = re.sub(r'\$[0-9a-fA-F]+|0[xX][0-9a-fA-F]+|%[01]+', num, s)
    e = re.sub(r"(?<![\w'])[A-Za-z_.][\w.]*|\$(?![0-9a-fA-F])", name, e)
    e = e.replace('/', '//')
    try:
        return int(eval(e, {'__builtins__': {}}, {'low': lambda v: v & 255, 'high': lambda v: (v >> 8) & 255}))
    except Exception as ex:
        raise Err('bad expression %r (%s)' % (s, ex))

def split_ops(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '(': depth += 1
        if ch == ')': depth -= 1
        if ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out

def assemble(text, fill=0x00, size=0x10000):
    lines = []
    for ln, raw in enumerate(text.splitlines(), 1):
        l = raw.split(';')[0].strip()
        if l: lines.append((ln, l))
    sym = {}
    img = bytearray([fill]) * size
    for final in (False, True):
        pc = 0; hi = 0
        for ln, l in lines:
            try:
                m = re.match(r'^([A-Za-z_.][\w.]*)\s*:\s*(.*)$', l)
                if m: sym[m.group(1)] = pc; l = m.group(2).strip()
                m = re.match(r'^([A-Za-z_][\w.]*)\s+equ\s+(.*)$', l, re.I)
                if m: sym[m.group(1)] = tokens_expr(m.group(2), sym, pc, final); continue
                if not l: continue
                mn, _, rest = l.partition(' ')
                mn = mn.lower(); rest = rest.strip()
                ops = split_ops(rest)
                ev = lambda e: tokens_expr(e, sym, pc, final)
                out = []
                if mn == '.org': pc = ev(rest); continue
                if mn == '.ds': out = [0] * ev(rest)
                elif mn == '.db':
                    for o in ops:
                        if o.startswith('"'): out += list(o.strip('"').encode())
                        else: out.append(ev(o) & 255)
                elif mn == '.dw':
                    for o in ops: v = ev(o); out += [v & 255, (v >> 8) & 255]
                else: out = encode(mn, ops, ev, pc, final)
                if final:
                    if pc + len(out) > size: raise Err('beyond the image')
                    img[pc:pc + len(out)] = bytes(out)
                pc += len(out); hi = max(hi, pc)
            except Err as e:
                raise SystemExit('%d: %s: %s' % (ln, l, e))
    return bytes(img), hi, sym

def is_ind(o): return re.match(r'^@r[0-3]$', o, re.I)
def is_imm(o): return o.startswith('#')
def d9(v):
    if not 0 <= v <= 0x1FF: raise Err('direct address out of range %#x' % v)
    return v
def r8(target, pc, ln, final):
    d = target - (pc + ln)
    if final and not -128 <= d <= 127: raise Err('branch out of range (%d)' % d)
    return d & 255

def encode(mn, ops, ev, pc, final):
    mn = mn.lower().rstrip('.')
    if mn in ('and', 'or'): mn += '_'
    if mn in ONE and not ops: return [ONE[mn]]
    if mn in ALU:
        o = ops[0]; b = ALU[mn]
        if is_imm(o): return [b | 1, ev(o[1:]) & 255]
        if is_ind(o): return [b | 4 | int(o[2])]
        v = d9(ev(o)); return [b | 2 | (v >> 8), v & 255]
    if mn in ('ld', 'st', 'xch', 'inc', 'dec', 'push', 'pop'):
        base = dict(ld=0x00, st=0x10, xch=0xC0, inc=0x60, dec=0x70, push=0x60, pop=0x70)[mn]
        o = ops[0]
        if is_ind(o):
            if mn in ('push', 'pop'): raise Err('no indirect form')
            return [base | 4 | int(o[2])]
        v = d9(ev(o))
        if mn in ('inc', 'dec'): return [base | 2 | (v >> 8), v & 255]
        if mn in ('push', 'pop'): return [base | (v >> 8), v & 255]
        return [base | 2 | (v >> 8), v & 255]
    if mn == 'mov':
        i = ev(ops[0][1:]) & 255
        if is_ind(ops[1]): return [0x24 | int(ops[1][2]), i]
        v = d9(ev(ops[1])); return [0x22 | (v >> 8), v & 255, i]
    if mn in BIT:
        v = d9(ev(ops[0])); b = ev(ops[1]) & 7
        return [BIT[mn] | (v >> 8) << 4 | b, v & 255]
    if mn in BBIT:
        v = d9(ev(ops[0])); b = ev(ops[1]) & 7
        return [BBIT[mn] | (v >> 8) << 4 | b, v & 255, r8(ev(ops[2]), pc, 3, final)]
    if mn in ('br', 'bz', 'bnz'):
        return [dict(br=0x01, bz=0x80, bnz=0x90)[mn], r8(ev(ops[0]), pc, 2, final)]
    if mn in ('brf', 'callr'):
        d = (ev(ops[0]) - (pc + 3) + 1) & 0xFFFF           # target = (address of the next instruction) - 1 + offset
        return [0x11 if mn == 'brf' else 0x10, d & 255, d >> 8]
    if mn in ('jmpf', 'callf'):
        t = ev(ops[0]); return [0x21 if mn == 'jmpf' else 0x20, t >> 8, t & 255]
    if mn in ('jmp', 'call'):
        t = ev(ops[0]); 
        if final and (t >> 12) != ((pc + 2) >> 12): raise Err('target outside the 4 KB page')
        return [(0x28 if mn == 'jmp' else 0x08) | ((t >> 8) & 7) | ((t >> 11 & 1) << 4), t & 255]
    if mn in ('be', 'bne'):
        b = dict(be=0x30, bne=0x40)[mn]
        if is_ind(ops[0]): return [b | 4 | int(ops[0][2]), ev(ops[1][1:]) & 255, r8(ev(ops[2]), pc, 3, final)]
        if is_imm(ops[0]): return [b | 1, ev(ops[0][1:]) & 255, r8(ev(ops[1]), pc, 3, final)]
        v = d9(ev(ops[0])); return [b | 2 | (v >> 8), v & 255, r8(ev(ops[1]), pc, 3, final)]
    if mn == 'dbnz':
        if is_ind(ops[0]): return [0x54 | int(ops[0][2]), r8(ev(ops[1]), pc, 2, final)]
        v = d9(ev(ops[0])); return [0x52 | (v >> 8), v & 255, r8(ev(ops[1]), pc, 3, final)]
    raise Err('unknown mnemonic or operands: %s %s' % (mn, ','.join(ops)))

if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) < 2: raise SystemExit(__doc__)
    size = 0x10000; fill = 0
    if '--size' in a: i = a.index('--size'); size = int(a[i + 1], 0); del a[i:i + 2]
    if '--fill' in a: i = a.index('--fill'); fill = int(a[i + 1], 0); del a[i:i + 2]
    img, hi, sym = assemble(open(a[0]).read(), fill, size)
    open(a[1], 'wb').write(img)
    print('%s: %d bytes used, image %d bytes' % (a[1], hi, len(img)))
