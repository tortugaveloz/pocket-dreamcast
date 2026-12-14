#include "inc.S"
        .text
kernel: /* independent ALU instructions: 7 instr / iteration */
1:      add     #1,r0
        add     #2,r1
        add     #3,r2
        add     #4,r7
        dt      r6
        bf/s    1b
        nop
