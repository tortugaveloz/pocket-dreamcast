#include "inc.S"
        .text
kernel: /* 4 dependent ALU instructions + loop: 8 instr / iteration (incl. dt, bf/s, delay slot nop) */
1:      add     #1,r0
        add     #2,r0
        add     r0,r1
        add     r1,r0
        dt      r6
        bf/s    1b
        nop
