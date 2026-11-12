#!/usr/bin/env python3
"""gen_arm.py <seed> <out.S> [items] [--user]: a random ARM (architecture version 3) program for tools/run_arm.sh.

Layout (the same for the bare image and for the qemu build, so that addresses read from r15 agree):
  0x00000  vectors, exception handlers, start-up            (bare image only)
  0x10000  the random body, its subroutines, the ending
  0x20000  data area of the body (r10 points at its middle, 0x21000); 0x22000 the register dump of the ending
  0x28000  log of the exception handlers (bare image only);   0x38000.. the stacks of the modes
--user: only what a user-mode program on a later ARM also does the same way (the three-way check with qemu):
no exceptions, no mode changes, no unaligned words, no r15 stored, none of the cases later versions left open.
Without it the program also prints the instruction counts for the interrupt lines ("@ fiq=..", "@ irq=..").
"""
import random
import sys

CONDS = ['eq', 'ne', 'cs', 'cc', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt', 'gt', 'le']
POOL = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 14]
BASE = 0x21000
USR, FIQ, IRQ, SVC, UND = 0x10, 0x11, 0x12, 0x13, 0x1B


def rn(k):
    return {13: 'sp', 14: 'lr', 15: 'pc'}.get(k, 'r%d' % k)


class Gen:
    def __init__(self, seed, user):
        self.r = random.Random(seed)
        self.user = user
        self.out = []
        self.lab = 0
        self.mode = SVC
        self.nsub = 4

    # ------------------------------------------------------------------ helpers
    def label(self):
        self.lab += 1
        return 'L%d' % self.lab

    def cond(self, p=0.25):
        return self.r.choice(CONDS) if self.r.random() < p else ''

    def reg(self, forb=()):
        return self.r.choice([k for k in POOL if k not in forb])

    def imm(self):
        v = self.r.randrange(256)
        rot = self.r.choice([0, 0, 0] + list(range(0, 32, 2)))
        return (v >> rot | v << (32 - rot)) & 0xFFFFFFFF

    def based(self, rb, aligned):
        """a temporary base register somewhere in the data area (an offset from r10 that fits an immediate)"""
        r = self.r
        off = r.choice([r.randrange(256) << 2, r.randrange(128) << 4] + ([] if aligned else [r.randrange(256)] * 2))
        return '%s %s, r10, #%d' % (r.choice(['add', 'sub']), rn(rb), off)

    def shifted(self, forb, pc_ok=True):
        """-> (lines before, operand text): a register with any of the shifts"""
        r = self.r
        pre = []
        rm = self.reg()
        k = r.randrange(10)
        if k < 2:
            if pc_ok and r.random() < 0.1:
                return pre, 'pc'
            return pre, rn(rm)
        if k < 6:
            typ = r.choice(['lsl', 'lsr', 'asr', 'ror', 'rrx'])
            if typ == 'rrx':
                return pre, '%s, rrx' % rn(rm)
            lo, hi = {'lsl': (0, 31), 'lsr': (1, 32), 'asr': (1, 32), 'ror': (1, 31)}[typ]
            n = r.choice([lo, hi, r.randint(lo, hi), r.randint(lo, hi)])
            if pc_ok and r.random() < 0.05:
                return pre, 'pc, %s #%d' % (typ, n)
            return pre, '%s, %s #%d' % (rn(rm), typ, n)
        rs = self.reg()
        x = r.random()
        if x < 0.55:                                            # amounts around 0..63, else whatever the byte is
            rs = self.reg(forb)
            pre.append('and %s, %s, #%d' % (rn(rs), rn(self.reg()), r.choice([31, 63, 63, 127])))
        elif x < 0.75:                                          # the edges: 0, 32 and its multiples, a zero low byte
            rs = self.reg(forb)
            pre.append('mov %s, #%d' % (rn(rs), r.choice([0, 1, 31, 32, 32, 33, 64, 96, 128, 224, 255, 256, 288])))
        typ = r.choice(['lsl', 'lsr', 'asr', 'ror'])
        if not self.user and pc_ok and r.random() < 0.05:
            return pre, 'pc, %s %s' % (typ, rn(rs))
        return pre, '%s, %s %s' % (rn(rm), typ, rn(rs))

    def operand2(self, forb, pc_ok=True):
        if self.r.random() < 0.35:
            return [], '#0x%x' % self.imm()
        return self.shifted(forb, pc_ok)

    # ------------------------------------------------------------------ simple items
    def dp(self, forb):
        r = self.r
        k = r.randrange(10)
        pre, op2 = self.operand2(forb)
        c = self.cond()
        regshift = op2.count(',') == 1 and '#' not in op2 and 'rrx' not in op2
        src = 'pc' if r.random() < 0.06 and not (self.user and regshift) else rn(self.reg())
        if src == 'pc' and op2[0] == '#':                       # (the assembler takes other constants with r15 for an address)
            op2 = '#%d' % r.randrange(256)
        if k < 6:
            op = r.choice(['and', 'eor', 'sub', 'rsb', 'add', 'adc', 'sbc', 'rsc', 'orr', 'bic'])
            s = 's' if r.random() < 0.5 else ''
            return pre + ['%s%s%s %s, %s, %s' % (op, c, s, rn(self.reg(forb)), src, op2)]
        if k < 8:
            s = 's' if r.random() < 0.5 else ''
            return pre + ['%s%s%s %s, %s' % (r.choice(['mov', 'mvn']), c, s, rn(self.reg(forb)), op2)]
        return pre + ['%s%s %s, %s' % (r.choice(['tst', 'teq', 'cmp', 'cmn']), c, src, op2)]

    def mul(self, forb):
        r = self.r
        rd = self.reg(forb)
        rm = self.reg([rd])
        s = 's' if r.random() < 0.5 else ''
        c = self.cond()
        if r.random() < 0.5:
            return ['mul%s%s %s, %s, %s' % (c, s, rn(rd), rn(rm), rn(self.reg()))]
        return ['mla%s%s %s, %s, %s, %s' % (c, s, rn(rd), rn(rm), rn(self.reg()), rn(self.reg()))]

    def mem(self, forb):
        """LDR / STR, words and bytes, every addressing mode, inside the data area"""
        r = self.r
        pre = []
        load = r.random() < 0.5
        byte = r.random() < 0.4
        aligned = self.user and not byte
        c = self.cond(0.15)
        op = ('ldr' if load else 'str') + c + ('b' if byte else '')
        rd = self.reg(forb if load else ())
        if not load and not byte and not self.user and r.random() < 0.05:
            rd = 15
        k = r.randrange(6)
        if k < 2:                                               # base r10, immediate offset
            off = r.randint(-0xFFF, 0xFFF)
            if aligned:
                off &= ~3
            return ['%s %s, [r10, #%d]' % (op, rn(rd), off)]
        if k < 4:                                               # base r10, register offset
            ri = self.reg(forb)
            pre.append('and %s, %s, #0xfc' % (rn(ri), rn(self.reg())))
            sh = r.choice(['', '', ', lsl #2', ', lsl #4', ', lsl #1', ', lsr #1', ', asr #2', ', ror #2', ', lsr #32', ', asr #32'])
            if aligned and sh not in ('', ', lsl #2', ', lsl #4', ', lsr #32', ', asr #32'):
                sh = ''
            if load and rd == ri and r.random() < 0.5:
                rd = self.reg(forb)
            return pre + ['%s %s, [r10, %s%s%s]' % (op, rn(rd), r.choice(['', '-']), rn(ri), sh)]
        # write-back: a temporary base
        rb = self.reg(list(forb) + ([] if (load and not self.user and r.random() < 0.1) else [rd]))
        pre.append(self.based(rb, aligned))
        if r.random() < 0.5:
            off = r.randint(-0x3FF, 0x3FF) & (~3 if aligned else ~0)
            offs = '#%d' % off
        else:
            ri = self.reg(list(forb) + [rb])
            pre.append('and %s, %s, #0xfc' % (rn(ri), rn(self.reg())))
            if load and rd == ri:
                rd = self.reg(list(forb) + [rb])
            offs = r.choice(['', '-']) + rn(ri) + r.choice(['', ', lsl #2'])
        if r.random() < 0.5:
            return pre + ['%s %s, [%s, %s]!' % (op, rn(rd), rn(rb), offs)]
        return pre + ['%s %s, [%s], %s' % (op, rn(rd), rn(rb), offs)]

    def block(self, forb):
        r = self.r
        load = r.random() < 0.5
        am = r.choice(['ia', 'ib', 'da', 'db'])
        wb = r.random() < 0.5
        rb = self.reg(forb)
        in_list_ok = not wb or (not self.user and r.random() < 0.3)
        cands = [k for k in POOL if not (load and k in forb) and (in_list_ok or k != rb)]
        regs = sorted(r.sample(cands, r.randint(1, min(len(cands), r.choice([1, 2, 3, 4, 8, 12])))))
        if not load and not self.user and r.random() < 0.15:
            regs.append(15)
        pre = [self.based(rb, True)]
        lst = ', '.join(rn(k) for k in regs)
        return pre + ['%s%s%s %s%s, {%s}' % ('ldm' if load else 'stm', self.cond(0.15), am, rn(rb), '!' if wb else '', lst)]

    def psr(self, forb):
        r = self.r
        k = r.randrange(3)
        if k == 0:
            return ['msr%s CPSR_f, #0x%x0000000' % (self.cond(0.15), r.randrange(1, 16))]
        if k == 1:
            return ['msr%s CPSR_f, %s' % (self.cond(0.15), rn(self.reg()))]
        rd = self.reg(forb)
        out = ['mrs%s %s, CPSR' % (self.cond(0.15), rn(rd))]
        if self.user:
            out.append('and %s, %s, #0xf0000000' % (rn(rd), rn(rd)))
        return out

    def swp(self, forb):
        r = self.r
        byte = r.random() < 0.4
        rd = self.reg(forb)
        rm = self.reg()
        rb = self.reg(list(forb) + [rd, rm])
        return [self.based(rb, self.user or r.random() < 0.6),
                'swp%s%s %s, %s, [%s]' % (self.cond(0.15), 'b' if byte else '', rn(rd), rn(rm), rn(rb))]

    def simple(self, forb):
        k = self.r.randrange(100)
        if k < 45:
            return self.dp(forb)
        if k < 55:
            return self.mul(forb)
        if k < 75:
            return self.mem(forb)
        if k < 87:
            return self.block(forb)
        if k < 95:
            return self.psr(forb)
        return self.swp(forb)

    # ------------------------------------------------------------------ control flow
    def skip(self, forb):
        l = self.label()
        out = ['b%s %s' % (self.r.choice(CONDS), l)]
        for _ in range(self.r.randint(1, 4)):
            out += self.simple(forb)
        return out + [l + ':']

    def loop(self):
        r = self.r
        rc = r.choice([4, 5, 6, 7, 8, 9, 11, 12])
        l = self.label()
        out = ['mov %s, #%d' % (rn(rc), r.randint(2, 5)), l + ':']
        for _ in range(r.randint(1, 4)):
            out += self.skip([rc]) if r.random() < 0.2 else self.simple([rc])
        if r.random() < 0.3:
            out.append('bl sub%d' % r.randrange(self.nsub))
        return out + ['subs %s, %s, #1' % (rn(rc), rn(rc)), 'bne ' + l]

    def table(self):
        r = self.r
        rx = self.reg()
        out = ['and %s, %s, #3' % (rn(rx), rn(self.reg())), 'add pc, pc, %s, lsl #2' % rn(rx), 'mvn r0, r0']
        for _ in range(4):
            x = self.dp(())
            out.append(x[-1])
        return out

    def load_pc(self):
        r = self.r
        l = self.label()
        rt = self.reg()
        off = r.randint(-0x3F0, 0x3F0) & ~3
        out = ['ldr %s, =%s' % (rn(rt), l), 'str %s, [r10, #%d]' % (rn(rt), off)]
        if r.random() < 0.5:
            out.append('ldr pc, [r10, #%d]' % off)
        else:
            rb = self.reg()
            rx = self.reg([rb])
            out += ['add %s, r10, #%d' % (rn(rb), off), 'str %s, [%s, #-4]' % (rn(rx), rn(rb)),
                    'sub %s, %s, #4' % (rn(rb), rn(rb)),
                    'ldmia %s%s, {%s, pc}' % (rn(rb), '!' if rx != rb and r.random() < 0.5 else '', rn(rx))]
        return out + ['mvn r1, r1', l + ':']

    # ------------------------------------------------------------------ privileged and exception items (bare image only)
    def newmode(self):
        m = self.r.choice([USR, FIQ, IRQ, SVC, UND, SVC, USR])
        m |= self.r.choice([0, 0, 0, 0x40, 0x80, 0xC0])
        # an interrupt taken in its own mode would overwrite the link register under a subroutine of the body
        return m | {FIQ: 0x40, IRQ: 0x80}.get(m & 0x1F, 0)

    def special(self):
        r = self.r
        k = r.randrange(13)
        priv = self.mode != USR
        base = 'mov r10, #0x%x' % BASE
        if k == 0:
            return ['swi 0x%x' % r.randrange(16)]
        if k == 1:                                              # the mode-setting service of the SWI handler
            m = self.newmode()
            self.mode = m & 0x1F
            return ['swi 0x%x' % (0x100 | m), base]
        if k == 2:
            w = r.choice([0x0C000000, 0x0D000000, 0x0E000000, 0x0E000010, 0x06000010, 0x07000010, 0x00000090 | r.choice([0x20, 0x40, 0x60]),
                          0x01000090 | r.choice([0x20, 0x40, 0x60]), 0x00400090, 0x00800090, 0x00C00090, 0x01000000, 0x01200010])
            w |= r.getrandbits(28) & {0x0C: 0x01FFFFFF, 0x0D: 0x01FFFFFF, 0x0E: 0x00FFFFEF, 0x06: 0x01FFFFEF, 0x07: 0x00FFFFEF}.get(w >> 24, 0)
            if w >> 24 == 0 and w & 0x90 == 0x90:
                w |= r.getrandbits(20) & 0x000FFF0F
            return ['.word 0x%08x' % (0xE0000000 | w)]
        if k == 3:
            return ['.word 0x%08x' % (0xF0000000 | r.getrandbits(28))]
        if k == 4 and not priv:                                 # user mode: the control field stays
            return ['msr CPSR_c, #0x%x' % self.newmode()]
        if k == 4 and priv:
            m = self.newmode()
            self.mode = m & 0x1F
            if r.random() < 0.5:
                return ['msr CPSR_c, #0x%x' % m, base]
            rx = self.reg()
            return ['mov %s, #0x%x' % (rn(rx), m), 'orr %s, %s, #0x%x0000000' % (rn(rx), rn(rx), r.randrange(16)),
                    'msr CPSR_fc, %s' % rn(rx), base]
        if k == 5 and priv:                                     # return from exception by MOVS / SUBS pc, or the old TEQP
            m = self.newmode()
            out = ['msr SPSR_c, #0x%x' % m, 'msr SPSR_f, #0x%x0000000' % r.randrange(16)]
            if r.random() < 0.5:                                # either field first: each write keeps the other
                out.reverse()
            self.mode = m & 0x1F
            if r.random() < 0.3:
                return out + ['.word 0x%08x' % (0xE110F000 | r.randrange(4) << 21 | self.reg() << 16 | self.reg()), base]
            if r.random() < 0.5:                                # by a block load with S and r15: the registers of the mode it leaves
                rb = self.reg()
                rx = self.reg([rb])
                regs = set(r.sample([x for x in POOL if x != rb], r.randint(1, 4)))
                if r.random() < 0.9:                            # mostly with a register the mode has of its own
                    regs.add(r.choice([x for x in (14, 14, 14, 14, 8, 9, 11, 12) if x != rb]))
                regs = sorted(regs)
                return out + [self.based(rb, True), 'add %s, pc, #8' % rn(rx), 'str %s, [%s, #%d]' % (rn(rx), rn(rb), 4 * len(regs)),
                              'ldmia %s, {%s, pc}^' % (rn(rb), ', '.join(rn(x) for x in regs)), 'mvn r2, r2', base,
                              # the link register of the mode arrived at: the loaded one only if that is the mode left
                              'eor %s, %s, lr' % (rn(rx), rn(rx))]
            return out + ['add lr, pc, #4', r.choice(['movs pc, lr', 'subs pc, lr, #0', 'adds pc, lr, #0']), 'mvn r2, r2', base]
        if k == 6:                                              # in user mode: no SPSR, the write does nothing, the read gives 0
            out = []
            if r.random() < 0.5:
                out.append('msr SPSR_f, %s' % rn(self.reg()))
            else:
                out.append('msr SPSR_f, #0x%x0000000' % r.randrange(16))
            return out + ['mrs %s, SPSR' % rn(self.reg())]
        if k == 7 and priv:                                     # the user registers from another mode
            load = r.random() < 0.5
            cands = [x for x in range(15) if not (load and x in (10, 13))]
            regs = sorted(r.sample(cands, r.randint(1, 8)))
            rb = self.reg(regs if load else ())
            return [self.based(rb, True),
                    '%s%s %s, {%s}^' % ('ldm' if load else 'stm', r.choice(['ia', 'ib', 'da', 'db']), rn(rb), ', '.join(rn(x) for x in regs)),
                    'mov r0, r0']
        if k == 8:                                              # unaligned words: a load rotates, a store ignores the low bits
            rd = self.reg()
            off = r.randint(-0xFFF, 0xFFF)
            return ['%s %s, [r10, #%d]' % (r.choice(['ldr', 'str']), rn(rd), off)]
        if k == 9:
            rb = self.reg()
            return [self.based(rb, False), '%s %s, [%s, #%d]!' % (r.choice(['ldr', 'str']), rn(self.reg([rb])), rn(rb), r.randint(-255, 255))]
        if k == 10:
            return ['mrs %s, CPSR' % rn(self.reg())]
        if k == 11:                                             # the flags and S with r15 as the first operand's source
            return ['%ss %s, pc, %s' % (r.choice(['add', 'sub', 'rsb', 'and', 'orr']), rn(self.reg()), rn(self.reg()))]
        return self.simple(())

    # ------------------------------------------------------------------ the program
    def program(self, items):
        r = self.r
        o = self.out
        o += ['@ generated by tools/gen_arm.py', '.text', 'body:']
        o += ['mov r10, #0x%x' % BASE]
        for k in POOL:
            o.append('ldr %s, =0x%08x' % (rn(k), r.choice([r.getrandbits(32), r.getrandbits(32), r.getrandbits(8), 0xFFFFFFFF, 0x80000000, 0])))
        o += ['msr CPSR_f, #0x%x0000000' % r.randrange(16), 'b L0', '.ltorg', 'L0:']
        since_pool = 0
        for _ in range(items):
            k = r.randrange(100)
            if k < 55:
                x = self.simple(())
            elif k < 65:
                x = self.skip(())
            elif k < 73:
                x = self.loop()
            elif k < 78:
                x = ['bl%s sub%d' % (self.cond(), r.randrange(self.nsub))]
            elif k < 82:
                x = self.table()
            elif k < 85:
                x = self.load_pc()
            elif self.user:
                x = self.simple(())
            else:
                x = self.special()
            o += x
            since_pool += len(x)
            if since_pool > 200:
                l = self.label()
                o += ['b ' + l, '.ltorg', l + ':']
                since_pool = 0
        o += ['b ending']
        for k in range(self.nsub):                              # leaf subroutines: they write r0..r3 only
            o.append('sub%d:' % k)
            for _ in range(r.randint(1, 4)):
                x = self.dp([4, 5, 6, 7, 8, 9, 11, 12, 14])
                o += [l for l in x]
            o.append(r.choice(['mov pc, lr', 'mov pc, lr', 'add pc, lr, #0', 'orr pc, lr, lr']))
        o += ['.ltorg']
        o += ENDING
        if not self.user:
            o += VECTORS
        o += ['.data']
        for _ in range(0x2000 // 4):
            o.append('.word 0x%08x' % r.getrandbits(32))
        o.append('.space 0x100')
        if not self.user:
            n = 40 * items // 10
            o.append('@ fiq=' + ','.join(str(x) for x in sorted(r.sample(range(60, n), 6))))
            o.append('@ irq=' + ','.join(str(x) for x in sorted(r.sample(range(60, n), 6))))
        return '\n'.join(o) + '\n'


ENDING = '''
ending:
.ifdef QEMU
    mov r10, #0x22000
    str r0, [r10]
    str r1, [r10, #4]
    str r2, [r10, #8]
    str r3, [r10, #12]
    str r4, [r10, #16]
    str r5, [r10, #20]
    str r6, [r10, #24]
    str r7, [r10, #28]
    str r8, [r10, #32]
    str r9, [r10, #36]
    str r11, [r10, #44]
    str r12, [r10, #48]
    str lr, [r10, #56]
    mrs r0, CPSR
    and r0, r0, #0xf0000000
    str r0, [r10, #60]
    mov r0, #1
    mov r1, #0x20000
    mov r2, #0x2100
    mov r7, #4
    swi 0
    mov r0, #0
    mov r7, #1
    swi 0
_start:
    .global _start
    b body
.else
    mov r10, #0x22000
    str r0, [r10]
    str r1, [r10, #4]
    str r2, [r10, #8]
    str r3, [r10, #12]
    str r4, [r10, #16]
    str r5, [r10, #20]
    str r6, [r10, #24]
    str r7, [r10, #28]
    str r8, [r10, #32]
    str r9, [r10, #36]
    str r11, [r10, #44]
    str r12, [r10, #48]
    str lr, [r10, #56]
    mrs r0, CPSR
    and r0, r0, #0xf0000000
    str r0, [r10, #60]
    mov r0, #0xf00000
    str r0, [r0]
1:  b 1b
.endif
'''.strip('\n').split('\n')

VECTORS = '''
.ifndef QEMU
.section .vec, "ax"
    b reset
    b und_h
    b swi_h
    b .
    b .
    b .
    b irq_h
    b fiq_h
reset:
    msr CPSR_c, #0xd1
    mov sp, #0x39000
    msr SPSR_c, #0xd3
    msr CPSR_c, #0xd2
    mov sp, #0x3a000
    msr SPSR_c, #0xd3
    msr CPSR_c, #0xdb
    mov sp, #0x3b000
    msr SPSR_c, #0xd3
    msr CPSR_c, #0xd3
    mov sp, #0x38000
    msr SPSR_c, #0xd3
    mov r0, #0x28000
    add r1, r0, #4
    str r1, [r0]
    stmdb sp, {sp}^
    mov r0, #0x3c000
    str r0, [sp, #-4]
    ldmdb sp, {sp}^
    mov r0, r0
    msr CPSR_c, #0x13
    b body
@ every handler logs its SPSR and its link register
und_h:
    stmfd sp!, {r0, r1}
    mrs r0, SPSR
    mov r1, #0x28000
    ldr r1, [r1]
    str r0, [r1], #4
    str lr, [r1], #4
    mov r0, #0x28000
    str r1, [r0]
    ldmfd sp!, {r0, r1}
    movs pc, lr
swi_h:
    stmfd sp!, {r0, r1}
    mrs r0, SPSR
    mov r1, #0x28000
    ldr r1, [r1]
    str r0, [r1], #4
    str lr, [r1], #4
    mov r0, #0x28000
    str r1, [r0]
    ldr r1, [lr, #-4]
    tst r1, #0x100
    beq 1f
    mrs r0, SPSR
    bic r0, r0, #0xff
    and r1, r1, #0xff
    orr r0, r0, r1
    msr SPSR_fc, r0
1:  ldmfd sp!, {r0, r1}
    movs pc, lr
irq_h:
    stmfd sp!, {r0, r1}
    mrs r0, SPSR
    mov r1, #0x28000
    ldr r1, [r1]
    str r0, [r1], #4
    str lr, [r1], #4
    mov r0, #0x28000
    str r1, [r0]
    mov r0, #0xf00000
    str r0, [r0, #8]
    ldmfd sp!, {r0, r1}
    subs pc, lr, #4
fiq_h:
    sub lr, lr, #4
    stmfd sp!, {r0, r1, lr}
    mrs r0, SPSR
    mov r1, #0x28000
    ldr r1, [r1]
    str r0, [r1], #4
    str lr, [r1], #4
    mov r0, #0x28000
    str r1, [r0]
    mov r0, #0xf00000
    str r0, [r0, #4]
    ldmfd sp!, {r0, r1, pc}^
.endif
'''.strip('\n').split('\n')


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    user = '--user' in sys.argv
    g = Gen(int(args[0]), user)
    text = g.program(int(args[2]) if len(args) > 2 else 300)
    open(args[1], 'w').write(text)


if __name__ == '__main__':
    main()
