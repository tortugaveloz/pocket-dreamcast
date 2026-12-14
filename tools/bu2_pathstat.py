import sys,glob,re
rows=[]
for f in sorted(glob.glob('study/bu2/%s_b*/full0_s*.txt'%sys.argv[1])):
    t=open(f).read()
    for pm in re.split(r'\nPath #',t)[1:]:
        m=re.match(r'(\d+): Setup slack is (-?[\d.]+)',pm)
        if not m: continue
        sl=float(m.group(2))
        if sl>0.0: continue
        skew=re.search(r'Clock Skew +; (-?[\d.]+)',pm); skew=float(skew.group(1)) if skew else 0
        da=pm.split('Data Arrival Path')[1].split('Data Required Path')[0]
        lines=[l for l in da.split('\n') if re.match(r'^;\s+[\d.]+\s+;',l)]
        ic=[];lut=[];
        started=False
        for l in lines:
            c=[x.strip() for x in l.strip().strip(';').split(';')]
            if len(c)<7: continue
            if c[3]=='uTco': started=True; continue
            if not started: continue
            if c[3]=='IC': ic.append((float(c[1]),c[4]))
            elif c[3]=='CELL': lut.append(float(c[1]))
        fr=re.search(r'From Node +; (\S+)',pm).group(1).split('|')[-1]; to=re.search(r'To Node +; (\S+)',pm).group(1).split('|')[-1]
        rows.append((sl,f.split('_s')[-1][:-4],fr,to,len(lut)-1,sum(i for i,_ in ic),max(i for i,_ in ic),[ (i,fo) for i,fo in ic]))
for r in sorted(rows)[:int(sys.argv[2])]:
    print('%+.3f s%-3s %-28s -> %-26s lv%d ICsum %.2f max %.2f  %s'%(r[0],r[1],r[2][:28],r[3][:26],r[4],r[5],r[6],' '.join('%.2f/%s'%(i,fo) for i,fo in r[7])))
import statistics
print('n',len(rows),'mean ICsum',statistics.mean(r[5] for r in rows),'mean levels',statistics.mean(r[4] for r in rows))
