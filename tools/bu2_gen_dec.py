#!/usr/bin/env python3
"""bu2_gen_dec.py <max step> <out.sv> : generates the two-stage decoder rtl/bu2/bu2_dec.sv of the incremental 200 MHz SH-4 from the instruction table below.
   Stage A (registers): one match line per instruction pattern (a masked compare of the 16-bit opcode, <= 2 LUT levels) + a copy of the opcode.
   Stage B (registers): every control bit = OR of match lines (+ AND of an opcode field for the register indices / immediates).
   The table says which step first needs an instruction; the decoder of step N only holds the entries with step <= N."""
import sys, re, os
NOFSEQ = bool(os.environ.get('BU2_NOFSEQ'))      # ablation: the FP patterns without the sequencer
maxstep = int(sys.argv[1]); out = sys.argv[2]
TSW = 23
# attributes: a,b = source register of operand a / b ('n' ir[11:8], 'm' ir[7:4], '0' R0); w = destination ('n', '0'); imm = 'sx8' | 'zx8'; bimm: operand b is the immediate
# xc: one-hot X controls (see bu_x); ts: T select index; wt: writes T; rt: reads T; late: result ready one stage later (SHAD / SHLD)
T = []
def E(step, name, pat, **k):
    pat = pat.replace('_', '').replace(' ', ''); assert len(pat) == 16, name
    T.append(dict(step=step, name=name, pat=pat, **k))
# ---- step 2: the first execute slice
E(2, 'NOP',   '0000000000001001')
E(2, 'MOVI',  '1110nnnniiiiiiii', w='n', imm='sx8', bimm=1, xc=['mov'])
E(2, 'MOV',   '0110nnnnmmmm0011', w='n', b='m', xc=['mov'])
E(2, 'ADD',   '0011nnnnmmmm1100', a='n', b='m', w='n', xc=['add'])
E(2, 'ADDI',  '0111nnnniiiiiiii', a='n', w='n', imm='sx8', bimm=1, xc=['add'])
E(2, 'SUB',   '0011nnnnmmmm1000', a='n', b='m', w='n', xc=['add', 'inv', 'cin1'])
E(2, 'AND',   '0010nnnnmmmm1001', a='n', b='m', w='n', xc=['and'])
E(2, 'OR',    '0010nnnnmmmm1011', a='n', b='m', w='n', xc=['or'])
E(2, 'XOR',   '0010nnnnmmmm1010', a='n', b='m', w='n', xc=['xor'])
E(2, 'NOT',   '0110nnnnmmmm0111', b='m', w='n', xc=['not'])
E(2, 'ANDI',  '11001001iiiiiiii', a='0', w='0', imm='zx8', bimm=1, xc=['and'])
E(2, 'ORI',   '11001011iiiiiiii', a='0', w='0', imm='zx8', bimm=1, xc=['or'])
E(2, 'XORI',  '11001010iiiiiiii', a='0', w='0', imm='zx8', bimm=1, xc=['xor'])
# ---- step 3: carries, negates, extends, swaps (no T flags yet except the carry in / out)
E(3, 'NEG',   '0110nnnnmmmm1011', b='m', w='n', xc=['add', 'inv', 'zero', 'cin1'])
E(3, 'EXTUB', '0110nnnnmmmm1100', b='m', w='n', xc=['pm2'])
E(3, 'EXTUW', '0110nnnnmmmm1101', b='m', w='n', xc=['pm3'])
E(3, 'EXTSB', '0110nnnnmmmm1110', b='m', w='n', xc=['pm0'])
E(3, 'EXTSW', '0110nnnnmmmm1111', b='m', w='n', xc=['pm1'])
E(3, 'SWAPB', '0110nnnnmmmm1000', b='m', w='n', xc=['pm4'])
E(3, 'SWAPW', '0110nnnnmmmm1001', b='m', w='n', xc=['pm5'])
E(3, 'XTRCT', '0010nnnnmmmm1101', a='n', b='m', w='n', xc=['pm6'])
E(4, 'ADDC',  '0011nnnnmmmm1110', a='n', b='m', w='n', xc=['add', 'cint'], wt=1, rt=1, ts=0)
E(4, 'SUBC',  '0011nnnnmmmm1010', a='n', b='m', w='n', xc=['add', 'inv', 'cinnt'], wt=1, rt=1, ts=1)
E(4, 'NEGC',  '0110nnnnmmmm1010', b='m', w='n', xc=['add', 'inv', 'zero', 'cinnt'], wt=1, rt=1, ts=1)
E(4, 'ADDV',  '0011nnnnmmmm1111', a='n', b='m', w='n', xc=['add'], wt=1, ts=2)
E(4, 'SUBV',  '0011nnnnmmmm1011', a='n', b='m', w='n', xc=['add', 'inv', 'cin1'], wt=1, ts=2)
# ---- step 5: compares, T bit
E(5, 'CMPEQ', '0011nnnnmmmm0000', a='n', b='m', xc=[], wt=1, ts=6)
E(5, 'CMPHS', '0011nnnnmmmm0010', a='n', b='m', xc=['inv', 'cin1'], wt=1, ts=0)
E(5, 'CMPGE', '0011nnnnmmmm0011', a='n', b='m', xc=['inv', 'cin1', 'sgn'], wt=1, ts=0)
E(5, 'CMPHI', '0011nnnnmmmm0110', a='n', b='m', xc=['inv'], wt=1, ts=0)
E(5, 'CMPGT', '0011nnnnmmmm0111', a='n', b='m', xc=['inv', 'sgn'], wt=1, ts=0)
E(5, 'CMPPZ', '0100nnnn00010001', a='n', xc=[], wt=1, ts=7)
E(5, 'CMPPL', '0100nnnn00010101', a='n', xc=[], wt=1, ts=8)
E(5, 'CMPSTR','0010nnnnmmmm1100', a='n', b='m', xc=[], wt=1, ts=9)
E(5, 'TST',   '0010nnnnmmmm1000', a='n', b='m', xc=[], wt=1, ts=10)
E(5, 'TSTI',  '11001000iiiiiiii', a='0', imm='zx8', bimm=1, xc=[], wt=1, ts=10)
E(5, 'CMPEQI','10001000iiiiiiii', a='0', imm='sx8', bimm=1, xc=[], wt=1, ts=6)
E(5, 'CLRT',  '0000000000001000', wt=1, xc=[])
E(5, 'SETT',  '0000000000011000', wt=1, ts=11, xc=[])
E(5, 'MOVT',  '0000nnnn00101001', w='n', rt=1, xc=['pm7'])
E(5, 'DT',    '0100nnnn00010000', a='n', w='n', imm='m1', bimm=1, xc=['add'], wt=1, ts=3)
# ---- step 6: shifts, rotates (T = shifted-out bit through ts 5)
for nm, pat, x, rt, ts in [('SHLL','0100nnnn00000000','sh0',0,5), ('SHAL','0100nnnn00100000','sh0',0,5), ('SHLR','0100nnnn00000001','sh1',0,4), ('SHAR','0100nnnn00100001','sh2',0,4),
                       ('ROTL','0100nnnn00000100','sh3',0,5), ('ROTR','0100nnnn00000101','sh4',0,4), ('ROTCL','0100nnnn00100100','sh5',1,5), ('ROTCR','0100nnnn00100101','sh6',1,4)]:
    E(6, nm, pat, a='n', w='n', xc=[x], wt=1, rt=rt, ts=ts)
for nm, pat, x in [('SHLL2','0100nnnn00001000','sh7'), ('SHLR2','0100nnnn00001001','sh8'), ('SHLL8','0100nnnn00011000','sh9'), ('SHLR8','0100nnnn00011001','sh10'),
                   ('SHLL16','0100nnnn00101000','sh11'), ('SHLR16','0100nnnn00101001','sh12')]:
    E(6, nm, pat, a='n', w='n', xc=[x])
E(7, 'SHAD',  '0100nnnnmmmm1100', a='n', b='m', w='n', xc=['shad'], late=1)
E(7, 'SHLD',  '0100nnnnmmmm1101', a='n', b='m', w='n', xc=['shld'], late=1)
# ---- step 7: branches (the target of a relative branch is computed in decode, a register-indirect one is taken from operand a)
E(7, 'BT',   '10001001dddddddd', br=['bt'])
E(7, 'BF',   '10001011dddddddd', br=['bf'])
E(7, 'BTS',  '10001101dddddddd', br=['bt', 'dly'])
E(7, 'BFS',  '10001111dddddddd', br=['bf', 'dly'])
E(7, 'BRA',  '1010dddddddddddd', br=['dly'])
E(7, 'BSR',  '1011dddddddddddd', br=['dly', 'wpr'])
E(7, 'JMP',  '0100nnnn00101011', a='n', xc=['add'], br=['dly', 'ind'])
E(7, 'JSR',  '0100nnnn00001011', a='n', xc=['add'], br=['dly', 'ind', 'wpr'])
E(7, 'RTS',  '0000000000001011', xc=['add'], br=['dly', 'rts'])
# BRAF / BSRF Rn: delayed branch to pc + 4 + Rn: the adder of X forms the target (operand a + the pc-relative immediate with displacement 0), the redirect takes it from there (`brf`: a late indirect branch)
E(7, 'BRAF', '0000nnnn00100011', a='n', bimm=1, pcimm=1, xc=['add'], br=['dly', 'ind', 'brf'])
E(7, 'BSRF', '0000nnnn00000011', a='n', bimm=1, pcimm=1, xc=['add'], br=['dly', 'ind', 'brf', 'wpr'])
# ---- step 8: stores (operand a = base, b = index R0 or the displacement as an immediate, c = the data; the address is the adder's result)
for nm, lo, sz in [('STB', '0000', 0), ('STW', '0001', 1), ('STL', '0010', 2)]:
    E(8, nm, '0010nnnnmmmm' + lo, a='n', c='m', st=1, sz=sz, xc=['add'])
for nm, lo, sz in [('STB0', '0100', 0), ('STW0', '0101', 1), ('STL0', '0110', 2)]:
    E(8, nm, '0000nnnnmmmm' + lo, a='n', b='0', c='m', st=1, sz=sz, xc=['add'])
E(8, 'STLD', '0001nnnnmmmmdddd', a='n', c='m', st=1, sz=2, imm='d4x4', bimm=1, xc=['add'])
E(8, 'STBD', '10000000nnnndddd', a='m', c='0', st=1, sz=0, imm='d4x1', bimm=1, xc=['add'])
E(8, 'STWD', '10000001nnnndddd', a='m', c='0', st=1, sz=1, imm='d4x2', bimm=1, xc=['add'])
# ---- step 9: loads (the data is written to the register file at the end of M2; consumers wait for it)
for nm, lo, sz in [('LDB', '0000', 0), ('LDW', '0001', 1), ('LDL', '0010', 2)]:
    E(9, nm, '0110nnnnmmmm' + lo, a='m', w='n', ld=1, sz=sz, xc=['add'])
for nm, lo, sz in [('LDB0', '1100', 0), ('LDW0', '1101', 1), ('LDL0', '1110', 2)]:
    E(9, nm, '0000nnnnmmmm' + lo, a='m', b='0', w='n', ld=1, sz=sz, xc=['add'])
E(9, 'LDLD', '0101nnnnmmmmdddd', a='m', w='n', ld=1, sz=2, imm='d4x4', bimm=1, xc=['add'])
E(9, 'LDBD', '10000100mmmmdddd', a='m', w='0', ld=1, sz=0, imm='d4x1', bimm=1, xc=['add'])
E(9, 'LDWD', '10000101mmmmdddd', a='m', w='0', ld=1, sz=1, imm='d4x2', bimm=1, xc=['add'])
# ---- step 10: PC-relative (literal pool) loads and MOVA: the address / value is the decoder's pc-relative adder result
E(10, 'LDLPC', '1101nnnndddddddd', w='n', ld=1, sz=2, bimm=1, pcimm=1, xc=['add'])
E(10, 'LDWPC', '1001nnnndddddddd', w='n', ld=1, sz=1, bimm=1, pcimm=1, xc=['add'])
E(10, 'MOVA',  '11000111dddddddd', w='0', bimm=1, pcimm=1, xc=['mov'])
# ---- step 11: pointer-modify loads / stores: the decoder emits a second micro-op (ADD #+-size,Rn) for the instruction (the front waits one clock, stage C re-emits itself)
for nm, lo, sz in [('LDBP', '0100', 0), ('LDWP', '0101', 1), ('LDLP', '0110', 2)]:
    E(11, nm, '0110nnnnmmmm' + lo, a='m', w='n', ld=1, sz=sz, mod=1, xc=['add'])
