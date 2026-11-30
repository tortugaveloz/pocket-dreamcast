import sys, numpy as np
d=np.fromfile(sys.argv[1],dtype=np.uint32).reshape(-1,2)
a=int(sys.argv[2]); n=int(sys.argv[3])
cmd={7:'NOP',3:'ACT',5:'RD ',4:'WR ',2:'PRE',1:'REF',0:'MRS'}
print('cyc    pc       ret hold miss dreq ireq rdy vld last wreq wrdy full wfn | ramrd rdy ramwr rdy | sdram')
for i in range(a,a+n):
    pc,f=d[i]
    b=lambda k:(f>>k)&1
    print('%-6d %08x  %d   %d    %d    %d    %d    %d   %d   %d    %d    %d    %d   %2d  |  %d    %d    %d    %d  | %s'%(i,pc,f&3,b(2),b(3),b(4),b(5),b(6),b(7),b(8),b(9),b(10),b(11),(f>>12)&15,b(19),b(20),b(21),b(22),cmd[(f>>16)&7]))
