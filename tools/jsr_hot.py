#!/usr/bin/env python3
"""jsr_hot.py <prof file of tb_snap +prof=> [granularity=256] [rows=25] : the clocks of the retiring PC by cause (wait-render, wait-TA, wait-other, exec, TA stall, store wait, fpu, dmem, front, rest) per block of main RAM, hottest first (docs/profile-jsr.md 4.1)"""
import sys, collections
f=sys.argv[1]; gran=int(sys.argv[2]) if len(sys.argv)>2 else 256
names=['wr','wta','wo','exec','tastall','stwait','fpu','dmem','front','rest']
reg=collections.defaultdict(lambda:[0]*10)
for l in open(f):
    p=l.split(); a=int(p[0],16); v=list(map(int,p[1:11]))
    r=a//gran*gran
    for i in range(10): reg[r][i]+=v[i]
tot=sum(sum(v) for v in reg.values())
print('total clocks',tot)
rows=sorted(reg.items(),key=lambda kv:-sum(kv[1]))[:int(sys.argv[3]) if len(sys.argv)>3 else 25]
cum=0
for a,v in rows:
    s=sum(v); cum+=s
    print('%08x %5.1f%% cum %5.1f%%  exec %4.0f%% fpu %4.0f%% dmem %4.0f%% front %4.0f%% rest %4.0f%% tast %3.0f%% stw %3.0f%%'%(a,100*s/tot,100*cum/tot,100*v[3]/s,100*v[6]/s,100*v[7]/s,100*v[8]/s,100*v[9]/s,100*v[4]/s,100*v[5]/s))
