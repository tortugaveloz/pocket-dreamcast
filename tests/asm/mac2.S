        .text
        .globl _start
_start:
        mov.l   spi,r15
        mov.l   v1,r2
        mov.l   v2,r3
        clrmac
        sts     macl,r4
        sts     mach,r5
        dmuls.l r2,r3
        sts     macl,r6
        sts     mach,r7
        mul.l   r2,r3
        sts     macl,r8
        bra     1f
        nop
        .align  2
v1:     .long   0x00120000
v2:     .long   0x00120000
spi:    .long   stack_top
1:
#include "epilogue.inc"
