import struct, sys
# synthetic traces of the memlat.S loops: opcode from the binary, data addresses as the loops generate them
img=open('ml/memlat.bin','rb').read()
syms={}
for l in open('ml/syms.txt'):
    a,_,n=l.split(); syms[n]=int(a,16)
def op(pc): o=(pc-0x8C010000); return struct.unpack('<H',img[o:o+2])[0]
def rec(kind,addr,size=2,aux=0): return struct.pack('<IBBH',addr,kind,size,aux)
def loop(name,iters,body_pcs,data):   # data: function(i)-> list of (pc, kind, addr, size)
    out=bytearray()
    for i in range(iters):
        ex={pc:(k,a,s) for pc,k,a,s in data(i)}
        for pc in body_pcs:
            out+=rec(0,pc,2,op(pc))
            if pc in ex:
                k,a,s=ex[pc]; out+=rec(k,a,s,0)
    open('micro_%s.trace'%name,'wb').write(out)
def pcs(start,end):  # inclusive start, exclusive end
    return list(range(start,end,2))
t=lambda n,k: syms['t%d_%s'%(n,k)]
# t1: loop body = 5 instrs; 'mov.l @r4,r0' at t1_loop; stride 0
loop('t1',512,pcs(t(1,'loop'),t(1,'end')-0),lambda i:[(t(1,'loop'),1,0x8C100000,4)])
loop('t2',512,pcs(t(2,'loop'),t(2,'end')),lambda i:[(t(2,'loop'),1,0x8C120000+32*i,4)])
loop('t3',512,pcs(t(3,'loop'),t(3,'end')),lambda i:[(t(3,'loop'),1,0x8C200000+4128*i,4)])
loop('t4',512,pcs(t(4,'loop'),t(4,'end')),lambda i:[(t(4,'loop'),2,0x8C160000,4),(t(4,'loop')+2,1,0x8C140000+32*i,4)])
loop('t6',128,pcs(t(6,'loop'),t(6,'end')),lambda i:[(t(6,'loop'),1,0xAC190000,4)])
loop('t7',128,pcs(t(7,'loop'),t(7,'end')),lambda i:[(t(7,'loop')+2*j,2,0x8C170000+4*j,4) for j in range(8)])
loop('t9',512,pcs(t(9,'loop'),t(9,'end')),lambda i:[(t(9,'loop'),1,0x8C180000+32*i,4)])
