/* call/return and branches: N calls of a small leaf function with a conditional */
#include "bench.inc"
        .text
kernel:
        mov.l   f_a,r8
1:      jsr     @r8
        add     #1,r3
        dt      r6
        bf      1b
        bra     done
        nop
        .align  2
f_a:    .long   leaf
leaf:   cmp/pl  r3
        bf      2f
        add     #2,r2
2:      rts
        nop
