#!/usr/bin/env python3
"""topline_capture.py <capture.jpg|png> ... : the first lines of a 1280 x 720 HDMI capture of the Pocket's Dock (the 4:3 picture is x 160 .. 1119, 3 capture pixels
for each of the 320 pixels of a line, 3 rows for each of the 240 lines; docs/top-line.md). For each capture: the dark run of the picture's first line (x in game
pixels), the first row that is lit all the way across, and the horizontal shift (game pixels) at which the first line's lit part best matches the row below it:
+133 is the right part of the row shown at the left (the odd field's partial line), -133 the left part shown at the right (the other field)."""
import sys
import numpy as np
from PIL import Image
for f in sys.argv[1:]:
    im = np.asarray(Image.open(f).convert('L'), dtype=float)
    if im.shape != (720, 1280): print(f, 'not a 1280 x 720 capture'); continue
    r1 = im[1, 160:1120]; dark = r1 < 40
    d = np.flatnonzero(dark); lit = np.flatnonzero(~dark)
    full = next((y for y in range(12) if (im[y, 170:1110] > 40).mean() > 0.9), None)
    if len(d) < 30 or len(lit) < 30: print(f'{f}: no partial dark line in row 1 (first full row {full})'); continue
    ref = im[5 if full is None else max(full, 5)]
    best = min(((np.abs(im[1, 160 + 30 + lit[0]:160 + lit[-1] - 30] - ref[160 + 30 + lit[0] + s:160 + lit[-1] - 30 + s]).mean(), s)
                for s in range(-420, 421, 3) if 160 + 30 + lit[0] + s >= 160 and 160 + lit[-1] - 30 + s <= 1120))[1]
    print(f'{f}: dark x {d[0] / 3:.0f}..{d[-1] / 3:.0f} of 320 ({len(d) / 3:.0f} px), lit x {lit[0] / 3:.0f}..{lit[-1] / 3:.0f}, first full row {full}, best shift {best / 3:+.0f} px')
