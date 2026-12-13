#!/bin/bash
# bu2_closed.sh <tag...> : seeds that close: setup slack >= 0 in all corners AND hold >= 0 AND min pulse >= 0
cat study/bu2/$1_b*/s*.txt | python3 -c "
import sys,re
n=c=0; cl=[]
for l in sys.stdin:
    m=re.search(r' (s\d+) T=.*worst-all (\S+) hold (\S+) minpulse (\S+)',l)
    if m:
        n+=1; s,w,h,p=m.group(1),float(m.group(2)),float(m.group(3)),float(m.group(4))
        if w>=0 and h>=0 and p>=0: c+=1; cl.append(s)
print('$1: %d of %d seeds close (setup, hold, pulse): %s' % (c,n,' '.join(cl)))"
