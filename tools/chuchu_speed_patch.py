#!/usr/bin/env python3
"""chuchu_speed_patch.py <file> [--factor 2 | --no-cursor] [--no-actors] [--out <patched copy>] [--check | --revert] : ChuChu Rocket! (USA, MK-51049) at the original pace.

Two patches of the game's own code (docs/chuchu-speed.md), both on by default:
  cursor  the in-game cursor (the arrow you place panels with) moves FACTOR times as fast (default 2): four float constants of the movement routine.
  actors  the mice and the cats move twice as fast in every mode (Puzzle, Stage Challenge, 4P and Team Battle), by constants only (no extra work a frame): the mouse
          speed constant 1.5 -> 3.0, the cat speed getter's `fmul fr5,fr0` (x 1.0) -> `fadd fr0,fr0` (x 2), and the Team Battle "Game speed" table's last entry 4.0 -> 2.0
          (so Fast stays the game's own maximum, 6 units a step; entries 1-4 are the old ones x 1 and the default 3 is now twice the old normal).
          The game steps its logic once for each frame it draws; on a core that draws this game at 30 fps the actors were at half the console's speed.
          Not touched: timers, countdowns, set-up waits, the frame counter, the HUD, the music.

<file> is the disc data as the Pocket core reads it, whichever of these the user has:
  * the joined high-density area file (`<game> (Area 2).bin`, what the CHD page / make_disc_json.py write for a disc of more than 15 tracks: on the SD
    /Assets/dreamcast/common/<game>/<game> (Area 2).bin),
  * the last data track of the Redump layout (`<game> (Track 19).bin`: 1ST_READ.BIN is in it, not in track 3),
  * a flat image of tools/make_disc_image.py (`.dcimg`).
Raw 2352-byte sectors, mode 1. The tool does not need the cue or the track table: it finds each sector that holds the code by its bytes, checks them, writes the
changed bytes and generates the sector's EDC and ECC again (when it had valid ones). Three sectors of 1ST_READ.BIN change (sectors 8, 13 and 203 of the file).

  chuchu_speed_patch.py "ChuChu ... (Area 2).bin"                 both patches, in place (three 2352-byte sectors are written)
  chuchu_speed_patch.py "... (Area 2).bin" --out new.bin          copy first, patch the copy
  chuchu_speed_patch.py file --no-cursor | --no-actors            only one of them
  chuchu_speed_patch.py file --check                              only report (original / patched / unknown) for each; exit 0 when all are found
  chuchu_speed_patch.py file --revert                             put the original bytes back (the patches selected: all by default)
"""
import mmap, os, shutil, struct, sys

SEC = 2352
SYNC = bytes([0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0])

# each patch: the sector is found by the signature (offset in the sector's 2048 data bytes, bytes), the edits are (offset, original bytes)
CURSOR_ORIG = {0x3c8: '62bebc38', 0x3cc: 'eb51b83d', 0x3d0: '6666e6bf', 0x3dc: '6666e63f'}   # floats: 9.0e-5, 0.09, -1.8, 1.8
CURSOR_NAMES = {0x3c8: 'stick scale', 0x3cc: 'stick dead zone', 0x3d0: 'D-pad window low', 0x3dc: 'D-pad step'}
SIGS = {
    'cursor': [(0x220, 'e62fd62fc62f224ffc7f65d3436c6364'),      # routine prologue at 0x8c014220
               (0x3c0, '4264018c88ee1a8c'),                      # literal pool before the floats (0x8c016442, 0x8c1aee88)
               (0x3d4, '000070410000003f')],                     # 15.0 (tile size), 0.5
    'actors': [(0x390, '2ed42fc703e308f5426510e03335038d46f40ce046f332f44cf052f00b00090026d403e39df510e042653335038d46f40ce046f332f44cf0'),   # the mouse / cat speed getters
               (0x3ca, '0b00090021d3'), (0x440, '145d078c34f6018c58f6018cb8e81a8c'), (0x454, 'c8e81a8c7c90018c0655018c')],      # (sector 13: 0x8c016b90 ..)
    'actoropt': [(0x560, '0000010000000200000003000000803e0000403f0000803f0000a03f'), (0x580, '426174746c654d6f64656c7300000000')],  # the "Game speed" table (sector 203)
}
# the actors' edits: (offset in the sector's data bytes, original, new)
EDITS = {
    'actors': [(0x3c8, '52f0', '00f0'),          # cat speed: fmul fr5,fr0 (x 1.0) -> fadd fr0,fr0 (x 2)
               (0x450, '0000c03f', '00004040')],  # mouse speed constant 1.5 -> 3.0 (0x8c016c50)
    'actoropt': [(0x57c, '00008040', '00000040')],   # Team Battle "Game speed" 5 (Fast): 4.0 -> 2.0 (the table is 0.25 0.75 1.0 1.25 4.0 of the speed; x 2 of the old normal is the default now)
}
NAMES = {'actors': 'mice and cats', 'actoropt': 'game speed table'}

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
def find_sector(mm, name):
    """the file offsets of the sectors that hold the patch's code (exactly one, or an error)"""
    sig = [(o, bytes.fromhex(h)) for o, h in SIGS[name]]
    off0, pat0 = sig[0]
    pos, hits = 0, []
    while True:
        pos = mm.find(pat0, pos)
        if pos < 0: break
        start = pos - 16 - off0
        pos += 1
        if start < 0 or start + SEC > len(mm) or mm[start:start + 12] != SYNC or mm[start + 15] != 1: continue
        if all(mm[start + 16 + o:start + 16 + o + len(p)] == p for o, p in sig[1:]): hits.append(start)
    return hits

