#!/usr/bin/env python3
"""arm_iss.py: instruction-set simulator of the AICA's sound CPU (ARM7DI: ARM architecture version 3, 32-bit program
and data space, little endian), written from the architecture's description: the reference for rtl/aica/arm7_core.sv.

  arm_iss.py <image.bin> <dump-prefix> [--fiq N,N..] [--irq N,N..] [--max N] [--trace file] [--memlen hex]

The image is loaded at address 0 of a 2 MiB RAM and the CPU starts at the reset vector. Ports (testbench only):
  0xF00000 write: halt          0xF00004 write: FIQ line low        0xF00008 write: IRQ line low
--fiq / --irq: the line goes high once that many instructions have run (and stays high until its port is written).
Writes <prefix>.reg (every register) and <prefix>.mem (the first --memlen bytes of the RAM).

What the architecture leaves unpredictable stops the run with an error (the random programs must not do it), except
where docs/aica.md section 2 defines what this CPU does.
"""
import sys

M32 = 0xFFFFFFFF
RAM_SIZE = 0x200000
USR, FIQ, IRQ, SVC, ABT, UND = 0x10, 0x11, 0x12, 0x13, 0x17, 0x1B
MODES = {USR: 'usr', FIQ: 'fiq', IRQ: 'irq', SVC: 'svc', ABT: 'abt', UND: 'und'}


class Stop(Exception):
    pass


