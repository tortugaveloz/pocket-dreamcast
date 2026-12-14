import sys,glob,re,collections
tag=sys.argv[1]; thr=float(sys.argv[2])
def norm(n):
    n=re.sub(r'bu2_top:u\||bu2_core:core\||fp2_cop:g_fpw\.g_cop2\.fpw\||fp2_fpu:fpu\||bu2_\w+:|fp2_\w+:|\|g\||altsyncram[^ ]*|sh_fpu_trigrom:rom\|',' ',n)
    return re.sub(r'~DUPLICATE|_OTERM\d+|~\d+','',re.sub(r'\s+','|',n.strip()))
res=collections.defaultdict(dict)
for f in glob.glob('study/bu2/%s_b*/paths*_s*.txt'%tag):
    if 'paths85' not in f and 'paths0' not in f: continue
    seed=int(re.search(r'_s(\d+)\.txt',f).group(1))
    for l in open(f):
        m=re.match(r'^; (-?\d+\.\d+) +; (\S+) +; (\S+) +;',l)
        if m and float(m.group(1))<=thr:
            k=norm(m.group(2))+' -> '+re.sub(r'\[\d+\]','',norm(m.group(3))); sl=float(m.group(1))
            if k not in res[seed] or sl<res[seed][k]: res[seed][k]=sl
for s in sorted(res):
    print('seed',s,len(res[s]))
    for k,v in sorted(res[s].items(),key=lambda x:x[1])[:8]: print('   %+.3f %s'%(v,k[:150]))