for nm, lo, sz, k in [('STBM', '0100', 0, 'n1'), ('STWM', '0101', 1, 'n2'), ('STLM', '0110', 2, 'n4')]:
    E(11, nm, '0010nnnnmmmm' + lo, a='n', c='m', st=1, sz=sz, mod=1, mpre=1, imm=k, bimm=1, xc=['add'])
# ---- step 12: system registers living in the register file (PR = 24, GBR = 25), GBR addressing, RTS through operand a, the PR write of BSR / JSR as a second micro-op
E(12, 'STSPR',  '0000nnnn00101010', b='p', w='n', xc=['mov'])
E(12, 'LDSPR',  '0100nnnn00101010', b='n', w='p', xc=['mov'])
E(12, 'STCGBR', '0000nnnn00010010', b='g', w='n', xc=['mov'])
E(12, 'LDCGBR', '0100nnnn00011110', b='n', w='g', xc=['mov'])
E(12, 'STSLPR', '0100nnnn00100010', a='n', c='p', st=1, sz=2, mod=1, mpre=1, imm='n4', bimm=1, xc=['add'])
E(12, 'LDSLPR', '0100nnnn00100110', a='n', w='p', ld=1, sz=2, mod=1, xc=['add'])
E(12, 'STCLGBR','0100nnnn00010011', a='n', c='g', st=1, sz=2, mod=1, mpre=1, imm='n4', bimm=1, xc=['add'])
E(12, 'LDCLGBR','0100nnnn00010111', a='n', w='g', ld=1, sz=2, mod=1, xc=['add'])
for nm, lo, sz, k in [('LDBG', '0100', 0, 'zx8'), ('LDWG', '0101', 1, 'z8x2'), ('LDLG', '0110', 2, 'z8x4')]:
    E(12, nm, '110001' + format(sz, '02b') + 'dddddddd'.replace('d', 'd'), a='g', w='0', ld=1, sz=sz, imm=k, bimm=1, xc=['add'])
for nm, sz, k in [('STBG', 0, 'zx8'), ('STWG', 1, 'z8x2'), ('STLG', 2, 'z8x4')]:
    E(12, nm, '110000' + format(sz, '02b') + 'dddddddd', a='g', c='0', st=1, sz=sz, imm=k, bimm=1, xc=['add'])
# ---- step 13: the multiplier (MUL.L / MULS.W / MULU.W / DMULS.L / DMULU.L) and MACH / MACL as register-file entries 27 / 26 (STS / LDS); DMUL emits a second micro-op (MACH)
E(13, 'STSMACH', '0000nnnn00001010', b='h', w='n', xc=['mov'])
E(13, 'STSMACL', '0000nnnn00011010', b='q', w='n', xc=['mov'])
E(13, 'LDSMACH', '0100nnnn00001010', b='n', w='h', xc=['mov'])
E(13, 'LDSMACL', '0100nnnn00011010', b='n', w='q', xc=['mov'])
E(13, 'MULL',    '0000nnnnmmmm0111', a='n', b='m', w='q', xc=['mul'])
E(13, 'MULSW',   '0010nnnnmmmm1111', a='n', b='m', w='q', xc=['mul', 'mmw', 'mslo'])
E(13, 'MULUW',   '0010nnnnmmmm1110', a='n', b='m', w='q', xc=['mul', 'mmw'])
E(13, 'DMULSL',  '0011nnnnmmmm1101', a='n', b='m', w='q', dm=1, xc=['mul', 'mshi'])
E(13, 'DMULUL',  '0011nnnnmmmm0101', a='n', b='m', w='q', dm=1, xc=['mul'])
# ---- step 15: DIV0U / DIV0S / DIV1 (Q and M live in bu2_tflag; DIV1: operand a is shifted left with T at RR, b is inverted (and cin set) when Q == M)
E(15, 'DIV0U', '0000000000011001', wt=1, ts=12)
E(15, 'DIV0S', '0010nnnnmmmm0111', a='n', b='m', wt=1, ts=13)
E(15, 'DIV1',  '0011nnnnmmmm0100', a='n', b='m', w='n', xc=['add', 'div'], wt=1, rt=1, rq=1, ts=14)
# ---- step 16: read-modify-write bytes at @(R0,GBR): three micro-ops: LD.B tmp(28), @(R0,GBR) ; tmp = tmp op #imm (TST.B: T = (tmp & #imm) == 0, no third) ; ST.B tmp, @(R0,GBR)
for nm, pat, k in [('ANDBG', '11001101', 'and'), ('ORBG', '11001111', 'or'), ('XORBG', '11001110', 'xor'), ('TSTBG', '11001100', 'tst')]:
    E(16, nm, pat + 'iiiiiiii', a='g', b='0', w='t', ld=1, sz=0, rmw=k, imm='zx8', xc=['add'])
# TAS.B @Rn: load the byte, T = (byte == 0) while it is OR-ed with 0x80, store it back (the same three micro-ops as OR.B; the base register of the store is Rn again: `u_rn`)
E(16, 'TASB', '0100nnnn00011011', a='n', w='t', ld=1, sz=0, rmw='or', imm='c80', xc=['add'], tas=1)
# ---- step 17: MOVCA.L R0,@Rn (a store of the write-through cache), PREF / OCBP / OCBWB @Rn (no effect; the source register is read)
E(17, 'MOVCA', '0000nnnn11000011', a='n', c='0', st=1, sz=2, xc=['add'])
E(17, 'PREF',  '0000nnnn10000011', a='n', st=1, sz=3, xc=['add','cop'])     # a store-like micro-op with size 3 (cop: no array write, no alignment check): the write buffer entry is the store-queue burst request of the bus side
E(17, 'OCBI',  '0000nnnn10010011', a='n', st=1, sz=0, xc=['add','cop'])     # cache maintenance: a store-like micro-op that writes nothing (bu2_dc: event + invalidate request through the fill FSM, token on the replay)
E(17, 'OCBP',  '0000nnnn10100011', a='n', st=1, sz=0, xc=['add','cop'])
E(17, 'OCBWB', '0000nnnn10110011', a='n')
# ---- step 18: SSR / SPC / VBR (register file entries 29 / 30 / 31): LDC / STC, LDC.L / STC.L
for nm, L, lo in [('SSR', 'S', '0011'), ('SPC', 'C', '0100'), ('VBR', 'V', '0010')]:
    E(18, 'LDC' + nm, '0100nnnn' + lo + '1110', b='n', w=L, xc=['mov'])
    if nm == 'SSR': E(18, 'STC' + nm, '0000nnnn' + lo + '0010', a=L, w='n', imm='ssrm', bimm=1, xc=['and'])        # SSR keeps only the bits SR defines (MD RB BL FD M Q IMASK S T): the others read 0
    else: E(18, 'STC' + nm, '0000nnnn' + lo + '0010', b=L, w='n', xc=['mov'])
    E(18, 'LDCL' + nm, '0100nnnn' + lo + '0111', a='n', w=L, ld=1, sz=2, mod=1, xc=['add'])
    E(18, 'STCL' + nm, '0100nnnn' + lo + '0011', a='n', c=L, st=1, sz=2, mod=1, mpre=1, imm='n4', bimm=1, xc=['add'])
# ---- step 19: SR (MD RB BL FD IMASK S in bu2_tflag, with T Q M), CLRS / SETS, the other register bank (LDC / STC Rn_BANK). An SR write serializes: the micro-ops behind it are squashed
#      and refetched (ts class 18 = SER, on the LAST micro-op of the instruction); class 15 = SR written from the result, 16 / 17 = CLRS / SETS, 19 = T unchanged
E(19, 'LDCSR',  '0100nnnn00001110', b='n', xc=['mov'], wt=1, ts=[15, 18])
E(19, 'STCSR',  '0000nnnn00000010', w='n', xc=['srrd'], rt=1)
E(19, 'LDCLSR', '0100nnnn00000111', a='n', ld=1, sz=2, mod=1, xc=['add'], wt=1, ts=[15], serm=1)
E(19, 'STCLSR', '0100nnnn00000011', a='n', st=1, sz=2, mod=1, mpre=1, imm='n4', bimm=1, xc=['add', 'csr'], rt=1)
E(19, 'STCSGR', '0000nnnn00111010', b='F', w='n', xc=['mov'])                       # STC SGR,Rn / STC.L SGR,@-Rn: SGR is read as R15 (the value of R15 at the last exception, as long as the handler has not changed R15)
E(19, 'STCLSGR', '0100nnnn00110010', a='n', c='F', st=1, sz=2, mod=1, mpre=1, imm='n4', bimm=1, xc=['add'])
E(19, 'CLRS',   '0000000001001000', wt=1, ts=[16, 18, 19])
E(19, 'SETS',   '0000000001011000', wt=1, ts=[17, 18, 19])
E(19, 'LDCBK',  '0100nnnn1mmm1110', b='n', w='B', xc=['mov'])
E(19, 'STCBK',  '0000nnnn1mmm0010', b='B', w='n', xc=['mov'])
E(19, 'LDCLBK', '0100nnnn1mmm0111', a='n', w='B', ld=1, sz=2, mod=1, xc=['add'])
E(19, 'STCLBK', '0100nnnn1mmm0011', a='n', c='B', st=1, sz=2, mod=1, mpre=1, imm='n4', bimm=1, xc=['add'])
# ---- step 20: exceptions: RTE, TRAPA, SLEEP / LDTLB (no effect); `priv`: privileged (illegal in user mode), `noslot`: illegal in a delay slot, `trap`: TRAPA
E(20, 'RTE',    '0000000000101011', a='C', b='S', xc=['mov'], br=['dly', 'ind'], wt=1, ts=[15])
E(20, 'TRAPA',  '11000011iiiiiiii', imm='zx8', trap=1)
E(20, 'SLEEP',  '0000000000011011', st=1, sz=1, xc=['add', 'cop'])      # a store-like micro-op with size 1 (cop): replays itself until an interrupt can be taken (bu2_dc `slp`)
E(20, 'LDTLB',  '0000000000111000')
# LDC Rm,DBR / STC DBR,Rn (the debug base register: the boot ROM keeps a value in it): a store / an uncached load of the wrapper's window (0xE3FC0000 | opcode << 2) like LDS Rm,FPUL / STS FPUL,Rn without the FPU
# disable check; bu2_top keeps the register (f_dbr / dq_dbr) and does not pass these opcodes to the FPU
E(23, 'LDCDBR', '0100nnnn11111010', c='n', st=1, sz=2, imm='fpa', bimm=1, xc=['add'])
E(23, 'STCDBR', '0000nnnn11111010', w='n', ld=1, sz=2, imm='fpa', bimm=1, xc=['add'])
for _e in T:
    if _e['name'] in ('RTE', 'SLEEP', 'LDTLB', 'LDCSR', 'STCSR', 'LDCLSR', 'STCLSR', 'LDCBK', 'STCBK', 'LDCLBK', 'STCLBK') or _e['name'][:3] in ('LDC', 'STC') and _e['name'][3:].lstrip('L') in ('SSR', 'SPC', 'VBR', 'SGR', 'DBR'):
        _e['priv'] = 1
    if _e['name'] in ('BT', 'BF', 'BTS', 'BFS', 'BRA', 'BSR', 'JMP', 'JSR', 'RTS', 'LDLPC', 'LDWPC', 'MOVA', 'TRAPA', 'RTE', 'LDCSR', 'LDCLSR', 'BRAF', 'BSRF'):
        _e['noslot'] = 1
# ---- step 21: MACH / MACL with the pointer forms, CLRMAC (two micro-ops: MACL <= 0, MACH <= 0)
E(21, 'STSLMACH', '0100nnnn00000010', a='n', c='h', st=1, sz=2, mod=1, mpre=1, imm='n4', bimm=1, xc=['add'])
E(21, 'STSLMACL', '0100nnnn00010010', a='n', c='q', st=1, sz=2, mod=1, mpre=1, imm='n4', bimm=1, xc=['add'])
E(21, 'LDSLMACH', '0100nnnn00000110', a='n', w='h', ld=1, sz=2, mod=1, xc=['add'])
E(21, 'LDSLMACL', '0100nnnn00010110', a='n', w='q', ld=1, sz=2, mod=1, xc=['add'])
E(21, 'CLRMAC',   '0000000000101000', w='q', bimm=1, mpre=1, clr=1, xc=['mov'])
# ---- step 23: the FPU (a coprocessor in the wrapper behind the in-order store / uncached-load channels, docs/cpu-200mhz-incremental.md "The FPU").
#      FP instruction without integer operands = a store of size 2 to the magic address 0xE3FC0000 | (opcode << 2) (the wrapper consumes it: `FPA`); FP -> integer (STS FPUL / FPSCR, FCMP -> T) = a load
#      from a magic address (`FPX`, uncached); LDS Rm,FPUL / FPSCR = a magic store with the data of Rm; FMOV loads = LD tmp(28), then a magic store with the data of 28 (the wrapper writes FRn);
#      FMOV stores = `STFP` (a store-like micro-op, size 3, cop: the write buffer entry carries {1, FR number}, the wrapper replaces it by the register's value; a valid cache line of its index is invalidated)
FPOPS = [('FADD', '1111nnnnmmmm0000'), ('FSUB', '1111nnnnmmmm0001'), ('FMUL', '1111nnnnmmmm0010'), ('FDIV', '1111nnnnmmmm0011'), ('FMAC', '1111nnnnmmmm1110'), ('FMOVR', '1111nnnnmmmm1100'),
         ('FSTS', '1111nnnn00001101'), ('FLDS', '1111nnnn00011101'), ('FLOAT', '1111nnnn00101101'), ('FTRC', '1111nnnn00111101'), ('FNEG', '1111nnnn01001101'), ('FABS', '1111nnnn01011101'),
         ('FSQRT', '1111nnnn01101101'), ('FSRRA', '1111nnnn01111101'), ('FLDI0', '1111nnnn10001101'), ('FLDI1', '1111nnnn10011101'), ('FCNVSD', '1111nnn010101101'), ('FCNVDS', '1111nnn010111101'),
         ('FIPR', '1111nnmm11101101'), ('FTRV', '1111nn0111111101'), ('FSCA', '1111nnn011111101'), ('FRCHG', '1111101111111101')]
