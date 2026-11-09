/* TBARGS: +nmi +irq=300,0,0 */
/* irq3: NMI is taken even with IMASK=F (SR.BL=0), INTEVT = 0x1C0 */
#include "irq_common.inc"
start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   st_a,r13
        mov.l   vbr_a,r1
        ldc     r1,vbr
        mov.l   sr_masked,r1
        ldc     r1,sr
        mov.l   cnt_a,r2
1:      dt      r2
        bf      1b
        mov.l   @r13,r1
        ckI     r1,1,1
        mov.l   @(4,r13),r1
        LIT32   r2,0x1C0
        cmp/eq  r2,r1
        bt      2f
        fail    2
2:      pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   stack_top
st_a:   .long   st
vbr_a:  .long   0x00400000
sr_masked: .long 0x400000F0
cnt_a:  .long   1000
