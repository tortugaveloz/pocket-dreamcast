/* sum of N longwords: a loop of independent loads feeding an add chain */
#include "bench.inc"
        .text
kernel:
        shlr    r6
1:      mov.l   @r4+,r0
        mov.l   @r4+,r1
        add     r0,r3
        add     r1,r3
        dt      r6
        bf      1b
        bra     done
        nop
