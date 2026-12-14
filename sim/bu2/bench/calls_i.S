#include "inc.S"
        .text
        .balign 8
kernel: /* jsr @r1 + rts, branches in different windows: 9 instr/iter incl. delay slots */
        mov.l   fa,r1
        .balign 8
1:      jsr     @r1
        nop
        nop
        nop
        dt      r6
        bf      1b
        bra     kernel
        nop
        .balign 8
f:      add     #1,r0
        rts
        nop
        .balign 4
fa:     .long   f
