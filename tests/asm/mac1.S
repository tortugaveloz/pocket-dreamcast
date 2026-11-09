        .text
        .globl _start
_start:
        mov.l   spi,r15
        mov.l   pb,r10
        mov.l   pb,r11
        mov     #0x12,r0
        mov.b   r0,@(2,r10)
        clrmac
        mac.l   @r10+,@r11+
        bra     1f
        nop
        .align  2
pb:     .long   buf + 2048
spi:    .long   stack_top
1:
#include "epilogue.inc"
