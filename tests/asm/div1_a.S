        .text
        .globl _start
_start:
        mov.l   spi,r15
        mov.l   c5,r5
        mov.l   c14,r14
        mov.l   c1,r1
        mov     #0,r0
        rotr    r1
        movt    r6
        div1    r14,r5
        movt    r7
        bra     1f
        nop
        .align  2
c5:     .long   0xaf327686
c14:    .long   0x12345678
c1:     .long   0xa8ff8829
spi:    .long   stack_top
1:
#include "epilogue.inc"
