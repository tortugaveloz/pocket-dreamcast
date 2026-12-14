#include "inc.S"
        .text
kernel: /* copies 16 words (64 B) repeatedly: cache-resident; per iteration (2 words): 7 instr */
outer:  mov.l   src_a2,r4
        mov.l   dst_a2,r5
        mov     #8,r2
1:      mov.l   @r4+,r0
        mov.l   @r4+,r1
        mov.l   r0,@r5
        mov.l   r1,@(4,r5)
        dt      r2
        bf/s    1b
        add     #8,r5
        bra     outer
        nop
        .align 2
src_a2: .long   srcbuf
dst_a2: .long   dstbuf
