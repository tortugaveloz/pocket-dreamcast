#!/usr/bin/env python3
"""bu2_gen_dec.py <max step> <out.sv> : generates the two-stage decoder rtl/bu2/bu2_dec.sv of the incremental 200 MHz SH-4 from the instruction table below.
   Stage A (registers): one match line per instruction pattern (a masked compare of the 16-bit opcode, <= 2 LUT levels) + a copy of the opcode.
   Stage B (registers): every control bit = OR of match lines (+ AND of an opcode field for the register indices / immediates).
   The table says which step first needs an instruction; the decoder of step N only holds the entries with step <= N."""
import sys, re
maxstep = int(sys.argv[1]); out = sys.argv[2]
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
E(3, 'ADDC',  '0011nnnnmmmm1110', a='n', b='m', w='n', xc=['add', 'cint'], wt=1, rt=1, ts=0)
E(3, 'SUBC',  '0011nnnnmmmm1010', a='n', b='m', w='n', xc=['add', 'inv', 'cinnt'], wt=1, rt=1, ts=1)
E(3, 'NEGC',  '0110nnnnmmmm1010', b='m', w='n', xc=['add', 'inv', 'zero', 'cinnt'], wt=1, rt=1, ts=1)
E(3, 'ADDV',  '0011nnnnmmmm1111', a='n', b='m', w='n', xc=['add'], wt=1, ts=2)
E(3, 'SUBV',  '0011nnnnmmmm1011', a='n', b='m', w='n', xc=['add', 'inv', 'cin1'], wt=1, ts=2)
# ---- step 4: compares, T bit
E(4, 'CMPEQ', '0011nnnnmmmm0000', a='n', b='m', xc=[], wt=1, ts=6)
E(4, 'CMPHS', '0011nnnnmmmm0010', a='n', b='m', xc=['inv', 'cin1'], wt=1, ts=7)
E(4, 'CMPGE', '0011nnnnmmmm0011', a='n', b='m', xc=['inv', 'cin1', 'sgn'], wt=1, ts=8)
E(4, 'CMPHI', '0011nnnnmmmm0110', a='n', b='m', xc=['inv'], wt=1, ts=9)
E(4, 'CMPGT', '0011nnnnmmmm0111', a='n', b='m', xc=['inv', 'sgn'], wt=1, ts=10)
E(4, 'CMPPZ', '0100nnnn00010001', a='n', xc=[], wt=1, ts=11)
E(4, 'CMPPL', '0100nnnn00010101', a='n', xc=[], wt=1, ts=12)
E(4, 'CMPSTR','0010nnnnmmmm1100', a='n', b='m', xc=[], wt=1, ts=13)
E(4, 'TST',   '0010nnnnmmmm1000', a='n', b='m', xc=[], wt=1, ts=14)
E(4, 'TSTI',  '11001000iiiiiiii', a='0', imm='zx8', bimm=1, xc=[], wt=1, ts=14)
E(4, 'CMPEQI','10001000iiiiiiii', a='0', imm='sx8', bimm=1, xc=[], wt=1, ts=6)
E(4, 'CLRT',  '0000000000001000', wt=1, xc=[])
E(4, 'SETT',  '0000000000011000', wt=1, ts=15, xc=[])
E(4, 'MOVT',  '0000nnnn00101001', w='n', rt=1, xc=['pm7'])
E(4, 'DT',    '0100nnnn00010000', a='n', w='n', imm='m1', bimm=1, xc=['add'], wt=1, ts=3)
# ---- step 5: shifts, rotates (T = shifted-out bit through ts 5)
for nm, pat, x, rt in [('SHLL','0100nnnn00000000','sh0',0), ('SHAL','0100nnnn00100000','sh0',0), ('SHLR','0100nnnn00000001','sh1',0), ('SHAR','0100nnnn00100001','sh2',0),
                       ('ROTL','0100nnnn00000100','sh3',0), ('ROTR','0100nnnn00000101','sh4',0), ('ROTCL','0100nnnn00100100','sh5',1), ('ROTCR','0100nnnn00100101','sh6',1)]:
    E(5, nm, pat, a='n', w='n', xc=[x], wt=1, rt=rt, ts=5)
for nm, pat, x in [('SHLL2','0100nnnn00001000','sh7'), ('SHLR2','0100nnnn00001001','sh8'), ('SHLL8','0100nnnn00011000','sh9'), ('SHLR8','0100nnnn00011001','sh10'),
                   ('SHLL16','0100nnnn00101000','sh11'), ('SHLR16','0100nnnn00101001','sh12')]:
    E(5, nm, pat, a='n', w='n', xc=[x])
E(5, 'SHAD',  '0100nnnnmmmm1100', a='n', b='m', w='n', xc=['shad'], late=1)
E(5, 'SHLD',  '0100nnnnmmmm1101', a='n', b='m', w='n', xc=['shld'], late=1)
T = [e for e in T if e['step'] <= maxstep]
XC = ['add','inv','zero','cin1','cint','cinnt','div','sgn','shpre','and','or','xor','not','mov'] + ['sh%d' % i for i in range(13)] + ['pm%d' % i for i in range(8)] + ['shad', 'shld']
used = [x for x in XC if any(x in e.get('xc', []) for e in T)]
def cond(pat):
    mask = int(''.join('1' if c in '01' else '0' for c in pat), 2); val = int(''.join('1' if c == '1' else '0' for c in pat), 2)
    return mask, val
