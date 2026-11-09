#!/usr/bin/env python3
"""Golden model of the SH-4 FPU's single-precision operations, from the SH7750 programming manual (section 6 and the
instruction descriptions of 10.26-10.47), with exact rational arithmetic.

Conventions (docs/fpu.md):
  * qNaN result 0x7FBFFFFF; sNaN = fraction MSB set.
  * DN = 1: denormal inputs are zeros (sign kept); DN = 0: a denormal input to an arithmetic instruction is an
    FPU error (E cause, destination unchanged).
  * Results below 2^-126 (after rounding to 24 bits with unbounded exponent) are flushed to a zero of the same sign
    (U and I set), in both DN modes.
  * RM 0 = nearest-even, 1 = toward zero.  Overflow: infinity (RN) or the largest normal (RZ), O and I set.
Flags returned as a string of the letters that are set among E V Z O U I.
"""
from fractions import Fraction
import math

QNAN = 0x7FBFFFFF
def cls(x, dn):
    e = (x >> 23) & 0xFF; f = x & 0x7FFFFF; s = x >> 31
    if e == 255: return ('snan' if f & 0x400000 else 'qnan') if f else 'inf'
    if e == 0:
        if f == 0: return 'zero'
        return 'zero' if dn else 'denorm'
    return 'norm'
def val(x):
    s = -1 if x >> 31 else 1
    e = (x >> 23) & 0xFF; f = x & 0x7FFFFF
    if e == 0: return s * Fraction(f, 1 << 149)
    return s * Fraction((1 << 23) | f, 1 << 23) * (Fraction(2) ** (e - 127))
def inf(s): return (s << 31) | 0x7F800000
def zero(s): return s << 31

def round_exact(v, rm):
    """Round a nonzero Fraction to a float32 pattern. Returns (bits, flags)."""
    s = 1 if v < 0 else 0
    a = abs(v)
    # exponent: a = m * 2^E with 1 <= m < 2
    E = a.numerator.bit_length() - a.denominator.bit_length()
    if Fraction(2) ** E > a: E -= 1
    if Fraction(2) ** (E + 1) <= a: E += 1
    scale = Fraction(2) ** (E - 23)
    q = a / scale                       # in [2^23, 2^24)
    fl = math.floor(q); rem = q - fl
    inexact = rem != 0
    if rm == 0:
        if rem > Fraction(1, 2) or (rem == Fraction(1, 2) and (fl & 1)): fl += 1
    if fl == (1 << 24): fl >>= 1; E += 1
    flags = ''
    if inexact: flags += 'I'
    if E < -126:                          # tiny: flush
        return zero(s), 'UI'
    if E > 127:
        flags += 'OI' if 'I' not in flags else 'O'
        return (inf(s) if rm == 0 else (s << 31) | 0x7F7FFFFF), flags
    return (s << 31) | ((E + 127) << 23) | (fl & 0x7FFFFF), flags
def fl_norm(flags): return ''.join(sorted(set(flags)))

def _nan_check(ops, dn):
    """returns (kind, ...) for the common NaN / denormal prechecks"""
    cs = [cls(x, dn) for x in ops]
    if 'snan' in cs: return ('res', QNAN, 'V')
    if 'qnan' in cs: return ('res', QNAN, '')
    if 'denorm' in cs: return ('E',)
    return None

def addsub(a, b, sub, rm, dn):
    """a = FRn, b = FRm: FRn +/- FRm"""
    pre = _nan_check([a, b], dn)
    if pre: return pre
    ca, cb = cls(a, dn), cls(b, dn)
    sa, sb = a >> 31, (b >> 31) ^ (1 if sub else 0)
    if ca == 'inf' and cb == 'inf': return ('res', inf(sa), '') if sa == sb else ('res', QNAN, 'V')
    if ca == 'inf': return ('res', inf(sa), '')
    if cb == 'inf': return ('res', inf(sb), '')
    if ca == 'zero' and cb == 'zero': return ('res', zero(sa & sb), '')
    va = Fraction(0) if ca == 'zero' else val(a)
    vb = Fraction(0) if cb == 'zero' else val(b) * (-1 if sub else 1)
    r = va + vb
    if cb == 'zero': return ('res', a if ca != 'zero' else zero(sa), '')       # x + 0 = x (a is normal here)
    if ca == 'zero': return ('res', (b ^ (0x80000000 if sub else 0)), '')
    if r == 0: return ('res', 0, '')
    bits, fl = round_exact(r, rm)
    return ('res', bits, fl_norm(fl))