def state(sector, name):
    """('original' | 'patched' | 'unknown', factor)"""
    d = sector[16:2064]
    if name in EDITS:
        cur = [bytes(d[o:o + len(a) // 2]).hex() for o, a, b in EDITS[name]]
        if cur == [a for o, a, b in EDITS[name]]: return 'original', None
        if cur == [b for o, a, b in EDITS[name]]: return 'patched', None
        return 'unknown', None
    cur = {o: bytes(d[o:o + 4]) for o in CURSOR_ORIG}
    if all(cur[o].hex() == h for o, h in CURSOR_ORIG.items()): return 'original', None
    f = [struct.unpack('<f', cur[o])[0] / struct.unpack('<f', bytes.fromhex(CURSOR_ORIG[o]))[0] for o in CURSOR_ORIG]
    if max(f) - min(f) < 1e-3 * max(f) and f[0] > 0: return 'patched', f[0]
    return 'unknown', None

def edits(name, revert, factor):
    """[(offset in the data bytes, what, new bytes)]"""
    if name in EDITS: return [(o, NAMES[name], bytes.fromhex(a if revert else b)) for o, a, b in EDITS[name]]
    return [(o, CURSOR_NAMES[o], bytes.fromhex(h) if revert else struct.pack('<f', struct.unpack('<f', bytes.fromhex(h))[0] * factor))
            for o, h in CURSOR_ORIG.items()]

def main():
    args = sys.argv[1:]
    if not args or args[0] in ('-h', '--help'): sys.exit(__doc__)
    opt = {'--factor': 2.0}; flags = set(); path = None
    i = 0
    while i < len(args):
        a = args[i]
        if a in ('--factor', '--out'): opt[a] = float(args[i + 1]) if a == '--factor' else args[i + 1]; i += 2; continue
        if a in ('--check', '--revert', '--no-cursor', '--no-actors'): flags.add(a)
        elif a.startswith('--'): sys.exit('unknown option ' + a)
        else: path = a
        i += 1
    if not path: sys.exit(__doc__)
    factor = opt['--factor']
    if not 1.0 <= factor <= 4.0: sys.exit('--factor: between 1 and 4 (2 is the checked one)')
    names = [n for n, off in (('cursor', '--no-cursor'), ('actors', '--no-actors'), ('actoropt', '--no-actors')) if off not in flags]
    if not names: sys.exit('nothing selected')
    check, revert = '--check' in flags, '--revert' in flags
    if not check and '--out' in opt and os.path.exists(opt['--out']): sys.exit(opt['--out'] + ' exists')
    found = {}
    with open(path, 'rb') as f:
        mm = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
        for n in names:
            hits = find_sector(mm, n)
            if len(hits) != 1:
                sys.exit('%s: the %s code of ChuChu Rocket! (USA) was %s (this tool is for the USA disc, MK-51049, raw 2352-byte sectors)' % (path, n, 'not found' if not hits else 'found %d times' % len(hits)))
            found[n] = (hits[0], bytearray(mm[hits[0]:hits[0] + SEC]))
        mm.close()
    todo = []
    for n in names:
        at, sector = found[n]
        st, cur = state(sector, n); ok = valid(sector)
        print('%s: %s: sector at file offset %d (EDC/ECC %s): %s%s' % (path, n, at, 'valid' if ok else 'NOT valid (left as they are)', st, ' (factor %.3g)' % cur if cur else ''))
        if st == 'unknown' and not check: sys.exit('the bytes are neither the original nor a patched state: not touching them')
        new = bytearray(sector)
        for o, nm, b in edits(n, revert, factor): new[16 + o:16 + o + len(b)] = b
        if ok: ecc_generate(new)
        todo.append((n, at, sector, new))
    if check: sys.exit(0 if all(state(found[n][1], n)[0] != 'unknown' for n in names) else 2)
    target = path
    if '--out' in opt:
        shutil.copyfile(path, opt['--out']); target = opt['--out']
    with open(target, 'r+b') as f:
        for n, at, sector, new in todo:
            if new == sector: print('%s: nothing to change' % n); continue
            f.seek(at); f.write(new)
            for o, nm, b in edits(n, revert, factor):
                print('  %s sector byte 0x%03x (%-16s) %s -> %s' % (n, o, nm, bytes(sector[16 + o:16 + o + len(b)]).hex(), b.hex()))
    print('written to %s: %s' % (target, 'originals restored' if revert else ', '.join('cursor %.3gx faster' % factor if n == 'cursor' else 'mice and cats 2x' if n == 'actors' else 'game speed table' for n in names)))

if __name__ == '__main__': main()
