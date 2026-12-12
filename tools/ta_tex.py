#!/usr/bin/env python3
"""ta_tex.py <capture prefix> : the polygon headers of a captured TA stream grouped by (list, ISP, TSP, texture control) with the vertex count and the screen bounding box."""
import struct, sys, collections
d = open(sys.argv[1] + '.ta', 'rb').read()
q = struct.unpack('<%dQ' % (len(d) // 8), d)
W = []
for i in range(0, len(q), 2):
    b = q[i + 1]; W += [b & 0xffffffff, b >> 32]
f = lambda w: struct.unpack('<f', struct.pack('<I', w))[0]
fmts = ['1555','565','4444','YUV','bump','PAL4','PAL8','rsv']
G = collections.OrderedDict(); hdr = None
cur_list = 0
for i in range(0, len(W) - 7, 8):
    c = W[i]; pt = (c >> 29) & 7
    if pt in (4, 5):
        isp, tsp, tex = W[i+1], W[i+2], W[i+3]
        hdr = (c >> 24 & 7, c, isp, tsp, tex)
        G.setdefault(hdr, [0, 1e9, 1e9, -1e9, -1e9, 0.0])
        G[hdr][5] += 1
    elif pt == 7 and hdr is not None:
        g = G[hdr]; g[0] += 1
        x, y = f(W[i+1]), f(W[i+2])
        if abs(x) < 1e5 and abs(y) < 1e5:
            g[1] = min(g[1], x); g[2] = min(g[2], y); g[3] = max(g[3], x); g[4] = max(g[4], y)
def dec(h):
    lst, c, isp, tsp, tex = h
    s = []
    s.append('list%d tex%d offs%d uv16=%d gour%d col%d' % (lst, (c>>3)&1, (c>>2)&1, c&1, (c>>1)&1, (c>>4)&3))
    if (c >> 3) & 1:
        fm = (tex >> 27) & 7
        s.append('addr %06x %s%s%s%s%s U%d V%d' % ((tex & 0x1fffff) * 8, fmts[fm], ' VQ' if tex>>30&1 else '', ' MIP' if tex>>31&1 else '', ' STRIDE' if tex>>25&1 and tex>>26&1 else '', ' NOTWID' if tex>>26&1 else '', 8<<((tsp>>3)&7), 8<<(tsp&7)))
        s.append('pal %d' % ((tex>>21)&0x3f if fm==5 else (tex>>25)&3))
        s.append('filt%d ss%d mipD%d shin%d ignA%d useA%d flipUV%d%d clampUV%d%d' % ((tsp>>13)&3,(tsp>>12)&1,(tsp>>8)&15,(tsp>>6)&3,(tsp>>19)&1,(tsp>>20)&1,(tsp>>18)&1,(tsp>>17)&1,(tsp>>16)&1,(tsp>>15)&1))
    s.append('src%d dst%d' % (tsp>>29, (tsp>>26)&7))
    return ' | '.join(s)
for h, g in sorted(G.items(), key=lambda kv: -kv[1][0]):
    print('%5d vtx %4d poly  bbox x[%.0f..%.0f] y[%.0f..%.0f]  %s  isp %08x tsp %08x tex %08x' % (g[0], g[5], g[1], g[3], g[2], g[4], dec(h), h[2], h[3], h[4]))