FEXOPS = ('FADD', 'FSUB', 'FMUL', 'FDIV', 'FMAC', 'FLOAT', 'FTRC', 'FSQRT', 'FSRRA', 'FCNVSD', 'FCNVDS', 'FIPR', 'FTRV', 'FSCA')      # arithmetic that can raise an FPU exception: followed by the check when FPSCR says exceptions are possible
for _nm, _pt in FPOPS:
    if _nm in FEXOPS:
        E(23, _nm, _pt, st=1, sz=2, imm='fpa', bimm=1, xc=['add', 'fpk'], fpu=1, gate='n')                                  # FPSCR says no exception is possible: a plain command
        E(23, _nm + '_S', _pt, w='t', ld=1, sz=2, imm='fpa', bimm=1, xc=['add'], fpu=1, fpq='fexs', gate='s')       # exceptions possible: the command is an uncached read (the wrapper executes it and answers bit 1 = exception), then CHK (faults when bit 1 is set)
    else: E(23, _nm, _pt, st=1, sz=2, imm='fpa', bimm=1, xc=['add', 'fpk'], fpu=1)
E(23, 'FSCHG',   '1111001111111101', st=1, sz=2, imm='fpa', bimm=1, xc=['add', 'fpk'], fpu=1, fpq='fsch')                          # the command, then a micro-op that toggles SZ at M4, serializing (the decoder of the instructions behind sees the new SZ): a serializing STORE would lose its push when the write buffer is full
E(23, 'LDSFPUL', '0100nnnn01011010', c='n', st=1, sz=2, imm='fpa', bimm=1, xc=['add', 'fpk'], fpu=1)
E(23, 'LDSFPSCR','0100nnnn01101010', c='n', st=1, sz=2, imm='fpa', bimm=1, xc=['add', 'fpk'], fpu=1, fpq='ldsf')                  # the command with the data, then a micro-op that takes SZ / the exception bits from the data at M4, serializing
E(23, 'STSFPUL', '0000nnnn01011010', fpu=1, fpq='stsx')                                                                    # (a micro-op that does nothing, then the read of the window: the replay of the read runs 6 clocks later, when the coprocessor's answer has come)
E(23, 'STSFPSCR','0000nnnn01101010', fpu=1, fpq='stsx')
E(23, 'LDSLFP',  '0100nnnn01010110', a='n', w='t', ld=1, sz=2, xc=['add'], fpu=1, fpq='ldsl')                              # LDS.L @Rm+,FPUL (bit 5 of the opcode = 0)
E(23, 'LDSLFS',  '0100nnnn01100110', a='n', w='t', ld=1, sz=2, xc=['add'], fpu=1, fpq='ldslf')                             # LDS.L @Rm+,FPSCR
E(23, 'STSLFP',  '0100nnnn01010010', w='t', ld=1, sz=2, imm='fpa', bimm=1, xc=['add'], fpu=1, fpq='stsl')                  # STS.L FPUL,@-Rn: FPX -> 28, ST 28, ADD
E(23, 'STSLFS',  '0100nnnn01100010', w='t', ld=1, sz=2, imm='fpa', bimm=1, xc=['add'], fpu=1, fpq='stsl')
E(23, 'FCMPEQ',  '1111nnnnmmmm0100', w='t', ld=1, sz=2, imm='fpa', bimm=1, xc=['add'], fpu=1, fpq='fcmp', gate='n')        # FCMP: an uncached read executes it and answers {exception, ~T}: LD 28, TST #1,28        # FCMP: an uncached read executes it and answers {exception, ~T}: LD 28, TST #1,28
E(23, 'FCMPGT',  '1111nnnnmmmm0101', w='t', ld=1, sz=2, imm='fpa', bimm=1, xc=['add'], fpu=1, fpq='fcmp', gate='n')
E(23, 'FCMPEQ_S','1111nnnnmmmm0100', w='t', ld=1, sz=2, imm='fpa', bimm=1, xc=['add'], fpu=1, fpq='fcmps', gate='s')      # ... with exceptions possible: LD 28, CHK 28, TST #1,28
E(23, 'FCMPGT_S','1111nnnnmmmm0101', w='t', ld=1, sz=2, imm='fpa', bimm=1, xc=['add'], fpu=1, fpq='fcmps', gate='s')
E(23, 'FMOVLD',  '1111nnnnmmmm1000', a='m', ld=1, sz=2, xc=['add', 'fpl'], fpu=1, fpq='fld')                               # FMOV @Rm,FRn: LD 28, command with the data of 28
E(23, 'FMOVLP',  '1111nnnnmmmm1001', a='m', ld=1, sz=2, xc=['add', 'fpl'], fpu=1, fpq='fldp')
E(23, 'FMOVLR0', '1111nnnnmmmm0110', a='m', b='0', ld=1, sz=2, xc=['add', 'fpl'], fpu=1, fpq='fldr0')
E(23, 'FMOVST',  '1111nnnnmmmm1010', a='n', st=1, sz=3, xc=['add', 'cop', 'fps'], fpu=1, fpq='fst')                         # FMOV FRm,@Rn: STFP (no command in front)
E(23, 'FMOVSM',  '1111nnnnmmmm1011', a='n', st=1, sz=3, imm='infp', bimm=1, xc=['add', 'cop', 'fps'], fpu=1, fpq='fstm')
E(23, 'FMOVSR0', '1111nnnnmmmm0111', a='n', b='0', w='t', xc=['add'], fpu=1, fpq='fstr0')                                    # FMOV FRm,@(R0,Rn): ADD 28 = Rn + R0, then the STFP micro-ops with base 28
# ---- step 24: MAC.L / MAC.W @Rm+,@Rn+ (docs/cpu-200mhz-incremental.md "MAC.W / MAC.L"). Micro-op 1 = the load of @Rn (the data goes to the multiplier unit, not to a register: xc ma1; a = Rn; the source c = Rm is read only so that
#      the hazard compare of this first micro-op covers both pointers; nbp: every source waits for the register file, the later micro-ops read Rm / Rn from it without a compare); the micro-ops 2 .. N come from the step table (FPSEQ 'macl' / 'macw')
E(24, 'MACL', '0000nnnnmmmm1111', a='n', c='m', w='t', ld=1, sz=2, xc=['add', 'ma1'], nbp=1, fpq='mac')
E(24, 'MACW', '0100nnnnmmmm1111', a='n', c='m', w='t', ld=1, sz=1, xc=['add', 'ma1'], nbp=1, fpq='mac')
T = [e for e in T if e['step'] <= maxstep]
if maxstep >= 12:
    for e in T:
        if e['name'] == 'RTS': e['a'] = 'p'; e['br'] = ['dly', 'ind', 'rts']
        if e['name'] in ('BSR', 'JSR', 'BSRF', 'BRAF'): e['prw'] = 1       # (the second micro-op of BRAF writes the scratch register: it only delays the slot by one clock, the target comes from the adder of X)
for e in T:
    if e.get('bimm'): e['xc'] = list(e.get('xc', [])) + ['bimm']
XC = ['bimm','add','inv','zero','cin1','cint','cinnt','div','sgn','shpre','lt0','lt1','lt2','lt3','hl1','hr1','hl2','hr2','hl8','hr8','hl16','hr16','hf0a31','hf0t','hf31a31','hf31a0','hf31t'] + ['pm%d' % i for i in range(8)] + ['shad', 'shld', 'mul', 'mulh', 'mmw', 'mshi', 'mslo', 'srrd', 'csr', 'cop', 'fps', 'fpc', 'ma1', 'ma2', 'acl', 'ach', 'acs', 'fpk', 'fpl']
# the table's short names -> the X control bits: the logic group is one 4-bit truth table (lt0..lt3 = f(a,b) for {a,b} = 00, 01, 10, 11), the shifters are premerged by source position
XMAP = {'and': ['lt3'], 'or': ['lt1', 'lt2', 'lt3'], 'xor': ['lt1', 'lt2'], 'not': ['lt0', 'lt2'], 'mov': ['lt1', 'lt3'],
        'sh0': ['hl1'], 'sh1': ['hr1'], 'sh2': ['hr1', 'hf31a31'], 'sh3': ['hl1', 'hf0a31'], 'sh4': ['hr1', 'hf31a0'], 'sh5': ['hl1', 'hf0t'], 'sh6': ['hr1', 'hf31t'],
        'sh7': ['hl2'], 'sh8': ['hr2'], 'sh9': ['hl8'], 'sh10': ['hr8'], 'sh11': ['hl16'], 'sh12': ['hr16']}
for e in T:
    xs = []
    for x in e.get('xc', []): xs += XMAP.get(x, [x])
    e['xc'] = xs
used = list(XC)      # fixed positions: bits no instruction of this step uses are constant 0 (Quartus removes them)
def cond(pat):
    mask = int(''.join('1' if c in '01' else '0' for c in pat), 2); val = int(''.join('1' if c == '1' else '0' for c in pat), 2)
    return mask, val
def irsrc(e, mask, val):
    if e['name'] in ('MACL', 'MACW'): return 'irg'      # MAC.L / MAC.W: the opcode copy of the FP match lines (the integer copies drive enough patterns already)
    if e['name'].startswith('F') or e['name'] in ('LDSFPSCR', 'LDSFPUL', 'LDSLFP', 'STSFPSCR', 'STSFPUL', 'STSLFP'):
        if bin(mask).count('1') >= 13: return 'irh'      # the wide patterns (13 .. 16 bits compared: FSCHG FRCHG FTRV FSCA FCNVSD FCNVDS ...): a copy of their own, two LUT levels with a short first hop
        return 'irf' if (val >> 1) & 1 == 0 else 'irg'
    if (mask & 0xf000) != 0xf000: return 'ir'
    t = val >> 12
    return {0: 'ir', 13: 'ir', 14: 'ir', 4: 'ir1', 5: 'ir1', 2: 'ir2', 3: 'ir2', 6: 'ir2', 1: 'ir2', 7: 'ir2'}.get(t, 'ir3')
