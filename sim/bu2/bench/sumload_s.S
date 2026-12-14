#include "inc.S"
        .text
kernel: /* sums 32 words repeatedly (load, add): 5 instr / iteration (mov.l @r4+, add, dt, bf/s, slot=nop) */
outer:  mov.l   src_a2,r4
        mov     #32,r2
1:      mov.l   @r4+,r0
        add     r0,r1
        dt      r2
        bf/s    1b
        nop
        bra     outer
        nop
        .align 2
src_a2: .long   srcbuf
