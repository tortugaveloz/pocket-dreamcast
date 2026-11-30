#!/usr/bin/env python3
"""fb_png.py <vram.bin> <out.png> [addr [width height [stride]]] : a 640 x 480 RGB565 frame buffer of a video-memory dump (the console's 32-bit view) as a PNG."""
import sys
from PIL import Image
import numpy as np
d = np.fromfile(sys.argv[1], dtype=np.uint8)
a = int(sys.argv[3], 0) if len(sys.argv) > 3 else 0x600000
w = int(sys.argv[4]) if len(sys.argv) > 5 else 640
h = int(sys.argv[5]) if len(sys.argv) > 5 else 480
st = int(sys.argv[6]) if len(sys.argv) > 6 else w * 2
rows = [d[a + y * st: a + y * st + w * 2].view('<u2') for y in range(h)]
p = np.array(rows, dtype=np.uint32)
r = ((p >> 11) & 31) * 255 // 31; g = ((p >> 5) & 63) * 255 // 63; b = (p & 31) * 255 // 31
Image.fromarray(np.dstack([r, g, b]).astype(np.uint8)).save(sys.argv[2])
