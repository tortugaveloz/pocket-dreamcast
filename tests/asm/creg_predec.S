/* TBARGS: +cache */
/* creg_predec: MOV.L Rm,@-Rn into the on-chip register page (QACR1 = FF00003C, QACR0 = FF000038, from Rn = FF000040 as Sonic Adventure sets them up):
 * the address FF000040 + (-4) carries out of its low 16 bits; the region compare of the core must still see the page (the store was once sent to the bus
 * instead of the register).  The values are read back through MOV.L @Rm,Rn.  Exit 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
        .org 0
_start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   qa_a,r1                 ! FF000040
        mov     #0x1c,r0
        mov.l   r0,@-r1                 ! QACR1 = FF00003C
        mov     #0x14,r0
        mov.l   r0,@-r1                 ! QACR0 = FF000038
        nop
        nop
        mov.l   qa0_a,r2
        mov.l   @r2,r3
        mov.l   qa1_a,r2
        mov.l   @r2,r4
        mov     #0x14,r0
        cmp/eq  r0,r3
        bt      1f
        fail    1
1:      mov     #0x1c,r0
        cmp/eq  r0,r4
        bt      2f
        fail    2
2:      pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x4ff000
qa_a:   .long   0xFF000040
qa0_a:  .long   0xFF000038
qa1_a:  .long   0xFF00003C
