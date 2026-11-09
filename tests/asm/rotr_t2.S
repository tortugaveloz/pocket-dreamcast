        .text
        .globl _start
_start:
        mov.l   spi,r15
        mov     #0,r0
        mov     #3,r1
        rotr    r1
        movt    r2
        mov     #3,r1
        rotr    r1
        movt    r3
        mov     #7,r1
        rotr    r1
        movt    r4
        mov     #1,r1
        rotr    r1
        movt    r5
        mov     #5,r1
        rotl    r1
        movt    r6
        mov     #-1,r1
        rotl    r1
        movt    r7
        bra     1f
        nop
        .align  2
spi:    .long   stack_top
1:
#include "epilogue.inc"
