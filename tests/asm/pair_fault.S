/* Faulting heads must not commit a younger integer result. The handler
 * observes the still-unmodified register and resumes at the second word. */
#include "sys.inc"
        .text
        .globl _start
_start:
        bra     start
        nop
        .org 0x100
handler:
        mov     r8,r9
        add     #1,r10
        stc     spc,r11
        mov.l   expevt,r0
        mov.l   @r0,r12
        mov     r11,r1
        add     #2,r1
        ldc     r1,spc
        rte
        nop
        .align  2
expevt: .long   0xff000024
        .org 0x200
start:
        LIT32   r14,EXITA
        LIT32   r1,0x00400000
        ldc     r1,vbr
        LIT32   r1,0x40000000
        ldc     r1,sr
        mov.l   ptr,r13
        mov     #0,r10
        mov     #23,r8
        mov     #0,r9
        mov     #5,r5
        mov     #1,r6
        add     r6,r13
        nop
        nop
badread:
        mov.l   @r13,r5
        add     #1,r8
        ckI     r9,23,1
        ckI     r8,24,2
        ckI     r5,5,3
        ckI     r10,1,4
        ck32    r12,0xe0,5
        ck32    r11,badread,6

        mov     #31,r8
        mov     #0,r9
        nop
        nop
badwrite:
        mov.l   r5,@r13
        mov     #-33,r8
        ckI     r9,31,7
        ckI     r8,-33,8
        ckI     r10,2,9
        ck32    r12,0x100,10
        ck32    r11,badwrite,11
        add     #-1,r13
        mov.l   @r13,r6
        ck32    r6,0x12345678,12

        LIT32   r1,0x40008000
        ldc     r1,sr
        mov     #19,r8
        mov     #0,r9
        mov     #43,r4
fd:
        fldi0   fr1
        mov     r4,r8
        ckI     r9,19,13
        ckI     r8,43,14
        ckI     r10,3,15
        ck32    r12,0x800,16
        ck32    r11,fd,17
        pass
        .align  2
ptr:    .long   data
        .data
        .balign 32
data:   .long   0x12345678,0