def orl(names): return ' | '.join('m_' + n for n in names) if names else "1'b0"
def sel(key, val): return [e['name'] for e in T if e.get(key) == val]
names = [e['name'] for e in T]
o = []
o.append('// generated by tools/bu2_gen_dec.py %d (do not edit): three-stage decoder. A: match lines (one per pattern); B: group flags (every one = OR of match lines); C: the fields / controls of the micro-op' % maxstep)
o.append('module bu2_dec0 (\n  input  logic clk, rst,\n  input  logic [15:0] irf, irg, irh, ir1, ir2, ir3,   // copies of the instruction word: irf / irg for the floating point match lines (irh: the wide ones), ir / ir1 / ir2 / ir3 for the others by the top nibble of the pattern (the fan-out of one register stays low)\n  input  logic adv_a, adv_b, adv_c, adv_cn, adv_cd,  // the pipe advances (registers of the caller; copies, one per stage)\n  input  logic rbk, md, fd, fsz, fser,    // SR.MD & SR.RB (bank), SR.MD (privileged), SR.FD (FPU disable), FPSCR.SZ, FPSCR says exceptions are possible\n  output logic u_flt, u_trap, u_nsl, u_fd, output logic [4:0] u_fi,\n                  // SR.MD & SR.RB: the banked registers R0-R7 are the second bank\n  input  logic flush,               // registered: clears the valid bits\n  input  logic [15:0] ir, input logic ir_pt, input logic ir_pk, input logic ir_v,\n  input  logic        c_w0, c_wt, c_st, input logic [4:0] c_w0i,   // the micro-ops in stage C (the copy of this stage), RR, X, M1, M2: the producers the hazard compare looks at\n  input  logic        d_w0, d_wt, d_st, input logic [4:0] d_w0i,\n  input  logic        x_w0, x_wt, x_st, input logic [4:0] x_w0i,\n  input  logic        m1_w0, m1_wt, input logic [4:0] m1_w0i,\n  input  logic        m2_w0, m2_wt, input logic [4:0] m2_w0i,\n  input  logic        c_ws, c_wl, d_ws, d_wl, x_ws, x_wl, m1_ws, m1_wl, m2_ws, m2_wl,       // class flags (valid and bypassable, valid and a load) of the producers\n\n  output logic        u_v,\n  output logic [4:0]  u_ra, u_rb, u_w0i,\n  output logic        u_uc, u_st,\n  output logic [1:0]  u_sz,\n  output logic [4:0]  u_rc,\n  output logic        u_ua, u_ub, u_w0, u_late, u_bimm, u_wt, u_rt, u_rq, u_unk, u_nbp, u_ws, u_wl, u_inh,\n  output logic        u_br, u_bt, u_bf, u_dly, u_wpr, u_ind, u_rts, u_brf,   // branch kind (a conditional branch has u_bt or u_bf, an unconditional one neither)\n  input  logic [31:1] ir_pc,        // pc of the instruction\n  output logic [31:0] u_tgt, u_pc4, // the target of a relative branch, pc + 4\n  output logic        u_ld, u_pcimm, u_seq, u_sec, seq_nxo,\n  output logic [2:0][5:0] h_lo, h_hm, h_hs, h_hl, output logic [4:0] h_t, output logic [5:0] h_q, output logic [3:0] h_st, output logic h_ov6,   // hazard compare, step 1 (registered at the entry of this stage): see bu2_decw\n  output logic [31:0] u_imm,\n  output logic [bu2_pkg::XCW-1:0] u_xc,\n  output logic [bu2_pkg::TSW-1:0] u_ts, output logic u_pt, u_pk, u_spec,\n  output logic fs_act, (* dont_merge, preserve *) output logic fs_actb, (* dont_merge, preserve *) output logic fs_actc, output logic [bu2_pkg::FSCW-1:0] fs_code, output logic [15:0] fs_fir   // the fields of an FP micro-op (step >= 2), muxed in stage C\n);')
o.append('  // ---- stage A')
o.append('  logic [15:0] a_ir; logic a_v; logic [31:1] a_pc;')
for n in names: o.append('  logic m_%s;' % n)
o.append('  always_ff @(posedge clk) begin')
o.append("    if (rst | flush) a_v <= 1'b0; else if (adv_a) a_v <= ir_v;")
o.append('    if (adv_a) begin')
o.append('      a_ir <= ir; a_pc <= ir_pc;')
for _i, e in enumerate(T):
    mask, val = cond(e['pat']); o.append("      m_%s <= ((%s & 16'h%04x) == 16'h%04x)%s;" % (e['name'], irsrc(e, mask, val), mask, val, {'s': ' & fser', 'n': ' & ~fser'}.get(e.get('gate'), '')))
o.append('    end')
o.append('  end')
groups = [('ua', [e for e in names if True]), ]
G = {}
G['ua'] = [e['name'] for e in T if e.get('a')]; G['ub'] = [e['name'] for e in T if e.get('b')]; G['w0'] = [e['name'] for e in T if e.get('w')]
G['late'] = [e['name'] for e in T if e.get('late')]; G['bimm'] = [e['name'] for e in T if e.get('bimm')]; G['wt'] = [e['name'] for e in T if e.get('wt')]; G['rt'] = [e['name'] for e in T if e.get('rt')]; G['rq'] = [e['name'] for e in T if e.get('rq')]
G['san'] = sel('a', 'n'); G['sam'] = sel('a', 'm'); G['sa0'] = sel('a', '0'); G['sbn'] = sel('b', 'n'); G['sbm'] = sel('b', 'm'); G['sb0'] = sel('b', '0')
for k in ['bt', 'bf', 'dly', 'wpr', 'ind', 'rts', 'brf']: G['br' + k] = [e['name'] for e in T if k in e.get('br', [])]
G['br'] = [e['name'] for e in T if e.get('br')]
G['sap'] = sel('a','p'); G['sag'] = sel('a','g'); G['sbp'] = sel('b','p'); G['sbg'] = sel('b','g'); G['scp'] = sel('c','p'); G['scg'] = sel('c','g'); G['wpr'] = sel('w','p'); G['wgb'] = sel('w','g'); G['prw'] = [e['name'] for e in T if e.get('prw')]
SYSX = {'S': 29, 'C': 30, 'V': 31}      # SSR, SPC, VBR: register file entries
for L in SYSX:
    for k in 'abc': G['s%s%s' % (k, L)] = sel(k, L)
    G['w' + L] = sel('w', L)
for k in 'abc': G['s%sB' % k] = sel(k, 'B')
for k in 'bc': G['s%sF' % k] = sel(k, 'F')
G['wB'] = sel('w', 'B'); G['serm'] = [e['name'] for e in T if e.get('serm')]
G['ldsame'] = [e['name'] for e in T if e.get('mod') and e.get('ld') and e.get('w') == 'n']
G['priv'] = [e['name'] for e in T if e.get('priv')]; G['noslot'] = [e['name'] for e in T if e.get('noslot')]; G['trap'] = [e['name'] for e in T if e.get('trap')]; G['known'] = [e['name'] for e in T]
G['wtm'] = sel('w','t'); G['rmw'] = [e['name'] for e in T if e.get('rmw')]; G['rmtas'] = [e['name'] for e in T if e.get('tas')]; G['ic80'] = sel('imm', 'c80')
for kk in ('and', 'or', 'xor', 'tst'): G['rm' + kk] = [e['name'] for e in T if e.get('rmw') == kk]
G['sbq'] = sel('b','q'); G['sbh'] = sel('b','h'); G['hbp'] = sel('b','p') + sel('b','q') + sel('b','h'); G['wq'] = sel('w','q'); G['wh'] = sel('w','h'); G['dm'] = [e['name'] for e in T if e.get('dm')]; G['ps'] = [e['name'] for e in T if e.get('dm') or e.get('prw') or e.get('clr')]; G['clr'] = [e['name'] for e in T if e.get('clr')]; G['scq'] = sel('c', 'q'); G['sch'] = sel('c', 'h')
G['xp'] = list(dict.fromkeys(sel('a','p') + sel('b','p') + sel('c','p') + sel('b','q') + sel('b','h'))); G['xg'] = list(dict.fromkeys(sel('a','g') + sel('b','g') + sel('c','g')))
G['scm'] = sel('c', 'm'); G['scn'] = sel('c', 'n'); G['sc0'] = sel('c', '0'); G['uc'] = [e['name'] for e in T if e.get('c')]; G['st'] = [e['name'] for e in T if e.get('st')]
for z in (0, 1, 2): G['sz%d' % z] = [e['name'] for e in T if (e.get('st') or e.get('ld')) and (e.get('sz') == z or (e.get('sz') == 3 and z in (1, 2)))]       # (sz 3 = PREF: the write buffer entry carries size 3, the bus side recognizes the store-queue burst request)
G['mod'] = [e['name'] for e in T if e.get('mod')]; G['mpre'] = [e['name'] for e in T if e.get('mpre')]; G['in1'] = sel('imm', 'n1'); G['in2'] = sel('imm', 'n2'); G['in4'] = sel('imm', 'n4')
G['nbp'] = [e['name'] for e in T if any(x in e.get('xc', []) for x in ('div', 'shad', 'shld', 'mul', 'mulh')) or e.get('nbp')]        # consumers that read the register file ports directly (no operand bypass)
G['wl'] = [e['name'] for e in T if e.get('w') and e.get('ld') and e.get('sz') == 2]                                         # producers of class L (long loads: the result is a register at M4, no sign fill; byte / word loads are class N)
G['wsx'] = [e['name'] for e in T if e.get('w') and ((not e.get('ld') and not e.get('late') and 'mul' not in e.get('xc', [])) or (e.get('ld') and e.get('sz') == 2))]      # producers whose result can be bypassed: class A (a register at M1) or class L
G['ld'] = [e['name'] for e in T if e.get('ld')]; G['pcimm'] = [e['name'] for e in T if e.get('pcimm')]; G['walu'] = [e['name'] for e in T if e.get('w') and not e.get('ld')]
G['xn'] = list(dict.fromkeys(sel('a','n') + sel('b','n') + sel('c','n'))); G['xm'] = list(dict.fromkeys(sel('a','m') + sel('b','m') + sel('c','m'))); G['x0'] = list(dict.fromkeys(sel('a','0') + sel('b','0') + sel('c','0')))
G['issr'] = sel('imm', 'ssrm'); G['iz2'] = sel('imm', 'z8x2'); G['iz4'] = sel('imm', 'z8x4'); G['id1'] = sel('imm', 'd4x1'); G['id2'] = sel('imm', 'd4x2'); G['id4'] = sel('imm', 'd4x4')
FPQ = ['ldsl', 'ldslf', 'ldsf', 'fsch', 'stsl', 'stsx', 'fcmp', 'fcmps', 'fld', 'fldp', 'fldr0', 'fst', 'fstm', 'fstr0', 'fexs', 'mac']
G['fpu'] = [e['name'] for e in T if e.get('fpu')]; G['fpld'] = [e['name'] for e in T if e.get('fpq') in ('fld', 'fldp', 'fldr0')]; G['fpa'] = sel('imm', 'fpa'); G['infp'] = sel('imm', 'infp')
for _q in FPQ: G['fq_' + _q] = [e['name'] for e in T if e.get('fpq') == _q]
G['fqany'] = [e['name'] for e in T if e.get('fpq')]
G['fqn3'] = [e['name'] for e in T if e.get('fpq') in ('ldsl', 'ldslf', 'stsl', 'fcmps', 'mac')]       # instructions with three or more micro-ops whatever SZ is
G['fqn3z'] = [e['name'] for e in T if e.get('fpq') in ('fldp', 'fldr0', 'fstm', 'fstr0')]               # ... with SZ = 1
G['wn'] = sel('w', 'n'); G['w00'] = sel('w', '0'); G['isx8'] = sel('imm', 'sx8'); G['izx8'] = sel('imm', 'zx8'); G['im1'] = sel('imm', 'm1')
o.append('  logic ' + ', '.join('g_' + k for k in G) + ';')
o.append('  logic [bu2_pkg::XCW-1:0] b_xc; logic [bu2_pkg::TSW-1:0] b_ts;')
# ---- stage P: partial ORs of the match lines (at most 6 lines each: one LUT), stage B: OR of the partials (at most 6 partials: one LUT)
PART = []
def partials(tag, lines):
    lines = list(dict.fromkeys(lines)); ch = [lines[i:i + 6] for i in range(0, len(lines), 6)] or [[]]
    regs = []
    for i, c in enumerate(ch):
        r = 'p_%s_%d' % (tag, i); PART.append((r, c)); regs.append(r)
    return regs