def fmul(a, b, rm, dn):
    pre = _nan_check([a, b], dn)
    if pre: return pre
    ca, cb = cls(a, dn), cls(b, dn)
    s = (a >> 31) ^ (b >> 31)
    if (ca == 'inf' and cb == 'zero') or (ca == 'zero' and cb == 'inf'): return ('res', QNAN, 'V')
    if ca == 'inf' or cb == 'inf': return ('res', inf(s), '')
    if ca == 'zero' or cb == 'zero': return ('res', zero(s), '')
    bits, fl = round_exact(val(a) * val(b), rm)
    return ('res', bits, fl_norm(fl))

def fmac(f0, fm, fn, rm, dn):
    """FR0 * FRm + FRn with a single rounding"""
    pre = _nan_check([f0, fm, fn], dn)
    if pre: return pre
    c0, cm, cn = cls(f0, dn), cls(fm, dn), cls(fn, dn)
    sp = (f0 >> 31) ^ (fm >> 31); sn = fn >> 31
    if (c0 == 'inf' and cm == 'zero') or (c0 == 'zero' and cm == 'inf'): return ('res', QNAN, 'V')
    pinf = c0 == 'inf' or cm == 'inf'
    if pinf and cn == 'inf': return ('res', inf(sn), '') if sp == sn else ('res', QNAN, 'V')
    if pinf: return ('res', inf(sp), '')
    if cn == 'inf': return ('res', inf(sn), '')
    pz = c0 == 'zero' or cm == 'zero'
    if pz and cn == 'zero': return ('res', zero(sp & sn), '')
    if pz: return ('res', fn, '')
    p = val(f0) * val(fm)
    r = p + (Fraction(0) if cn == 'zero' else val(fn))
    if r == 0: return ('res', 0, '')
    bits, fl = round_exact(r, rm)
    return ('res', bits, fl_norm(fl))

def fdiv(n, m, rm, dn):
    """FRn / FRm"""
    pre = _nan_check([n, m], dn)
    if pre: return pre
    cn, cm = cls(n, dn), cls(m, dn)
    s = (n >> 31) ^ (m >> 31)
    if (cn == 'zero' and cm == 'zero') or (cn == 'inf' and cm == 'inf'): return ('res', QNAN, 'V')
    if cn == 'inf': return ('res', inf(s), '')
    if cm == 'inf': return ('res', zero(s), '')
    if cm == 'zero': return ('res', inf(s), 'Z')
    if cn == 'zero': return ('res', zero(s), '')
    bits, fl = round_exact(val(n) / val(m), rm)
    return ('res', bits, fl_norm(fl))

