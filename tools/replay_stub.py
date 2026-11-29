#!/usr/bin/env python3
"""replay_stub.py <w000.snap> <out.bin> : build the boot stub that restores a Flycast snapshot (tools/replay.md, sim/tb_replay.cpp).
The stub runs at 0xA0200000 (physical 0x200000) after the reset vector jumps there: it sets CCR, the control registers, both
register banks, both FPU banks and FPSCR, and ends with RTE (SPC = the snapshot's PC, SSR = its SR).  Written for the state after reset:
SR.RB = 1, so R0-R7 are bank 1 and `ldc Rm,Rn_BANK` writes bank 0."""
import struct, subprocess, sys, os
snap, out = sys.argv[1], sys.argv[2]
h = struct.unpack('<256I', open(snap, 'rb').read(1024))
pc, sr, fpscr, fpul, pr, gbr, vbr, ssr, spc, sgr, dbr, macl, mach = h[1:14]
r = list(h[16:32]); fr = list(h[32:48]); xf = list(h[48:64]); rb = list(h[64:72]); ccr = h[80]
RB = (sr >> 29) & 1
bank1 = r[0:8] if RB else rb            # what R0-R7 hold when RB = 1
bank0 = rb if RB else r[0:8]
FR = (fpscr >> 21) & 1
fpb0 = fr if not FR else xf             # FPU register bank 0 / 1
fpb1 = xf if not FR else fr
ccr_w = (ccr | 0x808) & ~0x4            # invalidate both caches at start
tbl = []
asm = []
def A(s): asm.append('\t' + s)
def T(v): tbl.append(v & 0xFFFFFFFF)
A('mov.l 1f,r14')
A('mov.l @r14+,r1'); A('mov.l @r14+,r2'); T(0xFF00001C); T(ccr_w)
A('mov.l r2,@r1')
for _ in range(8): A('nop')
for name, v in (('gbr', gbr), ('vbr', vbr), ('ssr', sr), ('spc', pc), ('dbr', dbr)):
    A('mov.l @r14+,r0'); A('ldc r0,%s' % name); T(v)
for name, v in (('mach', mach), ('macl', macl), ('pr', pr), ('fpul', fpul)):
    A('mov.l @r14+,r0'); A('lds r0,%s' % name); T(v)
for i in range(8):
    A('mov.l @r14+,r0'); A('ldc r0,r%d_bank' % i); T(bank0[i])
A('mov #0,r0'); A('lds r0,fpscr')
for i in range(16): A('fmov.s @r14+,fr%d' % i); T(struct.unpack('<I', struct.pack('<I', fpb0[i]))[0])
A('frchg')
for i in range(16): A('fmov.s @r14+,fr%d' % i); T(fpb1[i])
A('mov.l @r14+,r0'); A('lds r0,fpscr'); T(fpscr)
for i in list(range(8, 14)) + [15]:
    A('mov.l @r14+,r%d' % i); T(r[i])
for i in range(1, 8): A('mov.l @r14+,r%d' % i); T(bank1[i])
A('mov.l @r14+,r0'); T(bank1[0])
A('mov.l @r14,r14'); T(r[14])
A('rte'); A('nop')
A('.align 2')
src = '\t.text\n\t.global _start\n_start:\n' + '\n'.join(asm) + '\n'
src += '1:\t.long 0xA0200000+tbl_off\n'
# the data table follows the code at a fixed offset 0x400
src = src.replace('0xA0200000+tbl_off', '0xA0200400')
src += '\t.org 0x400\n' + ''.join('\t.long 0x%08x\n' % v for v in tbl)
d = os.path.dirname(os.path.abspath(out))
sf = out + '.S'; open(sf, 'w').write(src)
sh4 = os.environ.get('SH4', 'sh4-linux-gnu')
subprocess.check_call([sh4 + '-gcc', '-m4', '-c', sf, '-o', out + '.o'])
subprocess.check_call([sh4 + '-ld', '-Ttext=0x200000', '-e', '_start', '-static', out + '.o', '-o', out + '.elf'])
subprocess.check_call([sh4 + '-objcopy', '-O', 'binary', out + '.elf', out])
print('stub %d bytes, entry pc=%08x sr=%08x ccr=%08x -> %08x' % (os.path.getsize(out), pc, sr, ccr, ccr_w))
