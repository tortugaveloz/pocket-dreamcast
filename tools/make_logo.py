#!/usr/bin/env python3
"""make_logo.py : the core's images from pocket/art/Dreamcast_logo.svg (Wikimedia Commons, Dreamcast_logo.svg).

  pocket/pkg/Cores/tortuga.Dreamcast/icon.bin        36 x 36: the swirl
  pocket/pkg/Platforms/_images/dreamcast.bin         521 x 165: the swirl and the name in a frame, as the Mirlo 64 core's

Pocket image format: 16 bits a pixel, little endian, the grey in the low byte; the picture is rotated 90 degrees counter-clockwise.
Needs cairosvg and PIL.
"""
import io, os
import cairosvg
from PIL import Image

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'pocket')
svg = os.path.join(root, 'art', 'Dreamcast_logo.svg')

def logo(width):
    """the logo's alpha mask (L), transparent background"""
    png = cairosvg.svg2png(url=svg, output_width=width)
    return Image.open(io.BytesIO(png)).convert('RGBA').getchannel('A')

def fit(mask, w, h):
    mask = mask.copy(); mask.thumbnail((w, h), Image.LANCZOS); return mask

def pocket_bin(im):
    st = im.rotate(90, expand=True).convert('L')
    out = bytearray()
    for v in st.tobytes(): out += bytes((v, 0))
    return bytes(out)

big = logo(2000)
sw = big.crop((0, 0, 2000, 1090))      # the swirl (above the name)
nm = big.crop((0, 1150, 2000, big.height))
sw = sw.crop(sw.getbbox()); nm = nm.crop(nm.getbbox())

# icon: the swirl on black, 32 px in the 36 x 36
ic = Image.new('L', (36, 36), 0)
s = fit(sw, 32, 32); ic.paste(s, ((36 - s.width) // 2, (36 - s.height) // 2), s)
open(os.path.join(root, 'pkg/Cores/tortuga.Dreamcast/icon.bin'), 'wb').write(pocket_bin(ic))

# platform: white frame on black, swirl on the left, name on the right
W, H = 521, 165
pl = Image.new('L', (W, H), 0)
m, t = 12, 4
for i in range(t):
    for x in range(m, W - m):
        pl.putpixel((x, m + i), 255); pl.putpixel((x, H - m - 1 - i), 255)
    for y in range(m, H - m):
        pl.putpixel((m + i, y), 255); pl.putpixel((W - m - 1 - i, y), 255)
s = fit(sw, 150, 112); n = fit(nm, 290, 80)
gap = 28; tot = s.width + gap + n.width; x0 = (W - tot) // 2
pl.paste(s, (x0, (H - s.height) // 2), s)
pl.paste(n, (x0 + s.width + gap, (H - n.height) // 2 + 4), n)
os.makedirs(os.path.join(root, 'pkg/Platforms/_images'), exist_ok=True)
open(os.path.join(root, 'pkg/Platforms/_images/dreamcast.bin'), 'wb').write(pocket_bin(pl))
ic.resize((144, 144), Image.NEAREST).save(os.environ.get('LOGO_PREVIEW', '/dev/null') + '_icon.png') if os.environ.get('LOGO_PREVIEW') else None
if os.environ.get('LOGO_PREVIEW'): pl.save(os.environ['LOGO_PREVIEW'] + '_platform.png')
