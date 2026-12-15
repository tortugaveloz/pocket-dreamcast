/* TBARGS: +cache */
/* sq4: store queue words written with FP commands (FADD, FMUL, FLDI1, FMOV FRm,FRn: the stores of the FPU window 0xE3FCxxxx inside the store queue range) in between: the words must reach
 * the destination unchanged (the FPU commands are not store queue data).  Exit code 0 = pass. */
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
        LIT32   r1,0xE0500200            /* SQ0 -> physical 0x00500200 */
        LIT32   r2,0xE0500220            /* SQ1 */
        fldi1   fr1
        LIT32   r3,0x11111111
        mov.l   r3,@(0,r1)
        fadd    fr1,fr1
        LIT32   r3,0x22222222
        mov.l   r3,@(4,r1)
        fmul    fr1,fr1
        LIT32   r3,0x33333333
        mov.l   r3,@(8,r1)
        fldi0   fr2
        LIT32   r3,0x44444444
        mov.l   r3,@(12,r1)
        fmov    fr1,fr3
        LIT32   r3,0x55555555
        mov.l   r3,@(16,r1)
        fadd    fr2,fr3
        LIT32   r3,0x66666666
        mov.l   r3,@(20,r1)
        fldi1   fr4
        LIT32   r3,0x77777777
        mov.l   r3,@(24,r1)
        fneg    fr4
        LIT32   r3,0x88888888
        mov.l   r3,@(28,r1)
        fabs    fr4
        pref    @r1
        LIT32   r3,0x99999999
        mov.l   r3,@(0,r2)
        fadd    fr1,fr1
        LIT32   r3,0xAAAAAAAA
        mov.l   r3,@(12,r2)
        fmul    fr1,fr1
        LIT32   r3,0xBBBBBBBB
        mov.l   r3,@(28,r2)
        fadd    fr1,fr1
        pref    @r2
        LIT32   r4,0xA0500200
        mov     #16,r5
1:      dt      r5
        bf      1b
        nop
        mov.l   @(0,r4),r5
        ck32    r5,0x11111111,1
        mov.l   @(4,r4),r5
        ck32    r5,0x22222222,2
        mov.l   @(8,r4),r5
        ck32    r5,0x33333333,3
        mov.l   @(12,r4),r5
        ck32    r5,0x44444444,4
        mov.l   @(16,r4),r5
        ck32    r5,0x55555555,5
        mov.l   @(20,r4),r5
        ck32    r5,0x66666666,6
        mov.l   @(24,r4),r5
        ck32    r5,0x77777777,7
        mov.l   @(28,r4),r5
        ck32    r5,0x88888888,8
        mov.l   @(32,r4),r5
        ck32    r5,0x99999999,9
        mov.l   @(44,r4),r5
        ck32    r5,0xAAAAAAAA,10
        mov.l   @(60,r4),r5
        ck32    r5,0xBBBBBBBB,11
        pass
        .align  2
exit_a: .long   EXITA
