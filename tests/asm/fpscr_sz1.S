/* TBARGS: +cache */
/* fpscr_sz1: an instruction right behind LDS Rm,FPSCR is decoded with the NEW FPSCR.SZ (FMOV with SZ = 1 is a 64 bit move: two micro-operations, the pointer moves by 8, SZ = 0: by 4).  The interrupt handler of
 * the games sets FPSCR to its own value (SZ = 0) while the interrupted code may have SZ = 1, and pushes the FP registers right behind (found by the JSR attract of the whole-SoC simulation,
 * docs/soc-cpu200.md 4.3: the first push moved the pointer by 8 and left a hole in the frame).  Same for LDS.L @Rm+,FPSCR and FSCHG.  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r15,0x8C700000
        mov.l   sz1_a,r1                /* FPSCR with SZ = 1 */
        mov.l   sz0_a,r2                /* FPSCR with SZ = 0 */
        lds     r1,fpscr
        lds     r2,fpscr
        mov     r15,r4
        fmov.s  fr0,@-r15               /* SZ = 0: pointer - 4 */
        sub     r15,r4
        ckI     r4,4,1
        lds     r2,fpscr
        lds     r1,fpscr
        mov     r15,r4
        fmov    dr0,@-r15               /* SZ = 1: pointer - 8 */
        sub     r15,r4
        ckI     r4,8,2
        /* LDS.L @Rm+,FPSCR */
        mov.l   p1_a,r5
        lds.l   @r5+,fpscr              /* SZ = 0 */
        mov     r15,r4
        fmov.s  fr0,@-r15
        sub     r15,r4
        ckI     r4,4,3
        mov.l   p0_a,r5
        lds.l   @r5+,fpscr              /* SZ = 1 */
        mov     r15,r4
        fmov    dr0,@-r15
        sub     r15,r4
        ckI     r4,8,4
        /* FSCHG */
        fschg                           /* SZ = 0 */
        mov     r15,r4
        fmov.s  fr0,@-r15
        sub     r15,r4
        ckI     r4,4,5
        fschg                           /* SZ = 1 */
        mov     r15,r4
        fmov    dr0,@-r15
        sub     r15,r4
        ckI     r4,8,6
        pass
        .align  2
exit_a: .long   EXITA
sz1_a:  .long   0x00100000
sz0_a:  .long   0x00040000
p1_a:   .long   w0
p0_a:   .long   w1
        .data
        .align  2
w0:     .long   0x00040000
w1:     .long   0x00100000
