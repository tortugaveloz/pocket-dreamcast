#!/usr/bin/env python3
"""olw_cache.py <prefix> [layers]: hit rate of an LRU / direct-mapped / two-way cache of the walker's ISP records on a captured picture (tb_snap +cap=); layers = the translucent list's passes."""
import struct, sys, collections
pre=sys.argv[1]; layers=float(sys.argv[2]) if len(sys.argv)>2 else 3.4
vram=open(pre+'.vram','rb').read()
regs=struct.unpack('<%dI'%(len(open(pre+'.regs','rb').read())//4),open(pre+'.regs','rb').read()); reg=dict(zip(regs[0::2],regs[1::2]))
def w(a): return struct.unpack_from('<I',vram,a&0x7FFFFF)[0]
rb=reg[0x02C]&0x7FFFFC; nptr=6 if (reg[0x07C]>>21)&1 else 5
stream=[]
a=rb
while True:
    ctl=w(a)
    for i in range(nptr-1):
        p=w(a+4+4*i)
        if p>>31 or i in (1,3): continue
        la=p&0x7FFFFC; ent=[]
        while True:
            e=w(la); t=e>>30
            if t==3: break
            if t==2: la=e&0x7FFFFC; continue
            ent.append(e&0xFFFF); la+=4
        rep = 1 if i!=2 else int(round(layers))
        for _ in range(rep): stream+=ent
    if ctl>>31: break
    a+=4*nptr
tot=len(stream); print('reads',tot)
def lru(N):
    c=collections.OrderedDict(); h=0
    for r in stream:
        if r in c: h+=1; c.move_to_end(r)
        else:
            c[r]=1
            if len(c)>N: c.popitem(last=False)
    return h
def dm(N,ways=1):
    sets=N//ways; tags=[[] for _ in range(sets)]; h=0
    for r in stream:
        s=(r^(r>>6))%sets; t=tags[s]
        if r in t: h+=1; t.remove(r); t.append(r)
        else:
            t.append(r)
            if len(t)>ways: t.pop(0)
    return h
for N in (16,32,64,128,256):
    print(N,'LRU %.0f%%  DM %.0f%%  2way %.0f%%'%(100*lru(N)/tot,100*dm(N)/tot,100*dm(N,2)/tot))
