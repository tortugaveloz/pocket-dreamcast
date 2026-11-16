/* SHAD / SHLD's shift amount (Rm) produced just before: by a load, an ALU result, a post-increment load, at every distance
   from 0 to 3 instructions (the hazard on the amount is tested when the second micro-op issues, on EX's and MEM's destinations). */
#include "sys.inc"
        .macro shcase pad, code
        mov     #0x10,r3
        mov.l   bufa,r10
        mov.l   @r10,r2          /* amount 3 (a load) */
        .rept   \pad
        nop
        .endr
        shld    r2,r3
        ck32    r3,0x80,\code
        mov     #0x10,r3
        mov     #1,r1
        add     r1,r1
        mov     r1,r2            /* amount 2 (ALU results) */
        .rept   \pad
        nop
        .endr
        shad    r2,r3
        ckI     r3,0x40,\code+1
        mov     #-32,r3
        mov.l   @(4,r10),r2      /* amount -2: to the right, the sign fills for SHAD */
        .rept   \pad
        nop
        .endr
        shad    r2,r3
        ckI     r3,-8,\code+2
        mov     #-32,r3
        mov.l   @(4,r10),r2
        .rept   \pad
        nop
        .endr
        shld    r2,r3
        mov     #-32,r0
        mov     r3,r4
        mov.l   @(8,r10),r5      /* 0x3FFFFFF8: (-32 >> 2 logical) */
        cmp/eq  r5,r4
        bt      .LLd\@
        fail    \code+3
.LLd\@:
        mov.l   @r10+,r2         /* post-increment load, then SHLD on it at once */
        mov     #1,r3
        .rept   \pad
        nop
        .endr
        shld    r2,r3
        ckI     r3,8,\code+4
        .endm
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        shcase  0, 10
        shcase  1, 20
        shcase  2, 30
        shcase  3, 40
        pass
        .align  2
exit_a: .long   EXITA
bufa:   .long   buf
        .data
        .align  2
buf:    .long   3, -2, 0x3FFFFFF8, 0
