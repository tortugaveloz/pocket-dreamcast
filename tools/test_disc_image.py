#!/usr/bin/env python3
"""test_disc_image.py : make_disc_image.py on a small synthetic GD-ROM (three tracks with a pregap on the audio one): the TOCs, the session entries and the
place of the sectors in the image, checked against figures worked out by hand (tracks of 20, 11 (with a 150-sector pregap: 3 sectors here) and 7 sectors)."""
import os, struct, subprocess, sys, tempfile
here = os.path.dirname(os.path.abspath(__file__))
d = tempfile.mkdtemp()
def mk(name, n, seed): open(os.path.join(d, name), 'wb').write(b''.join(bytes([(seed * 31 + s * 7 + i) & 255 for i in range(2352)]) for s in range(n)))
mk('t1.bin', 20, 1); mk('t2.bin', 11, 2); mk('t3.bin', 7, 3)
open(os.path.join(d, 'g.cue'), 'w').write('''REM SINGLE-DENSITY AREA
FILE "t1.bin" BINARY
  TRACK 01 MODE1/2352
    INDEX 01 00:00:00
FILE "t2.bin" BINARY
  TRACK 02 AUDIO
    INDEX 00 00:00:00
    INDEX 01 00:00:03
REM HIGH-DENSITY AREA
FILE "t3.bin" BINARY
  TRACK 03 MODE1/2352
    INDEX 01 00:00:00
''')
subprocess.check_call([sys.executable, os.path.join(here, 'make_disc_image.py'), os.path.join(d, 'g.cue'), os.path.join(d, 'o.dcimg')], stdout=subprocess.DEVNULL)
img = open(os.path.join(d, 'o.dcimg'), 'rb').read()
errs = 0
def chk(what, got, want):
    global errs
    if got != want: print('FAIL', what, got.hex() if isinstance(got, bytes) else got, 'wanted', want.hex() if isinstance(want, bytes) else want); errs += 1
fad = lambda x: struct.pack('>I', x)[1:]
# low density: track 1 at LBA 0 (FAD 150), track 2's file at LBA 20 with INDEX 01 three sectors in (FAD 150 + 20 + 3 = 173), lead-out FAD 150 + 31 = 181
toc0 = img[0:408]
chk('toc0 track 1', toc0[0:4], bytes([0x41]) + fad(150))
chk('toc0 track 2', toc0[4:8], bytes([0x01]) + fad(173))
chk('toc0 unused', toc0[8:396], b'\xff' * 388)
chk('toc0 first', toc0[396:400], bytes([0x41, 1, 0, 0]))
chk('toc0 last', toc0[400:404], bytes([0x01, 2, 0, 0]))
chk('toc0 lead-out', toc0[404:408], bytes([0x01]) + fad(181))
toc1 = img[0x200:0x200 + 408]
chk('toc1 tracks 1-2', toc1[0:8], b'\xff' * 8)
chk('toc1 track 3', toc1[8:12], bytes([0x41]) + fad(45150))
chk('toc1 first', toc1[396:400], bytes([0x41, 3, 0, 0]))
chk('toc1 last', toc1[400:404], bytes([0x41, 3, 0, 0]))
chk('toc1 lead-out', toc1[404:408], bytes([0x41]) + fad(45150 + 7))
chk('type, tocs, sessions', img[0x400:0x403], bytes([0x80, 2, 3]))
chk('session 0', img[0x408:0x40C], bytes([2]) + fad(45150 + 7))
chk('session 1', img[0x40C:0x410], bytes([1]) + fad(150))
chk('session 2', img[0x410:0x414], bytes([2]) + fad(45150))
sec = lambda lba: img[0x1000 + 2352 * lba:0x1000 + 2352 * (lba + 1)]
chk('sector 0 of track 1', sec(0), bytes([(31 + i) & 255 for i in range(2352)]))
chk('sector 19 of track 1', sec(19), bytes([(31 + 19 * 7 + i) & 255 for i in range(2352)]))
chk('sector 20 (track 2 file)', sec(20), bytes([(62 + i) & 255 for i in range(2352)]))
chk('gap is zero', sec(5000), bytes(2352))
chk('sector 45006 (track 3 last)', sec(45006), bytes([(93 + 6 * 7 + i) & 255 for i in range(2352)]))
chk('size', len(img), 0x1000 + 2352 * 45007)
print('FAIL' if errs else 'PASS: make_disc_image.py')
sys.exit(1 if errs else 0)