ORB = []
for k, v in G.items(): ORB.append(('g_' + k, partials('g' + k, v)))
for i, x in enumerate(used): ORB.append(('b_xc[%d]' % i, partials('x%d' % i, [e['name'] for e in T if x in e.get('xc', [])])))
for k in range(TSW): ORB.append(('b_ts[%d]' % k, partials('t%d' % k, [e['name'] for e in T if k in (e['ts'] if isinstance(e.get('ts'), (list, tuple)) else [e.get('ts')])])))
o.append('  // ---- stage P: partial ORs of the match lines')
o.append('  logic p_v; logic [15:0] p_ir; logic [31:0] p_pc4, p_rel;')
o.append('  logic ' + ', '.join(r for r, c in PART) + ';')
o.append('  always_ff @(posedge clk) begin')
o.append("    if (rst | flush) p_v <= 1'b0; else if (adv_b) p_v <= a_v;")
o.append('    if (adv_b) begin')
o.append("      p_pc4 <= {a_pc[31:2], a_pc[1] & ~(a_ir[15:12] == 4'hD || a_ir[15:12] == 4'hC), 1'b0} + 32'd4;      // (MOV.L @(disp,PC) and MOVA use (pc & ~3) + 4)")
o.append("      case (a_ir[15:12]) 4'h0: p_rel <= 32'd0; 4'hA, 4'hB: p_rel <= {{19{a_ir[11]}}, a_ir[11:0], 1'b0}; 4'h9: p_rel <= {23'd0, a_ir[7:0], 1'b0}; 4'hD, 4'hC: p_rel <= {22'd0, a_ir[7:0], 2'b00}; default: p_rel <= {{23{a_ir[7]}}, a_ir[7:0], 1'b0}; endcase")
o.append('      p_ir <= a_ir;')
for r, c in PART: o.append('      %s <= %s;' % (r, orl(c)))
o.append('    end')
o.append('  end')
o.append('  // ---- stage B: group flags = OR of the partials')
o.append("  // the decoder's own copy of FPSCR.SZ (docs/soc-cpu200.md 13.7): FSCHG toggles it when it passes the P -> B edge, so the instructions behind it are decoded with the new SZ without a refetch;")
o.append("  // after every flush it follows the architectural SZ (fsz: the commit of FSCHG at M4 is older than any flush it can meet) until the first instruction is decoded; b_sz = the SZ the instruction in stage B was decoded with")
o.append("  logic dsz, dsz_sync, b_sz;")
o.append("  always_ff @(posedge clk) begin")
o.append("    if (rst | flush) begin dsz <= fsz; dsz_sync <= 1'b1; end")
o.append("    else begin")
o.append("      if (dsz_sync) dsz <= fsz;")
o.append("      if (adv_b & p_v) begin dsz_sync <= 1'b0; if (p_ir == 16'hF3FD) dsz <= ~dsz; end")
o.append("    end")
o.append("  end")
o.append('  logic [4:0] b_spa, b_spb, b_spc, b_spw; logic b_seqc; (* dont_merge, preserve *) logic [4:0] b_sa, b_sb, b_sc, b_sa1, b_sb1, b_sc1; logic b_v, b_unk, b_pneq; logic [15:0] b_ir; logic [31:0] b_pc4, b_rel;')
o.append('  always_ff @(posedge clk) begin')
o.append("    if (rst | flush) b_v <= 1'b0; else if (adv_b) b_v <= p_v;")
o.append('    if (adv_b) begin')
o.append("      b_pneq <= (p_ir[11:8] == p_ir[7:4]); b_ir <= p_ir; b_pc4 <= p_pc4; b_rel <= p_rel; b_unk <= 1'b0;")
o.append("      b_sz <= dsz;")
for t, regs in ORB: o.append('      %s <= %s;' % (t, ' | '.join(regs)))
GR = {t: '(' + ' | '.join(regs) + ')' for t, regs in ORB}
GP = {t: regs for t, regs in ORB}
SPEC = {'a': {'p': 24, 'g': 25, 'S': 29, 'C': 30, 'V': 31}, 'b': {'p': 24, 'g': 25, 'q': 26, 'h': 27, 'S': 29, 'C': 30, 'V': 31, 'F': 23}, 'c': {'p': 24, 'g': 25, 'q': 26, 'h': 27, 'S': 29, 'C': 30, 'V': 31, 'F': 23}}
for _k, _d in SPEC.items():
    _bits = []
    for _i in range(5):
        _terms = [GR['g_s%s%s' % (_k, _L)] for _L, _v in _d.items() if (_v >> _i) & 1]
        _bits.append(' | '.join(_terms) if _terms else "1'b0")
    o.append("      b_sp%s <= {%s};            // the constant index of the rarely used sources (PR, GBR, MAC, SSR, SPC, VBR): one OR per bit, no multiplexer behind the register" % (_k, ', '.join('(' + _b + ')' for _b in reversed(_bits))))
_SW = {'wpr': 24, 'wgb': 25, 'wq': 26, 'wh': 27, 'wtm': 28, 'wS': 29, 'wC': 30, 'wV': 31}
_wb = []
for _i in range(5):
    _terms = [GR['g_' + _n] for _n, _v in _SW.items() if (_v >> _i) & 1]
    _wb.append('(' + ' | '.join(_terms) + ')')
o.append("      b_spw <= {%s};            // the constant destination index" % ', '.join(reversed(_wb)))
o.append("      b_unk <= p_v & ~%s;                      // not one of the patterns: illegal instruction" % GR['g_known'])
def dist(t, field):      # (OR of partials) & field, as an OR of (partial & field): the AND is distributed so that the cone is two LUT levels
    return ' | '.join('({5{%s}} & %s)' % (r, field) for r in GP[t])
def physp(hi, lo): return "{p_ir[%d], ~p_ir[%d] & ~rbk, p_ir[%d:%d]}" % (hi, hi, hi-1, lo)
FQ_SZ1 = ('fst', 'fld', 'fldr0')      # the FP instructions with micro-ops 2 .. N only when SZ = 1
_fq_always = ' | '.join(GR['g_fq_' + q] for q in FPQ if q not in FQ_SZ1) if (maxstep >= 23 and not NOFSEQ) else "1'b0"
_fq_sz = '((%s) & dsz)' % ' | '.join(GR['g_fq_' + q] for q in FQ_SZ1) if (maxstep >= 23 and not NOFSEQ) else "1'b0"
o.append("      b_seqc <= p_v & ((%s & ~(%s & (p_ir[11:8] == p_ir[7:4]))) | %s | %s | %s | %s);       // the instruction needs a second micro-op (registered here: no cone behind the group flags in stage C)" % (GR['g_mod'], GR['g_ldsame'], GR['g_ps'], GR['g_rmw'], _fq_always, _fq_sz))
o.append("      // the three source indices, resolved at this edge (from the registered partial ORs): the hazard compares of stage C are plain 5-bit compares")

for idx, l in enumerate(o):
    for nm, k in (('b_sa', 'a'), ('b_sa1', 'a'), ('b_sb', 'b'), ('b_sb1', 'b'), ('b_sc', 'c'), ('b_sc1', 'c')):
        if l.startswith("      %s <=" % nm):
            o[idx] = l[:-1] + ''.join(" | ({5{%s}} & 5'd%d)" % (GR['g_s%s%s' % (k, L)], v) for L, v in SYSX.items()) + " | ({5{%s}} & {2'b00, rbk, p_ir[6:4]});" % GR['g_s%sB' % k]
o.append('    end')
o.append('  end')


# ---- the FP sequencer (step >= 23): the micro-ops 2 .. N of the FP instructions that need more than one (stage G of the decoder: a priority branch in front of the seq branch)
R0S = "{1'b0, ~rbk, 3'b000}"
def XCV(names): return ' | '.join(('(u_fir[14] ? (1 << bu2_pkg::XC_MMW) : 0)' if n == 'mmwx' else '(1 << bu2_pkg::XC_%s)' % n.upper()) for n in names) if names else "'0"
def TSV(ids): return ' | '.join('(1 << %d)' % i for i in ids) if ids else "'0"
FPA_IR = "{14'h38FC, u_fir[15:0], 2'b00}"
FPA_HI = "{14'h38FC, 1'b0, u_fir[14:0], 2'b00}"
FPA_T  = "32'hE3FFFFFC"
def U(**k):
    d = dict(ua=0, ub=0, uc=0, w0=0, ld=0, st=0, ws=0, wl=0, wt=0, inh=0, bimm=0, ra="5'd0", rb="5'd0", rc="5'd0", w0i="5'd0", sz=0, imm="32'd0", xc=[], ts=[], tsx=None, wtx=None, dep=0, fi="5'd0")
    d.update(k); return d
def KD(dep=1, hi=False, fps=False):      # magic store with the data of 28 (command: the opcode in the address)
    return U(st=1, uc=1, rc="5'd28", sz=2, bimm=1, imm=FPA_HI if hi else FPA_IR, xc=['add', 'bimm', 'fpk'], dep=dep)
def LD28(base, imm=0, dep=0, rb=None):
    return U(ld=1, ua=1, ra=base, w0=1, w0i="5'd28", ws=1, wl=1, sz=2, bimm=0 if rb else 1, ub=1 if rb else 0, rb=rb or "5'd0", imm="32'd%d" % imm, xc=['add'] if rb else ['add', 'bimm'], dep=dep)
def LDFP(base, imm, hi=False, dep=0, rb=None):      # FMOV load, a micro-op that loads the word and sends it with the register number to the coprocessor (no integer destination)
    return U(ld=1, ua=1, ra=base, sz=2, bimm=0 if rb else 1, ub=1 if rb else 0, rb=rb or "5'd0", imm="32'd%d" % imm, xc=['add', 'fpl'] if rb else ['add', 'bimm', 'fpl'], fi="{1'b%d, u_fir[11:8]}" % (1 if hi else 0), dep=dep)
def ADDP(reg, imm, dep=0):
    return U(w0=1, w0i=reg, ua=1, ra=reg, ws=1, bimm=1, imm="32'd%d" % (imm & 0xffffffff), xc=['add', 'bimm'], dep=dep)
def STFP(base, imm, hi=False, dep=0):
    return U(st=1, ua=1, ra=base, sz=3, bimm=1, imm="32'd%d" % (imm & 0xffffffff), xc=['add', 'bimm', 'cop', 'fps'], fi="{1'b%d, u_fir[7:4]}" % (1 if hi else 0), dep=dep)
FPSEQ = {}      # class -> {sz: [micro-ops 2 ..]}
def SZOP(src, dep=1): return U(ub=1, rb=src, wt=1, xc=['lt1', 'lt3'], ts=[21, 19], dep=dep)       # (result = operand b: the data of FPSCR for tflag class 21)
FPSEQ['ldsl'] = {z: [KD(), ADDP("fpn", 4)] for z in (0, 1)}
FPSEQ['ldslf'] = {z: [KD(), SZOP("5'd28"), dict(ADDP("fpn", 4), ts=[18])] for z in (0, 1)}
FPSEQ['ldsf'] = {z: [dict(SZOP("fpn"), ts=[21, 19, 18])] for z in (0, 1)}       # LDS Rm,FPSCR serializes like FSCHG (class 18): the instructions behind it were decoded with the old SZ (an FMOV right behind it moved 8 bytes instead of 4: docs/soc-cpu200.md 4.3)
FPSEQ['fsch'] = {z: [U(wt=1, ts=[22, 19])] for z in (0, 1)}       # (no serialization since docs/soc-cpu200.md 13.7: the decoder tracks SZ itself, dsz)
FPSEQ['stsl'] = {z: [U(st=1, ua=1, ra="fpn", uc=1, rc="5'd28", sz=2, bimm=1, imm="32'hFFFFFFFC", xc=['add', 'bimm'], dep=1), ADDP("fpn", -4)] for z in (0, 1)}
def CHK(dep=1): return U(ua=1, ra="5'd28", bimm=1, imm="32'd0", xc=['bimm', 'fpc'], dep=dep)       # faults (FPU exception) when bit 1 of 28 is set
def TST28(dep=1): return U(ua=1, ra="5'd28", bimm=1, imm="32'd1", xc=['bimm'], wt=1, ts=[10], dep=dep)
def LDX(dest, dep=1):      # the read of the coprocessor's window that executes the command / returns the register (an uncached load: it replays until the answer is there)
    return U(ld=1, w0=1, w0i=dest, ws=1, wl=1, sz=2, bimm=1, imm=FPA_IR, xc=['add', 'bimm'], dep=dep)
