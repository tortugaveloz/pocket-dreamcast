#!/usr/bin/env python3
"""snap_stub.py <snapdir> <out-prefix> <bios.bin> <flash.bin> : the boot code that restores a Flycast snapshot of the whole machine (tools/flycast_snap.patch,
docs/gpu-perf.md). It writes <out-prefix>.rom (the boot ROM image with its reset vector changed to jump into the flash) and <out-prefix>.flash (the flash
image with the code and its table in an unused part of it: 0x2000 / 0x3000).
The CPU starts at 0xA0000000 (the boot ROM's place) and: invalidates the caches, writes Holly's / the PowerVR's / the CPU's on-chip registers from the
snapshot's register list (regs.bin: address, value pairs; the registers whose write starts something are skipped), starts the TA list (TA_LIST_INIT:
the snapshot is taken at the game's write of it), releases the sound CPU, restores both register banks, both FPU banks and FPSCR and ends with RTE
(SPC = the snapshot's PC, SSR = its SR)."""
import struct, subprocess, sys, os
snapdir, out, bios, flash = sys.argv[1:5]
h = struct.unpack('<256I', open(snapdir + '/cpu.bin', 'rb').read(1024))
regs = struct.unpack('<%dI' % (os.path.getsize(snapdir + '/regs.bin') // 4), open(snapdir + '/regs.bin', 'rb').read())
pc, sr, fpscr, fpul, pr, gbr, vbr, ssr, spc, sgr, dbr, macl, mach = h[1:14]
r = list(h[16:32]); fr = list(h[32:48]); xf = list(h[48:64]); rb = list(h[64:72]); ccr = h[80]
RB = (sr >> 29) & 1
bank1 = r[0:8] if RB else rb
bank0 = rb if RB else r[0:8]
FR = (fpscr >> 21) & 1
fpb0 = fr if not FR else xf
fpb1 = xf if not FR else fr
ccr_w = (ccr | 0x808) & ~0x4
# registers that start something or that are read-only status: not written
SKIP = {0x5F8008, 0x5F8014, 0x5F8144, 0x5F8160, 0x5F8004, 0x5F8000, 0x5F810C, 0x5F8138,
        0x5F6808, 0x5F6810, 0x5F6818, 0x5F6820, 0x5F6840, 0x5F6860, 0x5F6880, 0x5F6C14,
        0x5F6900, 0x5F6904, 0x5F6908}
# of 0x5F7000..0x5F7CFF (the drive's ATA registers, G1, G2, PVR-DMA; a newer capture keeps their values) only the G2 DMA's (channel 0, 0x5F7800..0x5F781F) are
# written: a game sets that DMA up once (enable, trigger) and later only starts it; the drive's and G1's would send commands or start a transfer
SKIP |= {a for a in range(0x5F7000, 0x5F7D00, 4) if not 0x5F7800 <= a < 0x5F7820}
# SKIP_ADST=1: the G2 DMA's start register (0x5F7818) is not written either: its value in a capture is the last one the game wrote, whether or not the transfer
# has ended (Flycast keeps it at 1), and writing it starts the transfer again and raises its end interrupt (ISTNRM 15) that the game did not expect:
# Jet Set Radio's sound-stream code then loops on its G2 DMA for ever (docs/profile-jsr.md)
if os.environ.get('SKIP_ADST') == '1': SKIP.add(0x5F7818)
ta = [(a, v) for a, v in zip(regs[0::2], regs[1::2])]
mmio = []
for a, v in ta:
    if a in SKIP or (0x5F6800 <= a < 0x5F7000 and a >= 0x5F6C00 and a not in (0x5F6C04, 0x5F6C10, 0x5F6C80)): continue
    if 0x5F6800 <= a < 0x5F7000 and not (a < 0x5F6B00 or a in (0x5F6C04, 0x5F6C10, 0x5F6C80)): continue
    if 0x5F8800 <= a < 0x5F9000: continue          # the PowerVR's decode ignores the address bits above 0x7FF: 0x5F8814 would be STARTRENDER again
    if 0x5F8000 <= a < 0x5FA000 or 0x5F6800 <= a < 0x5F7000 or 0x5F7800 <= a < 0x5F7820:
        mmio.append((0xA0000000 | a, v))
special = [(a, v) for a, v in ta if a >= 0xFF000000]       # on-chip registers: sizes by address
# DMAOR: the capture does not keep the DMA controller's registers; the boot ROM sets DMAOR = 0x8201 once (DME, the priority mode) and a game that
# feeds the TA through channel 2 (Street Fighter III) starts each transfer with SAR2 / DMATCR2 / CHCR2 only
if not any(a == 0xFFA00040 for a, v in special):
    special.append((0xFFA00040, 0x8201))
asm = []; tbl = []
def A(s): asm.append('\t' + s)
def T(v): tbl.append(v & 0xFFFFFFFF)
A('mov.l 1f,r14')
A('mov.l @r14+,r1'); A('mov.l @r14+,r2'); T(0xFF00001C); T(ccr_w)
A('mov.l r2,@r1')
for _ in range(8): A('nop')
# the register list: (address, value) until address 0
A('mov.l 2f,r13')
asm.append('3:')
A('mov.l @r13+,r1'); A('mov.l @r13+,r2')
A('tst r1,r1'); A('bt 4f'); A('nop')
A('bra 3b'); A('mov.l r2,@r1')
asm.append('4:')
# on-chip registers
def onchip(a, v):
    if a in (0xFF000038, 0xFF00003C): sz = 'l'
    elif 0xFFD00000 <= a < 0xFFD00020: sz = 'w'
    elif a == 0xFFA00040: sz = 'w'
    elif a in (0xFFD80000, 0xFFD80004): sz = 'b'
    elif 0xFFD80008 <= a < 0xFFD8002C: sz = 'w' if (a - 0xFFD80008) % 12 == 8 else 'l'
    else: return
    A('mov.l @r14+,r1'); A('mov.l @r14+,r2'); T(a); T(v)
    A('mov.%s r2,@r1' % sz)
tstr = None
for a, v in special:
    if a == 0xFFD80004: tstr = v; continue
    onchip(a, v)
if tstr is not None: onchip(0xFFD80004, tstr)
onchip(0xFFA00040, 0x8201)       # DMAOR: the BIOS sets it (the PVR DMA of channel 2 starts only with DME); the game programs the rest of channel 2 itself
# TA_LIST_INIT, then the sound CPU out of reset
A('mov.l @r14+,r1'); A('mov.l @r14+,r2'); T(0xA05F8144); T(0x80000000); A('mov.l r2,@r1')
if os.environ.get('SND_RUN', '1') == '1':
    A('mov.l @r14+,r1'); A('mov.l @r14+,r2'); T(0xA0702C00); T(0); A('mov.l r2,@r1')
for name, v in (('gbr', gbr), ('vbr', vbr), ('ssr', sr), ('spc', pc), ('dbr', dbr)):
    A('mov.l @r14+,r0'); A('ldc r0,%s' % name); T(v)
for name, v in (('mach', mach), ('macl', macl), ('pr', pr), ('fpul', fpul)):
    A('mov.l @r14+,r0'); A('lds r0,%s' % name); T(v)
for i in range(8):
    A('mov.l @r14+,r0'); A('ldc r0,r%d_bank' % i); T(bank0[i])
A('mov #0,r0'); A('lds r0,fpscr')
for i in range(16): A('fmov.s @r14+,fr%d' % i); T(fpb0[i])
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
TB = 0x1000; RB_ = 0x400
src = '\t.text\n\t.global _start\n_start:\n' + '\n'.join(asm) + '\n'
src += '1:\t.long 0xA0203000\n'
src += '2:\t.long 0xA0203000+%d\n' % (4 * len(tbl))
src += '\t.org 0x1000\n' + ''.join('\t.long 0x%08x\n' % v for v in tbl)
for a, v in mmio: src += '\t.long 0x%08x\n\t.long 0x%08x\n' % (a, v)
src += '\t.long 0\n\t.long 0\n'
sf = out + '.S'; open(sf, 'w').write(src)
sh4 = os.environ.get('SH4', 'sh4-linux-gnu')
subprocess.check_call([sh4 + '-gcc', '-m4', '-c', sf, '-o', out + '.o'])
subprocess.check_call([sh4 + '-ld', '-Ttext=0xA0202000', '-e', '_start', '-static', out + '.o', '-o', out + '.elf'])
subprocess.check_call([sh4 + '-objcopy', '-O', 'binary', out + '.elf', out + '.bin'])
code = open(out + '.bin', 'rb').read()
fl = bytearray(open(flash, 'rb').read()); assert all(b == 0xFF for b in fl[0x2000:0x2000 + len(code)]), 'the flash is not empty there'
fl[0x2000:0x2000 + len(code)] = code
open(out + '.flash', 'wb').write(fl)
rom = bytearray(open(bios, 'rb').read())
rom[0:8] = bytes([0x01, 0xD0, 0x2B, 0x40, 0x09, 0x00, 0x09, 0x00])     # mov.l @(8),r0; jmp @r0; nop; nop  (little endian)
rom[8:12] = struct.pack('<I', 0xA0202000)
open(out + '.rom', 'wb').write(rom)
print('stub %d bytes, %d register writes, entry pc=%08x sr=%08x ccr=%08x -> %08x' % (len(code), len(mmio), pc, sr, ccr, ccr_w))
