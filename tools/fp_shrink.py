#!/usr/bin/env python3
# shrink.py <full.S> <K> <btop> <ref>: delta-debug the prefix program (lines of Lcode 1..K): remove single lines while the dump still differs
import sys, subprocess, os, re
T=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); env=dict(os.environ)
env['PATH']=os.path.expanduser('~/local/usr/bin')+':'+env['PATH']; env['LD_LIBRARY_PATH']=os.path.expanduser('~/local/usr/lib/x86_64-linux-gnu')+':'+os.path.expanduser('~/local/usr/lib')
SH4='sh4-linux-gnu'
full=open(sys.argv[1]).read().split('\n'); K=int(sys.argv[2]); bt=sys.argv[3]; ref=sys.argv[4]
L0=[i for i,l in enumerate(full) if l.startswith('Lcode:')][0]
L1=[i for i,l in enumerate(full) if 'mov.l fpbase2,r8' in l][0]
head=full[:L0+1]; tail=full[L1:]; body=full[L0+1:L0+1+K]
os.chdir('/tmp/pocket-dreamcast/fptools/bis')
def run(body):
    open('s.S','w').write('\n'.join(head+body+tail))
    r=subprocess.run([SH4+'-gcc','-x','assembler-with-cpp','-c','s.S','-o','s.o','-m4','-I.'],env=env,capture_output=True)
    if r.returncode: return 2
    subprocess.run([SH4+'-ld','-Ttext=0x400000','-Tdata=0x500000','-e','_start','-static','s.o','-o','s.elf'],env=env,check=True)
    subprocess.run([SH4+'-objcopy','-O','binary','s.elf','s.bin'],env=env,check=True)
    nm=subprocess.run([SH4+'-nm','s.elf'],env=env,capture_output=True,text=True).stdout
    dbuf=re.search(r'(\w+) \w dbuf$',nm,re.M).group(1); dend=re.search(r'(\w+) \w dbuf_end$',nm,re.M).group(1); ln=int(dend,16)-int(dbuf,16)
    subprocess.run([ref,'s.bin','+dump=r.dump','+dumpbase='+dbuf,'+dumplen=%x'%ln,'+maxcyc=200000'],env=env,capture_output=True)
    subprocess.run([T+'/sim/bu2/'+bt+'/Vsh4_top','s.bin','+dump=n.dump','+dumpbase='+dbuf,'+dumplen=%x'%ln,'+maxcyc=200000','+bgap=2'],env=env,capture_output=True)
    r=subprocess.run(['python3',T+'/tools/cmp_fp.py','r.dump','n.dump',dbuf,dend],env=env,capture_output=True,text=True)
    return r.returncode
assert run(body)==1
changed=True
while changed:
    changed=False
    for i in range(len(body)-1,-1,-1):
        t=body[:i]+body[i+1:]
        if run(t)==1: body=t; changed=True
print('\n'.join(body))