FPSEQ['fcmp'] = {z: [TST28()] for z in (0, 1)}
FPSEQ['stsx'] = {z: [LDX("fpn")] for z in (0, 1)}
FPSEQ['fcmps'] = {z: [CHK(), TST28(0)] for z in (0, 1)}
FPSEQ['fexs'] = {z: [CHK()] for z in (0, 1)}
FPSEQ['fld'] = {0: [], 1: [dict(LDFP("fpm", 4, hi=True), inh=1)]}
FPSEQ['fldp'] = {0: [dict(ADDP("fpm", 4), inh=1)], 1: [dict(LDFP("fpm", 4, hi=True), inh=1), dict(ADDP("fpm", 8), inh=1)]}
FPSEQ['fldr0'] = {0: [], 1: [U(w0=1, w0i="5'd28", ua=1, ra="fpm", ub=1, rb=R0S, ws=1, xc=['add'], dep=1), LDFP("5'd28", 4, hi=True, dep=1)]}
FPSEQ['fst'] = {0: [], 1: [dict(STFP("fpn", 4, hi=True), inh=1)]}
FPSEQ['fstm'] = {0: [dict(ADDP("fpn", -4), inh=1)], 1: [dict(STFP("fpn", -4, hi=True), inh=1), dict(ADDP("fpn", -8), inh=1)]}
FPSEQ['fstr0'] = {0: [STFP("5'd28", 0, dep=1)], 1: [STFP("5'd28", 0, dep=1), dict(STFP("5'd28", 4, hi=True), inh=1)]}
# MAC.L / MAC.W @Rm+,@Rn+ (step 24). Micro-op 1 (decoder table, xc ma1): load @Rn, the data goes into the multiplier unit (H1); the micro-ops of the table (z = 1: Rm == Rn):
#   LD2  : load @(Rm + 0) (z = 1: Rm + size, the pointer is not updated yet), the data goes into the multiplier unit (xc ma2: product starts at M4)
#   ADD  : Rn += size (z = 1: += 2 * size), ADD: Rm += size (z = 1: nothing)   -- after both loads: a replay restarts the instruction at micro-op 1 (the unit holds H1 across it, see bu2_mulu), they never run twice
#   NOPs : (z = 1: the place of the second ADD; MACNOP more if wanted) the product needs LD2 + 9 clocks: RD has dep = 1 (the wait of 6 clocks behind the micro-op in front of it) which makes the distance at least 2 + 7
#   RD   : reads MACH (a) and MACL (b), starts the accumulate passes in the multiplier unit (xc acs; W: mmw); no result; dep = 1 (waits 6 clocks behind the micro-op in front of it)
#   WBH  : MACH <= result (xc ach: the unit selects hi into its result at M4)
#   WBL  : MACL <= result (xc acl: lo)
MACNOP = int(os.environ.get('BU2_MACNOP', '0'))
MW = "u_fir[14]"      # MAC.W (0x4nmF) / MAC.L (0x0nmF): the size of the micro-ops comes from the opcode (one table for both: fewer micro-op codes in the decoder)
MSZ = "(%s ? 32'd2 : 32'd4)" % MW; MSZ2 = "(%s ? 32'd4 : 32'd8)" % MW
def MACSEQ():
    out = {}
    for z in (0, 1):
        ops = [U(ld=1, ua=1, ra="fpm", w0=1, w0i="5'd28", sz="(%s ? 2'd1 : 2'd2)" % MW, bimm=1, imm=MSZ if z else "32'd0", xc=['add', 'bimm', 'ma2'])]      # (LD1 / LD2 write the scratch register with their data: their register file write gate (wf_we) is the commit gate of the unit)
        if z: ops += [U(w0=1, w0i="fpn", ua=1, ra="fpn", ws=1, bimm=1, imm=MSZ2, xc=['add', 'bimm']), U()]
        else: ops += [U(w0=1, w0i="fpn", ua=1, ra="fpn", ws=1, bimm=1, imm=MSZ, xc=['add', 'bimm']), U(w0=1, w0i="fpm", ua=1, ra="fpm", ws=1, bimm=1, imm=MSZ, xc=['add', 'bimm'])]
        ops += [U() for _ in range(MACNOP)]
        ops += [U(ua=1, ra="5'd27", ub=1, rb="5'd26", xc=['acs', 'mmwx'], dep=1), U(w0=1, w0i="5'd27", xc=['ach']), U(w0=1, w0i="5'd26", xc=['acl'])]      # (dep: RD waits 6 clocks behind the micro-op in front of it: at least 9 clocks behind LD2 whatever the pace of the sequencer is)
        out[z] = ops
    return out
FPSEQ['mac'] = MACSEQ()
GFIELDS = [('ua', 1), ('ub', 1), ('uc', 1), ('w0', 1), ('ld', 1), ('st', 1), ('ws', 1), ('wl', 1), ('wt', 1), ('dep', 1), ('inh', 1)]      # what stage G needs (the compare of the next instruction, the waits); w0i: a selector
WFIELDS = ['ra', 'rb', 'rc', 'imm', 'sz', 'bimm', 'fi']
def fp_ops():
    ops = []; idx = {}
    def key(m): return tuple((k, str(m[k])) for k in WFIELDS) + (tuple(m['xc']), tuple(m['ts']))
    for q in FPQ:
        for z in (0, 1):
            for m in FPSEQ[q][z]:
                k = key(m)
                if k not in idx: idx[k] = len(ops); ops.append(m)
    return ops, idx, key
FPOPS_L, FPOPS_IDX, fp_key = fp_ops()
FSCW = max(1, (len(FPOPS_L) - 1).bit_length())
# the step table: one entry per micro-op 2 .. N of every (class, SZ); entry id holds the micro-op that follows the one that is in G when u_fid == id (ids of a sequence are consecutive: u_fid is loaded with the first at step 1 and incremented at every load)
FPIDS = []; FPBASE = {}
for _q in FPQ:
    for _z in (0, 1):
        _st = FPSEQ[_q][_z]
        if _st: FPBASE[(_q, _z)] = len(FPIDS)
        for _si, _m in enumerate(_st): FPIDS.append((_q, _z, _si, _m, len(_st)))
FPIDW = max(1, (len(FPIDS) - 1).bit_length())
def w0sel(m):
    e = m['w0i']
    return {"5'd28": 0, 'fpn': 1, 'fpm': 2, "5'd0": 3, "5'd26": 4, "5'd27": 5}[e]
def fsdec_sv():
    L = ['// generated by tools/bu2_gen_dec.py: the fields of the micro-ops 2 .. N of the FP instructions, from the micro-op code (a lookup of the sequencer in bu2_dec0), for the multiplexers of stage C',
         'module bu2_fsdec import bu2_pkg::*; (input logic [15:0] u_fir, input logic rbk, input logic [FSCW-1:0] code, output logic [4:0] ra, rb, rc, fi, output logic [1:0] sz, output logic bimm, output logic [31:0] imm, output logic [XCW-1:0] xc, output logic [TSW-1:0] ts);',
         "  wire [4:0] fpn = {u_fir[11], ~u_fir[11] & ~rbk, u_fir[10:8]}, fpm = {u_fir[7], ~u_fir[7] & ~rbk, u_fir[6:4]};",
         '  always_comb begin',
         "    ra = '0; rb = '0; rc = '0; fi = '0; sz = '0; bimm = 1'b0; imm = '0; xc = '0; ts = '0;",
         '    case (code)']
    for ci, m in enumerate(FPOPS_L):
        L.append("      %d'd%d: begin ra = %s; rb = %s; rc = %s; fi = %s; sz = %s; bimm = 1'b%d; imm = %s; xc = %s; ts = %s; end" % (FSCW, ci, m['ra'], m['rb'], m['rc'], m['fi'], ("2'd%d" % m['sz']) if isinstance(m['sz'], int) else m['sz'], m['bimm'], m['imm'], XCV(m['xc']), TSV(m['ts'])))
    L += ['      default: ;', '    endcase', '  end', 'endmodule']
    return L
def fpseq_sv():
    L = ['  // ---- FP sequencer: the micro-op that follows the one in stage G (u_fid: its entry of the step table, ids of a sequence are consecutive) is looked up into the registers nx_* in the clock after a step was loaded (nx_ok = 0: a bubble),',
         '  //      so that the G registers take it from registers at the next advance; the wide fields are decoded from the code (nx_code) in stage C (bu2_fsdec)']
    L.append('  logic ' + ', '.join('f_' + k for k, w in GFIELDS) + ', f_last, f_more;')
    L.append('  logic [2:0] f_w0s; logic [bu2_pkg::FSCW-1:0] f_code;')
    L.append('  logic nx_ok, nx_last, nx_more; ' + ' '.join('logic nx_%s;' % k for k, w in GFIELDS) + ' logic [4:0] nx_w0i; logic [bu2_pkg::FSCW-1:0] nx_code;')
    L.append('  always_comb begin')
    for k, w in GFIELDS: L.append("    f_%s = '0;" % k)
    L.append("    f_last = 1'b0; f_more = 1'b0; f_code = '0; f_w0s = 3'd3;")
    L.append('    case (u_fid)')
    for ii, (q, z, si, m, n) in enumerate(FPIDS):
        a = ["f_%s = 1'b%d;" % (k, m[k]) for k, w in GFIELDS]
        L.append("      %d'd%d: begin %s f_w0s = 3'd%d; f_code = %d'd%d; f_last = 1'b%d; f_more = 1'b%d; end" % (FPIDW, ii, ' '.join(a), w0sel(m), FSCW, FPOPS_IDX[fp_key(m)], 1 if si == n - 1 else 0, 1 if si + 2 <= n - 1 else 0))
    L.append('      default: ;')
    L.append('    endcase')
    L.append('  end')
    L.append('  always_ff @(posedge clk) begin')
    L.append("    if (rst | flush) nx_ok <= 1'b0;")
    L.append("    else if (adv_c && ~u_seq) nx_ok <= 1'b0;                          // step 1 is loaded: the lookahead restarts")
    L.append("    else if (adv_c && u_seq && u_fq && nx_ok) nx_ok <= 1'b0;          // a step is loaded")
    L.append("    else if (u_fq && ~nx_ok) nx_ok <= 1'b1;                            // the lookahead of the next step is registered")
    L.append("    if (u_fq && ~nx_ok) begin")
    for k, w in GFIELDS: L.append("      nx_%s <= f_%s;" % (k, k))
    L.append("      nx_w0i <= f_w0s[2] ? (f_w0s[0] ? 5'd27 : 5'd26) : f_w0s[1] ? (f_w0s[0] ? 5'd0 : fpm) : (f_w0s[0] ? fpn : 5'd28);")
    L.append("      nx_code <= f_code; nx_last <= f_last; nx_more <= f_more;")
    L.append("    end")
    L.append('  end')
    return L

# ---- stage B2: a copy of stage B (all registers C reads) plus the three source indices, resolved from the registered group flags
C_START = len(o)
o.append('  // ---- stage C: the micro-op')
def phys(hi, lo): return "{b_ir[%d], ~b_ir[%d] & ~rbk, b_ir[%d:%d]}" % (hi, hi, hi-1, lo)
o.append('  wire [4:0] pn = %s, pm = %s;' % (phys(11, 8), phys(7, 4)))
o.append("  logic [4:0] u_w0i2; logic [31:0] u_simm; logic [bu2_pkg::XCW-1:0] u_sxc;")
o.append("  logic u_prw, u_dm, u_clr, u_rm, u_ph, u_more, u_serm; logic [4:0] u_rk; logic [4:0] u_rn;")
o.append("  logic u_mpre; wire seq_c = b_v & b_seqc;   // the instruction in stage B needs a second micro-op (pointer update)")
o.append("  assign seq_nxo = (adv_cn & ~u_seq & seq_c) | (u_seq & ~adv_cn) | (u_seq & u_more);   // the front keeps waiting while step 1 has not left stage C")
o.append('  always_ff @(posedge clk) begin')
o.append("    if (rst | flush) begin u_seq <= 1'b0; u_v <= 1'b0; u_ua <= 1'b0; u_ub <= 1'b0; u_uc <= 1'b0; u_w0 <= 1'b0; u_ld <= 1'b0; u_wt <= 1'b0; u_adja <= 1'b0; u_adjb <= 1'b0; u_adjc <= 1'b0; u_m1a <= 1'b0; u_m1b <= 1'b0; u_m1c <= 1'b0; u_m2a <= 1'b0; u_m2b <= 1'b0; u_m2c <= 1'b0; u_m3a <= 1'b0; u_m3b <= 1'b0; u_m3c <= 1'b0; u_pw5 <= 1'b0; u_pw4 <= 1'b0; u_pw3 <= 1'b0; u_rw4 <= 1'b0; u_rw3 <= 1'b0; u_rw2 <= 1'b0; u_rw1 <= 1'b0; u_inh <= 1'b0; u_ws <= 1'b0; u_wl <= 1'b0; u_nbp <= 1'b0; end")
o.append('    else if (adv_c && u_seq) begin                 // step 2 of a pointer-modify instruction: ADD #+-size,Rn')
o.append("      u_seq <= u_more; u_more <= 1'b0; u_ph <= u_rm; u_sec <= 1'b1; u_inh <= ~u_rm & ~u_prw & ~u_dm & ~u_clr; u_ws <= (u_rm ? (~u_ph & ~u_rk[3]) : 1'b1) & ~u_dm; u_wl <= 1'b0; u_nbp <= 1'b0; u_ua <= u_rm | (~u_prw & ~u_dm & ~u_clr); u_ub <= u_rm & u_ph & ~u_rk[4]; u_uc <= u_rm & u_ph; u_w0 <= u_rm ? (~u_ph & ~u_rk[3]) : 1'b1; u_ld <= 1'b0; u_wt <= u_rm & ~u_ph & (u_rk[3] | u_rk[4]); u_adja <= 1'b0; u_adjb <= 1'b0; u_adjc <= 1'b0;")
o.append("      u_m1a <= u_adja & ~u_prw; u_m2a <= u_m1a & ~u_prw; u_m3a <= u_m2a & ~u_prw; u_m1b <= 1'b0; u_m2b <= 1'b0; u_m3b <= 1'b0; u_m1c <= 1'b0; u_m2c <= 1'b0; u_m3c <= 1'b0; u_pw5 <= u_rm; u_pw4 <= 1'b0; u_pw3 <= 1'b0; u_rw4 <= 1'b0; u_rw3 <= 1'b0; u_rw2 <= 1'b0; u_rw1 <= 1'b0;")
o.append('    end else if (adv_c) begin')
o.append('      u_seq <= seq_c; u_sec <= 1\'b0; u_ph <= 1\'b0; u_more <= b_v & g_rmw & ~g_rmtst; u_inh <= 1\'b0; u_ws <= b_v & g_wsx; u_wl <= b_v & g_wl; u_nbp <= g_nbp;')
o.append('      u_v <= b_v; u_ua <= b_v & g_ua; u_ub <= b_v & g_ub; u_uc <= b_v & g_uc; u_w0 <= b_v & g_w0; u_ld <= b_v & g_ld; u_wt <= b_v & g_wt;')
for k in 'abc':
    o.append('      u_adj%s <= %s1; u_m1%s <= %s2 & ~%s1; u_m2%s <= %s3 & ~%s2 & ~%s1; u_m3%s <= %s4 & ~%s3 & ~%s2 & ~%s1;   // (a load producer sets the flag too: the wait moves it to M3)' % (k, k, k, k, k, k, k, k, k, k, k, k, k, k))