o = []
o.append('// generated by tools/bu2_gen_dec.py %d (do not edit): two-stage decoder, stage A = match lines, stage B = control registers' % maxstep)
o.append('module bu2_dec (\n  input  logic clk, rst,\n  input  logic adv,                 // the pipe advances (a register of the caller)\n  input  logic flush,               // registered: clears the valid bits\n  input  logic [15:0] ir, input logic ir_v,\n  output logic        u_v,\n  output logic [4:0]  u_ra, u_rb, u_w0i,\n  output logic        u_ua, u_ub, u_w0, u_late, u_bimm, u_wt, u_rt, u_unk,\n  output logic [31:0] u_imm,\n  output logic [bu2_pkg::XCW-1:0] u_xc,\n  output logic [15:0] u_ts\n);')
o.append('  // ---- stage A')
o.append('  logic [15:0] a_ir; logic a_v;')
for i, e in enumerate(T): o.append('  logic m_%s;' % e['name'])
o.append('  always_ff @(posedge clk) begin')
o.append('    if (rst | flush) a_v <= 1\'b0; else if (adv) a_v <= ir_v;')
o.append('    if (adv) begin')
o.append('      a_ir <= ir;')
for e in T:
    mask, val = cond(e['pat']); o.append("      m_%s <= ((ir & 16'h%04x) == 16'h%04x);" % (e['name'], mask, val))
o.append('    end')
o.append('  end')
def orl(names): return ' | '.join('m_' + n for n in names) if names else "1'b0"
def sel(key, val): return [e['name'] for e in T if e.get(key) == val]
def phys(hi, lo): return '{a_ir[%d], ~a_ir[%d], a_ir[%d:%d]}' % (hi, hi, hi-1, lo)
o.append('  // ---- stage B')
o.append('  wire [4:0] pn = %s, pm = %s;' % (phys(11, 8), phys(7, 4)))
o.append('  wire any_m = ' + (orl([e['name'] for e in T]) if T else "1'b0") + ';')
o.append('  always_ff @(posedge clk) if (rst | flush) u_v <= 1\'b0; else if (adv) u_v <= a_v;')
o.append('  always_ff @(posedge clk) if (adv) begin')
o.append('    u_unk <= a_v & ~any_m;')
for nm, key, val in [('a', 'a', 'n'), ('b', 'b', 'm')]: pass
sa_n, sa_m, sa_0 = sel('a', 'n'), sel('a', 'm'), sel('a', '0'); sb_n, sb_m, sb_0 = sel('b', 'n'), sel('b', 'm'), sel('b', '0')
o.append("    u_ra  <= ({5{%s}} & pn) | ({5{%s}} & pm) | ({5{%s}} & 5'd8);" % (orl(sa_n), orl(sa_m), orl(sa_0)))
o.append("    u_rb  <= ({5{%s}} & pn) | ({5{%s}} & pm) | ({5{%s}} & 5'd8);" % (orl(sb_n), orl(sb_m), orl(sb_0)))
o.append("    u_w0i <= ({5{%s}} & pn) | ({5{%s}} & 5'd8);" % (orl(sel('w', 'n')), orl(sel('w', '0'))))
o.append('    u_ua  <= %s;' % orl([e['name'] for e in T if e.get('a')]))
o.append('    u_ub  <= %s;' % orl([e['name'] for e in T if e.get('b')]))
o.append('    u_w0  <= %s;' % orl([e['name'] for e in T if e.get('w')]))
o.append('    u_late<= %s;' % orl([e['name'] for e in T if e.get('late')]))
o.append('    u_bimm<= %s;' % orl([e['name'] for e in T if e.get('bimm')]))
o.append('    u_wt  <= %s;' % orl([e['name'] for e in T if e.get('wt')]))
o.append('    u_rt  <= %s;' % orl([e['name'] for e in T if e.get('rt')]))
o.append("    u_imm <= ({32{%s}} & {{24{a_ir[7]}}, a_ir[7:0]}) | ({32{%s}} & {24'd0, a_ir[7:0]}) | ({32{%s}} & 32'hFFFFFFFF);" % (orl(sel('imm', 'sx8')), orl(sel('imm', 'zx8')), orl(sel('imm', 'm1'))))
for i, x in enumerate(used): o.append('    u_xc[%d] <= %s;   // %s' % (i, orl([e['name'] for e in T if x in e.get('xc', [])]), x))
if not used: o.append("    u_xc <= 1'b0;")
for k in range(16): o.append('    u_ts[%d] <= %s;' % (k, orl([e['name'] for e in T if e.get('ts') == k])))
o.append('  end')
o.append('endmodule')
open(out, 'w').write('\n'.join(o) + '\n')
pk = ['// generated by tools/bu2_gen_dec.py (do not edit)', 'package bu2_pkg;', '  localparam int XCW = %d;' % max(len(used), 1)]
for i, x in enumerate(used): pk.append('  localparam int XC_%s = %d;' % (x.upper(), i))
pk.append('endpackage')
open(out.replace('bu2_dec.sv', 'bu2_pkg.sv'), 'w').write('\n'.join(pk) + '\n')
print('%d patterns, xc bits: %s' % (len(T), ' '.join(used)))
