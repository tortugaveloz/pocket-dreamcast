#!/usr/bin/env python3
"""vmu_mkcard.py <out.vmu> [--game game.vms] [--data file.vms ...] [--name NAME] : a VMU memory card image of 128 KiB (256 blocks of 512 bytes, the format
the Dreamcast console, the Dreamcast core's card and this core's flash use) from .vms files, to try the core without the console.

  --game F    a mini-game (the VMU core installs a game named in an instance JSON on a new card with exactly these bytes: sim/tb_fmt.cpp compares them): stored from block 0 (the VMU runs the game from the start of the flash), directory type 0xCC, header offset 1 block (the VMS header
              is at 0x200 of a game file; the first 0x200 bytes are the vectors and code)
  --data F    a data file (a save, an icon file ...): stored from block 199 downwards, type 0x33, header offset 0

Layout (Comstedt's flash page): block 255 root (0x55 x16, colour flag, BCD date, FAT location 254, size 1, directory 253, size 13, 200 user blocks), block 254 the FAT
(16-bit little endian entries: 0xFFFC free, 0xFFFA last block of a file, else the next block), blocks 253 .. 241 the directory (32-byte entries, file type, copy flag,
first block, 12-character name, BCD time, size in blocks, header offset).  Same as tools/vmu_blank.py when no file is given.
A game's directory name is the first 12 bytes of its VMS header (at 0x200 of the file) with every byte outside 0x20..0x7E turned into a space (a byte past the file's last 32-bit word is a space): the core has the file's bytes but not its name.  The date of the card and of every entry is the Dreamcast core's blank card's (1998-11-27 00:00:59); --now uses the clock.
The core installs games up to 128 blocks (64 KiB); the card format allows 200.
"""
import struct, sys, os, time

STAMP = bytes([0x19, 0x98, 0x11, 0x27, 0x00, 0x00, 0x59, 0x04])     # the blank card's date (tools/vmu_blank.py, rtl/vmu_fmt.sv)

def game_name(raw):
    # the core sees the file as 32-bit words (the last one padded with zeros): bytes past the file's last word are not there at all (a space)
    rp = raw + b'\x00' * (-len(raw) % 4)
    h = bytes((rp[0x200 + i] if 0x200 + i < len(rp) else 0x20) for i in range(12))
    return bytes(c if 0x20 <= c <= 0x7E else 0x20 for c in h)

def build(game=None, data=(), stamp=None):
    img = bytearray(b'\xFF' * (241 * 512)) + bytearray(15 * 512)          # blocks 0-240 erased (0xFF, as the Pocket fills a new card), the system blocks 241-255 start at zero
    fat = [0xFFFC] * 256
    fat[241] = 0xFFFA
    for b in range(242, 254): fat[b] = b - 1
    fat[254] = fat[255] = 0xFFFA
    if stamp:
        bcd = lambda v: ((v // 10) << 4) | (v % 10)
        ts = bytes([bcd(stamp.tm_year // 100), bcd(stamp.tm_year % 100), bcd(stamp.tm_mon), bcd(stamp.tm_mday), bcd(stamp.tm_hour), bcd(stamp.tm_min), bcd(stamp.tm_sec), (stamp.tm_wday + 1) % 7])
    else: ts = STAMP
    entries = []
    def place(path, ftype, first_free_up, hdr):
        raw = open(path, 'rb').read()
        n = (len(raw) + 511) // 512
        raw += b'\x00' * (n * 512 - len(raw))
        return raw, n
    def chain(first, n):
        for i in range(n): fat[first + i] = first + i + 1 if i < n - 1 else 0xFFFA
    top = 199
    if game:
        raw, n = place(game, 0xCC, 0, 1)
        if n > 200: raise SystemExit('game larger than 200 blocks')
        img[0:n * 512] = raw; chain(0, n)
        entries.append((0xCC, 0, game_name(open(game, 'rb').read()), n, 1))
        low = n
    else: low = 0
    for path in data:
        raw, n = place(path, 0x33, 0, 0)
        first = top - n + 1
        if first < low: raise SystemExit('the card is full')
        img[first * 512:(first + n) * 512] = raw; chain(first, n); top = first - 1
        entries.append((0x33, first, os.path.splitext(os.path.basename(path))[0].encode('ascii', 'replace'), n, 0))
    d = bytearray(13 * 512)
    for i, (ft, first, name, n, hdr) in enumerate(entries):
        e = struct.pack('<BBH12s8sHH4s', ft, 0x00, first, name[:12].ljust(12, b' '), ts, n, hdr, b'\0' * 4)
        # entries are stored from the last directory block (253) backwards
        blk = 12 - (i // 16); off = (i % 16) * 32
        d[blk * 512 + off: blk * 512 + off + 32] = e
    img[241 * 512:254 * 512] = d
    img[254 * 512:255 * 512] = struct.pack('<256H', *fat)
    r = 255 * 512
    img[r:r + 16] = b'\x55' * 16
    img[r + 0x10:r + 0x15] = bytes([1, 0xFF, 0xFF, 0xFF, 0x64])
    img[r + 0x30:r + 0x38] = ts
    img[r + 0x40:r + 0x58] = struct.pack('<12H', 255, 0, 255, 254, 1, 253, 13, 5, 200, 31, 0, 0x80)
    return bytes(img)

if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0].startswith('-'): raise SystemExit(__doc__)
    a = [x for x in a]
    out = a[0]; game = None; data = []
    i = 1
    while i < len(a):
        if a[i] == '--game': game = a[i + 1]; i += 2
        elif a[i] == '--data': data.append(a[i + 1]); i += 2
        elif a[i] == '--now': i += 1
        else: raise SystemExit(__doc__)
    open(out, 'wb').write(build(game, data, time.localtime() if '--now' in a else None))
    print('%s: %d games, %d data files' % (out, 1 if game else 0, len(data)))
