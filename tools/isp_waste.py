#!/usr/bin/env python3
"""isp_waste.py <prefix> [L=2] : how much of the ISP's raster time is spent on pixels the triangle does not cover (a captured picture: <prefix>.vram, .regs).
For every triangle-tile pair of the region array's lists (opaque and translucent, once each) three counts of L-pixel segments: the clamped bounding box (what isp_tile walks),
the box of each row (first to last covered segment of the row) and the segments with at least one covered pixel."""
import struct, sys
import numpy as np
pre = sys.argv[1]; L = int(sys.argv[2]) if len(sys.argv) > 2 else 2
vram = np.fromfile(pre + '.vram', dtype=np.uint8)
regs = struct.unpack('<%dI' % (len(open(pre + '.regs', 'rb').read()) // 4), open(pre + '.regs', 'rb').read())
reg = dict(zip(regs[0::2], regs[1::2]))
def w(a): return int(vram[a:a + 4].view('<u4')[0])
rb = reg[0x02C] & 0x7FFFFC; nptr = 6 if (reg[0x07C] >> 21) & 1 else 5
def s20(v): return v - (1 << 20) if v & (1 << 19) else v
pairs = []
a = rb
while True:
    ctl = w(a); tx = (ctl >> 2) & 63; ty = (ctl >> 8) & 31
    for i in range(nptr - 1):
        p = w(a + 4 + 4 * i)
        if p >> 31 or i in (1, 3): continue
        la = p & 0x7FFFFC
        while True:
            e = w(la); t = e >> 30
            if t == 3: break
            if t == 2: la = e & 0x7FFFFC; continue
            pairs.append((tx, ty, e & 0xFFFF, i)); la += 4
    if ctl >> 31: break
    a += 4 * nptr
box = row = seg = 0; npairs = 0; area = 0
ys, xs = np.mgrid[0:32, 0:32]
for tx, ty, blk, lst in pairs:
    r = int.from_bytes(vram[blk * 128: blk * 128 + 32].tobytes(), 'little')
    v = [s20((r >> (20 * k)) & 0xFFFFF) / 16.0 for k in range(6)]
    X = [v[0], v[2], v[4]]; Y = [v[1], v[3], v[5]]
    x0, x1 = max(int(np.floor(min(X) - tx * 32)), 0), min(int(np.ceil(max(X) - tx * 32)), 31)
    y0, y1 = max(int(np.floor(min(Y) - ty * 32)), 0), min(int(np.ceil(max(Y) - ty * 32)), 31)
    if x0 > x1 or y0 > y1: continue
    npairs += 1
    nseg = (x1 // L) - (x0 // L) + 1
    box += nseg * (y1 - y0 + 1)
    px = xs + 0.5 + tx * 32; py = ys + 0.5 + ty * 32
    def edge(xa, ya, xb, yb): return (px - xa) * (yb - ya) - (py - ya) * (xb - xa)
    e0, e1, e2 = edge(X[0], Y[0], X[1], Y[1]), edge(X[1], Y[1], X[2], Y[2]), edge(X[2], Y[2], X[0], Y[0])
    inside = ((e0 >= 0) & (e1 >= 0) & (e2 >= 0)) | ((e0 <= 0) & (e1 <= 0) & (e2 <= 0))
    inside[:y0] = False; inside[y1 + 1:] = False; inside[:, :x0] = False; inside[:, x1 + 1:] = False
    area += int(inside.sum())
    sg = inside.reshape(32, 32 // L, L).any(axis=2)
    seg += int(sg.sum())
    for y in range(y0, y1 + 1):
        idx = np.nonzero(sg[y])[0]
        if len(idx): row += idx[-1] - idx[0] + 1
print('%d triangle-tile pairs (%d with a non-empty box); L = %d' % (len(pairs), npairs, L))
print('segments: box %d, box of each row %d (%.0f %%), covered segments %d (%.0f %%); covered pixels %d' % (box, row, 100.0 * row / box, seg, 100.0 * seg / box, area))
print('ISP clocks for the pixels: box %d, per-row box %d, covered %d  (plus the setup of every pair, about 9 clocks: %d)' % (box, row, seg, 9 * npairs))
