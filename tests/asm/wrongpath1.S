/* Instructions on the wrong path of a mispredicted non-delayed branch: a delayed branch right behind a taken
   forward BF (predicted not taken) and its delay slot must not execute; nor a multi-micro-op delay slot (MAC.L, SZ=1 FMOV)
   behind such a branch; and the delay slot of a delayed branch must run all of its micro-ops when the branch redirects. */
#include "sys.inc"
        .macro wp pad, code
        .rept \pad
        nop
        .endr
        mov     #0,r5
        mov     #0,r6
        clrt
        bf      11f              /* taken, forward: predicted not taken */
        bra     wrong              /* wrong path */
        add     #1,r5           /* wrong path delay slot */
11:      nop
        nop
        ckI     r5,0,\code
        /* the same with a long delay slot */
        mova    buf,r0
        mov     r0,r10
        mov     r0,r11
        clrmac
        clrt
        bf      13f
        bra     wrong
        mac.l   @r10+,@r11+     /* wrong path: must not touch MAC, r10, r11 */
13:      sts     macl,r1
        ckI     r1,0,\code+1
        mova    buf,r0
        cmp/eq  r0,r10
        bt      14f
        fail    \code+2
14:
        .endm
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        wp 0, 10
        wp 1, 13
        wp 2, 16
        wp 3, 19
        wp 0, 30
        wp 1, 33
        wp 2, 36
        wp 3, 39
        bra 4f
        nop
4:      /* a delayed branch whose slot is MAC.L: all five micro-ops run, then the target */
        mova    buf,r0
        mov     r0,r10
        mov     r0,r11
        clrmac
        bra     5f
        mac.l   @r10+,@r11+
        fail    4
5:      sts     macl,r1
        ckI     r1,9,5
        mova    buf+4,r0
        cmp/eq  r0,r10
        bt      6f
        fail    6
6:      /* JSR with a MAC.L slot, a BSR whose slot is MAC.L, back to back */
        mova    buf,r0
        mov     r0,r10
        mov     r0,r11
        clrmac
        bsr     sub1
        mac.l   @r10+,@r11+
        sts     macl,r1
        ckI     r1,18,7
        /* a backward BF without slot that is the target of a redirect (it comes straight from the fetch response and is
           predicted in DEC): its fall-through must not run while the loop is taken */
        mov     #4,r1
        mov     #0,r5
7:      dt      r1
        bra     8f
        nop
        .rept   5
        nop
        .endr
8:      bf      7b
        add     #1,r5
        ckI     r5,1,40
        pass
sub1:   rts
        mac.l   @r10+,@r11+
2:      fail    8
wrong:  fail    9
        .align  2
buf:    .long   3, 3, 0, 0
exit_a: .long   EXITA
