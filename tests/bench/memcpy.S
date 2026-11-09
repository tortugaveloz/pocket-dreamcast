/* memcpy of N longwords, 2 per iteration, software-pipelined by hand */
#include "bench.inc"
        .text
kernel:
        shlr    r6                      /* N/2 iterations */
1:      mov.l   @r4+,r0
        mov.l   @r4+,r1
        mov.l   r0,@r5
        mov.l   r1,@(4,r5)
        dt      r6
        bf/s    1b
        add     #8,r5
        bra     done
        nop
