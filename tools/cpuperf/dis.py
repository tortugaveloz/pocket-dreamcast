import numpy as np, sys, struct, subprocess, os
f=sys.argv[1]; lo=int(sys.argv[2],16); hi=int(sys.argv[3],16)
dt=np.dtype([('addr','<u4'),('kind','u1'),('size','u1'),('aux','<u2')])
d=np.memmap(f,dtype=dt,mode='r',shape=(min(len(np.memmap(f,dtype=dt,mode='r')),int(sys.argv[4]) if len(sys.argv)>4 else 10**9),))
m=(d['kind']==0)&(d['addr']>=lo)&(d['addr']<hi)
a=d['addr'][m]; o=d['aux'][m]
u,idx=np.unique(a,return_index=True)
cnt=dict(zip(*np.unique(a,return_counts=True)))
buf=bytearray()
for x,i in zip(u,idx): pass
base=int(u[0]); end=int(u[-1])+2
img=bytearray(end-base)
for x,i in zip(u,idx): struct.pack_into('<H',img,int(x)-base,int(o[i]))
open('/tmp/dis.bin','wb').write(img)
env=dict(os.environ); 
r=subprocess.run(['bash','-c','. /home/dcampora/projects/pocket-dreamcast-cpu-mem/tools/env.sh; sh4-linux-gnu-objdump -D -b binary -m sh4 -EL --adjust-vma=0x%x /tmp/dis.bin'%base],capture_output=True,text=True)
for l in r.stdout.splitlines():
    p=l.split(':')
    try: a=int(p[0].strip(),16); print('%8d'%cnt.get(a,0),l)
    except: pass
