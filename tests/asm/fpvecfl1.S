/* fpvecfl1: FLOAT / FTRC (and FADD) issued right behind a running FIPR / FTRV must not disturb the vector operation (with FIPR_SER = 1 the steps run on the
 * FMA unit, whose operation selects must follow the instruction that issues, not the one waiting in the issue stage).  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
        .org 0
_start:
        bra     start
        nop
        .org 0x400
start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        LIT32   r1,0x00040000
        lds     r1,fpscr                /* PR = 0, DN = 1, FR = 0 */
        mov.l   mat_a,r2
        frchg                           /* the matrix: XF0..XF15 = 1..16 (row-major as stored) */
        fmov.s  @r2+,fr0
        fmov.s  @r2+,fr1
        fmov.s  @r2+,fr2
        fmov.s  @r2+,fr3
        fmov.s  @r2+,fr4
        fmov.s  @r2+,fr5
        fmov.s  @r2+,fr6
        fmov.s  @r2+,fr7
        fmov.s  @r2+,fr8
        fmov.s  @r2+,fr9
        fmov.s  @r2+,fr10
        fmov.s  @r2+,fr11
        fmov.s  @r2+,fr12
        fmov.s  @r2+,fr13
        fmov.s  @r2+,fr14
        fmov.s  @r2+,fr15
        frchg
        mov.l   vec_a,r2
        fmov.s  @r2+,fr8                /* fv8 = 1 2 3 4 */
        fmov.s  @r2+,fr9
        fmov.s  @r2+,fr10
        fmov.s  @r2+,fr11
        fmov.s  @r2+,fr12               /* fv12 = 1 1 1 1 */
        fmov.s  @r2+,fr13
        fmov.s  @r2+,fr14
        fmov.s  @r2+,fr15
        LIT32   r1,0x40A00000
        lds     r1,fpul
        fsts    fpul,fr5                /* 5.0 */
        /* 1: fipr then ftrc */
        fipr    fv8,fv12                /* fr15 = 1 + 2 + 3 + 4 = 10.0 */
        ftrc    fr5,fpul
        float   fpul,fr1
        flds    fr15,fpul
        sts     fpul,r1
        ck32    r1,0x41200000,1
        sts     fpul,r1
        /* 2: fipr then float */
        fldi1   fr15
        mov     #7,r3
        lds     r3,fpul
        fipr    fv8,fv12
        float   fpul,fr2
        flds    fr15,fpul
        sts     fpul,r1
        ck32    r1,0x41200000,2
        flds    fr2,fpul
        sts     fpul,r1
        ck32    r1,0x40E00000,3         /* 7.0 */
        /* 3: ftrv then ftrc */
        fldi1   fr4
        fldi1   fr5
        fldi1   fr6
        fldi1   fr7
        ftrv    xmtrx,fv4              /* fv4 = M * (1 1 1 1): each row sum */
        ftrc    fr9,fpul
        float   fpul,fr0
        fadd    fr1,fr2
        flds    fr4,fpul
        sts     fpul,r1
        ck32    r1,0x41E00000,4        /* 1 + 5 + 9 + 13 = 28.0 */
        flds    fr7,fpul
        sts     fpul,r1
        ck32    r1,0x42200000,5        /* 4 + 8 + 12 + 16 = 40.0 */
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   stack_top
mat_a:  .long   mat
vec_a:  .long   vec
        .data
        .align 4
mat:    .float  1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
vec:    .float  1,2,3,4,1,1,1,1
        .space  256
stack_top:
        .space  16
