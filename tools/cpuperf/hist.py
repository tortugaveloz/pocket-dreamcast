import numpy as np, sys, collections
f=sys.argv[1]
dt=np.dtype([('addr','<u4'),('kind','u1'),('size','u1'),('aux','<u2')])
d=np.memmap(f,dtype=dt,mode='r')
ifm=d['kind']==0
pcs=d['addr'][ifm]
print('instr',len(pcs))
blk=pcs>>5
u,c=np.unique(blk,return_counts=True)
o=np.argsort(-c)
tot=c.sum()
print('distinct 32B code lines',len(u),'= %d KB'%(len(u)*32//1024))
cum=0
for i in range(25):
    cum+=c[o[i]]
    print('%08x %6.2f%%  cum %6.2f%%'%(u[o[i]]<<5,100*c[o[i]]/tot,100*cum/tot))
# coverage curve
cs=np.cumsum(c[o])/tot
for p in (0.5,0.8,0.9,0.95,0.99):
    print('lines for %.0f%% of instructions: %d (%d KB)'%(p*100,np.searchsorted(cs,p)+1,(np.searchsorted(cs,p)+1)*32//1024))
