#!/usr/bin/env python3
"""gpu_pathblocks.py <tag> [margin ns=1.0] : the worst setup path (slow 0 C) of every seed of <tag>_b* (start -> end) and, over all seeds, the blocks of the endpoints of the paths within <margin> of zero."""
import sys, glob, re, collections
tag = sys.argv[1]; mar = float(sys.argv[2]) if len(sys.argv) > 2 else 1.0
d = __import__('os').path.dirname(__import__('os').path.dirname(__import__('os').path.abspath(__file__))) + '/study/gpu-new'
cnt = collections.Counter(); worst = []
def blk(n):
    n = n.replace('gpu_top_h|', '')
    m = re.match(r'gpu_top:u\|([a-z_]+):[a-z_0-9]+\|', n)
    if m: return m.group(1)
    return 'gpu_top (glue)'
for f in sorted(glob.glob('%s/%s_b*/paths0_s*.txt' % (d, tag))):
    s = re.search(r'_s(\d+)\.txt', f).group(1); first = True
    for l in open(f):
        m = re.match(r'; (-?\d+\.\d+) ; (\S+)\s+; (\S+)', l)
        if not m: continue
        sl = float(m.group(1))
        if first: worst.append((int(s), sl, blk(m.group(2)), blk(m.group(3)), m.group(2)[-40:], m.group(3)[-30:])); first = False
        if sl < mar: cnt[(blk(m.group(2)), blk(m.group(3)))] += 1
for w in sorted(worst): print('s%d %+.3f  %s -> %s   (%s -> %s)' % w)
print('paths within %.1f ns, by (start block, end block):' % mar)
for k, v in cnt.most_common(12): print('  %5d  %s -> %s' % (v, k[0], k[1]))
