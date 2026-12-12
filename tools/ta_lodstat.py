#!/usr/bin/env python3
"""ta_lodstat.py <capture prefix> [W H] : the mip level the tile accelerator's level constant gives against the exact one, per picture (docs/sa2-ground.md).
For every textured, mipmapped triangle of a captured TA stream (tb_snap +cap=, <prefix>.ta; opaque, punch-through and translucent lists) it takes sample points
inside the visible part of the triangle (full-size picture W x H, default 640 x 480), computes the exact level there (log2 of the largest of the four texel steps
per pixel, from the perspective-correct interpolation) and the model's: K + 2 log2 w with K from
  MODE=v0    vertex 0's derivative (the tree before docs/sa2-ground.md),
  MODE=vmin  the smallest of the three vertices' constants (the tree with docs/sa2-ground.md),
  MODE=cen   the centroid's (sim/gpu/front_model.h's builder), MODE=vbest the vertex nearest the visible box's centre, MODE=vis the visible box's centre,
  MODE=vmed / vmax / vavg  the median / largest / mean of the vertices' constants.
Prints the histogram of (model - exact), rounded to levels, weighted by the visible area, the share of the area off by 1 level or more, and the polygons with the
largest area x error. Positive: the model's level is coarser (a blurrier texture) than the exact one."""
import struct, sys, math, collections
d = open(sys.argv[1] + '.ta', 'rb').read()
import os
MODE = os.environ.get('MODE', 'v0')
SW = int(sys.argv[2]) if len(sys.argv) > 2 else 640; SH = int(sys.argv[3]) if len(sys.argv) > 3 else 480
q = struct.unpack('<%dQ' % (len(d) // 8), d)
W = []
for i in range(0, len(q), 2):
    b = q[i + 1]; W += [b & 0xffffffff, b >> 32]
f = lambda w: struct.unpack('<f', struct.pack('<I', w))[0]
def h16(w): return struct.unpack('<f', struct.pack('<I', (w & 0xffff) << 16))[0]
tris = []; hdr = None; strip = []
for i in range(0, len(W) - 7, 8):
    c = W[i]; pt = (c >> 29) & 7
    if pt in (4, 5): hdr = (i // 8, c, W[i+1], W[i+2], W[i+3]); strip = []
    elif pt == 7 and hdr is not None:
        c0 = hdr[1]
        if not ((c0 >> 3) & 1) or not (hdr[4] >> 31) or ((c0 >> 24) & 7) > 4: strip = [] if (c >> 28) & 1 else strip; continue
        v = [f(W[i+1]), f(W[i+2]), f(W[i+3])]
        if c0 & 1: v += [h16(W[i+4] >> 16), h16(W[i+4])]
        else: v += [f(W[i+4]), f(W[i+5])]
        strip.append(v)
        if len(strip) >= 3: tris.append((hdr, strip[-3:]))
        if (c >> 28) & 1: strip = []
hist = collections.Counter(); tot = 0.0; worst = []
for hdr, t in tris:
    if any(abs(c) > 1e6 or c != c for v in t for c in v[:3]): continue
    if any(v[2] <= 0 for v in t): continue
    tsp = hdr[3]; S = 8 << ((tsp >> 3) & 7)
    (x0,y0,q0,u0,v0),(x1,y1,q1,u1,v1),(x2,y2,q2,u2,v2) = t
    D = (x1-x0)*(y2-y0)-(y1-y0)*(x2-x0)
    if abs(D) < 1e-9: continue
    def at(x, y):
        m1 = ((x-x0)*(y2-y0)-(y-y0)*(x2-x0))/D; m2 = ((x1-x0)*(y-y0)-(y1-y0)*(x-x0))/D; m0 = 1-m1-m2
        qq = m0*q0+m1*q1+m2*q2
        return (m0*q0*u0+m1*q1*u1+m2*q2*u2)/qq*S, (m0*q0*v0+m1*q1*v1+m2*q2*v2)/qq*S, qq, (m0, m1, m2)
    def rho(x, y):
        u, v, qq, _ = at(x, y); r = 1e-12
        for dx, dy in ((1, 0), (0, 1)):
            u2, v2, _, _ = at(x + dx, y + dy); r = max(r, abs(u2-u), abs(v2-v))
        return r, qq
    bx0, bx1 = max(0, min(x0,x1,x2)), min(SW, max(x0,x1,x2)); by0, by1 = max(0, min(y0,y1,y2)), min(SH, max(y0,y1,y2))
    if bx1 <= bx0 or by1 <= by0: continue
    if MODE == 'v0': cx, cy = x0, y0          # the RTL's K: the derivative at vertex 0 (gpu_ta.sv: u = U0 there), scaled by w^2
    elif MODE == 'cen': cx, cy = (x0+x1+x2)/3, (y0+y1+y2)/3      # front_model.h's: the centroid
    elif MODE == 'vis': cx, cy = (bx0+bx1)/2, (by0+by1)/2          # the centre of the box clipped to the picture (clamped into the triangle's plane: any point works)
    elif MODE == 'vbest':                                          # the vertex nearest to the clipped box's centre
        mx, my = (bx0+bx1)/2, (by0+by1)/2
        cx, cy = min(((x0,y0),(x1,y1),(x2,y2)), key=lambda p: (p[0]-mx)**2 + (p[1]-my)**2)
    if MODE in ('vmin', 'vmed', 'vmax', 'vavg'):
        Ks = sorted(math.log2(rho(vx, vy)[0]) + 2*math.log2(vq) for (vx, vy, vq) in ((x0,y0,q0),(x1,y1,q1),(x2,y2,q2)))
        K = Ks[0] if MODE == 'vmin' else Ks[1] if MODE == 'vmed' else Ks[2] if MODE == 'vmax' else sum(Ks)/3
    else:
        rc, qc = rho(cx, cy); K = math.log2(rc) + 2*math.log2(qc)
    # samples: a 6x6 grid of the triangle's bounding box clipped to the picture, kept if inside the triangle
    n = 6; pts = []
    for i in range(n):
        for j in range(n):
            x = bx0 + (bx1-bx0)*(i+.5)/n; y = by0 + (by1-by0)*(j+.5)/n
            if all(m >= 0 for m in at(x, y)[3]): pts.append((x, y))
    if not pts: continue
    area = abs(D)/2; vis = (bx1-bx0)*(by1-by0)/(n*n)
    wgt = min(area, (bx1-bx0)*(by1-by0)) / len(pts)
    errs = []
    for (x, y) in pts:
        r, qq = rho(x, y)
        ex = math.log2(r); md = K - 2*math.log2(qq)
        e = md - ex
        hist[max(-4, min(6, round(e)))] += wgt; tot += wgt; errs.append(e)
    worst.append((sum(errs)/len(errs), hdr, len(pts), wgt*len(pts)))
print('mode', MODE); print('levels (model - exact), share of the visible area:')
for k in sorted(hist): print('  %+d: %5.1f %%' % (k, 100*hist[k]/tot))
print('mean |err| %.2f levels, area with |err| >= 1: %.1f %%' % (sum(abs(k)*v for k, v in hist.items())/tot, 100*sum(v for k, v in hist.items() if abs(k) >= 1)/tot))
worst.sort(key=lambda w: -w[3]*abs(w[0]))
print('largest area x error:')
for e, hdr, n, a in worst[:8]: print('  mean err %+.2f levels, area %.0f px, tex %08x tsp %08x' % (e, a, hdr[4], hdr[3]))