o.append('      u_pw5 <= any1 | (u_wt & b_v & g_rt); u_pw4 <= u_st & b_v & g_ld; u_pw3 <= 1\'b0;                      // (T is written at the end of M4 like a register; a load behind a store: the array is written at the end of M4)')
o.append('      u_rw4 <= any2 | (d_wt & b_v & g_rt); u_rw3 <= any3 | (x_wt & b_v & g_rt) | (d_st & b_v & g_ld); u_rw2 <= any4 | (m1_wt & b_v & g_rt) | (x_st & b_v & g_ld); u_rw1 <= any5 | (m2_wt & b_v & g_rt) | (m1_st & b_v & g_ld);')
o.append("    end else begin u_m1a <= 1'b0; u_m1b <= 1'b0; u_m1c <= 1'b0; u_m2a <= u_m1a; u_m2b <= u_m1b; u_m2c <= u_m1c; u_m3a <= u_m2a; u_m3b <= u_m2b; u_m3c <= u_m2c; u_rw1 <= u_rw2; u_rw2 <= u_rw3; u_rw3 <= u_rw4; u_rw4 <= 1\'b0; end     // (the front waits: the producers in front move on)")
o.append('  end')
o.append('  always_ff @(posedge clk) if (adv_cd && u_seq) begin')
o.append("    u_flt <= 1'b0; u_trap <= 1'b0; u_nsl <= 1'b0;")
o.append("    u_w0i <= u_w0i2; u_ra <= u_rm ? (u_ph ? (u_rk[4] ? u_rn : 5'd25) : 5'd28) : u_ra; u_rb <= u_rm ? {1'b0, ~rbk, 3'b000} : u_rb; u_rc <= u_rm ? 5'd28 : u_rc; u_imm <= u_simm; u_bt <= 1'b0; u_bf <= 1'b0; u_dly <= 1'b0; u_wpr <= 1'b0; u_ind <= 1'b0; u_rts <= 1'b0; u_brf <= 1'b0; u_xc <= (u_rm & u_ph) ? (1 << bu2_pkg::XC_ADD) : u_sxc; u_bimm <= ~(u_rm & u_ph); u_st <= u_rm & u_ph; u_rt <= 1'b0; u_ts <= (u_rm & ~u_ph & u_rk[3]) ? (1 << 10) : (u_rm & ~u_ph & u_rk[4]) ? (1 << 20) : u_serm ? (1 << 18) : '0; u_pcimm <= 1'b0; u_br <= 1'b0;")
o.append('  end else if (adv_cd) begin')
o.append('    u_mpre <= g_mpre; u_prw <= g_prw; u_dm <= g_dm; u_clr <= g_clr; u_rm <= g_rmw; u_serm <= g_serm; u_rk <= {g_rmtas, g_rmtst, g_rmxor, g_rmor, g_rmand}; u_rn <= b_sa;')
o.append("    u_w0i2 <= g_rmw ? 5'd28 : g_prw ? ((g_brbrf & ~g_brwpr) ? 5'd28 : 5'd24) : (g_dm | g_clr) ? 5'd27 : b_sa;")
o.append('    u_unk <= b_unk; u_flt <= b_v & (b_unk | (g_priv & ~md)); u_trap <= b_v & g_trap; u_nsl <= b_v & g_noslot;')
o.append("    u_rc  <= b_sc;")
o.append('    u_st <= b_v & g_st; u_sz <= {g_sz2, g_sz1};')
o.append("    u_ra  <= b_sa;")
o.append("    u_rb  <= b_sb;")
o.append("    u_w0i <= ({5{g_wn}} & pn) | ({5{g_w00}} & {1'b0, ~rbk, 3'b000}) | ({5{g_wB}} & {2'b00, rbk, b_ir[6:4]}) | b_spw;")
o.append("    u_late <= g_late; u_bimm <= g_bimm; u_rt <= g_rt; u_rq <= g_rq;")
IMM_EXPR = """({32{g_isx8}} & {{24{b_ir[7]}}, b_ir[7:0]}) | ({32{g_izx8}} & {24'd0, b_ir[7:0]}) | ({32{g_im1}} & 32'hFFFFFFFF) | ({32{g_id1}} & {28'd0, b_ir[3:0]}) | ({32{g_id2}} & {27'd0, b_ir[3:0], 1'b0}) | ({32{g_id4}} & {26'd0, b_ir[3:0], 2'b00}) | ({32{g_in1}} & 32'hFFFFFFFF) | ({32{g_in2}} & 32'hFFFFFFFE) | ({32{g_in4}} & 32'hFFFFFFFC) | ({32{g_iz2}} & {23'd0, b_ir[7:0], 1'b0}) | ({32{g_iz4}} & {22'd0, b_ir[7:0], 2'b00}) | ({32{g_ic80}} & 32'h80) | ({32{g_issr}} & 32'h700083F3) | ({32{g_fpa}} & {14'h38FC, b_ir[15:0], 2'b00}) | ({32{g_infp}} & {29'h1FFFFFFF, ~b_sz, 2'b00})"""
o.append("    u_imm <= b_imm; u_simm <= g_prw ? b_pc4 : (g_rmw | g_mpre) ? b_imm : (32'd1 << {g_sz2, g_sz1}); u_sxc <= g_rmw ? ((g_rmand ? (1 << bu2_pkg::XC_LT3) : 0) | (g_rmor ? ((1 << bu2_pkg::XC_LT1) | (1 << bu2_pkg::XC_LT2) | (1 << bu2_pkg::XC_LT3)) : 0) | (g_rmxor ? ((1 << bu2_pkg::XC_LT1) | (1 << bu2_pkg::XC_LT2)) : 0) | (1 << bu2_pkg::XC_BIMM)) : g_clr ? ((1 << bu2_pkg::XC_LT1) | (1 << bu2_pkg::XC_LT3) | (1 << bu2_pkg::XC_BIMM)) : g_dm ? (1 << bu2_pkg::XC_MULH) : ((1 << bu2_pkg::XC_ADD) | (1 << bu2_pkg::XC_BIMM));      // (u_simm: the immediate of the second micro-op, prepared a stage ahead)")
o.append('    u_xc <= b_xc; u_ts <= b_ts;')
o.append('    u_br <= g_br; u_bt <= g_brbt; u_bf <= g_brbf; u_dly <= g_brdly; u_wpr <= g_brwpr; u_ind <= g_brind; u_rts <= g_brrts; u_brf <= g_brbrf;')
o.append('    u_tgt <= b_tgt; u_pc4 <= b_pc4; u_pcimm <= g_pcimm;')
o.append('  end')
FPSEQ_DEF = None
o.append('endmodule')

import re as _re
NAMES = set(); WID = {'b_imm': 32, 'b_tgt': 32, 'b_spw': 5, 'b_ir': 16, 'b_pc4': 32, 'b_rel': 32, 'b_xc': 'XCW', 'b_ts': 'TSW'}
RX = _re.compile(r'\b(g_[A-Za-z0-9_]+|b_imm|b_tgt|b_spw|b_v|b_unk|b_ir|b_pc4|b_rel|b_xc|b_ts|b_seqc|b_pneq)\b')
for i in range(C_START, len(o)):
    for m in RX.finditer(o[i]): NAMES.add(m.group(1))
if maxstep >= 23: NAMES |= {'g_fpu', 'g_fpld', 'g_fqany', 'g_fqn3', 'g_fqn3z'} | {'g_fq_' + _q for _q in FPQ} | {'b_pneq'}
SRC = _re.compile(r'\b(b_s[abc]1?)\b')
SRCN = set()
for i in range(C_START, len(o)):
    for m in SRC.finditer(o[i]): SRCN.add(m.group(1))
SRCN |= {'b_sa', 'b_sb', 'b_sc', 'b_sa1', 'b_sb1', 'b_sc1'}      # (the hazard compare, step 1, appended at the end, reads them)
for i in range(C_START, len(o)):
    o[i] = RX.sub(r'\1_2', o[i]); o[i] = SRC.sub(r'\1_2', o[i])
COMP = {'b_imm': IMM_EXPR, 'b_tgt': 'b_pc4 + b_rel'}
decl = ['  // ---- stage B2: the registers stage C reads (a copy of stage B) and the resolved source indices']
for nme in sorted(NAMES):
    if nme == 'b_v': continue
    w = WID.get(nme)
    if w is None: decl.append('  logic %s_2;' % nme)
    elif isinstance(w, int): decl.append('  logic [%d:0] %s_2;' % (w - 1, nme))
    else: decl.append('  logic [bu2_pkg::%s-1:0] %s_2;' % (w, nme))
