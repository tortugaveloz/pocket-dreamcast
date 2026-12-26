/* TBARGS: +cache +bgap=4 */
/* A store into the queue whose burst just started replays. The following
 * FNEG must execute once. A second negation would restore +1.0.
 * Keep the three instructions in one fetch group and warm the I-cache. */
#include "sys.inc"
        .text
        .globl _start
_start:
        LIT32   r14,EXITA
        LIT32   r1,0xe0500200
        LIT32   r2,0xff000038
        LIT32   r3,0xbf800000
        mov     #0,r0
        mov.l   r0,@r2          /* QACR0, burst to scratch RAM */
        mov     #4,r5
        .align  5
loop:
        fldi1   fr1
        nop
        nop
        nop
        pref    @r1
        mov.l   r0,@r1
        fneg    fr1
        flds    fr1,fpul
        sts     fpul,r4
        cmp/eq  r3,r4
        bf      bad
        dt      r5
        bf      loop
        pass
bad:
        fail    1
