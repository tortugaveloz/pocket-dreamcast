import sys, struct, numpy as np
d=np.fromfile(sys.argv[1],dtype=np.uint32).reshape(-1,2)
pc=d[:,0]; f=d[:,1]
syms={}
for l in open(sys.argv[2]):
    a,_,n=l.split(); syms[n]=int(a,16)
ret=(f&3)
cyc=np.arange(len(d))
def times(pcv):
    m=(pc==pcv)&(ret>0)
    return cyc[m]
for t in range(1,12):
    nm='t%d_loop'%t
    if nm not in syms: continue
    c=times(syms[nm])
    dc=np.diff(c)
    if len(dc)==0: continue
    print(nm,'iters',len(c),'median',int(np.median(dc)),'mean(skip first 8)',round(float(dc[8:].mean()),2) if len(dc)>10 else '-', 'min',dc.min(),'max',dc.max(), 'first', dc[:6].tolist())
for nm in ['t5_a','t5_b','t5_end']:
    c=times(syms[nm]); print(nm, c.tolist())
