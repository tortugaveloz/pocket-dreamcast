#!/usr/bin/env python3
"""cmp_fp.py ref.dump rtl.dump dbuf dend : compare the FP dump (64 bytes before buf+2048... offsets 1984..2128), NaNs and denormals normalised"""
import sys, struct
a = open(sys.argv[1], 'rb').read(); b = open(sys.argv[2], 'rb').read()
if len(a) != len(b): print("length", len(a), len(b)); sys.exit(1)
off = 2048 - 64
def norm(x):
    e = (x >> 23) & 255; f = x & 0x7FFFFF
    if e == 255 and f: return 0x7FC00000
    if e == 0: return x & 0x80000000
    return x
bad = 0
for i in range(0, 16 + 3):
    x = struct.unpack_from('<I', a, off + 4 * i)[0]; y = struct.unpack_from('<I', b, off + 4 * i)[0]
    if i < 16:
        if norm(x) != norm(y): print("fr%d ref=%08x rtl=%08x" % (i, x, y)); bad += 1
    elif x != y and not (x == 0x7FFFFFFF and y == 0x80000000):   # FTRC of NaN: qemu gives 0x7FFFFFFF, the manual 0x80000000 (docs/fpu.md)
        print("slot%d ref=%08x rtl=%08x" % (i, x, y)); bad += 1
# the rest of the data buffer (stores through r8/r9/r10)
for i in range(0, 4096, 4):
    if off <= i < off + 76: continue
    x = struct.unpack_from('<I', a, i)[0]; y = struct.unpack_from('<I', b, i)[0]
    if x != y and norm(x) != norm(y): print("mem+%#x ref=%08x rtl=%08x" % (i, x, y)); bad += 1; break
sys.exit(1 if bad else 0)