def fsqrt(n, rm, dn):
    pre = _nan_check([n], dn)
    if pre: return pre
    c = cls(n, dn); s = n >> 31
    if c == 'zero': return ('res', n if (n & 0x7FFFFFFF) == 0 else zero(s), '')
    if s: return ('res', QNAN, 'V')
    if c == 'inf': return ('res', n, '')
    v = val(n)
    # exact square root as a rational is not available: bracket with integers
    E = 0
    num = v.numerator * (1 << 200) // v.denominator    # v * 2^200 floor
    # sqrt(v) = sqrt(num / 2^200)
    r = math.isqrt(num * (1 << 200))                    # floor(sqrt(v) * 2^200) when num*2^200 = v*2^400
    exact = (r * r == num * (1 << 200)) and (num * (1 << 200) == v.numerator * (1 << 400) // v.denominator) and (v.numerator * (1 << 400)) % v.denominator == 0
    approx = Fraction(r, 1 << 200)
    # make a value strictly between floor and next so that rounding sees "inexact" correctly
    if not exact: approx = approx + Fraction(1, 1 << 201)
    bits, fl = round_exact(approx, rm)
    if not exact: fl = fl + 'I' if 'I' not in fl else fl
    return ('res', bits, fl_norm(fl))

def float_(i, rm):
    i = i - (1 << 32) if i & 0x80000000 else i
    if i == 0: return ('res', 0, '')
    bits, fl = round_exact(Fraction(i), rm)
    return ('res', bits, fl_norm(fl))

def ftrc(x, dn):
    """returns result, flags ('V' when out of range / NaN / inf)"""
    s = x >> 31; mag = x & 0x7FFFFFFF
    if s == 0:
        if mag > 0x7F800000: return ('res', 0x80000000, 'V')       # NaN
        if mag > 0x4EFFFFFF: return ('res', 0x7FFFFFFF, 'V')       # out of range, +inf
    else:
        if mag > 0x4F000000: return ('res', 0x80000000, 'V')
    c = cls(x, 1)
    if c == 'zero' or mag < 0x3F800000 and (mag >> 23) == 0 or (mag >> 23) < 127: return ('res', 0, '')
    v = int(val(x))                                            # truncation toward zero
    return ('res', v & 0xFFFFFFFF, '')

def fcmp(a, b, gt):
    """FRn ? FRm, a = FRn, b = FRm.  returns (T, flags)"""
    ca, cb = cls(a, 0), cls(b, 0)       # (denormals compared by value)
    if 'snan' in (ca, cb): return (0, 'V')
    if 'qnan' in (ca, cb): return (0, '')
    # numeric (with +0 == -0)
    va = val(a) if ca != 'inf' else None
    def key(x, c):
        if c == 'inf': return math.inf if not (x >> 31) else -math.inf
        return val(x)
    ka, kb = key(a, ca), key(b, cb)
    return (1 if (ka > kb if gt else ka == kb) else 0, '')


def dot_special(xs, ys, dn):
    """special cases of FIPR/FTRV rows: ('res', bits, flags) or ('E',) or None when the datapath applies"""
    ks = [cls(v, dn) for v in xs + ys]
    if 'snan' in ks: return ('res', QNAN, 'V')
    if 'qnan' in ks: return ('res', QNAN, '')
    if 'denorm' in ks: return ('E',)
    pinf = ninf = False; allz = True; zs = True
    for x, y in zip(xs, ys):
        cx, cy = cls(x, dn), cls(y, dn); s = (x >> 31) ^ (y >> 31)
        if (cx == 'inf' and cy == 'zero') or (cx == 'zero' and cy == 'inf'): return ('res', QNAN, 'V')
        isinf = cx == 'inf' or cy == 'inf'; isz = cx == 'zero' or cy == 'zero'
        if isinf and not s: pinf = True
        if isinf and s: ninf = True
        if not isz: allz = False
        if isz and not s: zs = False
    if pinf and ninf: return ('res', QNAN, 'V')
    if pinf: return ('res', 0x7F800000, '')
    if ninf: return ('res', 0xFF800000, '')
    if allz: return ('res', zero(1 if zs else 0), '')
    return None

def dot_model(xs, ys, rm, dn):
    """bit-exact model of the RTL algorithm (sh4_fpu_dot): the unnormalised products aligned to the largest product
    exponent in a 52-bit window (bit 50 = the weight of bit 46 of the largest product), summed, rounded once"""
    sp = dot_special(xs, ys, dn)
    if sp: return sp
    terms = []
    for x, y in zip(xs, ys):
        cx, cy = cls(x, dn), cls(y, dn)
        if cx == 'zero' or cy == 'zero': continue
        mx = (1 << 23) | (x & 0x7FFFFF); my = (1 << 23) | (y & 0x7FFFFF)
        pm = mx * my; e = ((x >> 23) & 255) + ((y >> 23) & 255) - 127
        terms.append((pm, e, (x >> 31) ^ (y >> 31)))
    emax = max(t[1] for t in terms)
    tot = 0
    for pm, e, s in terms:
        sh = emax - e
        al = (pm << 4) >> sh
        tot += -al if s else al
    if tot == 0: return ('res', 0, 'I')
    s = 1 if tot < 0 else 0; mg = abs(tot)
    q = mg.bit_length() - 1                 # leading one position
    ex = emax + q - 50
    # mantissa: 24 bits from q down, guard, sticky
    if q >= 23:
        m24 = mg >> (q - 23); rest = mg & ((1 << (q - 23)) - 1); nb = q - 23
        guard = (rest >> (nb - 1)) & 1 if nb else 0; sticky = 1 if (nb and (rest & ((1 << (nb - 1)) - 1))) else 0
    else:
        m24 = mg << (23 - q); guard = 0; sticky = 0
    up = (rm == 0) and guard and (sticky or (m24 & 1))
    m24 += 1 if up else 0
    if m24 >> 24: m24 >>= 1; ex += 1
    fl = 'I'
    if ex <= 0: return ('res', zero(s), 'UI')
    if ex >= 255: return ('res', inf(s) if rm == 0 else (s << 31) | 0x7F7FFFFF, 'OI')
    return ('res', (s << 31) | (ex << 23) | (m24 & 0x7FFFFF), 'I')

def chain_model(xs, ys, rm, dn):
    """bit-exact model of the serial inner product on the FMA unit (FIPR_SER = 1): sum = ((p0 + p1) + p2) + p3, every
    partial sum exact up to a 53-bit window with a sticky bit, then truncated to 48 bits; only the last one is rounded"""
    sp = dot_special(xs, ys, dn)
    if sp: return sp
    acc = None                                   # (mantissa 48 bits with the leading one at bit 47, exponent, sign, zero)
    for k in range(4):
        x, y = xs[k], ys[k]
        pz = cls(x, dn) == 'zero' or cls(y, dn) == 'zero'
        sp_ = (x >> 31) ^ (y >> 31)
        pm = ((1 << 23) | (x & 0x7FFFFF)) * ((1 << 23) | (y & 0x7FFFFF))
        ep = ((x >> 23) & 255) + ((y >> 23) & 255) - 127
        if pm >> 47: ep += 1
        else: pm <<= 1
        if acc is None: cn, ec, sc, cz = 0, 0, 0, True
        else: cn, ec, sc, cz = acc
        sw = pz or (not cz and (ec > ep or (ec == ep and cn > pm)))
        if pz and cz: lo, so, el, sl = 0, 0, ec, sc
        elif sw: lo, so, el, sl, d = cn, 0 if pz else pm, ec, sc, ec - ep
        else: lo, so, el, sl, d = pm, 0 if cz else cn, ep, sp_, ep - ec
        s52 = so << 4
        if so:
            d = min(d, 63)
            ssh = s52 >> d; stk = 1 if s52 & ((1 << d) - 1) else 0
            ss = ssh | stk
        else: ss = 0
        ll = lo << 4
        sm = ll - ss if (sp_ ^ sc) else ll + ss
        if sm == 0: nm, ex, z = 0, el, True
        else:
            lz = 53 - sm.bit_length(); nm = sm << lz; ex = el + 1 - lz; z = False
        if k < 3: acc = (nm >> 5, ex, sl, z)
    if z: return ('res', 0, 'I')
    m24 = nm >> 29; guard = (nm >> 28) & 1; sticky = 1 if nm & ((1 << 28) - 1) else 0
    if rm == 0 and guard and (sticky or (m24 & 1)): m24 += 1
    if m24 >> 24: m24 >>= 1; ex += 1
    if ex <= 0: return ('res', zero(sl), 'UI')
    if ex >= 255: return ('res', inf(sl) if rm == 0 else (sl << 31) | 0x7F7FFFFF, 'OI')
    return ('res', (sl << 31) | (ex << 23) | (m24 & 0x7FFFFF), 'I')

def dot_exact_bound(xs, ys, got_bits, dn=1):
    """True when got_bits is within the SH7750 manual's maximum error of the exact inner product"""
    v = lambda x: Fraction(0) if cls(x, dn) == 'zero' else val(x)
    ex = sum(v(x) * v(y) for x, y in zip(xs, ys))
    g = val(got_bits)
    mx = max(abs(v(x) * v(y)) for x, y in zip(xs, ys))
    bound = mx * Fraction(1, 1 << 23) + max(abs(ex) * Fraction(1, 1 << 23), Fraction(1, 1 << 149))
    return abs(g - ex) <= bound
