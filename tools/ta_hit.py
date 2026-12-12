#!/usr/bin/env python3
"""ta_hit.py <capture prefix> x y [x y ...] : the triangles (opaque/punch-through lists) of a captured TA stream that cover the pixel (full-size coordinates), nearest first,
with the polygon header's texture words and the three vertices (x y z u v)."""
import struct, sys
d = open(sys.argv[1] + '.ta', 'rb').read()
q = struct.unpack('<%dQ' % (len(d) // 8), d)
W = []
for i in range(0, len(q), 2):
    b = q[i + 1]; W += [b & 0xffffffff, b >> 32]
f = lambda w: struct.unpack('<f', struct.pack('<I', w))[0]
def h16(w): return struct.unpack('<f', struct.pack('<I', (w & 0xffff) << 16))[0]
pts = [(int(sys.argv[k]), int(sys.argv[k + 1])) for k in range(2, len(sys.argv) - 1, 2)]
tris = []; hdr = None; strip = []
for i in range(0, len(W) - 7, 8):
    c = W[i]; pt = (c >> 29) & 7
    if pt in (4, 5):
        hdr = (i // 8, c, W[i+1], W[i+2], W[i+3]); strip = []
    elif pt == 7 and hdr is not None:
        c0 = hdr[1]; uv16 = c0 & 1
        v = [f(W[i+1]), f(W[i+2]), f(W[i+3])]
        if (c0 >> 3) & 1:
            if uv16: v += [h16(W[i+4] >> 16), h16(W[i+4])]
            else: v += [f(W[i+4]), f(W[i+5])]
        strip.append(v)
        if len(strip) >= 3:
            tris.append((hdr, i // 8, strip[-3:], len(strip)))
        if (c >> 28) & 1: strip = []
def inside(t, p):
    (x0, y0), (x1, y1), (x2, y2) = [(v[0], v[1]) for v in t]
    d = (x1-x0)*(y2-y0) - (x2-x0)*(y1-y0)
    if d == 0: return False
    a = ((x1-p[0])*(y2-p[1]) - (x2-p[0])*(y1-p[1]))/d
    b = ((x2-p[0])*(y0-p[1]) - (x0-p[0])*(y2-p[1]))/d
    c = 1 - a - b
    return a >= 0 and b >= 0 and c >= 0
for p in pts:
    hits = []
    for hdr, vi, t, n in tris:
        if any(abs(c) > 1e6 or c != c for v in t for c in v[:3]): continue
        if inside(t, p):
            z = sum(v[2] for v in t) / 3
            hits.append((z, hdr, vi, t))
    hits.sort(key=lambda h: -h[0])
    print('pixel', p, len(hits), 'triangles')
    for z, hdr, vi, t in hits[:6]:
        lst = (hdr[1] >> 24) & 7
        print('  list%d hdr@%d tsp %08x tex %08x isp %08x z %.5g' % (lst, hdr[0], hdr[3], hdr[4], hdr[2], z))
        for v in t: print('     ' + ' '.join('%9.4g' % c for c in v))
