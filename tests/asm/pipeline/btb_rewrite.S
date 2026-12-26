/* A branch in uncached P2 memory changes its target and loses its delay
 * slot. A prior taken prediction must not override the new instruction. */
/* TBARGS: +cache +bgap=4 +ilat=3 +dwait=20 */
#include "sys.inc"
        .text
        .globl _start
_start:
        LIT32   r14,EXITA
        LIT32   r8,routine+0xa0000000
        LIT32   r9,site+0xa0000000
        mov     #8,r10
again:  jsr     @r8
        nop
        ckI     r7,1,11
        dt      r10
        bf      again

        /* BT new_result, displacement (new_result - site - 4) / 2.
         * Check that the write has reached memory before calling again. */
        LIT32   r4,0xffff890a
        mov.w   r4,@r9
        mov.w   @r9,r5
        cmp/eq  r4,r5
        bt      saved
        fail    12
saved:
        mov     #0,r6
        sett
        jsr     @r8
        nop
        ckI     r7,2,14
        ckI     r6,0,15
        pass

        /* Last halfword of an 8 KiB region, slot in the next fetch. */
        .org    0x1fe0
routine:
        .rept   15
        nop
        .endr
site:   bra     old_result
        add     #1,r6
        mov     #3,r7
        rts
        nop
        nop
old_result:
        mov     #1,r7
        rts
        nop
        nop
        nop
        nop
new_result:
        mov     #2,r7
        rts
        nop
