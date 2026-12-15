import sys, numpy as np, collections
sys.argv = [sys.argv[0]] + sys.argv[1:]
exec(open(__import__('os').path.join(__import__('os').path.dirname(__import__('os').path.abspath(__file__)), 'fp_rtprof.py')).read().split("tot = collections.Counter()")[0])
dts = np.diff(t, prepend=t[0])
pair = collections.defaultdict(lambda: [0, 0])
cl = [cls(opc(int(p))) if (p >> 24) == 0x8c else 'nongame' for p in pc]
for i in range(1, len(t)):
    d = int(dts[i])
    if d > 3000: continue
    key = (cl[i-1], cl[i]); pair[key][0] += 1; pair[key][1] += d
tot = sum(v[1] for v in pair.values())
print('pairs (prev -> this) by clocks; top 40')
for k, v in sorted(pair.items(), key=lambda x: -x[1][1])[:40]:
    print('%-16s -> %-16s n=%7d clocks=%9d (%4.1f%%) avg %6.2f' % (k[0], k[1], v[0], v[1], 100.0 * v[1] / tot, v[1] / v[0]))
