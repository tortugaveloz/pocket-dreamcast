#!/usr/bin/env python3
"""chuchu_speed_patch.py <file> [--factor 2] [--out <patched copy>] [--check | --revert] : ChuChu Rocket! (USA, MK-51049): the in-game cursor moves FACTOR times as fast.

<file> is the disc data as the Pocket core reads it, whichever of these the user has:
  * the joined high-density area file (`<game> (Area 2).bin`, what the CHD page / make_disc_json.py write for a disc of more than 15 tracks: on the SD
    /Assets/dreamcast/common/<game>/<game> (Area 2).bin),
  * the last data track of the Redump layout (`<game> (Track 19).bin`: 1ST_READ.BIN is in it, not in track 3),
  * a flat image of tools/make_disc_image.py (`.dcimg`).
Raw 2352-byte sectors, mode 1. The tool does not need the cue or the track table: it finds the one sector that holds the code by its bytes.

What it changes (docs/chuchu-speed.md): four 32-bit float constants in the literal pool of the game's cursor-movement routine (1ST_READ.BIN, loaded at
0x8c010000, routine 0x8c014220), file offsets 0x43c8 / 0x43cc / 0x43d0 / 0x43dc = bytes 0x3c8 / 0x3cc / 0x3d0 / 0x3dc of the 1ST_READ's sector 8:
    0x8c0143c8  analog stick scale   9.0e-5  -> x FACTOR      (cursor units a frame = stick * 256 * scale; a tile is 15 units)
    0x8c0143cc  analog dead zone     0.09    -> x FACTOR      (so the dead zone stays the same in stick units)
    0x8c0143d0  D-pad arrival window -1.8    -> x FACTOR      (lower edge of "arrived at the tile centre", relative to the centre)
    0x8c0143dc  D-pad step           +1.8    -> x FACTOR      (units a frame toward the next tile's centre, also the upper edge)
The sector's EDC and ECC are generated again (when the sector had valid ones), so the data stays a well-formed mode 1 sector. Nothing else is touched.

  chuchu_speed_patch.py "ChuChu ... (Area 2).bin"              patch in place (one 2352-byte sector is written)
  chuchu_speed_patch.py "ChuChu ... (Area 2).bin" --out new.bin  copy first, patch the copy
  chuchu_speed_patch.py file --check                           only report (original / patched / unknown); exit 0 when found
  chuchu_speed_patch.py file --revert                          put the original constants back
"""
import mmap, os, shutil, struct, sys

SEC = 2352
SYNC = bytes([0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0])

# where the routine sits in its sector's 2048 data bytes (1ST_READ.BIN file offset 0x4000..0x47ff = sector 8 of the file)
SIG = [(0x220, bytes.fromhex('e62fd62fc62f224ffc7f65d3436c6364')),     # routine prologue (mov.l r14,@-r15 ... mov r6,r4)
       (0x3c0, bytes.fromhex('4264018c88ee1a8c')),                      # literal pool before the floats (0x8c016442, 0x8c1aee88)
       (0x3d4, bytes.fromhex('000070410000003f'))]                          # 15.0 (tile size), 0.5
# (payload offset, original float, what it is)
ORIG = {0x3c8: bytes.fromhex('62bebc38'), 0x3cc: bytes.fromhex('eb51b83d'), 0x3d0: bytes.fromhex('6666e6bf'), 0x3dc: bytes.fromhex('6666e63f')}
CONST = [(o, struct.unpack('<f', ORIG[o])[0], n) for o, n in ((0x3c8, 'stick scale'), (0x3cc, 'stick dead zone'), (0x3d0, 'D-pad window low'), (0x3dc, 'D-pad step'))]

# ---- CD sector EDC / ECC (ECMA-130, mode 1) ----
F = [0] * 256; B = [0] * 256; EDC = [0] * 256
for i in range(256):
    j = (i << 1) ^ (0x11D if i & 0x80 else 0)
    F[i] = j & 255; B[i ^ (j & 255)] = i
    e = i
    for _ in range(8): e = (e >> 1) ^ (0xD8018001 if e & 1 else 0)
    EDC[i] = e

def edc(s, a, b):
    e = 0
    for i in range(a, b): e = (e >> 8) ^ EDC[(e ^ s[i]) & 255]
    return e

