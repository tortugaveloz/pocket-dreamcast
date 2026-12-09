#!/usr/bin/env python3
"""jsr_acct.py <tb_snap log> [...] : the cycle accounting of one picture (the mean over the pictures of the logs; the first, partial picture of a log is left out) from the
PIC / ISSPIC / RESTPIC / FPUPIC / XOPPIC / TAPIC / PIC2 lines of sim/soc tb_snap (docs/profile-jsr.md 3). Clocks of 10 ns; a picture is the time between two STARTRENDERs."""
import re, sys

KEYS = {
    'PIC': ['clocks', 'wait-render', 'wait-TA', 'wait-other', 'exec', 'TA-beat-stall', 'store-wait', 'fpu', 'dmem', 'front', 'rest', 'retired', 'TA beats', 'render busy',
            'walker', 'ISP', 'TSP front', 'TSP', 'write-back', 'any'],
    'ISSPIC': ['issued', 'buffer empty after a redirect', 'buffer empty', 'replay', 'serial FIPR/FTRV', 'sequence', 'SR block', 'FP', 'load-use', 'misc', 'ctrl-reg', 'mac',
               'delay slot', 'redirect', 'other'],
    'RESTPIC': ['load-use', 'misc', 'ctrl-reg', 'mac+other-hold', 'sr-block', 'delay-slot', 'no-hazard-no-issue', 'issued-not-retired'],
    'FPUPIC': ['exclusive-busy', 'exclusive-waits-idle', 'operand-not-ready', 'write-calendar', 'other'],
    'XOPPIC': ['div', 'sqrt', 'ipr', 'trv', 'sca', 'others'],
    'TAPIC': ['IN', 'GO', 'OPEN', 'PROG', 'PWAIT', 'TRI', 'TWAIT', 'EMIT', 'EWAIT', 'BIN', 'NEXT', 'CLOSE', 'BIN s0', 'BIN s1', 'BIN s2', 'BIN s3', 'BIN s4', 'BIN s5', 'BIN s6', 'not drained'],
    'PIC2': ['I-cache fills', 'I-fill clocks outstanding', 'D-cache line fills', 'D-fill clocks outstanding', 'uncached reads', 'uncached clocks outstanding', 'bus writes',
             'store-queue bursts', 'core store requests', 'load misses'],
}


def main(fns):
    acc = {t: [0] * len(k) for t, k in KEYS.items()}; cnt = {t: 0 for t in KEYS}
    for fn in fns:
        for l in open(fn, errors='ignore'):
            m = re.match(r'\s*\d+ (PIC2|PIC|ISSPIC|RESTPIC|FPUPIC|XOPPIC|TAPIC) (\d+)(.*)', l)
            if not m: continue
            t, n, rest = m.group(1), int(m.group(2)), m.group(3)
            if n == 0: continue                                  # the partial picture the snapshot starts in
            if t == 'PIC': rest = rest.split(':', 1)[1] if ':' in rest else rest; rest = 'clocks ' + l.split('clocks', 1)[1].split(':')[0] + ' ' + rest
            v = [int(x) for x in re.findall(r'(?<![A-Za-z0-9])(\d+)(?![A-Za-z0-9])', rest)] if t != 'PIC' else [int(x) for x in re.findall(r'\b(\d+)\b', rest)]
            if t == 'TAPIC': v = [int(x) for x in re.findall(r'\b(\d+)\b', rest)]
            keys = KEYS[t]
            if len(v) < len(keys): continue
            for i in range(len(keys)): acc[t][i] += v[i]
            cnt[t] += 1
    n = cnt['PIC']
    if not n:
        print('no complete picture in the logs'); return
    c = dict(zip(KEYS['PIC'], [x / n for x in acc['PIC']]))
    clk = c['clocks']
    print('pictures averaged: %d; one picture = %.2f M clocks = %.1f ms (%.2f V-blanks)' % (n, clk / 1e6, clk / 1e5, clk / 1.668e6))
    print('\nCPU time by cause (every clock is charged to the first that applies; PIC line):')
    for k in ['exec', 'fpu', 'dmem', 'front', 'rest', 'TA-beat-stall', 'store-wait', 'wait-render', 'wait-TA', 'wait-other']:
        print('  %-14s %8.3f M  %5.1f %%   %6.1f ms' % (k, c[k] / 1e6, 100 * c[k] / clk, c[k] / 1e5))
    print('  retired instructions %.3f M  (CPI %.2f)  TA beats %.0f (%.2f MB)  render busy %.2f M clocks (%.1f ms; ISP %.2f M, TSP front %.2f M, TSP %.2f M)' % (c['retired'] / 1e6, clk / max(1, c['retired']),
          c['TA beats'], c['TA beats'] * 8 / 1e6, c['render busy'] / 1e6, c['render busy'] / 1e5, c['ISP'] / 1e6, c['TSP front'] / 1e6, c['TSP'] / 1e6))
    for t, title in (('ISSPIC', 'issue slot: issued, or why not (clocks a picture)'), ('RESTPIC', 'the "rest" bucket by reason (clocks)'), ('FPUPIC', 'FPU stalls (clocks)'),
                     ('XOPPIC', 'FPU stalls behind an exclusive op (clocks)'), ('TAPIC', "the TA's states (clocks)"), ('PIC2', 'the CPU memory side (events / clocks a picture)')):
        if cnt[t]:
            print('\n%s:' % title)
            print('  ' + '; '.join('%s %.0f' % (k, x / cnt[t]) for k, x in zip(KEYS[t], acc[t])))


if __name__ == '__main__':
    main(sys.argv[1:])
