/* TBARGS: +irq=1800,5,2a0 */
/* Repeated independent pairs across a real interrupt, bank switch and RTE.
 * Losing or duplicating either instruction must change one of the counts. */
#include "irq_common.inc"
start:
        LIT32   r14,EXITA
        mov.l   sp_addr,r15
        mov.l   st_addr,r13
        LIT32   r1,0x00400000
        ldc     r1,vbr
        LIT32   r1,0x40000000
        ldc     r1,sr
        mov.l   iters,r8
        mov     #0,r9
        mov     #0,r10
        mov     #0,r11
        mov     #0,r12
        mov     #0,r4
        mov     #0,r5
        mov     #7,r6
        bra     loop
        nop
        .balign 32
loop:
        cmp/eq  r4,r5
        add     #1,r9
        mov.l   r9,@(16,r13)
        add     #-1,r10
        mov.l   @(16,r13),r11
        add     #2,r4
        cmp/eq  r11,r9
        add     #2,r5
        bf      bad
        mov.l   @(16,r13),r12
        mov     #7,r6
        dt      r8
        bf      loop
        mov.l   @r13,r1
        ckI     r1,1,1
        ck32    r9,1024,2
        ck32    r10,-1024,3
        ck32    r11,1024,4
        ck32    r12,1024,5
        ck32    r4,2048,6
        ck32    r5,2048,7
        ckI     r6,7,8
        mov.l   @(4,r13),r1
        ck32    r1,0x2a0,9
        pass
bad:    fail    10
        .align  2
sp_addr: .long stack_top
st_addr: .long st
iters:   .long 1024
