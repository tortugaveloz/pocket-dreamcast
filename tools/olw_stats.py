#!/usr/bin/env python3
"""olw_stats.py <prefix> : the object-list walker's record reads of a captured picture (tb_snap +cap=, <prefix>.vram / .regs): the region array and the lists in the video
memory (gpu_olw's format), the number of ISP-record reads (one per triangle entry of a tile's list) and the hit rate of an LRU cache of N records in front of them."""
import struct, sys, collections
pre = sys.argv[1]
vram = open(pre + '.vram', 'rb').read()
regs = struct.unpack('<%dI' % (len(open(pre + '.regs', 'rb').read()) // 4), open(pre + '.regs', 'rb').read())
reg = dict(zip(regs[0::2], regs[1::2]))
rb = reg[0x02C] & 0x7FFFFC
t2 = (reg[0x07C] >> 21) & 1
def w(a): return struct.unpack_from('<I', vram, a & 0x7FFFFF)[0]
nptr = 6 if t2 else 5
stream = []; ents = collections.Counter(); tiles = 0; per = collections.Counter(); tris = set()
a = rb
while True:
    ctl = w(a); tiles += 1
    ptrs = [w(a + 4 + 4 * i) for i in range(nptr - 1)]
    names = ['opaque', 'opaque MV', 'translucent', 'translucent MV', 'punch-through']
    for i, p in enumerate(ptrs):
        if p >> 31: continue
        la = (p & 0xFFFFFC) if False else ((p >> 2) & 0x3FFFFF) << 2
        la = p & 0x7FFFFC
        n = 0
        while True:
            e = w(la); t = e >> 30
            if t == 3: break
            if t == 2: la = ((e >> 2) & 0x1FFFFF) << 2; continue
            if i not in (1, 3): stream.append((i, e & 0xFFFF)) 
            ents[names[i]] += 1; n += 1; tris.add(e & 0xFFFF); la += 4
            if n > 100000: break
    if ctl >> 31: break
    a += 4 * nptr
print('%d tiles, %d distinct triangles; list entries by list: %s' % (tiles, len(tris), dict(ents)))
tot = len(stream)
print('record reads (every entry once): %d' % tot)
for N in (0, 4, 8, 16, 32, 64, 128):
    cache = collections.OrderedDict(); hit = 0
    for kind, r in stream:
        if r in cache: hit += 1; cache.move_to_end(r)
        else:
            cache[r] = 1
            if len(cache) > N: cache.popitem(last=False)
    print('LRU %3d records: hit rate %.1f %% (%d reads left)' % (N, 100.0 * hit / tot, tot - hit))
