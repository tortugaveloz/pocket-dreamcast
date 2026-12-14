#include "inc.S"
        .text
kernel: /* bsr + rts: 2 + (add,rts,slot) + loop = 7 instr/iter incl. delay slots */
1:      bsr     f
        nop
        dt      r6
        bf      1b
        bra     kernel
        nop
f:      add     #1,r0
        rts
        nop
