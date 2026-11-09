#!/usr/bin/env python3
"""Cross-check the decoder's legal/illegal map against binutils (sh4) for all 65536 opcodes.
usage: check_decode.py <decode_dump.txt>   """
import subprocess, sys, os, struct, re, tempfile
dump = {}
for l in open(sys.argv[1]):
    a = l.split(); dump[int(a[0],16)] = tuple(map(int,a[1:]))
home = os.environ['HOME']
objdump = home + '/local/usr/bin/sh4-linux-gnu-objdump'
env = dict(os.environ, LD_LIBRARY_PATH=f'{home}/local/usr/lib/x86_64-linux-gnu:{home}/local/usr/lib')
fd, path = tempfile.mkstemp(suffix='.bin'); os.close(fd)
open(path,'wb').write(b''.join(struct.pack('<H', i) for i in range(65536)))
out = subprocess.run([objdump,'-D','-b','binary','-m','sh4','-EL',path],capture_output=True,text=True,env=env).stdout
os.unlink(path)
valid = {}
for l in out.splitlines():
    m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f]{2}) ([0-9a-f]{2})\s+(.*)', l)
    if m:
        addr = int(m.group(1),16)//2
        txt = m.group(4).strip()
        valid[addr] = not (txt.startswith('.word') or txt.startswith('.short') or txt.startswith('.byte'))
# LDC Rm,SGR / LDC.L @Rm+,SGR (4n3a, 4n36) exist in binutils' sh4 table but are SH-4A additions;
# the SH7750 manual has SGR read-only, so they stay illegal here.
SH4A_ONLY = {(n<<8)|0x4036 for n in range(16)} | {(n<<8)|0x403a for n in range(16)}
# FSCA (1111nnn011111101) and FSRRA (1111nnnn01111101) are SH-4A additions as well
SH4A_ONLY |= {0xF0FD | (n << 9) for n in range(8)} | {0xF07D | (n << 8) for n in range(16)}
bad = 0
for i in range(0x10000):
    if i in SH4A_ONLY: continue
    if i not in valid: print('no objdump line', hex(i)); bad += 1; continue
    ill = dump[i][0]
    if valid[i] == bool(ill):
        bad += 1
        if bad < 60: print('MISMATCH %04x objdump_valid=%d decoder_ill=%d' % (i, valid[i], ill))
print('mismatches:', bad)
sys.exit(1 if bad else 0)
