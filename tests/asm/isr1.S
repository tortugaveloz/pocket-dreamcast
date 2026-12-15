/* TBARGS: +cache */
/* isr1: the register save / restore of a game's interrupt handler (Sega's): STC.L SR, STS.L FPUL / FPSCR, LDS FPSCR, 2 x 16 FMOV FRn,@-R15 around FRCHG, and back (FMOV @R15+, LDS.L @R15+,FPSCR / FPUL, LDC.L @R15+,SR):
 * SR, FPUL, FPSCR and the stack pointer must come back unchanged.  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r15,0x8C700000
        LIT32   r1,0x70000000        /* SR as after an exception: MD RB BL, IMASK 0 */
        ldc     r1,sr
        LIT32   r1,0x12345678
        lds     r1,fpul
        mov     r15,r4                 /* touch the stack lines first: the pushes then hit the data cache */
        mov     #32,r5
9:      add     #-4,r4
        mov.l   @r4,r6
        dt      r5
        bf      9b
        mov     r15,r9
        stc     sr,r8
        stc.l   sr,@-r15
        sts.l   fpul,@-r15
        sts.l   fpscr,@-r15
        mov     #4,r0
        shll16  r0
        lds     r0,fpscr
        xor     r0,r0
        lds     r0,fpul
        fmov.s  fr15,@-r15
        fmov.s  fr14,@-r15
        fmov.s  fr13,@-r15
        fmov.s  fr12,@-r15
        fmov.s  fr11,@-r15
        fmov.s  fr10,@-r15
        fmov.s  fr9,@-r15
        fmov.s  fr8,@-r15
        fmov.s  fr7,@-r15
        fmov.s  fr6,@-r15
        fmov.s  fr5,@-r15
        fmov.s  fr4,@-r15
        fmov.s  fr3,@-r15
        fmov.s  fr2,@-r15
        fmov.s  fr1,@-r15
        fmov.s  fr0,@-r15
        frchg
        fmov.s  fr15,@-r15
        fmov.s  fr14,@-r15
        fmov.s  fr13,@-r15
        fmov.s  fr12,@-r15
        fmov.s  fr11,@-r15
        fmov.s  fr10,@-r15
        fmov.s  fr9,@-r15
        fmov.s  fr8,@-r15
        fmov.s  fr7,@-r15
        fmov.s  fr6,@-r15
        fmov.s  fr5,@-r15
        fmov.s  fr4,@-r15
        fmov.s  fr3,@-r15
        fmov.s  fr2,@-r15
        fmov.s  fr1,@-r15
        fmov.s  fr0,@-r15
        frchg
        /* the epilogue */
        frchg
        fmov.s  @r15+,fr0
        fmov.s  @r15+,fr1
        fmov.s  @r15+,fr2
        fmov.s  @r15+,fr3
        fmov.s  @r15+,fr4
        fmov.s  @r15+,fr5
        fmov.s  @r15+,fr6
        fmov.s  @r15+,fr7
        fmov.s  @r15+,fr8
        fmov.s  @r15+,fr9
        fmov.s  @r15+,fr10
        fmov.s  @r15+,fr11
        fmov.s  @r15+,fr12
        fmov.s  @r15+,fr13
        fmov.s  @r15+,fr14
        fmov.s  @r15+,fr15
        frchg
        fmov.s  @r15+,fr0
        fmov.s  @r15+,fr1
        fmov.s  @r15+,fr2
        fmov.s  @r15+,fr3
        fmov.s  @r15+,fr4
        fmov.s  @r15+,fr5
        fmov.s  @r15+,fr6
        fmov.s  @r15+,fr7
        fmov.s  @r15+,fr8
        fmov.s  @r15+,fr9
        fmov.s  @r15+,fr10
        fmov.s  @r15+,fr11
        fmov.s  @r15+,fr12
        fmov.s  @r15+,fr13
        fmov.s  @r15+,fr14
        fmov.s  @r15+,fr15
        lds.l   @r15+,fpscr
        lds.l   @r15+,fpul
        ldc.l   @r15+,sr
        stc     sr,r2
        cmp/eq  r2,r8
        bt      4f
        fail    1
4:
        cmp/eq  r9,r15
        bt      1f
        fail    2
1:      sts     fpul,r3
        ck32    r3,0x12345678,3
        pass
        .align  2
exit_a: .long   EXITA
