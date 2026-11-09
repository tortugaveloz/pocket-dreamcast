/* TBARGS: +irq=400,3,240 */
/* irq2: SLEEP, woken by an interrupt; execution resumes after the SLEEP (SPC = next instruction) */
#include "irq_common.inc"
start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   st_a,r13
        mov.l   vbr_a,r1
        ldc     r1,vbr
        mov.l   sr_open,r1
        ldc     r1,sr                   /* IMASK=0 */
        sleep
after:  mov.l   @r13,r1
        ckI     r1,1,1
        mov.l   @(8,r13),r1
        mov.l   after_a,r2
        cmp/eq  r2,r1
        bt      1f
        fail    2
1:      mov.l   @(4,r13),r1
        LIT32   r2,0x240
        cmp/eq  r2,r1
        bt      2f
        fail    3
2:      pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   stack_top
st_a:   .long   st
vbr_a:  .long   0x00400000
sr_open:   .long 0x40000000
after_a: .long  after
