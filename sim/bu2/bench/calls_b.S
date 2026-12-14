#include "inc.S"
        .text
        .balign 8
kernel: /* bsr + rts with the branches in different 8-byte windows (the branch target buffer has one entry per window): 9 instr/iter incl. delay slots */
1:      bsr     f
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