decl.append('  logic b_v_2;')
decl.append('  (* dont_merge, preserve *) logic [4:0] ' + ', '.join(sorted(n + '_2' for n in SRCN)) + ';')
decl.append('  wire [4:0] bpn = {b_ir[11], ~b_ir[11] & ~rbk, b_ir[10:8]}, bpm = {b_ir[7], ~b_ir[7] & ~rbk, b_ir[6:4]};')
for _i, nm in enumerate(sorted(SRCN)):
    k = nm[3]
    if k == 'a': t = ["({5{g_san}} & bpn)", "({5{g_sam}} & bpm)", "({5{g_sa0}} & {1'b0, ~rbk, 3'b000})", "({5{g_saB}} & {2'b00, rbk, b_ir[6:4]})", "b_spa"]
    elif k == 'b': t = ["({5{g_sbn}} & bpn)", "({5{g_sbm}} & bpm)", "({5{g_sb0}} & {1'b0, ~rbk, 3'b000})", "({5{g_sbB}} & {2'b00, rbk, b_ir[6:4]})", "b_spb"]
    else: t = ["({5{g_scn}} & bpn)", "({5{g_scm}} & bpm)", "({5{g_sc0}} & {1'b0, ~rbk, 3'b000})", "({5{g_scB}} & {2'b00, rbk, b_ir[6:4]})", "b_spc"]
    r = (_i // 3) % len(t); t = t[r:] + t[:r]
    decl.append('  (* keep *) wire [4:0] %s_2d = %s;     // a private last LUT for every register (a LUT that feeds two registers leaves one with the slow asdata input)' % (nm, ' | '.join(t)))
decl.append('  always_ff @(posedge clk) begin')
decl.append("    if (rst | flush) b_v_2 <= 1'b0; else if (adv_b) b_v_2 <= b_v;")
decl.append('    if (adv_b) begin')
for nme in sorted(NAMES):
    if nme == 'b_v': continue
    decl.append('      %s_2 <= %s;' % (nme, COMP.get(nme, nme)))
for nm in sorted(SRCN):
    decl.append('      %s_2 <= %s_2d;' % (nm, nm))
decl.append('    end')
decl.append('  end')
o[C_START:C_START] = decl

txt = '\n'.join(o)
txt = re.sub(r"\bu_(?:adj[abc]|m[123][abc]|pw[345]|rw[1234]) <= [^;]*;\s*", "", txt)
# the predicted-taken end flag of the halfword travels with the instruction (A, P, B, B2) and is loaded into the micro-op registers of stage G with the normal load
txt = txt.replace("      a_ir <= ir; a_pc <= ir_pc;", "      a_ir <= ir; a_pc <= ir_pc; a_pt <= ir_pt; a_pk <= ir_pk;", 1)
txt = txt.replace("      p_ir <= a_ir;", "      p_ir <= a_ir; p_pt <= a_pt; p_pk <= a_pk;", 1)
txt = txt.replace("b_ir <= p_ir; b_pc4 <= p_pc4;", "b_ir <= p_ir; b_pt <= p_pt; b_pk <= p_pk; b_pc4 <= p_pc4;", 1)
txt = txt.replace("      b_ir_2 <= b_ir;", "      b_ir_2 <= b_ir; b_pt_2 <= b_pt; b_pk_2 <= b_pk;", 1)
txt = txt.replace("  // ---- stage A", "  logic a_pt, p_pt, b_pt, b_pt_2, b_spec_2, a_pk, p_pk, b_pk, b_pk_2;\n  // ---- stage A", 1)
txt = txt.replace("      b_ir_2 <= b_ir; b_pt_2 <= b_pt; b_pk_2 <= b_pk;", "      b_ir_2 <= b_ir; b_pt_2 <= b_pt; b_pk_2 <= b_pk; b_spec_2 <= g_brdly ? (p_pt & p_v) : b_pt;", 1)

# ---- FP: the sequencer state and the priority branches in stage G
def fp_patch(txt):
    def rep(old, new, cnt=1):
        nonlocal txt
        assert txt.count(old) >= 1, old
        txt = txt.replace(old, new, cnt)
    fid_terms = [(b, '(g_fq_%s_2 & %s%s)' % (q, '' if z else '~', 'b_pneq_2' if q == 'mac' else 'b_sz')) for (q, z), b in FPBASE.items()]      # (MAC: the table index is Rm == Rn)
    fid_base = '{' + ', '.join('(' + ' | '.join(t for b, t in fid_terms if (b >> bit) & 1) + ')' if any((b >> bit) & 1 for b, t in fid_terms) else "1'b0" for bit in reversed(range(FPIDW))) + '}'
    decl = "  assign fs_fir = u_fir;\n  logic [15:0] u_fir; wire [4:0] fpn = {u_fir[11], ~u_fir[11] & ~rbk, u_fir[10:8]}, fpm = {u_fir[7], ~u_fir[7] & ~rbk, u_fir[6:4]};\n  logic u_fq; logic [%d:0] u_fid;\n" % (FPIDW - 1) + '\n'.join(fpseq_sv()) + "\n"
    rep("  logic u_mpre; wire seq_c = b_v_2 & b_seqc_2;", decl + "  logic u_mpre; wire seq_c = b_v_2 & b_seqc_2;")
    rep("assign seq_nxo = (adv_cn & ~u_seq & seq_c) | (u_seq & ~adv_cn) | (u_seq & u_more);", "assign seq_nxo = (adv_cn & ~u_seq & seq_c) | (u_seq & ~adv_cn) | (u_seq & u_more) | (u_seq & u_fq & ~nx_ok);")
    rep("if (rst | flush) begin u_seq <= 1'b0; u_v <= 1'b0;", "if (rst | flush) begin u_fq <= 1'b0; u_seq <= 1'b0; u_v <= 1'b0;")
    fpb1 = ("    else if (adv_c && u_seq && u_fq) begin        // the next micro-op of an FP sequence (a bubble while the lookahead is not registered)\n"
            "      u_v <= nx_ok; if (nx_ok) begin u_seq <= ~nx_last; u_more <= nx_more; u_fq <= ~nx_last; u_fid <= u_fid + 1'b1; end\n"
            "      u_ph <= 1'b0; u_sec <= 1'b1; u_inh <= ~nx_ok | nx_inh; u_ws <= nx_ok & nx_ws; u_wl <= nx_ok & nx_wl; u_nbp <= 1'b0; u_ua <= nx_ok & nx_ua; u_ub <= nx_ok & nx_ub; u_uc <= nx_ok & nx_uc; u_w0 <= nx_ok & nx_w0; u_ld <= nx_ok & nx_ld; u_wt <= nx_ok & nx_wt;\n"
            "    end\n")
    rep("    else if (adv_c && u_seq) begin                 // step 2 of a pointer-modify instruction", fpb1 + "    else if (adv_c && u_seq) begin                 // step 2 of a pointer-modify instruction")
    rep("      u_seq <= seq_c; u_sec <= 1'b0; u_ph <= 1'b0; u_more <= b_v_2 & g_rmw_2 & ~g_rmtst_2;",
        "      u_seq <= seq_c; u_fq <= seq_c & g_fqany_2; u_fid <= %s; u_fir <= b_ir_2; u_sec <= 1'b0; u_ph <= 1'b0; u_more <= (b_v_2 & g_rmw_2 & ~g_rmtst_2) | (b_v_2 & (g_fqn3_2 | (b_sz & g_fqn3z_2)));" % fid_base)
    fpb2 = ("  always_ff @(posedge clk) if (adv_cd && u_seq && u_fq) begin\n"
            "    u_flt <= 1'b0; u_trap <= 1'b0; u_nsl <= 1'b0; u_fd <= 1'b0; u_w0i <= nx_w0i; u_st <= nx_ok & nx_st;\n"
            "  end else if (adv_cd && u_seq) begin\n")
    fsr = ("  always_ff @(posedge clk) begin\n"
           "    if (rst | flush) begin fs_act <= 1'b0; fs_actb <= 1'b0; fs_actc <= 1'b0; end\n"
           "    else if (adv_cd && u_seq && u_fq) begin fs_act <= nx_ok; fs_actb <= nx_ok; fs_actc <= nx_ok; fs_code <= nx_code; end\n"
           "    else if (adv_cd) begin fs_act <= 1'b0; fs_actb <= 1'b0; fs_actc <= 1'b0; end\n"
           "  end\n")
    rep("  always_ff @(posedge clk) if (adv_cd && u_seq) begin\n", fsr + fpb2)
    rep("    u_unk <= b_unk_2; u_flt <= b_v_2 & (b_unk_2 | (g_priv_2 & ~md));", "    u_fd <= b_v_2 & g_fpu_2 & fd; u_fi <= g_fpld_2 ? {1'b0, b_ir_2[11:8]} : {1'b0, b_ir_2[7:4]};\n    u_unk <= b_unk_2; u_flt <= b_v_2 & (b_unk_2 | (g_priv_2 & ~md));")
    rep("h_st <= '0; h_ov6 <= u_rm; end", "h_st <= '0; h_ov6 <= u_rm | (u_fq & nx_ok & nx_dep); end")
    return txt

# the old compare / bypass flags are gone; the step-1 registers of the hazard compare
pos_v = ['u_w0', 'c_w0', 'd_w0', 'x_w0', 'm1_w0', 'm2_w0']; pos_i = ['u_w0i', 'c_w0i', 'd_w0i', 'x_w0i', 'm1_w0i', 'm2_w0i']
pos_s = ['u_ws', 'c_ws', 'd_ws', 'x_ws', 'm1_ws', 'm2_ws']; pos_l = ['u_wl', 'c_wl', 'd_wl', 'x_wl', 'm1_wl', 'm2_wl']      # producer valid and class A / L, class L
pos_t = ['u_wt', 'c_wt', 'd_wt', 'x_wt', 'm1_wt']; pos_q = pos_t + ['m2_wt']; pos_st = ['u_st', 'c_st', 'd_st', 'x_st']
hz = ["  // ---- hazard compare, step 1: the sources of the instruction in stage B2 against the destinations of the micro-ops ahead (stage C0 = this stage, C, RR, X, M1, M2), as partial equalities",
      "  //      (registered at the entry of this stage; step 2 forms the wait flags and the bypass positions in bu2_decw). Valid / use / class flags are folded in: every register is one LUT of at most 6 inputs.",
      "  //      h_lo: low 3 index bits equal; h_hm: high 2 bits equal, producer valid, source used (any match); h_hs: ... and the producer's result can be bypassed and the consumer reads the operand registers; h_hl: ... a class L producer",
      "  always_ff @(posedge clk) begin",
      "    if (rst | flush) begin h_lo <= '0; h_hm <= '0; h_hs <= '0; h_hl <= '0; h_t <= '0; h_q <= '0; h_st <= '0; h_ov6 <= 1'b0; end",
      "    else if (adv_c && u_seq) begin h_lo <= '0; h_hm <= '0; h_hs <= '0; h_hl <= '0; h_t <= '0; h_q <= '0; h_st <= '0; h_ov6 <= u_rm; end",
      "    else if (adv_c) begin"]
for si, sc in enumerate('abc'):
    for k in range(6):
        src = 'b_s%s_2' % sc if k < 2 else 'b_s%s1_2' % sc
        eqh = "(%s[4:3] == %s[4:3])" % (src, pos_i[k])
        hz.append("      h_lo[%d][%d] <= (%s[2:0] == %s[2:0]); h_hm[%d][%d] <= %s & %s & b_v_2 & g_u%s_2; h_hs[%d][%d] <= %s & %s & b_v_2 & g_u%s_2 & ~g_nbp_2; h_hl[%d][%d] <= %s & %s & b_v_2 & g_u%s_2 & ~g_nbp_2;" % (si, k, src, pos_i[k], si, k, eqh, pos_v[k], sc, si, k, eqh, pos_s[k], sc, si, k, eqh, pos_l[k], sc))
for k in range(5): hz.append("      h_t[%d] <= %s & b_v_2 & g_rt_2 & ~g_rq_2;" % (k, pos_t[k]))
for k in range(6): hz.append("      h_q[%d] <= %s & b_v_2 & g_rq_2;       // DIV1 reads Q and M: they must be final one clock earlier than T (the subtract select is a register formed from them)" % (k, pos_q[k]))
for k in range(4): hz.append("      h_st[%d] <= %s & b_v_2 & g_ld_2;" % (k, pos_st[k]))
hz += ["      h_ov6 <= 1'b0;", "    end",
       "    else begin       // stage G holds (the front waits behind a stalled RR): C and RR stay, the producers in X and beyond move on one stage (the flags follow them)",
       "      for (int si = 0; si < 3; si++) begin h_lo[si][2] <= 1'b0; h_hm[si][2] <= 1'b0; h_hs[si][2] <= 1'b0; h_hl[si][2] <= 1'b0; for (int k = 3; k < 6; k++) begin h_lo[si][k] <= h_lo[si][k-1]; h_hm[si][k] <= h_hm[si][k-1]; h_hs[si][k] <= h_hs[si][k-1]; h_hl[si][k] <= h_hl[si][k-1]; end end",
       "    end", "  end", "  always_ff @(posedge clk) begin", "    if (rst | flush) begin u_pt <= 1'b0; u_pk <= 1'b0; end else if (adv_c && u_seq) begin end else if (adv_c) begin u_pt <= b_pt_2 & b_v_2; u_pk <= b_pk_2 & b_v_2 & b_pt_2; end       // (the later micro-ops of a multi-micro-op instruction keep the prediction flags: the delay slot redirect / verification is decided at its last micro-op)", "  end", "  always_ff @(posedge clk) begin", "    if (rst | flush) u_spec <= 1'b0; else if (adv_c && u_seq) u_spec <= 1'b0; else if (adv_c) u_spec <= b_spec_2 & b_v_2;", "  end"]
txt = txt.replace("endmodule", "\n".join(hz) + "\nendmodule", 1) if txt.count("endmodule") == 1 else txt
if maxstep >= 23 and not NOFSEQ: txt = fp_patch(txt)
txt = re.sub(r"u_seq <= ([^;]+);", lambda m: "u_seq <= %s; u_seqc <= %s;" % (m.group(1), m.group(1)), txt)      # (u_seqc: a private copy of u_seq for the pc registers' enables in the core)
txt = txt.replace("output logic        u_ld, u_pcimm, u_seq, u_sec, seq_nxo,", "output logic        u_ld, u_pcimm, u_seq, u_sec, seq_nxo, output logic u_seqc,", 1)
open(out, 'w').write(txt + '\n' + ('\n'.join(fsdec_sv()) + '\n' if maxstep >= 23 and not NOFSEQ else ''))

pk = ['// generated by tools/bu2_gen_dec.py (do not edit)', 'package bu2_pkg;', '  localparam int XCW = %d;' % max(len(used), 1), '  localparam int TSW = %d;' % TSW]
for i, x in enumerate(used): pk.append('  localparam int XC_%s = %d;' % (x.upper(), i))
pk.append('  localparam int FSCW = %d;' % FSCW)
pk.append('  localparam bit MAC_EN = 1\'b%d;      // decoder step >= 24: MAC.W / MAC.L (the unit in bu2_mulu is pruned when 0: its inputs are constants)' % (1 if maxstep >= 24 else 0))
pk += ['  // RF_NS: slices per read port of the register file (bu2_rf) = copies of the read address registers of bu2_rr. RF4 (docs/soc200.md section 9): four 32 x 8 slices per port, one address register copy each',
       '  // (the address net of a 16-load copy was 1.75 ns in the worst RF read path); default: two 32 x 16 slices.', '`ifdef RF4', '  localparam int RF_NS = 4;', '`else', '  localparam int RF_NS = 2;', '`endif']
pk.append('endpackage')
open(out.replace('bu2_dec0.sv', 'bu2_pkg.sv'), 'w').write('\n'.join(pk) + '\n')
print('%d patterns' % len(T))
import subprocess, os      # the reset of the stage A .. C registers: private copies (fan-out), see tools/bu2_rstsplit.py
if out.endswith('bu2_dec0.sv'): subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'bu2_rstsplit.py'), out, '3'], check=True)
