#!/usr/bin/env python3
"""profread.py <capture.png|.jpg> [...] : reads the DBG_PROF probe's squares (rtl/soc/dc_top.sv, docs/profile-jsr.md) from a capture of the Pocket's HDMI
output (1280x720; any size is scaled) and prints the last window's 16 fields.

The probe draws 128 squares of 8 x 8 pixels of the core's 320 x 240 (or 640 x 480) picture at its top left, four rows of 32, white = 1, most significant bit
first. In the 1280 x 720 capture of the 240p core a square is 12 x 12 pixels at x = 160 + 12 c, y = 12 r (the picture is centred, scale 1.5): the geometry
below is that of tools/hwread.py of the earlier DBG_HW probe; PROF_X0 / PROF_PX / PROF_PY override it (a core built for 640 x 480 has 8-pixel squares at x0 = 0).
Several captures: the fields are printed one line per capture, then the mean of the windows that differ (a window lasts 1.342 s: take one capture a
second or two apart; a repeated window number is the same window).

Each window is 2^27 clocks of 100 MHz = 1.342 s.  Fractions are x/256 of the window's clocks; counts saturate at 255.
"""
import os, sys
from PIL import Image

X0 = int(os.environ.get('PROF_X0', 160)); PX = float(os.environ.get('PROF_PX', 12)); PY = float(os.environ.get('PROF_PY', 12))
NAMES = ['win', 'vblanks', 'renders_ended', 'renders_started', 'render_busy', 'ta_stalled', 'ta_words_512KB', 'ifill_out', 'dfill_out', 'uncached_out',
         'ipc', 'bus_write_beats', 'vram_read_out', 'vram_wq_full', 'sound_ram_req', 'spare']
FRAC = {'render_busy', 'ta_stalled', 'ifill_out', 'dfill_out', 'uncached_out', 'ipc', 'bus_write_beats', 'vram_read_out', 'vram_wq_full', 'sound_ram_req'}
WIN_S = (1 << 27) / 100e6


def bits(path):
    im = Image.open(path).convert('L')
    w, h = im.size
    sx, sy = w / 1280.0, h / 720.0
    out = []
    for r in range(4):
        for c in range(32):
            out.append(1 if im.getpixel((int((X0 + PX * c + PX / 2) * sx), int((PY * r + PY / 2) * sy))) > 140 else 0)
    return out


def fields(b):
    v = 0
    for x in b:
        v = (v << 1) | x
    return [(v >> (120 - 8 * i)) & 0xFF for i in range(16)]


def show(path, f):
    d = dict(zip(NAMES, f))
    s = ['%s: win %3d  V-blanks %3d (%.1f/s)  renders ended %3d (%.1f/s) started %3d' % (os.path.basename(path), d['win'], d['vblanks'], d['vblanks'] / WIN_S,
         d['renders_ended'], d['renders_ended'] / WIN_S, d['renders_started'])]
    s.append('   render busy %.2f  TA stalled %.2f  TA data %.1f MB (%.1f MB/picture)' % (d['render_busy'] / 256, d['ta_stalled'] / 256, d['ta_words_512KB'] * 0.5,
             d['ta_words_512KB'] * 0.5 / max(1, d['renders_started'])))
    s.append('   CPU: IPC %.3f (CPI %.2f)  I-fills out %.2f  D-line-fills out %.2f  uncached reads out %.2f  bus write beats %.2f' % (d['ipc'] / 256, 256 / max(1, d['ipc']),
             d['ifill_out'] / 256, d['dfill_out'] / 256, d['uncached_out'] / 256, d['bus_write_beats'] / 256))
    s.append('   memory: VRAM read out %.2f  VRAM write queue full %.2f  sound RAM requests %.2f   (spare field %d)' % (d['vram_read_out'] / 256, d['vram_wq_full'] / 256,
             d['sound_ram_req'] / 256, d['spare']))
    print('\n'.join(s))


if __name__ == '__main__':
    seen = {}
    for p in sys.argv[1:]:
        f = fields(bits(p))
        show(p, f)
        seen[f[0]] = f
    if len(seen) > 1:
        print('mean over %d distinct windows: ' % len(seen) + '  '.join('%s %.3f' % (n, sum(f[i] for f in seen.values()) / len(seen) / (256 if n in FRAC else 1))
              for i, n in enumerate(NAMES) if i > 0 and n != 'spare'))
