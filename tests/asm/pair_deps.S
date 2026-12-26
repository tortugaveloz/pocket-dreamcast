/* Two-instruction issue. Check the visible values on either side of a pair,
 * including cold line fills, dependencies and bank changes. Also runs scalar. */
#include "sys.inc"
        .text
        .globl _start
_start:
        LIT32   r14,EXITA
        mov.l   data_addr,r8
        mov     #0,r9
        mov     #0,r10
        mov     #12,r11
        mov     #23,r12
        mov     #0,r13
        bra     loop
        nop
        .balign 32
loop:
        mov.l   @r8,r4
        add     #1,r9                    /* replay of the load may add only once */
        mov.l   @(4,r8),r3
        mov     r4,r5                    /* previous load must reach lane two */
        mov.l   @(4,r8),r6
        add     #-3,r6                   /* RAW and WAW on the head */
        mov.l   @r8,r7
        mov     r7,r2                    /* RAW on the head */
        mov.l   @r8,r7
        mov     #-1,r7                   /* WAW on the head */
        mov.l   r12,@(8,r8)
        add     #1,r12                   /* store uses the old value */
        mov.l   @(8,r8),r1
        mov     #17,r0
        add     #1,r1
        cmp/eq  r12,r1
        add     #2,r10
        bf      bad
        cmp/eq  r4,r5
        mov     r10,r13
        bf      bad
        cmp/eq  r4,r2
        mov     #-128,r1
        bf      bad
        cmp/eq  r10,r13
        mov     r13,r0
        bf      bad
        dt      r11
        bf/s    loop
        add     #1,r13                  /* only this instruction is the delay slot */
        bra     check
        nop
bad:    fail    1
check:
        ckI     r9,12,2
        ckI     r10,24,3
        ckI     r13,25,4
        ckI     r12,35,5
        ckI     r3,50,6
        ckI     r6,47,7
        ckI     r7,-1,8
        ckI     r1,-128,9
        ckI     r5,31,10
        ckI     r2,31,11

        /* SR.RB selects an independent bank for r0 through r7. */
        stc     sr,r9
        LIT32   r10,0x20000000
        xor     r9,r10
        mov     #37,r6
        ldc     r10,sr
        mov     #11,r6
        mov.l   @r8,r5
        add     #-2,r6
        mov     r6,r11
        ldc     r9,sr
        ckI     r11,9,12
        ckI     r6,37,13

        /* Exercise the extra integer operand alongside R0-indexed FMOV. */
        LIT32   r2,0x00040000
        lds     r2,fpscr
        mov     #12,r0
        mov     #5,r1
        fmov.s  @(r0,r8),fr0
        add     #3,r1
        fmov.s  fr0,@(r0,r8)
        mov     r1,r3
        flds    fr0,fpul
        sts     fpul,r4
        ck32    r4,0x40200000,14
        ckI     r3,8,15
        pass
        .align 2
data_addr: .long data
        .data
        .balign 32
data:   .long 31,50,0,0x40200000