class Arm:
    def __init__(self, image, fiq_at=(), irq_at=()):
        self.ram = bytearray(RAM_SIZE)
        self.ram[:len(image)] = image
        self.r = [0] * 16                       # user registers; r[15] = address of the instruction being run
        self.bank = {FIQ: [0] * 7, IRQ: [0] * 2, SVC: [0] * 2, ABT: [0] * 2, UND: [0] * 2}     # r8..r14 / r13..r14
        self.spsr = {FIQ: 0, IRQ: 0, SVC: 0, ABT: 0, UND: 0}
        self.n = self.z = self.c = self.v = 0
        self.i = self.f = 1
        self.mode = SVC
        self.pc = 0
        self.npc = 0
        self.count = 0
        self.fiq_at, self.irq_at = set(fiq_at), set(irq_at)
        self.fiq_line = self.irq_line = 0
        self.halted = False
        self.trace = None

    # ------------------------------------------------------------------ registers
    def _slot(self, n, mode):
        if n == 15 or n < 8 or mode == USR:
            return None
        if mode == FIQ:
            return (FIQ, n - 8)
        if n >= 13 and mode in self.bank:
            return (mode, n - 13)
        return None

    def get(self, n, mode=None):
        s = self._slot(n, self.mode if mode is None else mode)
        return self.r[n] if s is None else self.bank[s[0]][s[1]]

    def set(self, n, val, mode=None):
        s = self._slot(n, self.mode if mode is None else mode)
        if s is None:
            self.r[n] = val & M32
        else:
            self.bank[s[0]][s[1]] = val & M32

    def cpsr(self):
        return self.n << 31 | self.z << 30 | self.c << 29 | self.v << 28 | self.i << 7 | self.f << 6 | self.mode

    def set_cpsr(self, val, flags=True, control=True):
        if flags:
            self.n, self.z, self.c, self.v = val >> 31 & 1, val >> 30 & 1, val >> 29 & 1, val >> 28 & 1
        if control:
            if (val & 0x1F) not in MODES:
                raise Stop('mode %#x' % (val & 0x1F))
            self.i, self.f, self.mode = val >> 7 & 1, val >> 6 & 1, val & 0x1F

    # ------------------------------------------------------------------ memory
    def rd32(self, a):
        a &= ~3 & M32
        if a < RAM_SIZE:
            return int.from_bytes(self.ram[a:a + 4], 'little')
        if 0xF00000 <= a < 0xF00010:
            return 0
        raise Stop('read at %#x' % a)

    def rd8(self, a):
        return self.rd32(a) >> 8 * (a & 3) & 0xFF

    def wr32(self, a, val):
        a &= ~3 & M32
        if a < RAM_SIZE:
            self.ram[a:a + 4] = (val & M32).to_bytes(4, 'little')
        elif a == 0xF00000:
            self.halted = True
        elif a == 0xF00004:
            self.fiq_line = 0
        elif a == 0xF00008:
            self.irq_line = 0
        else:
            raise Stop('write at %#x' % a)

    def wr8(self, a, val):
        if a < RAM_SIZE:
            self.ram[a] = val & 0xFF
        else:
            self.wr32(a, val)

    # ------------------------------------------------------------------ exceptions
    def exception(self, mode, vector, link, fiq=False):
        old = self.cpsr()
        self.mode = mode
        self.set(14, link)
        self.spsr[mode] = old
        self.i = 1
        if fiq:
            self.f = 1
        self.npc = vector

    # ------------------------------------------------------------------ operands
    def shift(self, val, typ, amt, imm_form):
        """-> (value, carry out). imm_form: the amount is the instruction's 5-bit field (0 has special meanings)."""
        c = self.c
        if imm_form:
            if amt == 0:
                if typ == 0:
                    return val, c
                if typ == 3:                                    # RRX
                    return (c << 31 | val >> 1), val & 1
                amt = 32
        elif amt == 0:
            return val, c
        if typ == 0:
            if amt < 32:
                return val << amt & M32, val >> (32 - amt) & 1
            return 0, (val & 1 if amt == 32 else 0)
        if typ == 1:
            if amt < 32:
                return val >> amt, val >> (amt - 1) & 1
            return 0, (val >> 31 if amt == 32 else 0)
        if typ == 2:
            if amt >= 32:
                return (M32 if val >> 31 else 0), val >> 31
            s = val - (1 << 32) if val >> 31 else val
            return (s >> amt) & M32, val >> (amt - 1) & 1
        amt &= 31
        if amt == 0:
            return val, val >> 31
        return (val >> amt | val << (32 - amt)) & M32, val >> (amt - 1) & 1

    def reg_operand(self, insn, pc_val):
        """the shifted register of bits 11..0 -> (value, carry out)"""
        rm = insn & 15
        typ = insn >> 5 & 3
        if insn & 0x10:
            rs = insn >> 8 & 15
            if rs == 15:
                raise Stop('shift amount in r15')
            val = pc_val + 4 if rm == 15 else self.get(rm)      # one more word ahead with a register amount
            return self.shift(val & M32, typ, self.get(rs) & 0xFF, False)
        val = pc_val if rm == 15 else self.get(rm)
        return self.shift(val, typ, insn >> 7 & 31, True)

    # ------------------------------------------------------------------ one instruction
    def step(self):
        if self.count in self.fiq_at:
            self.fiq_line = 1
        if self.count in self.irq_at:
            self.irq_line = 1
        if self.fiq_line and not self.f:
            self.exception(FIQ, 0x1C, self.pc + 4, fiq=True)
            self.pc = self.npc
            return
        if self.irq_line and not self.i:
            self.exception(IRQ, 0x18, self.pc + 4)
            self.pc = self.npc
            return
        if self.trace:
            self.trace.write('%08x %08x %s\n' % (self.pc, self.cpsr(), ' '.join('%08x' % self.get(k) for k in range(15))))
        insn = self.rd32(self.pc)
        self.count += 1
        self.npc = (self.pc + 4) & M32
        if self.cond(insn >> 28):
            self.execute(insn)
        self.pc = self.npc & ~3 & M32

    def cond(self, cc):
        n, z, c, v = self.n, self.z, self.c, self.v
        t = [z, c, n, v, c and not z, n == v, not z and n == v, True][cc >> 1]
        return bool(t) != bool(cc & 1)

    def execute(self, insn):
        pc8 = (self.pc + 8) & M32
        if insn & 0x0FC000F0 == 0x00000090:
            self.multiply(insn)
        elif insn & 0x0FB00FF0 == 0x01000090:
            self.swap(insn)
        elif insn & 0x0E000090 == 0x00000090:
            self.undefined()
        elif insn & 0x0FBF0FFF == 0x010F0000:                   # MRS
            rd = insn >> 12 & 15
            if rd == 15:
                raise Stop('MRS to r15')
            if insn & 0x00400000:
                self.set(rd, self.spsr.get(self.mode, 0))
            else:
                self.set(rd, self.cpsr())
        elif insn & 0x0DB0F000 == 0x0120F000 and (insn & 0x02000000 or insn & 0xFF0 == 0):
            self.msr(insn)
        elif insn & 0x0D900000 == 0x01000000:
            self.undefined()
        elif insn & 0x0C000000 == 0:
            self.data_processing(insn, pc8)
        elif insn & 0x0E000010 == 0x06000010:
            self.undefined()
        elif insn & 0x0C000000 == 0x04000000:
            self.load_store(insn, pc8)
        elif insn & 0x0E000000 == 0x08000000:
            self.block(insn)
        elif insn & 0x0E000000 == 0x0A000000:
            off = insn & 0xFFFFFF
            if off & 0x800000:
                off -= 0x1000000
            if insn & 0x01000000:
                self.set(14, self.pc + 4)
            self.npc = (pc8 + off * 4) & M32
        elif insn & 0x0F000000 == 0x0F000000:
            self.exception(SVC, 0x08, self.pc + 4)
        else:
            self.undefined()                                    # coprocessor instructions: there is none

    def undefined(self):
        self.exception(UND, 0x04, self.pc + 4)

    def data_processing(self, insn, pc8):
        op = insn >> 21 & 15
        s = insn >> 20 & 1
        rn, rd = insn >> 16 & 15, insn >> 12 & 15
        regshift = not insn & 0x02000000 and insn & 0x10
        if insn & 0x02000000:
            rot = insn >> 7 & 30
            imm = insn & 0xFF
            b = (imm >> rot | imm << (32 - rot)) & M32
            sc = b >> 31 if rot else self.c
        else:
            b, sc = self.reg_operand(insn, pc8)
        a = (pc8 + (4 if regshift else 0)) & M32 if rn == 15 else self.get(rn)
        c, v = sc, self.v
        if op in (0, 8):
            res = a & b
        elif op in (1, 9):
            res = a ^ b
        elif op in (2, 10):
            res, c, v = self.add(a, ~b & M32, 1)
        elif op == 3:
            res, c, v = self.add(b, ~a & M32, 1)
        elif op in (4, 11):
            res, c, v = self.add(a, b, 0)
        elif op == 5:
            res, c, v = self.add(a, b, self.c)
        elif op == 6:
            res, c, v = self.add(a, ~b & M32, self.c)
        elif op == 7:
            res, c, v = self.add(b, ~a & M32, self.c)
        elif op == 12:
            res = a | b
        elif op == 13:
            res = b
        elif op == 14:
            res = a & ~b & M32
        else:
            res = ~b & M32
        test = 8 <= op <= 11
        if not test:
            if rd == 15:
                self.npc = res
            else:
                self.set(rd, res)
        if s:
            if rd == 15:                                        # CPSR <- SPSR (also the old TEQP forms); nothing in user mode
                if self.mode != USR:
                    self.set_cpsr(self.spsr[self.mode])
            else:
                self.n, self.z, self.c, self.v = res >> 31, int(res == 0), c, v

    @staticmethod
    def add(a, b, cin):
        t = a + b + cin
        res = t & M32
        v = (~(a ^ b) & (a ^ res)) >> 31 & 1
        return res, t >> 32, v

    def multiply(self, insn):
        rd, rn, rs, rm = insn >> 16 & 15, insn >> 12 & 15, insn >> 8 & 15, insn & 15
        acc = insn >> 21 & 1
        if 15 in (rd, rs, rm) or (acc and rn == 15) or rd == rm:
            raise Stop('multiply operands')
        res = self.get(rm) * self.get(rs) + (self.get(rn) if acc else 0) & M32
        res &= M32
        self.set(rd, res)
        if insn & 0x00100000:                                   # C is meaningless after a multiply: here it is kept
            self.n, self.z = res >> 31, int(res == 0)

    def swap(self, insn):
        rn, rd, rm = insn >> 16 & 15, insn >> 12 & 15, insn & 15
        if 15 in (rn, rd, rm):
            raise Stop('SWP with r15')
        a = self.get(rn)
        src = self.get(rm)
        if insn & 0x00400000:
            val = self.rd8(a)
            self.wr8(a, src)
        else:
            val = self.rd32(a)
            rot = 8 * (a & 3)
            val = (val >> rot | val << (32 - rot)) & M32
            self.wr32(a, src)
        self.set(rd, val)

    def msr(self, insn):
        if insn & 0x02000000:
            rot = insn >> 7 & 30
            imm = insn & 0xFF
            val = (imm >> rot | imm << (32 - rot)) & M32
        else:
            if insn & 15 == 15:
                raise Stop('MSR from r15')
            val = self.get(insn & 15)
        flags, control = insn >> 19 & 1, insn >> 16 & 1
        if insn & 0x00400000:
            if self.mode == USR:
                return
            old = self.spsr[self.mode]
            new = (val if flags else old) & 0xF0000000 | (val if control else old) & 0xFF
            self.spsr[self.mode] = new
        else:
            self.set_cpsr(val, flags=bool(flags), control=bool(control) and self.mode != USR)

    def load_store(self, insn, pc8):
        p, u, b, w, l = (insn >> k & 1 for k in (24, 23, 22, 21, 20))
        rn, rd = insn >> 16 & 15, insn >> 12 & 15
        if insn & 0x02000000:
            if insn & 15 == 15:
                raise Stop('offset in r15')
            off, _ = self.reg_operand(insn, pc8)
        else:
            off = insn & 0xFFF
        base = pc8 if rn == 15 else self.get(rn)
        idx = (base + off if u else base - off) & M32
        addr = idx if p else base
        wb = not p or w
        if wb and rn == 15:
            raise Stop('write-back to r15')
        # write-back to the register moved: a load's word wins, a store writes the value before the write-back
        if l:
            if b:
                val = self.rd8(addr)
            else:
                rot = 8 * (addr & 3)
                val = self.rd32(addr)
                val = (val >> rot | val << (32 - rot)) & M32
            if wb:
                self.set(rn, idx)
            if rd == 15:
                if b:
                    raise Stop('byte load to r15')
                self.npc = val
            else:
                self.set(rd, val)
        else:
            val = (self.pc + 12) & M32 if rd == 15 else self.get(rd)
            if b:
                self.wr8(addr, val)
            else:
                self.wr32(addr, val)
            if wb:
                self.set(rn, idx)

    def block(self, insn):
        p, u, s, w, l = (insn >> k & 1 for k in (24, 23, 22, 21, 20))
        rn = insn >> 16 & 15
        regs = [k for k in range(16) if insn >> k & 1]
        if rn == 15 or not regs:
            raise Stop('block transfer: base r15 or empty list')
        n = len(regs)
        base = self.get(rn)
        final = (base + 4 * n if u else base - 4 * n) & M32
        if u:
            addr = base + 4 if p else base
        else:
            addr = final if p else final + 4
        user = s and not (l and 15 in regs)
        if user and w:
            raise Stop('block transfer of the user registers with write-back')
        mode = USR if user else None
        if l:
            if w:                                               # a base in the list: the word loaded wins
                self.set(rn, final)
            for k in regs:
                val = self.rd32(addr & M32)
                addr += 4
                if k == 15:
                    self.npc = val
                    if s and self.mode != USR:
                        self.set_cpsr(self.spsr[self.mode])
                else:
                    self.set(k, val, mode)
        else:
            first = True
            for k in regs:
                val = (self.pc + 12) & M32 if k == 15 else self.get(k, mode)
                self.wr32(addr & M32, val)
                addr += 4
                if first and w:                                 # the base is written back after the first store
                    self.set(rn, final)
                first = False

    # ------------------------------------------------------------------ run and dump
    def run(self, maxn):
        while not self.halted:
            if self.count >= maxn:
                raise Stop('instruction limit')
            self.step()

    def dump(self, prefix, memlen):
        with open(prefix + '.reg', 'w') as f:
            for k in range(15):
                f.write('r%d %08x\n' % (k, self.r[k]))
            f.write('pc %08x\n' % self.pc)
            f.write('cpsr %08x\n' % self.cpsr())
            for k in range(7):
                f.write('r%d_fiq %08x\n' % (k + 8, self.bank[FIQ][k]))
            for m in (IRQ, SVC, ABT, UND):
                for k in range(2):
                    f.write('r%d_%s %08x\n' % (k + 13, MODES[m], self.bank[m][k]))
            for m in (FIQ, IRQ, SVC, ABT, UND):
                f.write('spsr_%s %08x\n' % (MODES[m], self.spsr[m]))
        with open(prefix + '.mem', 'wb') as f:
            f.write(self.ram[:memlen])


def main():
    args = sys.argv[1:]
    opt = {'--fiq': '', '--irq': '', '--max': '2000000', '--trace': '', '--memlen': '40000'}
    pos = []
    while args:
        a = args.pop(0)
        if a in opt:
            opt[a] = args.pop(0)
        else:
            pos.append(a)
    image = open(pos[0], 'rb').read()
    at = lambda s: [int(x) for x in s.split(',') if x]
    cpu = Arm(image, at(opt['--fiq']), at(opt['--irq']))
    if opt['--trace']:
        cpu.trace = open(opt['--trace'], 'w')
    try:
        cpu.run(int(opt['--max']))
    except Stop as e:
        print('ISS stopped at pc %08x after %d instructions: %s' % (cpu.pc, cpu.count, e))
        cpu.dump(pos[1], int(opt['--memlen'], 16))
        sys.exit(1)
    cpu.dump(pos[1], int(opt['--memlen'], 16))
    print('ISS: halted after %d instructions' % cpu.count)


if __name__ == '__main__':
    main()
