/* slot1: a multi-micro-op instruction (MOV.L @Rm+,Rn: load + pointer update) in the delay slot of BSR / BRA / JSR / RTS / a mispredicted BT/S:
 * both micro-ops must run when the branch redirects the fetch (the first, unpredicted execution). Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        mova    buf,r0
        mov     r0,r1
        mov     #0,r2
        bsr     sub1
        mov.l   @r1+,r2                      /* slot of BSR */
        mova    buf,r0
        add     #4,r0
        cmp/eq  r0,r1
        bt      1f
        fail    1
1:      ckI     r2,3,2
        mova    buf,r0
        mov     r0,r1
        bra     2f
        mov.l   @r1+,r2                      /* slot of BRA */
        fail    3
2:      mova    buf,r0
        add     #4,r0
        cmp/eq  r0,r1
        bt      3f
        fail    4
3:      mova    buf,r0
        mov     r0,r1
        mova    sub2,r0
        jsr     @r0
        mov.l   @r1+,r3                      /* slot of JSR */
        mova    buf,r0
        add     #4,r0
        cmp/eq  r0,r1
        bt      4f
        fail    5
4:      mova    buf,r0
        mov     r0,r1
        mov     #0,r5
        sett
        bt/s    5f                           /* taken */
        mov.l   @r1+,r5                      /* slot of BT/S */
        fail    6
5:      mova    buf,r0
        add     #4,r0
        cmp/eq  r0,r1
        bt      6f
        fail    7
6:      mova    buf,r0
        mov     r0,r1
        clrt
        bt/s    7f                           /* not taken */
        mov.l   @r1+,r5
        mov.l   @r1+,r5
7:      mova    buf,r0
        add     #8,r0
        cmp/eq  r0,r1
        bt      8f
        fail    8
8:      pass
sub1:   rts
        nop
        .align  2
sub2:   rts
        nop
        .align  2
buf:    .long   3, 3, 0, 0
exit_a: .long   EXITA
