#!/usr/bin/env python3
"""replay_report.py <snap> <pcs-file> [N] : the N hottest instructions (cycles spent with the instruction at the head of the issue stage,
split by cause) of a tb_replay run, with the disassembly taken from the snapshot's RAM.  CAUSE names: see sim/tb_replay.cpp."""
import sys, subprocess, os, tempfile
snap, pcsf = sys.argv[1], sys.argv[2]
N = int(sys.argv[3]) if len(sys.argv) > 3 else 30
NAMES = ["issue", "extra-uop", "ld-use", "cr-hz", "mac", "fp-wait", "mf-ld", "st-full", "srr", "shd", "blk", "need-ds", "fp-ser",
         "redir-E", "redir-I", "redir-D", "redir-Q", "dmiss", "imiss", "dec-srw", "fetch", "xcpt", "other", "fp-x", "fp-drain", "fp-raw", "fp-cal"]
rows = []
for l in open(pcsf):
    f = l.split(); pc = int(f[0], 16); ir = int(f[1], 16); ret = int(f[2]); cy = list(map(int, f[3:]))
    rows.append((sum(cy), pc, ir, ret, cy))
rows.sort(reverse=True)
tot = sum(r[0] for r in rows)
sh4 = os.environ.get('SH4', 'sh4-linux-gnu')
ram = open(snap, 'rb').read()[1024:]
def dis(pc, ir):
    with tempfile.NamedTemporaryFile(delete=False) as t: t.write(ir.to_bytes(2, 'little')); n = t.name
    o = subprocess.run([sh4 + '-objdump', '-D', '-b', 'binary', '-m', 'sh4', '--endian=little', '--adjust-vma=0x%x' % pc, n], capture_output=True, text=True).stdout
    os.unlink(n)
    for l in o.splitlines():
        if ':' in l and '\t' in l:
            p = l.split('\t')
            if len(p) >= 3: return (p[2] + ' ' + (p[3] if len(p) > 3 else '')).strip()
    return '?'
print('total %d cycles over %d distinct pcs' % (tot, len(rows)))
for c, pc, ir, ret, cy in rows[:N]:
    parts = ' '.join('%s=%d' % (NAMES[i], v) for i, v in sorted(enumerate(cy), key=lambda x: -x[1]) if v and i != 0)[:110]
    print('%08x %-26s ret=%-7d cyc=%-8d (%4.1f%%) issue=%d %s' % (pc, dis(pc, ir), ret, c, 100.0 * c / tot, cy[0], parts))
