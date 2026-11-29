#!/usr/bin/env python3
"""sh4_class.py : opcode -> (group, mnemonic) for the SH-4 instruction set (from the opcode map of the programming manual), used by the
trace / replay profile tools.  Groups: ld st movr alu cmp shift mul mac bra bcc jmp rts sys fld fst fmov fadd fmul fmac fdot fdiv fcvt fcmp fctl other"""
def classify(x):
    n = x >> 12; lo = x & 15; m = (x >> 4) & 15; hi8 = x >> 8
    if n == 0:
        if lo in (4, 5, 6): return 'st', 'mov.x Rm,@(R0,Rn)'
        if lo == 7: return 'mul', 'mul.l'
        if lo in (0xC, 0xD, 0xE): return 'ld', 'mov.x @(R0,Rm),Rn'
        if lo == 0xF: return 'mac', 'mac.l'
        if x == 0x000B: return 'rts', 'rts'
        if x == 0x002B: return 'rts', 'rte'
        if lo == 3:
            if m in (2, 0): return 'jmp', 'braf/bsrf'
            return 'ld', 'pref/ocb/movca'
        if lo == 2 or lo == 0xA: return 'sys', 'stc/sts'
        if x == 0x0009: return 'movr', 'nop'
        if x in (0x0008, 0x0018, 0x0028, 0x0048, 0x0058, 0x0019): return 'alu', 'clrt/sett/clrmac/clrs/sets/div0u'
        if lo == 9: return 'movr', 'movt'
        return 'sys', 'sys'
    if n == 1: return 'st', 'mov.l Rm,@(d,Rn)'
    if n == 2:
        if lo in (0, 1, 2, 4, 5, 6): return 'st', 'mov.x Rm,@Rn / @-Rn'
        if lo == 7: return 'alu', 'div0s'
        if lo == 8: return 'cmp', 'tst'
        if lo in (9, 0xA, 0xB, 0xD): return 'alu', 'and/xor/or/xtrct'
        if lo == 0xC: return 'cmp', 'cmp/str'
        return 'mul', 'mulu.w/muls.w'
    if n == 3:
        if lo in (0, 2, 3, 6, 7): return 'cmp', 'cmp/..'
        if lo == 4: return 'alu', 'div1'
        if lo in (5, 0xD): return 'mul', 'dmul'
        return 'alu', 'add/sub/addc/subc/addv/subv'
    if n == 4:
        if lo == 0xC or lo == 0xD: return 'shift', 'shad/shld'
        if lo == 0xF: return 'mac', 'mac.w'
        if lo == 0xB:
            if m == 0 or m == 2: return 'jmp', 'jsr/jmp'
            return 'sys', 'tas.b'
        if lo in (0, 1, 4, 5, 8, 9):
            if m == 1 and lo in (1, 5): return 'cmp', 'cmp/pz,pl'
            if m == 1 and lo == 0: return 'alu', 'dt'
            return 'shift', 'shl/shr/rot'
        if lo in (2, 3, 6, 7): return 'sys', 'sts.l/stc.l/lds.l/ldc.l'
        if lo in (0xA, 0xE): return 'sys', 'lds/ldc'
        return 'alu', 'other4'
    if n == 5: return 'ld', 'mov.l @(d,Rm),Rn'
    if n == 6:
        if lo in (0, 1, 2, 4, 5, 6): return 'ld', 'mov.x @Rm(+),Rn'
        if lo == 3: return 'movr', 'mov Rm,Rn'
        return 'alu', 'not/swap/neg/ext'
    if n == 7: return 'alu', 'add #imm'
    if n == 8:
        if hi8 in (0x80, 0x81): return 'st', 'mov.x R0,@(d,Rn)'
        if hi8 in (0x84, 0x85): return 'ld', 'mov.x @(d,Rm),R0'
        if hi8 == 0x88: return 'cmp', 'cmp/eq #imm'
        if hi8 in (0x89, 0x8B): return 'bcc', 'bt/bf'
        if hi8 in (0x8D, 0x8F): return 'bcc', 'bt/s,bf/s'
        return 'other', 'other8'
    if n == 9: return 'ld', 'mov.w @(d,pc),Rn'
    if n == 0xA: return 'bra', 'bra'
    if n == 0xB: return 'bra', 'bsr'
    if n == 0xC:
        s = hi8 & 0xF
        if s <= 2: return 'st', 'mov.x R0,@(d,GBR)'
        if s == 3: return 'sys', 'trapa'
        if s in (4, 5, 6): return 'ld', 'mov.x @(d,GBR),R0'
        if s == 7: return 'movr', 'mova'
        if s == 8: return 'cmp', 'tst #imm'
        if s in (9, 0xA, 0xB): return 'alu', 'and/xor/or #imm'
        if s == 0xC: return 'ld', 'tst.b #imm,@(R0,GBR)'
        return 'ld', 'and/xor/or.b #imm,@(R0,GBR)'
    if n == 0xD: return 'ld', 'mov.l @(d,pc),Rn'
    if n == 0xE: return 'movr', 'mov #imm,Rn'
    # F: FPU
    if lo == 0 or lo == 1: return 'fadd', 'fadd/fsub'
    if lo == 2: return 'fmul', 'fmul'
    if lo == 3: return 'fdiv', 'fdiv'
    if lo in (4, 5): return 'fcmp', 'fcmp'
    if lo in (6, 8, 9): return 'fld', 'fmov.s load'
    if lo in (7, 0xA, 0xB): return 'fst', 'fmov.s store'
    if lo == 0xC: return 'fmov', 'fmov FRm,FRn'
    if lo == 0xE: return 'fmac', 'fmac'
    if lo == 0xD:
        if m in (0, 1): return 'fmov', 'fsts/flds'
        if m == 2: return 'fcvt', 'float'
        if m == 3: return 'fcvt', 'ftrc'
        if m in (4, 5, 8, 9): return 'fmov', 'fneg/fabs/fldi'
        if m == 6 or m == 7: return 'fdiv', 'fsqrt/fsrra'
        if m in (0xA, 0xB): return 'fcvt', 'fcnv'
        if m == 0xE: return 'fdot', 'fipr'
        if m == 0xF:
            if x in (0xF3FD, 0xFBFD): return 'fctl', 'fschg/frchg'
            return 'fdot', 'ftrv'
        if m == 0xC: return 'fctl', 'fsca'
    return 'other', 'otherF'
GROUPS = ['ld', 'st', 'movr', 'alu', 'cmp', 'shift', 'mul', 'mac', 'bra', 'bcc', 'jmp', 'rts', 'sys', 'fld', 'fst', 'fmov', 'fadd', 'fmul', 'fmac', 'fdot', 'fdiv', 'fcvt', 'fcmp', 'fctl', 'other']
