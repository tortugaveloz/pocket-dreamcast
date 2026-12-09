#!/usr/bin/env python3
"""jsr_report.py <tb_snap log> [...] : the picture rate of Jet Set Radio's attract mode (or any game) from the logs of sim/soc tb_snap (docs/profile-jsr.md).

A picture is the interval between two STARTRENDER events (the game's write of STARTRENDER at a V-blank); the first one after a snapshot starts is the
picture the snapshot was taken in the middle of, so only the intervals between STARTRENDERs count. Per log: the intervals in V-blanks of the console's own
frame (16.68 ms = 1.668 M clocks of 100 MHz) and the rate. The last line is the figure to compare: the pictures a second over all the logs' pictures
(total pictures / total time; each picture counts once) and the mean of the logs' rates.
Also per picture, from the events of the log: the CPU's build phase (TA_LIST_INIT -> the last list end before the next STARTRENDER), the wait from that
to the STARTRENDER (the V-blank, or the render of the picture before), and the render (STARTRENDER -> render done).  Clocks of 10 ns.
"""
import re, sys

VBL = 1668000        # clocks of one V-blank period of the console's frame (SPG_LOAD 525 x 858 at 13.5 MHz pixel clock = 16.68 ms)


def parse(fn):
    ev = []
    for l in open(fn, errors='ignore'):
        m = re.match(r'\s*(\d+) EV (\w+) (\d+)', l)
        if m: ev.append((int(m.group(1)), m.group(2), int(m.group(3))))
        else:
            m = re.match(r'\s*(\d+) render took (\d+)', l)
            if m: ev.append((int(m.group(1)), 'RTOOK', int(m.group(2))))
    return ev


def main(fns):
    tot_t = 0; tot_n = 0; rates = []
    agg = dict(build=0, wait=0, render=0, n=0)
    for fn in fns:
        ev = parse(fn)
        st = [c for c, n, a in ev if n == 'STARTRENDER']
        if len(st) < 2:
            print('%s: %d STARTRENDER events: not enough (run more clocks)' % (fn, len(st))); continue
        per = [b - a for a, b in zip(st, st[1:])]
        t = sum(per); n = len(per)
        # phases
        for a, b in zip(st, st[1:]):
            li = [c for c, nm, x in ev if nm == 'LISTINIT' and a <= c < b]
            le = [c for c, nm, x in ev if nm == 'LISTEND' and a <= c < b]
            rd = [c for c, nm, x in ev if nm == 'RENDERDONE' and a <= c < b]
            if li and le:
                agg['build'] += max(le) - min(li); agg['wait'] += b - max(le); agg['n'] += 1
            if rd: agg['render'] += 0   # (the render of picture k ends inside period k, counted below from the RTOOK lines)
        rt = [x for c, nm, x in ev if nm == 'RTOOK']
        print('%s: %d pictures, periods %s ms = %s V-blanks; %.2f pictures/s%s' % (fn.split('/')[-1], n, ' '.join('%.1f' % (p / 1e5) for p in per),
              ' '.join('%.2f' % (p / VBL) for p in per), 1e8 * n / t, '; render %s ms' % ' '.join('%.0f' % (x / 1e5) for x in rt[:n]) if rt else ''))
        tot_t += t; tot_n += n; rates.append(1e8 * n / t)
    if tot_n:
        print('JSR attract: %.2f pictures/s (%d pictures, %.0f ms each on average; mean of the %d runs\' rates %.2f)' % (1e8 * tot_n / tot_t, tot_n, tot_t / tot_n / 1e5, len(rates), sum(rates) / len(rates)))
        if agg['n']:
            print('  per picture: CPU build phase (TA_LIST_INIT -> last list end) %.1f ms, wait for the next STARTRENDER %.1f ms (%d pictures with all events)' %
                  (agg['build'] / agg['n'] / 1e5, agg['wait'] / agg['n'] / 1e5, agg['n']))


if __name__ == '__main__':
    main(sys.argv[1:])
