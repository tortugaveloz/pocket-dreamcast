#!/usr/bin/env python3
# fpmeas.py : measured latency / throughput of FP operations on the wrapper (cycles per op = (cycles(N2) - cycles(N1)) / (N2 - N1))
import subprocess, re, sys, os
T=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); W=os.environ.get('FPMW','/tmp/pocket-dreamcast/fpmeas'); os.makedirs(W, exist_ok=True)
SIM=os.environ.get('SIMB', T+'/sim/bu2/'+os.environ.get('BTOP','b_top4')+'/Vsh4_top')
env=dict(os.environ); env['LD_LIBRARY_PATH']=os.path.expanduser('~/local/usr/lib/x86_64-linux-gnu')+':'+os.path.expanduser('~/local/usr/lib'); env['PATH']=os.path.expanduser('~/local/usr/bin')+':'+env['PATH']; SH4='sh4-linux-gnu'
HEAD='''#include "sys.inc"
        .text
        .globl _start
        .org 0
_start:
        bra     start
        nop
        .org 0x400
start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        LIT32   r1,0x00040000
        lds     r1,fpscr
'''
def prog(setup, body, n):
    s=HEAD+setup+"        mov.l   t0_a,r4\n"
    for i in range(n): s+=body(i)
    s+="        flds    fr0,fpul\n        sts     fpul,r1\n        pass\n        .align 2\nexit_a: .long EXITA\nsp_a: .long stack_top\nt0_a: .long 0\n        .data\n        .align 4\n        .space 256\nstack_top:\n        .space 16\n"
    return s
def run(src, name):
    p=W+'/'+re.sub(r'[^A-Za-z0-9]','_',name)
    open(p+'.S','w').write(src)
    subprocess.run([SH4+'-gcc','-x','assembler-with-cpp','-c',p+'.S','-o',p+'.o','-m4','-I'+T+'/tests/asm'],check=True,env=env)
    subprocess.run([SH4+'-ld','-Ttext=0x400000','-Tdata=0x500000','-e','_start','-static',p+'.o','-o',p+'.elf'],check=True,env=env)
    subprocess.run([SH4+'-objcopy','-O','binary',p+'.elf',p+'.bin'],check=True,env=env)
    out=subprocess.run([SIM,p+'.bin','+maxcyc=400000','+bgap=2'],capture_output=True,text=True,env=env).stdout.strip().split('\n')[-1]
    m=re.search(r'cycles=(\d+)',out); assert 'exit=0' in out, (name,out)
    return int(m.group(1))
ones=''.join('        fldi1   fr%d\n'%i for i in range(16))
def per(name, setup, body, n1=8, n2=40):
    c1=run(prog(setup,body,n1),name+'1'); c2=run(prog(setup,body,n2),name+'2')
    return (c2-c1)/(n2-n1)
rows=[]
def R(name, setup, body, **kw): rows.append((name, per(name, setup, body, **kw))); print('%-34s %7.2f' % rows[-1]); sys.stdout.flush()
R('fadd dependent (latency)', ones, lambda i: '        fadd fr1,fr0\n')
R('fadd independent (throughput)', ones, lambda i: '        fadd fr1,fr%d\n' % (2+i%8))
R('fmul dependent', ones, lambda i: '        fmul fr1,fr0\n')
R('fmul independent', ones, lambda i: '        fmul fr1,fr%d\n' % (2+i%8))
R('fmac independent', ones, lambda i: '        fmac fr0,fr1,fr%d\n' % (2+i%8))
R('fmov fr,fr independent', ones, lambda i: '        fmov fr1,fr%d\n' % (2+i%8))
R('fneg independent', ones, lambda i: '        fneg fr%d\n' % (1+i%8))
R('fldi1 independent', ones, lambda i: '        fldi1 fr%d\n' % (1+i%8))
R('float fpul,fr independent', ones, lambda i: '        float fpul,fr%d\n' % (1+i%8))
R('ftrc fr,fpul', ones, lambda i: '        ftrc fr1,fpul\n')
R('fcmp/gt fr,fr', ones, lambda i: '        fcmp/gt fr1,fr2\n')
R('fdiv', ones, lambda i: '        fdiv fr1,fr%d\n' % (2+i%8), n1=4, n2=12)
R('fsqrt', ones, lambda i: '        fsqrt fr%d\n' % (2+i%8), n1=4, n2=12)
R('fipr fv0,fv4', ones, lambda i: '        fipr fv0,fv4\n', n1=2, n2=8)
R('ftrv xmtrx,fv0', ones, lambda i: '        ftrv xmtrx,fv0\n', n1=2, n2=8)
R('fsca fpul,dr0', ones, lambda i: '        fsca fpul,dr0\n', n1=2, n2=8)
R('fmov.s @r4,fr (load, cached)', ones+'        mov.l t0_a,r4\n', lambda i: '        fmov.s @r4,fr%d\n' % (2+i%8))
R('sts fpul,r1 (FP->int)', ones, lambda i: '        sts fpul,r1\n', n1=2, n2=8)
