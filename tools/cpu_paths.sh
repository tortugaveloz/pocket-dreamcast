#!/bin/bash
# cpu_paths.sh <run dir> [n classes] : the worst setup paths of a c200.sh run, grouped by (start register group -> end register group)
D=$1; N=${2:-30}
cd $D
cat > rep.tcl <<'EOT'
project_open p
create_timing_netlist -model slow
read_sdc
update_timing_netlist
report_timing -setup -npaths 6000 -nworst 1 -detail summary -panel_name "setup" -file paths.txt
delete_timing_netlist
EOT
${QB:-$QUARTUS_BIN}/quartus_sta -t rep.tcl > rep.log 2>&1
python3 -I - $N <<'EOP'
import re,collections,sys
N=int(sys.argv[1])
rows=[]
for l in open('paths.txt'):
    p=[x.strip() for x in l.strip().strip(';').split(';')]
    if len(p)>6 and re.match(r'^-?\d+\.\d+$',p[0]): rows.append((float(p[0]),p[1],p[2]))
def key(n):
    n=n.replace('sh4_top:u_cpu|','').replace('sh4_core:core|','')
    n=re.sub(r'\[\d+\]','',n); n=re.sub(r'\.\d+$','',n); n=re.sub(r'altsyncram:mem__\d+','altsyncram',n)
    return n[:58]
g=collections.OrderedDict()
for s,f,t in rows:
    k=(key(f),key(t))
    if k not in g: g[k]=[s,0]
    g[k][1]+=1
print('TNS(<0, top 6000) %.1f, n<0 %d;'%(sum(r[0] for r in rows if r[0]<0),sum(1 for r in rows if r[0]<0)))
print('worst %.3f; paths < -3: %d, < -2: %d, < -1: %d (of %d listed)'%(rows[0][0],sum(1 for r in rows if r[0]<-3),sum(1 for r in rows if r[0]<-2),sum(1 for r in rows if r[0]<-1),len(rows)))
for (f,t),(s,n) in list(g.items())[:N]: print('%6.2f x%-4d %-58s -> %s'%(s,n,f,t))
EOP
