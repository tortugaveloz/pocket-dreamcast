/* TBARGS: +cache */
/* sq2: store queues used back to back as KallistiOS sq_cpy does: PREF SQ0 and PREF SQ1 in consecutive instructions, and a store
 * into SQ0 right behind its PREF (the burst must carry the data before that store); then a second PREF of SQ0 to another
 * destination.  The destinations are read back through P2. Exit code 0 = pass. */
#include "sys.inc"
#define QACR0_A 0xFF000038
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r8,QACR0_A
        mov     #0,r0
        mov.l   r0,@r8
        mov.l   r0,@(4,r8)
        LIT32   r1,0xE0500200
        LIT32   r2,0xE0500220
        LIT32   r9,0xE0500240
        mov     #16,r0
        mov.l   r0,@(0,r1)
        mov     #17,r0
        mov.l   r0,@(4,r1)
        mov     #18,r0
        mov.l   r0,@(8,r1)
        mov     #19,r0
        mov.l   r0,@(12,r1)
        mov     #20,r0
        mov.l   r0,@(16,r1)
        mov     #21,r0
        mov.l   r0,@(20,r1)
        mov     #22,r0
        mov.l   r0,@(24,r1)
        mov     #23,r0
        mov.l   r0,@(28,r1)
        mov     #32,r0
        mov.l   r0,@(0,r2)
        mov     #33,r0
        mov.l   r0,@(4,r2)
        mov     #34,r0
        mov.l   r0,@(8,r2)
        mov     #35,r0
        mov.l   r0,@(12,r2)
        mov     #36,r0
        mov.l   r0,@(16,r2)
        mov     #37,r0
        mov.l   r0,@(20,r2)
        mov     #38,r0
        mov.l   r0,@(24,r2)
        mov     #39,r0
        mov.l   r0,@(28,r2)
        mov     #0x55,r3
        pref    @r1
        pref    @r2
        mov.l   r3,@r1
        pref    @r9
        /* read back */
        LIT32   r4,0xA0500200
        mov.l   @(0,r4),r5
        ckI     r5,16,1
        mov.l   @(4,r4),r5
        ckI     r5,17,2
        mov.l   @(8,r4),r5
        ckI     r5,18,3
        mov.l   @(12,r4),r5
        ckI     r5,19,4
        mov.l   @(16,r4),r5
        ckI     r5,20,5
        mov.l   @(20,r4),r5
        ckI     r5,21,6
        mov.l   @(24,r4),r5
        ckI     r5,22,7
        mov.l   @(28,r4),r5
        ckI     r5,23,8
        mov.l   @(32,r4),r5
        ckI     r5,32,9
        mov.l   @(36,r4),r5
        ckI     r5,33,10
        mov.l   @(40,r4),r5
        ckI     r5,34,11
        mov.l   @(44,r4),r5
        ckI     r5,35,12
        mov.l   @(48,r4),r5
        ckI     r5,36,13
        mov.l   @(52,r4),r5
        ckI     r5,37,14
        mov.l   @(56,r4),r5
        ckI     r5,38,15
        mov.l   @(60,r4),r5
        ckI     r5,39,16
        LIT32   r6,0xA0500240
        mov.l   @(0,r6),r5
        ckI     r5,85,17
        mov.l   @(4,r6),r5
        ckI     r5,17,18
        mov.l   @(8,r6),r5
        ckI     r5,18,19
        mov.l   @(12,r6),r5
        ckI     r5,19,20
        mov.l   @(16,r6),r5
        ckI     r5,20,21
        mov.l   @(20,r6),r5
        ckI     r5,21,22
        mov.l   @(24,r6),r5
        ckI     r5,22,23
        mov.l   @(28,r6),r5
        ckI     r5,23,24
        pass
        .align  2
exit_a: .long   EXITA
