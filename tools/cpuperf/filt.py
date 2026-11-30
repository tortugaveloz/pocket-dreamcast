import numpy as np, sys
# filt.py in out [blk=20000] [thr=300]: drop the blocks of BLK instructions that visit fewer than THR distinct 2-byte PCs (idle / spin loops)
f=sys.argv[1]; out=sys.argv[2]; BLK=int(sys.argv[3]) if len(sys.argv)>3 else 20000; THR=int(sys.argv[4]) if len(sys.argv)>4 else 300
dt=np.dtype([('addr','<u4'),('kind','u1'),('size','u1'),('aux','<u2')])
d=np.memmap(f,dtype=dt,mode='r')
isi=np.flatnonzero(d['kind']==0)
nblk=len(isi)//BLK
keep_ranges=[]; kept=0; dropped=0; bi=[]
for b in range(nblk+1):
    lo=isi[b*BLK] if b*BLK<len(isi) else len(d)
    hi=isi[(b+1)*BLK] if (b+1)*BLK<len(isi) else len(d)
    if lo>=hi: continue
    seg=d[lo:hi]
    n=len(np.unique(seg['addr'][seg['kind']==0]))
    if n>=THR: keep_ranges.append((lo,hi)); kept+=BLK
    else: dropped+=BLK
print('kept %d instr (%.1f%%), dropped %d (spin)'%(kept,100*kept/(kept+dropped),dropped))
with open(out,'wb') as o:
    for lo,hi in keep_ranges: o.write(np.asarray(d[lo:hi]).tobytes())
