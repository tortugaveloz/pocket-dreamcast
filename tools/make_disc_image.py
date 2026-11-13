#!/usr/bin/env python3
"""make_disc_image.py <disc.cue> <out.dcimg> : the flat disc image dc_discfeed reads (rtl/soc/dc_discfeed.sv).

  0x000000..0xFFF   the information block dc_g1 wants (rtl/soc/dc_g1.sv): +0x000 the low-density area's TOC (408 bytes), +0x200 the
                    high-density area's, +0x400 disc type, +0x401 number of TOCs, +0x402 number of session entries, +0x408 + 4n the
                    session entries
  0x001000 + 2352 * LBA   the raw sector LBA (FAD = LBA + 150); the gap before the high-density area (LBA 45000) is zeros

The cue sheet is the redump-style one of a GD-ROM: tracks of the single-density area first, then a `REM HIGH-DENSITY AREA` comment and the
tracks of the high-density area, which start at LBA 45000. A track's file holds its pregap when the cue has an INDEX 00 (the pregap is the
distance to INDEX 01); the track's TOC entry is at INDEX 01. TOC entry: (control << 4 | 1), the FAD big-endian; control 4 for data, 0 for
audio; first-track and last-track records (the control/adr byte, the track number, two zeros) and the lead-out (the last track's control
byte, the FAD of the end of its file) come after the 99 entries; entries of tracks not in the area are 0xFFFFFFFF. Session entries: index 0 the
number of sessions and the disc's lead-out, index n the session's number and its first track's start FAD (a GD-ROM has two sessions).
"""
import os, re, struct, sys

SEC = 2352
HD_LBA = 45000
INFO = 0x1000

def parse_cue(path):
    tracks, hd, cur = [], False, None
    d = os.path.dirname(os.path.abspath(path))
    for line in open(path, encoding='utf-8', errors='replace'):
        t = line.strip()
        if t.startswith('REM HIGH-DENSITY'): hd = True
        m = re.match(r'FILE\s+"(.*)"\s+BINARY', t)
        if m: fname = os.path.join(d, m.group(1))
        m = re.match(r'TRACK\s+(\d+)\s+(\S+)', t)
        if m:
            cur = dict(n=int(m.group(1)), mode=m.group(2), file=fname, hd=hd, idx={})
            tracks.append(cur)
        m = re.match(r'INDEX\s+(\d+)\s+(\d+):(\d+):(\d+)', t)
        if m: cur['idx'][int(m.group(1))] = (int(m.group(2)) * 60 + int(m.group(3))) * 75 + int(m.group(4))
    for t in tracks:
        size = os.path.getsize(t['file'])
        if size % SEC: raise SystemExit('%s: not a multiple of 2352 bytes' % t['file'])
        t['sectors'] = size // SEC
        t['ctrl'] = 0 if t['mode'] == 'AUDIO' else 4
    return tracks

def layout(tracks):
    cursor_ld, cursor_hd = 0, HD_LBA
    for t in tracks:
        cur = cursor_hd if t['hd'] else cursor_ld
        t['lba'] = cur                                    # the first sector of the file
        t['start'] = cur + (t['idx'].get(1, 0) - t['idx'].get(0, t['idx'].get(1, 0)))   # INDEX 01: after the pregap in the file
        t['end'] = cur + t['sectors']
        if t['hd']: cursor_hd = t['end']
        else: cursor_ld = t['end']
    return tracks

def toc(tracks, hd):
    area = [t for t in tracks if t['hd'] == hd]
    b = bytearray(b'\xff' * 408)
    be = lambda fad: struct.pack('>I', fad)[1:]
    for t in area: b[(t['n'] - 1) * 4:(t['n'] - 1) * 4 + 4] = bytes([t['ctrl'] << 4 | 1]) + be(t['start'] + 150)
    f, l = area[0], area[-1]
    b[396:400] = bytes([f['ctrl'] << 4 | 1, f['n'], 0, 0])
    b[400:404] = bytes([l['ctrl'] << 4 | 1, l['n'], 0, 0])
    b[404:408] = bytes([l['ctrl'] << 4 | 1]) + be(l['end'] + 150)
    return bytes(b)

def info_block(tracks):
    b = bytearray(INFO)
    ld, hd = any(not t['hd'] for t in tracks), any(t['hd'] for t in tracks)
    b[0:408] = toc(tracks, False)
    ntoc = 1
    if hd: b[0x200:0x200 + 408] = toc(tracks, True); ntoc = 2
    b[0x400] = 0x80 if hd else 0x10                      # GD-ROM, or a CD-ROM
    b[0x401] = ntoc
    last = tracks[-1]
    ses = [(len([1 for _ in range(ntoc)]), last['end'] + 150)]                       # index 0: the number of sessions, the lead-out
    first_ld = [t for t in tracks if not t['hd']][0]
    ses.append((1, first_ld['start'] + 150))
    if hd: ses.append((2, [t for t in tracks if t['hd']][0]['start'] + 150))
    b[0x402] = len(ses)
    for i, (n, fad) in enumerate(ses): b[0x408 + 4 * i:0x408 + 4 * i + 4] = bytes([n]) + struct.pack('>I', fad)[1:]
    return bytes(b)

def main():
    if len(sys.argv) != 3: raise SystemExit(__doc__)
    tracks = layout(parse_cue(sys.argv[1]))
    with open(sys.argv[2], 'wb') as out:
        out.write(info_block(tracks))
        for t in tracks:
            out.seek(INFO + t['lba'] * SEC)
            with open(t['file'], 'rb') as f:
                while True:
                    blk = f.read(1 << 22)
                    if not blk: break
                    out.write(blk)
    for t in tracks:
        print('track %d %s%s: LBA %d (INDEX 01 at FAD %d), %d sectors' % (t['n'], t['mode'], ' HD' if t['hd'] else '', t['lba'], t['start'] + 150, t['sectors']))

if __name__ == '__main__': main()
