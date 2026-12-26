/* A trap following a cache miss must see the replayed load and ADD.
 * The trap itself must happen once with the following halfword as SPC. */
/* TBARGS: +cache +bgap=4 */
#include "sys.inc"
        .text
        .globl _start
_start:
        bra     start
        nop
        .org 0x100
handler:
        mov     r8,r11
        mov     r9,r12
        stc     spc,r13
        add     #1,r10
        rte
        nop

        .org 0x200
start:
        LIT32   r14,EXITA
        LIT32   r1,0x00400000
        ldc     r1,vbr
        LIT32   r1,0x40000000
        ldc     r1,sr
        mov.l   ptr,r13
        mov     #0,r10
        mov     #41,r8
        mov     #-1,r9
        mov     #0,r3
        mov     #0,r11
        mov     #0,r12
        /* Keep the load, ADD and trap in one fetch window. The earlier
         * dependent ADD lets the instruction queue fill. */
        .align  3
        add     #1,r3
        add     #1,r3
        mov.l   ptr,r1
        add     r3,r1
        nop
retry:
        mov.l   @r13,r9
        add     #1,r8
        trapa   #0x23
after:
        ck32    r12,0x12345678,1
        ck32    r9,0x12345678,2
        ckI     r10,1,3
        ckI     r11,42,4
        ck32    r13,after,5
        pass
        .align  2
ptr:    .long   data
        .data
        .balign 32
data:   .long   0x12345678,0
