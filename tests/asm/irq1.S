/* TBARGS: +irq=300,5,2A0 */
/* irq1: a level-5 interrupt (code 0x2A0) pending from cycle 300 is held off by IMASK=F and taken after IMASK=4 */
#include "irq_common.inc"
start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   st_a,r13
        mov.l   vbr_a,r1
        ldc     r1,vbr
        mov.l   sr_masked,r1
        ldc     r1,sr                   /* MD RB, BL=0, IMASK=F */
        mov.l   cnt_a,r2
1:      dt      r2
        bf      1b                      /* long enough for the request to appear */
        mov.l   @r13,r1
        ckI     r1,0,1                  /* not taken while masked */
        mov.l   sr_eq,r1
        ldc     r1,sr                   /* IMASK=5: a level-5 request is not above it */
        mov     #20,r2
6:      dt      r2
        bf      6b
        mov.l   @r13,r1
        ckI     r1,0,6
        mov.l   sr_open,r1
        ldc     r1,sr                   /* IMASK=4 < 5 */
        mov     #20,r2
2:      dt      r2
        bf      2b
        mov.l   @r13,r1
        ckI     r1,1,2                  /* taken exactly once */
        mov.l   @(4,r13),r1
        LIT32   r2,0x2A0
        cmp/eq  r2,r1
        bt      3f
        fail    3
3:      mov.l   @(12,r13),r1            /* SR in the handler: MD RB BL set, IMASK still 4 */
        LIT32   r2,0x70000040
        and     #0,r0
        cmp/eq  r2,r1
        bt      4f
        fail    4
4:      stc     sr,r1                   /* RTE restored BL=0 */
        LIT32   r2,0x10000000
        tst     r2,r1
        bt      5f
        fail    5
5:      pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   stack_top
st_a:   .long   st
vbr_a:  .long   0x00400000
sr_masked: .long 0x400000F0
sr_open:   .long 0x40000040
sr_eq:     .long 0x40000050
cnt_a:  .long   1000
