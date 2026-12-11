#!/usr/bin/env python3
"""cmp_fb_pixels.py <prefix> <a.vram> <b.vram> : pixels of the 320x240 (and 640x480 if drawn full) picture at FB_W_SOF1 (the capture's registers) that differ."""
import sys, struct
r = dict(struct.iter_unpack('<II', open(sys.argv[1] + '.regs', 'rb').read()))
sof = r[0x60]; stride = r[0x4c] * 8; w = 320; h = 240
a = open(sys.argv[2], 'rb').read(); b = open(sys.argv[3], 'rb').read()
n = 0
for y in range(h):
    o = sof + y * stride
    ra, rb = a[o:o + 2 * w], b[o:o + 2 * w]
    if ra != rb: n += sum(1 for x in range(0, 2 * w, 2) if ra[x:x + 2] != rb[x:x + 2])
print('%d of %d pixels differ (FB_W_SOF1 %x, stride %d)' % (n, w * h, sof, stride))
