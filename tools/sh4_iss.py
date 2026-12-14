#!/usr/bin/env python3
"""Small SH-4 integer instruction-set simulator written from the SH7750 programming manual.

Second, independent reference for the RTL (qemu-sh4 mis-implements ADDV/SUBV and the T bit of
ROTL/ROTR/ROTCL/ROTCR and reads MAC.W operands as aligned words; see docs/verification.md).
Little-endian, user-level + the privileged control registers needed by tests; no MMU/caches.
usage: sh4_iss.py <image.elf> <dumpfile> <dump_start_hex> <dump_len_hex> [maxsteps]
"""
import sys, struct

M32 = 0xFFFFFFFF
def s32(x): x &= M32; return x - (1 << 32) if x & 0x80000000 else x
def s16(x): x &= 0xFFFF; return x - 0x10000 if x & 0x8000 else x
def s8(x):  x &= 0xFF;   return x - 0x100 if x & 0x80 else x

class Halt(Exception): pass
class AddrErr(Halt):
    def __init__(self, code, addr): self.code = code; self.addr = addr; Halt.__init__(self, 'address error %#x' % addr)

class ISS:
    def __init__(self):
        self.mem = bytearray(64 << 20)
        self.r = [0] * 16
        self.T = self.S = self.M = self.Q = 0
        self.mach = self.macl = self.pr = self.gbr = 0; self.ssr = self.spc = self.vbr = 0; self.expevt = 0; self.tra = 0; self.tea = 0; self.faulted = False; self.rte_pending = False; self.bpc = 0; self.sr_hi = 0x400000F0; self.bank = [0] * 8
        self.pc = 0
        self.steps = 0
    # ------------------------------------------------------------ memory
    def rd(self, a, n):
        a0 = a & M32; a &= 0x1FFFFFFF
        if n > 1 and a % n: raise AddrErr(0x0E0, a0)
        return int.from_bytes(self.mem[a:a+n], 'little')
    def wr(self, a, n, v):
        a0 = a & M32; a &= 0x1FFFFFFF
        if n > 1 and a % n: raise AddrErr(0x100, a0)
        if a == 0x1FFF0000: raise Halt("exit")
        self.mem[a:a+n] = (v & ((1 << (8*n)) - 1)).to_bytes(n, 'little')
    def load_elf(self, path):
        d = open(path, 'rb').read()
        entry = struct.unpack_from('<I', d, 24)[0]
        phoff = struct.unpack_from('<I', d, 28)[0]
        phentsize, phnum = struct.unpack_from('<HH', d, 42)
        for i in range(phnum):
            t, off, va, pa, fsz, msz, fl, al = struct.unpack_from('<8I', d, phoff + i * phentsize)
            if t == 1:
                self.mem[va & 0x1FFFFFFF:(va & 0x1FFFFFFF) + fsz] = d[off:off+fsz]
        self.pc = entry
    # ------------------------------------------------------------ execution
    def step(self):
        pc = self.pc
        op = self.rd(pc, 2)
        self.steps += 1
        self.pc = (pc + 2) & M32
        delayed = self.exec(op, pc)
        if delayed is not None:
            # delay slot
            sp = self.pc
            op2 = self.rd(sp, 2)
            self.steps += 1
            self.pc = (sp + 2) & M32
            d2 = self.exec(op2, sp, in_slot=True)
            self.pc = delayed
    def sr_get(self): return self.sr_hi | self.M << 9 | self.Q << 8 | self.S << 1 | self.T
    def sr_set(self, v):
        r = self.r; old = (self.sr_hi >> 29) & (self.sr_hi >> 30) & 1
        self.sr_hi = v & 0x700080F0; self.M = (v >> 9) & 1; self.Q = (v >> 8) & 1; self.S = (v >> 1) & 1; self.T = v & 1
        new = (self.sr_hi >> 29) & (self.sr_hi >> 30) & 1
        if new != old:
            for k in range(8): r[k], self.bank[k] = self.bank[k], r[k]
    def take_exc(self, code, spc, vec_off=0x100):
        # exception entry: SPC, SSR, MD = RB = BL = 1 (the bank switches), EXPEVT, pc = VBR + vec_off
        self.spc = spc & M32; self.ssr = self.sr_get(); self.expevt = code
        self.sr_set(self.sr_get() | 0x70000000); self.faulted = True; self.pc = (self.vbr + vec_off) & M32
    def take_int(self, spc):
        self.spc = spc & M32; self.ssr = self.sr_get(); self.sr_set(self.sr_get() | 0x70000000); self.pc = (self.vbr + 0x600) & M32
    def exec(self, op, pc, in_slot=False):
        snap = (list(self.r), list(self.bank), self.mach, self.macl, self.pr, self.gbr, self.ssr, self.spc, self.vbr, self.sr_hi, self.T, self.S, self.Q, self.M)
        try: return self._exec(op, pc, in_slot)
        except AddrErr as e:       # a precise exception: the instruction has no effect, SPC = its address (the branch's in a delay slot)
            (self.r[:], self.bank[:], self.mach, self.macl, self.pr, self.gbr, self.ssr, self.spc, self.vbr, self.sr_hi, self.T, self.S, self.Q, self.M) = snap
            self.tea = e.addr; self.take_exc(e.code, self.bpc if in_slot else pc); return None
    def _exec(self, op, pc, in_slot=False):
        r = self.r
        n = (op >> 8) & 15; m = (op >> 4) & 15
        i8 = op & 0xFF; d4 = op & 15
        hi = op >> 12
        def flag_t(v): self.T = 1 if v else 0
        # ---- exceptions: 0x0001 is an undefined opcode here (illegal instruction); TRAPA; RTE (delayed: SR <= SSR, pc <= SPC after the slot)
        if op == 0x0001 or (in_slot and op in (0x002B,) ) or (in_slot and (op >> 12 in (0xA, 0xB) or op & 0xFF00 in (0x8900, 0x8B00, 0x8D00, 0x8F00, 0xC300))):
            self.take_exc(0x1A0 if in_slot else 0x180, self.bpc if in_slot else pc); return None
        if op & 0xFF00 == 0xC300:
            self.tra = (op & 0xFF) << 2; self.take_exc(0x160, pc + 2); return None
        if op == 0x002B: self.rte_pending = True; return self.spc
        # ---- SR (MD RB BL FD IMASK in sr_hi), the other register bank
        sr_get = self.sr_get; sr_set = self.sr_set
        bk = (op >> 4) & 7
        if (op & 0xF0FF) == 0x400E: sr_set(r[n]); return                                                         # LDC Rm,SR
        if (op & 0xF0FF) == 0x0002: r[n] = sr_get(); return                                                      # STC SR,Rn
        if (op & 0xF0FF) == 0x4007: v = self.rd(r[n], 4); r[n] = (r[n] + 4) & M32; sr_set(v); return              # LDC.L @Rm+,SR
        if (op & 0xF0FF) == 0x4003: r[n] = (r[n] - 4) & M32; self.wr(r[n], 4, sr_get()); return                   # STC.L SR,@-Rn
        if (op & 0xF08F) == 0x408E: self.bank[bk] = r[n]; return                                                  # LDC Rm,Rn_BANK
        if (op & 0xF08F) == 0x0082: r[n] = self.bank[bk]; return                                                  # STC Rm_BANK,Rn
        if (op & 0xF08F) == 0x4087: self.bank[bk] = self.rd(r[n], 4); r[n] = (r[n] + 4) & M32; return             # LDC.L @Rm+,Rn_BANK
        if (op & 0xF08F) == 0x4083: r[n] = (r[n] - 4) & M32; self.wr(r[n], 4, self.bank[bk]); return               # STC.L Rm_BANK,@-Rn
        # ---- SSR / SPC / VBR (privileged state; no privilege check here)
        for nm, lo in (('ssr', 0x3), ('spc', 0x4), ('vbr', 0x2)):
            if (op & 0xF0FF) == 0x400E | lo << 4: setattr(self, nm, r[n]); return                                   # LDC Rm,xxx
            if (op & 0xF0FF) == 0x0002 | lo << 4: r[n] = getattr(self, nm) & (0x700083F3 if nm == 'ssr' else M32); return                                  # STC xxx,Rn
            if (op & 0xF0FF) == 0x4007 | lo << 4: setattr(self, nm, self.rd(r[n], 4)); r[n] = (r[n] + 4) & M32; return    # LDC.L @Rm+,xxx
            if (op & 0xF0FF) == 0x4003 | lo << 4: r[n] = (r[n] - 4) & M32; self.wr(r[n], 4, getattr(self, nm)); return    # STC.L xxx,@-Rn
        # ---- 0xxx
        if hi == 0:
            lo = op & 15
            if lo == 4: self.wr(r[0] + r[n], 1, r[m]); return
            if lo == 5: self.wr(r[0] + r[n], 2, r[m]); return
            if lo == 6: self.wr(r[0] + r[n], 4, r[m]); return
            if lo == 7: self.macl = (r[n] * r[m]) & M32; return
            if op == 0x0008: self.T = 0; return
            if op == 0x0018: self.T = 1; return
            if op == 0x0028: self.mach = self.macl = 0; return
            if op == 0x0048: self.S = 0; return
            if op == 0x0058: self.S = 1; return
            if op == 0x0009: return
            if (op & 0xF0FF) == 0x00C3: self.wr(r[n], 4, r[0]); return              # MOVCA.L R0,@Rn
            if (op & 0xF0FF) in (0x0083, 0x00A3, 0x00B3): return                      # PREF @Rn, OCBP @Rn, OCBWB @Rn (no effect on the architectural state)
            if op == 0x0019: self.M = self.Q = self.T = 0; return
            if (op & 0xF0FF) == 0x0029: r[n] = self.T; return
            if (op & 0xF0FF) == 0x000A: r[n] = self.mach; return
            if (op & 0xF0FF) == 0x001A: r[n] = self.macl; return
            if (op & 0xF0FF) == 0x002A: r[n] = self.pr; return
            if (op & 0xF0FF) == 0x0012: r[n] = self.gbr; return
            if lo == 0xC: r[n] = s8(self.rd(r[0] + r[m], 1)) & M32; return
            if lo == 0xD: r[n] = s16(self.rd(r[0] + r[m], 2)) & M32; return
            if lo == 0xE: r[n] = self.rd(r[0] + r[m], 4); return
            if lo == 0xF: self.mac_l(n, m); return
            if (op & 0xF0FF) == 0x0003: self.pr = (pc + 4) & M32; return (pc + 4 + r[n]) & M32
            if (op & 0xF0FF) == 0x0023: return (pc + 4 + r[n]) & M32
            if (op & 0xF0FF) in (0x0083, 0x0093, 0x00A3, 0x00B3): return   # pref / ocbi / ocbp / ocbwb
            if (op & 0xF0FF) == 0x00C3: self.wr(r[n], 4, r[0]); return      # movca.l
            if op == 0x000B: return self.pr
            raise Halt(f"unsupported {op:04x} at {pc:#x}")
        if hi == 1: self.wr(r[n] + d4 * 4, 4, r[m]); return
        if hi == 2:
            lo = op & 15
            if lo == 0: self.wr(r[n], 1, r[m]); return
            if lo == 1: self.wr(r[n], 2, r[m]); return
            if lo == 2: self.wr(r[n], 4, r[m]); return
            if lo == 4: v = r[m]; r[n] = (r[n] - 1) & M32; self.wr(r[n], 1, v); return
            if lo == 5: v = r[m]; r[n] = (r[n] - 2) & M32; self.wr(r[n], 2, v); return
            if lo == 6: v = r[m]; r[n] = (r[n] - 4) & M32; self.wr(r[n], 4, v); return
            if lo == 7: self.Q = r[n] >> 31; self.M = r[m] >> 31; self.T = self.Q ^ self.M; return
            if lo == 8: flag_t((r[n] & r[m]) == 0); return
            if lo == 9: r[n] &= r[m]; return
            if lo == 0xA: r[n] ^= r[m]; return
            if lo == 0xB: r[n] |= r[m]; return
            if lo == 0xC:
                x = r[n] ^ r[m]
                flag_t(any(((x >> s) & 0xFF) == 0 for s in (0, 8, 16, 24))); return
            if lo == 0xD: r[n] = ((r[m] & 0xFFFF) << 16 | (r[n] >> 16)) & M32; return
            if lo == 0xE: self.macl = ((r[n] & 0xFFFF) * (r[m] & 0xFFFF)) & M32; return
            if lo == 0xF: self.macl = (s16(r[n]) * s16(r[m])) & M32; return
        if hi == 3:
            lo = op & 15
            a, b = r[n], r[m]
            if lo == 0: flag_t(a == b); return
            if lo == 2: flag_t(a >= b); return
            if lo == 3: flag_t(s32(a) >= s32(b)); return
            if lo == 4: self.div1(n, m); return
            if lo == 5: p = a * b; self.mach = (p >> 32) & M32; self.macl = p & M32; return
            if lo == 6: flag_t(a > b); return
            if lo == 7: flag_t(s32(a) > s32(b)); return
            if lo == 8: r[n] = (a - b) & M32; return
            if lo == 0xA:
                t = a - b - self.T; r[n] = t & M32; self.T = 1 if t < 0 else 0; return
            if lo == 0xB:
                res = (a - b) & M32; self.T = 1 if ((a ^ b) & (a ^ res)) >> 31 else 0; r[n] = res; return
            if lo == 0xC: r[n] = (a + b) & M32; return
            if lo == 0xD: p = (s32(a) * s32(b)) & ((1 << 64) - 1); self.mach = p >> 32; self.macl = p & M32; return
            if lo == 0xE:
                t = a + b + self.T; r[n] = t & M32; self.T = 1 if t >> 32 else 0; return
            if lo == 0xF:
                res = (a + b) & M32; self.T = 1 if (~(a ^ b) & (a ^ res)) >> 31 & 1 else 0; r[n] = res; return
        if hi == 4:
            lo = op & 15; mid = (op >> 4) & 15
            a = r[n]
            if (op & 0xF0FF) == 0x4000: self.T = a >> 31; r[n] = (a << 1) & M32; return
            if (op & 0xF0FF) == 0x4001: self.T = a & 1; r[n] = a >> 1; return
            if (op & 0xF0FF) == 0x4010: r[n] = (a - 1) & M32; flag_t(r[n] == 0); return
            if (op & 0xF0FF) == 0x4011: flag_t(s32(a) >= 0); return
            if (op & 0xF0FF) == 0x4015: flag_t(s32(a) > 0); return
            if (op & 0xF0FF) == 0x4004: self.T = a >> 31; r[n] = ((a << 1) | (a >> 31)) & M32; return
            if (op & 0xF0FF) == 0x4005: self.T = a & 1; r[n] = ((a >> 1) | ((a & 1) << 31)) & M32; return
            if (op & 0xF0FF) == 0x4024: t = self.T; self.T = a >> 31; r[n] = ((a << 1) | t) & M32; return
            if (op & 0xF0FF) == 0x4025: t = self.T; self.T = a & 1; r[n] = ((a >> 1) | (t << 31)) & M32; return
            if (op & 0xF0FF) == 0x4020: self.T = a >> 31; r[n] = (a << 1) & M32; return
            if (op & 0xF0FF) == 0x4021: self.T = a & 1; r[n] = (s32(a) >> 1) & M32; return
            if (op & 0xF0FF) == 0x4008: r[n] = (a << 2) & M32; return
            if (op & 0xF0FF) == 0x4009: r[n] = a >> 2; return
            if (op & 0xF0FF) == 0x4018: r[n] = (a << 8) & M32; return
            if (op & 0xF0FF) == 0x4019: r[n] = a >> 8; return
            if (op & 0xF0FF) == 0x4028: r[n] = (a << 16) & M32; return
            if (op & 0xF0FF) == 0x4029: r[n] = a >> 16; return
            if lo == 0xC or lo == 0xD:       # SHAD / SHLD
                sh = r[m]
                if not (sh >> 31):
                    r[n] = (a << (sh & 31)) & M32
                else:
                    k = (-s32(sh)) & 31
                    if k == 0:
                        r[n] = (M32 if (a >> 31) else 0) if lo == 0xC else 0
                    elif lo == 0xC:
                        r[n] = (s32(a) >> k) & M32
                    else:
                        r[n] = a >> k
                return
            if (op & 0xF0FF) == 0x4022: r[n] = (a - 4) & M32; self.wr(r[n], 4, self.pr); return
            if (op & 0xF0FF) == 0x4002: r[n] = (a - 4) & M32; self.wr(r[n], 4, self.mach); return
            if (op & 0xF0FF) == 0x4012: r[n] = (a - 4) & M32; self.wr(r[n], 4, self.macl); return
            if (op & 0xF0FF) == 0x4013: r[n] = (a - 4) & M32; self.wr(r[n], 4, self.gbr); return
            if (op & 0xF0FF) == 0x4006: self.mach = self.rd(a, 4); r[n] = (a + 4) & M32; return
            if (op & 0xF0FF) == 0x4016: self.macl = self.rd(a, 4); r[n] = (a + 4) & M32; return
            if (op & 0xF0FF) == 0x4026: self.pr = self.rd(a, 4); r[n] = (a + 4) & M32; return
            if (op & 0xF0FF) == 0x4017: self.gbr = self.rd(a, 4); r[n] = (a + 4) & M32; return
            if (op & 0xF0FF) == 0x400A: self.mach = a; return
            if (op & 0xF0FF) == 0x401A: self.macl = a; return
            if (op & 0xF0FF) == 0x402A: self.pr = a; return
            if (op & 0xF0FF) == 0x401E: self.gbr = a; return
            if (op & 0xF0FF) == 0x400B: self.pr = (pc + 4) & M32; return a
            if (op & 0xF0FF) == 0x402B: return a
            if (op & 0xF0FF) == 0x401B:
                v = self.rd(a, 1); flag_t(v == 0); self.wr(a, 1, v | 0x80); return
            if lo == 0xF: self.mac_w(n, m); return
        if hi == 5: r[n] = self.rd(r[m] + d4 * 4, 4); return
        if hi == 6:
            lo = op & 15; b = r[m]
            if lo == 0: r[n] = s8(self.rd(b, 1)) & M32; return
            if lo == 1: r[n] = s16(self.rd(b, 2)) & M32; return
            if lo == 2: r[n] = self.rd(b, 4); return
            if lo == 3: r[n] = b; return
            if lo == 4: v = s8(self.rd(b, 1)) & M32; r[m] = (r[m] + 1) & M32; r[n] = v; return
            if lo == 5: v = s16(self.rd(b, 2)) & M32; r[m] = (r[m] + 2) & M32; r[n] = v; return
            if lo == 6: v = self.rd(b, 4); r[m] = (r[m] + 4) & M32; r[n] = v; return
            if lo == 7: r[n] = ~b & M32; return
            if lo == 8: r[n] = (b & 0xFFFF0000) | ((b & 0xFF) << 8) | ((b >> 8) & 0xFF); return
            if lo == 9: r[n] = ((b & 0xFFFF) << 16) | (b >> 16); return
            if lo == 0xA:
                t = 0 - b - self.T; r[n] = t & M32; self.T = 1 if t < 0 else 0; return
            if lo == 0xB: r[n] = (-b) & M32; return
            if lo == 0xC: r[n] = b & 0xFF; return
            if lo == 0xD: r[n] = b & 0xFFFF; return
            if lo == 0xE: r[n] = s8(b) & M32; return
            if lo == 0xF: r[n] = s16(b) & M32; return
        if hi == 7: r[n] = (r[n] + s8(i8)) & M32; return
        if hi == 8:
            sub = n
            if sub == 0: self.wr(r[m] + d4, 1, r[0]); return
            if sub == 1: self.wr(r[m] + d4 * 2, 2, r[0]); return
            if sub == 4: r[0] = s8(self.rd(r[m] + d4, 1)) & M32; return
            if sub == 5: r[0] = s16(self.rd(r[m] + d4 * 2, 2)) & M32; return
            if sub == 8: flag_t(r[0] == (s8(i8) & M32)); return
            if sub == 9:
                if self.T: self.pc = (pc + 4 + s8(i8) * 2) & M32
                return
            if sub == 0xB:
                if not self.T: self.pc = (pc + 4 + s8(i8) * 2) & M32
                return
            if sub == 0xD:
                return (pc + 4 + s8(i8) * 2) & M32 if self.T else (pc + 4) & M32
            if sub == 0xF:
                return (pc + 4 + s8(i8) * 2) & M32 if not self.T else (pc + 4) & M32
        if hi == 9: r[n] = s16(self.rd(pc + 4 + i8 * 2, 2)) & M32; return
        if hi == 0xA:
            d = op & 0xFFF; d = d - 0x1000 if d & 0x800 else d
            return (pc + 4 + d * 2) & M32
        if hi == 0xB:
            d = op & 0xFFF; d = d - 0x1000 if d & 0x800 else d
            self.pr = (pc + 4) & M32
            return (pc + 4 + d * 2) & M32
        if hi == 0xC:
            sub = n
            if sub == 0: self.wr(self.gbr + i8, 1, r[0]); return
            if sub == 1: self.wr(self.gbr + i8 * 2, 2, r[0]); return
            if sub == 2: self.wr(self.gbr + i8 * 4, 4, r[0]); return
            if sub == 4: r[0] = s8(self.rd(self.gbr + i8, 1)) & M32; return
            if sub == 5: r[0] = s16(self.rd(self.gbr + i8 * 2, 2)) & M32; return
            if sub == 6: r[0] = self.rd(self.gbr + i8 * 4, 4); return
            if sub == 7: r[0] = ((pc + 4) & ~3) + i8 * 4 & M32; return
            if sub == 8: flag_t((r[0] & i8) == 0); return
            if sub == 9: r[0] &= i8; return
            if sub == 0xA: r[0] ^= i8; return
            if sub == 0xB: r[0] |= i8; return
            ea = r[0] + self.gbr
            if sub == 0xC: flag_t((self.rd(ea, 1) & i8) == 0); return
            if sub == 0xD: self.wr(ea, 1, self.rd(ea, 1) & i8); return
            if sub == 0xE: self.wr(ea, 1, self.rd(ea, 1) ^ i8); return
            if sub == 0xF: self.wr(ea, 1, self.rd(ea, 1) | i8); return
        if hi == 0xD: r[n] = self.rd(((pc + 4) & ~3) + i8 * 4, 4); return
        if hi == 0xE: r[n] = s8(i8) & M32; return
        raise Halt(f"unsupported {op:04x} at {pc:#x}")
    # ------------------------------------------------------------ helpers
    def div1(self, n, m):
        # Rm is read before Rn is shifted (matters only for DIV1 Rn,Rn; the manual's C code reads it afterwards)
        r = self.r
        rm = r[m]
        old_q = self.Q; self.Q = r[n] >> 31
        r[n] = ((r[n] << 1) | self.T) & M32
        t0 = r[n]
        sub = (old_q == self.M)
        if sub: r[n] = (r[n] - rm) & M32; t1 = r[n] > t0
        else:   r[n] = (r[n] + rm) & M32; t1 = r[n] < t0
        # Q' = tmp1 when (new Q == M) else !tmp1   (derived from the four cases of the manual's code)
        self.Q = (1 if t1 else 0) if self.Q == self.M else (0 if t1 else 1)
        self.T = 1 if self.Q == self.M else 0
    def mac_l(self, n, m):
        r = self.r
        tn = s32(self.rd(r[n], 4)); r[n] = (r[n] + 4) & M32
        tm = s32(self.rd(r[m], 4)); r[m] = (r[m] + 4) & M32
        mac = (self.mach << 32) | self.macl
        p = tn * tm
        if not self.S:
            mac = (mac + p) & ((1 << 64) - 1)
            self.mach, self.macl = mac >> 32, mac & M32
        else:
            acc = ((self.mach & 0xFFFF) << 32 | self.macl)
            if acc >> 47: acc -= 1 << 48
            tot = acc + p
            tot = max(-(1 << 47), min((1 << 47) - 1, tot))
            self.macl = tot & M32
            self.mach = (self.mach & 0xFFFF0000) | ((tot >> 32) & 0xFFFF)
    def mac_w(self, n, m):
        r = self.r
        tn = s16(self.rd(r[n], 2)); r[n] = (r[n] + 2) & M32
        tm = s16(self.rd(r[m], 2)); r[m] = (r[m] + 2) & M32
        p = tn * tm
        if not self.S:
            mac = ((self.mach << 32) | self.macl)
            mac = (mac + p) & ((1 << 64) - 1)
            self.mach, self.macl = mac >> 32, mac & M32
        else:
            tot = s32(self.macl) + p
            if tot > 0x7FFFFFFF: self.macl = 0x7FFFFFFF; self.mach |= 1
            elif tot < -0x80000000: self.macl = 0x80000000; self.mach |= 1
            else: self.macl = tot & M32

def main():
    elf, dumpf, ds, dl = sys.argv[1], sys.argv[2], int(sys.argv[3], 16), int(sys.argv[4], 16)
    maxsteps = int(sys.argv[5]) if len(sys.argv) > 5 else 2000000
    cpu = ISS(); cpu.load_elf(elf)
    # the RTL boot stub leaves the registers unspecified; tests initialise what they use
    try:
        while cpu.steps < maxsteps: cpu.step()
    except Halt as h:
        if str(h) != "exit": print("halt:", h, "pc=%08x" % cpu.pc, file=sys.stderr); sys.exit(2)
    open(dumpf, 'wb').write(bytes(cpu.mem[ds & 0x1FFFFFFF:(ds & 0x1FFFFFFF) + dl]))
main()
