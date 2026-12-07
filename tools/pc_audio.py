#!/usr/bin/env python3
"""pc_audio.py <capture.wav> [top=30] [--from S] [--to S] : the CPU's profile from a capture of the Pocket's HDMI audio with a DBG_PCAUD build.

Each 48 kHz stereo sample of a DBG_PCAUD build carries the last retiring pc of the CPU (pocket/target/core_top.sv):
left = pc[16:1], right = {pc[23:17], 1, left[7:0] ^ left[15:8]}; the pc is 0x8c000000 | pc[23:1] << 1 (the game's P1 code).
A sample whose marker or check does not hold is not counted (the Pocket's audio path altering a sample shows here).
Prints how many samples were good, then the busiest 256-byte regions and 32-byte blocks (percent of the good samples).
Record the audio with:  sudo ffmpeg -f alsa -ac 2 -ar 48000 -i hw:2,0 -t 30 cap.wav
"""
import sys, wave, struct, collections

args = [a for a in sys.argv[1:] if not a.startswith('--')]
opts = dict(zip(sys.argv[1::2], sys.argv[2::2]))
f = args[0]; top = int(args[1]) if len(args) > 1 else 30
w = wave.open(f, 'rb')
assert w.getnchannels() == 2 and w.getsampwidth() == 2, "16-bit stereo expected"
rate = w.getframerate()
raw = w.readframes(w.getnframes())
n = len(raw) // 4
t0 = int(float(opts.get('--from', 0)) * rate); t1 = int(float(opts.get('--to', 1e9)) * rate)
good = 0; bad = 0
blk = collections.Counter(); reg = collections.Counter()
for i in range(max(0, t0), min(n, t1)):
    l, r = struct.unpack_from('<HH', raw, 4 * i)
    if (r >> 8) & 1 != 1 or (r & 0xFF) != ((l & 0xFF) ^ (l >> 8)):
        bad += 1; continue
    pc = 0x8c000000 | ((r >> 9) << 17) | (l << 1)
    good += 1; blk[pc & ~31] += 1; reg[pc & ~255] += 1
print("%s: %d Hz, %d samples, good %d, bad %d (%.2f %%)" % (f, rate, n, good, bad, 100.0 * bad / max(1, good + bad)))
if good:
    print("busiest 256-byte regions:")
    for a, c in reg.most_common(top): print("  %08x %6.2f %%" % (a, 100.0 * c / good))
    print("busiest 32-byte blocks:")
    for a, c in blk.most_common(top): print("  %08x %6.2f %%" % (a, 100.0 * c / good))
