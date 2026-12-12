#!/usr/bin/env python3
"""chuchu_speed_patch.py <file> [--factor 2 | --no-cursor] [--no-actors] [--out <patched copy>] [--check | --revert] : ChuChu Rocket! (USA, MK-51049) at the original pace.

Two patches of the game's own code (docs/chuchu-speed.md), both on by default:
  cursor  the in-game cursor (the arrow you place panels with) moves FACTOR times as fast (default 2): four float constants of the movement routine.
  actors  the game logic (mice, cats, Kapu-Kapu, rockets: every "task" of the game's task list) runs two steps for each frame: one branch of the frame function
          (0x8c02c390, `bt` -> `nop`) that the game itself takes in its 30 fps modes ("if the double-step flag is set, run the step again").
          The game steps its logic once for each frame it draws; on a core that draws this game at 30 fps the actors are at half the console's speed.

<file> is the disc data as the Pocket core reads it, whichever of these the user has:
  * the joined high-density area file (`<game> (Area 2).bin`, what the CHD page / make_disc_json.py write for a disc of more than 15 tracks: on the SD
    /Assets/dreamcast/common/<game>/<game> (Area 2).bin),
  * the last data track of the Redump layout (`<game> (Track 19).bin`: 1ST_READ.BIN is in it, not in track 3),
  * a flat image of tools/make_disc_image.py (`.dcimg`).
Raw 2352-byte sectors, mode 1. The tool does not need the cue or the track table: it finds each sector that holds the code by its bytes, checks them, writes the
changed bytes and generates the sector's EDC and ECC again (when it had valid ones). Two sectors of 1ST_READ.BIN change (sector 8 and sector 56 of the file).

  chuchu_speed_patch.py "ChuChu ... (Area 2).bin"                 both patches, in place (two 2352-byte sectors are written)
  chuchu_speed_patch.py "... (Area 2).bin" --out new.bin          copy first, patch the copy
  chuchu_speed_patch.py file --no-cursor | --no-actors            only one of them
  chuchu_speed_patch.py file --check                              only report (original / patched / unknown) for each; exit 0 when both are found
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
    'actors': [(0x376, '224f1ed20b4209001ed10b4109001dd20b4209001dd222611821'),                    # the frame step (0x8c02c376 ..) up to the branch
               (0x392, '18d10b41090017d20b42090017d12b41264f')],                              # and after it
}
ACTORS_AT, ACTORS_ORIG, ACTORS_NEW = 0x390, '0889', '0900'      # bt 0x8c02c3a4 (skip the second step when the flag is 0)  ->  nop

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
    if name == 'actors':
        cur = bytes(d[ACTORS_AT:ACTORS_AT + 2]).hex()
        return ('original' if cur == ACTORS_ORIG else 'patched' if cur == ACTORS_NEW else 'unknown'), None
    cur = {o: bytes(d[o:o + 4]) for o in CURSOR_ORIG}
    if all(cur[o].hex() == h for o, h in CURSOR_ORIG.items()): return 'original', None
    f = [struct.unpack('<f', cur[o])[0] / struct.unpack('<f', bytes.fromhex(CURSOR_ORIG[o]))[0] for o in CURSOR_ORIG]
    if max(f) - min(f) < 1e-3 * max(f) and f[0] > 0: return 'patched', f[0]
    return 'unknown', None

def edits(name, revert, factor):
    """[(offset in the data bytes, old-name, new bytes)]"""
    if name == 'actors': return [(ACTORS_AT, 'branch', bytes.fromhex(ACTORS_ORIG if revert else ACTORS_NEW))]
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
    names = [n for n, off in (('cursor', '--no-cursor'), ('actors', '--no-actors')) if off not in flags]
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
    print('written to %s: %s' % (target, 'originals restored' if revert else ', '.join('cursor %.3gx faster' % factor if n == 'cursor' else 'two logic steps a frame' for n in names)))

if __name__ == '__main__': main()
