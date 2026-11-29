#!/usr/bin/env python3
# path_groups.py setup85.txt [n] : slack bands and the failing endpoints grouped by (source, destination) module, from a report_timing -npaths N -nworst 1 -detail summary file
import re,sys,collections
rows=[]
for l in open(sys.argv[1],errors='replace'):
    if re.match(r'^;\s*-?[0-9]',l):
        f=[x.strip() for x in l.split(';')]
        rows.append((float(f[1]),f[2],f[3]))
print(len(rows),'endpoints; worst',rows[0][0] if rows else None)
bands=[-9,-3,-2,-1,-0.5,0,1e9]
for lo,hi in zip(bands,bands[1:]):
    print('band',lo,hi,sum(1 for r in rows if lo<=r[0]<hi))
def grp(n):
    n=re.sub(r'\[\d+\]','',n); n=re.sub(r'\|[^|]*$','',n)
    return n[:60]
c=collections.Counter(); w={}
for s,a,b in rows:
    if s<0:
        k=(grp(a),grp(b)); c[k]+=1; w[k]=min(w.get(k,9),s)
for k,n in sorted(c.items(),key=lambda kv:w[kv[0]])[:int(sys.argv[2]) if len(sys.argv)>2 else 60]:
    print(f'{w[k]:7.3f} {n:4d}  {k[0]} -> {k[1]}')
