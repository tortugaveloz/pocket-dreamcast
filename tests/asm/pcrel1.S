/* pcrel1: every form of PC-relative address (the decoder forms them with one adder): MOV.W @(disp,PC) (pc + 4), MOV.L @(disp,PC) and MOVA
 * ((pc & ~3) + 4, at both word alignments), BRA forward and BSR backward over more than 1 KB (12-bit displacement, both signs), BRAF / BSRF
 * (the address of the instruction after the delay slot, and PR).  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        bra     main
        nop
sub:    mov     #1,r5                   /* reached by a BSR backward over about 2 KB */
        rts
        nop
        .space  2100
main:   mov.l   exit_a,r14
        mov.w   wl,r1                   /* sign-extended word literal */
        ck32    r1,0xFFFF8765,1
        mov.l   ll,r2                   /* the same load at both word alignments */
        ck32    r2,0x12345678,2
        nop
        mov.l   ll,r2
        ck32    r2,0x12345678,3
        mova    ll,r0
        mov.l   ll_a,r3
        cmp/eq  r3,r0
        bt      1f
        fail    4
1:      nop
        mova    ll,r0
        cmp/eq  r3,r0
        bt      1f
        fail    5
1:      bsr     sub                     /* backward, displacement about -1050 words */
        nop
        ckI     r5,1,6
        bra     far                     /* forward, displacement about +1050 words */
        nop
        fail    7
        .align  2
exit_a: .long   EXITA
wl:     .word   0x8765
        .align  2
ll:     .long   0x12345678
ll_a:   .long   ll
        .space  2100
far:    mov     #0,r6
        /* BRAF / BSRF: the target is the address of the instruction after the delay slot plus Rn; BSRF sets PR to that address */
        mov.l   kk,r7
b1:     braf    r7
        nop
        fail    8
kk1:    mov.l   kk2,r7
b2:     bsrf    r7
        nop
bk:     sts     pr,r8                   /* PR = b2 + 4 = bk, kept by the RTS of sub2 */
        mov.l   bk_a,r9
        cmp/eq  r9,r8
        bt      1f
        fail    10
1:      pass
sub2:   rts
        nop
        .align  2
kk:     .long   kk1 - b1 - 4
kk2:    .long   sub2 - b2 - 4
bk_a:   .long   bk
