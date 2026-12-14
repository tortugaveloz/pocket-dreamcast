import sys,glob,re,collections
tags=sys.argv[1].split(','); thr=float(sys.argv[2]); mode=sys.argv[3] if len(sys.argv)>3 else 'ee'
def norm(n):
    n=re.sub(r'bu2_top:u\||bu2_core:core\||fp2_cop:g_fpw\.g_cop2\.fpw\||fp2_fpu:fpu\||bu2_\w+:|fp2_\w+:|\|g\|',' ',n)
    n=re.sub(r'~DUPLICATE|_OTERM\d+|~\d+|\[\d+\]|\.\d+|_\d+(?=\W|$)|\d+','',n)
    return re.sub(r'\s+','|',n.strip())
fam=collections.defaultdict(dict); seeds=set()
for t in tags:
  for f in glob.glob('study/bu2/%s_b*/paths*_s*.txt'%t):
    if 'paths85' not in f and 'paths0' not in f: continue
    seed=t+f.split('_s')[-1].replace('.txt',''); seeds.add(seed)
    for l in open(f):
        m=re.match(r'^; (-?\d+\.\d+) +; (\S+) +; (\S+) +;',l)
        if not m: continue
        sl=float(m.group(1))
        if sl>thr: continue
        if len(sys.argv)>4 and not re.search(sys.argv[4],m.group(3)): continue
        a,b=norm(m.group(2)),norm(m.group(3))
        k=(a+' -> '+b) if mode=='ee' else b
        d=fam[k]
        if seed not in d or sl<d[seed]: d[seed]=sl
print(len(seeds),'seeds')
# greedy cover
rem=set(seeds); fa=dict(fam)
while rem and fa:
    k=max(fa,key=lambda k:len(set(fa[k])&rem))
    c=set(fa[k])&rem
    if not c: break
    print('%3d new (%3d total) worst %+.3f  %s'%(len(c),len(fa[k]),min(fa[k].values()),k)); rem-=c; del fa[k]
    if len(rem)<=0: break