def block(s, base, major, minor, mult, inc, dest):
    size = major * minor
    for m in range(major):
        idx = (m >> 1) * mult + (m & 1); a = b = 0
        for _ in range(minor):
            t = s[base + idx]; idx += inc
            if idx >= size: idx -= size
            a ^= t; b ^= t; a = F[a]
        a = B[F[a] ^ b]
        s[dest + m] = a; s[dest + m + major] = a ^ b

def ecc_generate(v):
    v[2064:2068] = struct.pack('<I', edc(v, 0, 2064))
    v[2068:2076] = bytes(8)
    block(v, 12, 86, 24, 2, 86, 2076); block(v, 12, 52, 43, 86, 88, 2248)

def valid(v):
    w = bytearray(v); ecc_generate(w); return w == v

# ---- locate ----
def find_sector(mm):
    """the file offset of the sector that holds the routine (exactly one, or an error)"""
    off0, pat0 = SIG[0]
    pos, hits = 0, []
    while True:
        pos = mm.find(pat0, pos)
        if pos < 0: break
        start = pos - 16 - off0
        pos += 1
        if start < 0 or start + SEC > len(mm) or mm[start:start + 12] != SYNC or mm[start + 15] != 1: continue
        if all(mm[start + 16 + o:start + 16 + o + len(p)] == p for o, p in SIG[1:]): hits.append(start)
    return hits

def state(sector):
    d = sector[16:2064]
    cur = {o: bytes(d[o:o + 4]) for o, _, _ in CONST}
    if cur == ORIG: return 'original', None
    # patched with some factor: the scale / window / step must be the original floats times one factor
    f = [struct.unpack('<f', cur[o])[0] / v for o, v, _ in CONST]
    if max(f) - min(f) < 1e-3 * max(f) and f[0] > 0: return 'patched', f[0]
    return 'unknown', None

def f32(x): return struct.pack('<f', x)

def main():
    args = sys.argv[1:]
    if not args or args[0] in ('-h', '--help'): sys.exit(__doc__)
    opt = {'--factor': 2.0}; flags = set(); path = None
    i = 0
    while i < len(args):
        a = args[i]
        if a in ('--factor', '--out'): opt[a] = float(args[i + 1]) if a == '--factor' else args[i + 1]; i += 2; continue
        if a in ('--check', '--revert'): flags.add(a)
        elif a.startswith('--'): sys.exit('unknown option ' + a)
        else: path = a
        i += 1
    if not path: sys.exit(__doc__)
    factor = opt['--factor']
    if not 1.0 <= factor <= 4.0: sys.exit('--factor: between 1 and 4 (2 is the checked one)')
    if '--check' not in flags and '--out' in opt:
        if os.path.exists(opt['--out']): sys.exit(opt['--out'] + ' exists')
    with open(path, 'rb') as f:
        mm = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
        hits = find_sector(mm)
        if len(hits) != 1:
            sys.exit('%s: the cursor routine of ChuChu Rocket! (USA) was %s (this tool is for the USA disc, MK-51049, raw 2352-byte sectors)' % (path, 'not found' if not hits else 'found %d times' % len(hits)))
        at = hits[0]; sector = bytearray(mm[at:at + SEC])
        mm.close()
    st, cur = state(sector)
    ok_ecc = valid(sector)
    print('%s: the routine is in the sector at file offset %d (sector %s of the file, EDC/ECC %s): constants are %s%s' % (
        path, at, at / SEC if at % SEC else at // SEC, 'valid' if ok_ecc else 'NOT valid (left as they are)', st, ' (factor %.3g)' % cur if cur else ''))
    if '--check' in flags: sys.exit(0 if st != 'unknown' else 2)
    new = bytearray(sector)
    for o, v, _ in CONST:
        new[16 + o:16 + o + 4] = ORIG[o] if '--revert' in flags else f32(v * factor)
    if ok_ecc: ecc_generate(new)
    if new == sector: print('nothing to change'); return
    target = path
    if '--out' in opt:
        shutil.copyfile(path, opt['--out']); target = opt['--out']
    with open(target, 'r+b') as f:
        f.seek(at); f.write(new)
    d = [(o, bytes(sector[16 + o:16 + o + 4]).hex(), bytes(new[16 + o:16 + o + 4]).hex(), n) for o, _, n in CONST]
    for o, a, b, n in d: print('  sector byte 0x%03x (%-16s) %s -> %s' % (o, n, a, b))
    print('written to %s: %s' % (target, 'originals restored' if '--revert' in flags else 'cursor %.3gx faster' % factor))

if __name__ == '__main__': main()
