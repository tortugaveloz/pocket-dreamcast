        .text
        .globl _start
_start:
        mov     #0,r0
        mov.l   spi,r15
        mov.l   pb,r10
        mov.l   pb,r11
        mov.l   v1,r2
        mov.l   r2,@r10
        mov.l   r2,@(4,r10)
        clrmac
        mac.l   @r10+,@r11+
        sts     macl,r4
        sts     mach,r5
        mac.l   @r10+,@r11+
        sts     macl,r6
        sts     mach,r7
        bra     1f
        nop
        .align  2
v1:     .long   0x00120003
pb:     .long   buf + 2048
spi:    .long   stack_top
1:
#include "epilogue.inc"
