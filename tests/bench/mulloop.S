/* integer multiply-accumulate loop: acc += a[i] * b[i] using MUL.L and STS MACL */
#include "bench.inc"
        .text
kernel:
        mov     r5,r7
1:      mov.l   @r4+,r0
        mov.l   @r7+,r1
        mul.l   r0,r1
        sts     macl,r2
        add     r2,r3
        dt      r6
        bf      1b
        bra     done
        nop
