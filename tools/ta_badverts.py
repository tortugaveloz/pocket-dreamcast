#!/usr/bin/env python3
"""ta_badverts.py <capture prefix> : the vertices of a captured TA stream (tb_snap +cap=, <prefix>.ta) whose x, y or z is not a number or huge
(the vertices gpu_ta drops with their triangles: x, y exponent >= 211, z exponent >= 252; Flycast's is_vertex_inf), by polygon header.
Sonic Adventure 2's City Escape pictures hold about 750 of them (x, y, z = inf), see docs/sa2.md."""
import struct, sys, math
d = open(sys.argv[1] + '.ta', 'rb').read()
q = struct.unpack('<%dQ' % (len(d) // 8), d)
W = []
for i in range(0, len(q), 2):
    b = q[i + 1]; W += [b & 0xffffffff, b >> 32]
f = lambda w: struct.unpack('<f', struct.pack('<I', w))[0]
hdr = None; bad = 0; nv = 0; strips = set()
for i in range(0, len(W) - 7, 8):
    c = W[i]; pt = (c >> 29) & 7
    if pt in (4, 5): hdr = i // 8
    elif pt == 7:
        nv += 1
        e = lambda k: (W[i + k] >> 23) & 0xff
        if e(1) >= 211 or e(2) >= 211 or e(3) >= 252:
            bad += 1; strips.add(hdr)
            if bad <= 5: print('param %d (header %s): x %g y %g z %g' % (i // 8, hdr, f(W[i + 1]), f(W[i + 2]), f(W[i + 3])))
print('%d vertices of %d are not numbers or huge, in %d polygons' % (bad, nv, len(strips)))
