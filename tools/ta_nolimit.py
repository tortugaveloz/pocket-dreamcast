#!/usr/bin/env python3
# ta_nolimit.py <capture prefix> <out prefix> [isp_base isp_limit]: a copy of a capture (tb_snap +cap=; the .ta and .vram are links) whose TA_ISP_BASE (0x128)
# and TA_ISP_LIMIT (0x130) move the parameter records to free video memory (default 0x560000 .. 0x68f000, a 1.2 MB hole of the ChuChu captures; look for
# zero pages of the .vram first) and take the pool off (the limits no longer meet in the middle): the picture without any limit, to compare a replay with
# (docs/chuchu.md section 8):  sim/soc/build_frame/Vframe_top <out prefix> +mode=3 +png=<out.vram>
import struct,sys,os
src,dst=sys.argv[1],sys.argv[2]; nb=int(sys.argv[3],0) if len(sys.argv)>3 else 0x560000; nl=int(sys.argv[4],0) if len(sys.argv)>4 else 0x68f000
d=bytearray(open(src+'.regs','rb').read())
n=0
for i in range(0,len(d),8):
    o,v=struct.unpack_from('<II',d,i)
    if o==0x128:
        struct.pack_into('<I',d,i+4,nb); n+=1
    if o==0x130:
        struct.pack_into('<I',d,i+4,nl); n+=1
open(dst+'.regs','wb').write(d)
for e in ('ta','vram'):
    if os.path.lexists(dst+'.'+e): os.remove(dst+'.'+e)
    os.symlink(src+'.'+e,dst+'.'+e)
print('edited',n)
