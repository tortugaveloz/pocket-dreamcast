#!/usr/bin/env python3
"""fps_from_capture.py <capture> [--size WxH] [--thr T] [--skip S] : frames per second of what a game draws, from a recording of the
console's video made at the display's rate (60 Hz).

A game that draws 30 frames a second shows each picture for two refreshes of a 60 Hz output; the recording has the same picture in two
consecutive frames. The script decodes the recording at its own frame rate (every frame, none repeated or dropped by the decoder), takes
the mean absolute difference of each frame to the one before, calls a frame "distinct" when that difference is above a threshold, and counts
the distinct frames in each second. The threshold is found by itself from the differences (the gap between the repeated frames' noise and the
changes of real pictures), or given with --thr.

Reports: the recording's frame rate and length, the capture's own timing gaps (frames the capture dropped), the distinct frames per second
(average, minimum, maximum, second by second) and how many refreshes each picture stayed (1 = 60 fps, 2 = 30 fps, 3 = 20 fps, ...).
With an interlaced output (the Pocket's 480i) a new picture can show up as two changes in two consecutive refreshes (its two fields): the report
also gives the pictures with such pairs merged (--merge 1; 0 turns it off). A game that draws a new picture every refresh (60 fps) reads as one
long run of changes there: look at the raw count too.
Needs ffmpeg/ffprobe and numpy. The scene should move all the time (a camera or a character in motion): a still picture repeats whatever
the game does.
"""
import argparse, subprocess, sys
import numpy as np


def probe(path):
    out = subprocess.run(["ffprobe", "-v", "error", "-select_streams", "v:0", "-show_entries", "stream=avg_frame_rate,r_frame_rate",
                          "-of", "csv=p=0", path], capture_output=True, text=True).stdout.strip().split(",")
    def rate(s):
        a, b = s.split("/"); return float(a) / float(b)
    return rate(out[0]), rate(out[1])


def pts_gaps(path, rate):
    out = subprocess.run(["ffprobe", "-v", "error", "-select_streams", "v:0", "-show_entries", "frame=pts_time,pkt_pts_time",
                          "-of", "csv=p=0", path], capture_output=True, text=True).stdout.split()
    t = []
    for line in out:
        for f in line.split(","):
            if f and f != "N/A":
                t.append(float(f)); break
    t = np.array(t)
    if len(t) < 2:
        return len(t), 0, 0.0
    d = np.diff(t)
    lost = int(np.sum(np.round(d / (1.0 / rate)) - 1, where=d > 1.5 / rate))
    return len(t), lost, float(t[-1] - t[0])


def frames(path, w, h, skip):
    cmd = ["ffmpeg", "-v", "error", "-i", path, "-vf", "scale=%d:%d:flags=area,format=gray" % (w, h), "-f", "rawvideo", "-pix_fmt", "gray",
           "-vsync", "passthrough", "-"]
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE)
    n = w * h; k = 0
    while True:
        b = p.stdout.read(n)
        if len(b) < n:
            break
        k += 1
        if k > skip:
            yield np.frombuffer(b, dtype=np.uint8).astype(np.int16)
    p.wait()


NOISE = 0.3          # a repeated picture differs from the one before by less than this (0-255 scale, 320x180 gray): its compression noise


def auto_threshold(d):
    """between the noise of repeated frames and the changes of real ones: the largest gap in the sorted log differences, searched between
    the 5th and the 95th percentile. When not even the lowest 5 % look like a repetition (the game draws a new picture every refresh) there
    is no gap to find: the threshold is the noise level"""
    if np.percentile(d, 5) > NOISE:
        return NOISE
    s = np.sort(np.log10(d + 1e-3))
    lo, hi = int(len(s) * 0.05), int(len(s) * 0.95)
    if hi - lo < 3:
        return float(d.mean())
    g = np.diff(s[lo:hi]); i = int(np.argmax(g))
    return float(10 ** ((s[lo + i] + s[lo + i + 1]) / 2))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("capture")
    ap.add_argument("--size", default="320x180")
    ap.add_argument("--thr", type=float, default=None, help="mean absolute difference (0-255) above which a frame is a new picture")
    ap.add_argument("--skip", type=int, default=0, help="frames to drop from the start")
    ap.add_argument("--merge", type=int, default=1, help="changes this many refreshes apart or less are one picture (an interlaced output paints one in two)")
    a = ap.parse_args()
    w, h = (int(x) for x in a.size.split("x"))
    avg, rate = probe(a.capture)
    rate = avg if avg > 1 else rate
    nfr, lost, span = pts_gaps(a.capture, rate)
    print("recording: %d frames in %.2f s (%.2f fps), capture gaps: %d frames lost" % (nfr, span, rate, lost))
    prev = None; d = []
    for f in frames(a.capture, w, h, a.skip):
        if prev is not None:
            d.append(float(np.mean(np.abs(f - prev))))
        prev = f
    d = np.array(d)
    if len(d) < int(rate):
        sys.exit("too short")
    thr = a.thr if a.thr is not None else auto_threshold(d)
    dist = d > thr
    print("difference between frames: median %.3f, 10th %.3f, 90th %.3f; threshold %.3f%s" %
          (np.median(d), np.percentile(d, 10), np.percentile(d, 90), thr, "" if a.thr is not None else " (found)"))
    per = int(round(rate))
    secs = [int(np.sum(dist[i:i + per])) for i in range(0, len(dist) - per + 1, per)]
    print("distinct frames: %d of %d  ->  %.1f fps on average" % (int(dist.sum()), len(dist), dist.sum() * rate / len(dist)))
    print("per second (%d s): min %d, max %d, %s" % (len(secs), min(secs), max(secs), secs))
    # an interlaced output (the Pocket's 480i) paints a new picture in two refreshes in a row (its two fields): changes at most MERGE refreshes
    # apart are one picture
    idx0 = np.where(dist)[0]
    pic = [int(i) for k, i in enumerate(idx0) if k == 0 or i - idx0[k - 1] > a.merge]
    psec = [sum(1 for i in pic if j <= i < j + per) for j in range(0, len(dist) - per + 1, per)]
    print("pictures (changes %d refreshes or less apart merged): %d  ->  %.1f fps on average; per second min %d, max %d, %s" %
          (a.merge, len(pic), len(pic) * rate / len(dist), min(psec), max(psec), psec))
    # how many refreshes each picture stayed: run lengths between distinct frames
    idx = np.where(dist)[0]
    runs = np.diff(idx) if len(idx) > 1 else np.array([])
    if len(runs):
        vals, cnt = np.unique(runs, return_counts=True)
        tot = cnt.sum()
        print("refreshes per picture: " + ", ".join("%d: %.0f%%" % (v, 100.0 * c / tot) for v, c in zip(vals, cnt) if c * 100 >= tot))
        print("  (1 = %.0f fps, 2 = %.0f fps, 3 = %.0f fps, 4 = %.0f fps)" % (rate, rate / 2, rate / 3, rate / 4))


if __name__ == "__main__":
    main()
