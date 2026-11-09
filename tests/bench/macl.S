/* dot product with MAC.L */
#include "bench.inc"
        .text
kernel:
        mov     r5,r7
        clrmac
1:      mac.l   @r4+,@r7+
        dt      r6
        bf      1b
        bra     done
        nop
