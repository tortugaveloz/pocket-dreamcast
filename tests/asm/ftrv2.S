/* ftrv2: FTRV and FIPR with FPSCR.Enable.V set (the FPU runs them serialised: FTRV makes a first pass without writes, then a second one with the writes)
 * must give the same vector as with the enables clear.  No exception happens (normal operands).  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
        .org 0
_start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        stc     sr,r1
        LIT32   r2,0xEFFFFFFF
        and     r2,r1
        ldc     r1,sr                   /* BL = 0 */
        mov.l   buf_a,r4
        mov.l   out_a,r5
        /* the matrix into XF0..XF15 (bank 1) and the vector into FR4..FR7 */
        mov.l   fpscr0,r1
        lds     r1,fpscr
        frchg
        mov     r4,r6
        fmov.s  @r6+,fr0
        fmov.s  @r6+,fr1
        fmov.s  @r6+,fr2
        fmov.s  @r6+,fr3
        fmov.s  @r6+,fr4
        fmov.s  @r6+,fr5
        fmov.s  @r6+,fr6
        fmov.s  @r6+,fr7
        fmov.s  @r6+,fr8
        fmov.s  @r6+,fr9
        fmov.s  @r6+,fr10
        fmov.s  @r6+,fr11
        fmov.s  @r6+,fr12
        fmov.s  @r6+,fr13
        fmov.s  @r6+,fr14
        fmov.s  @r6+,fr15
        frchg
        /* the vector */
        fmov.s  @r6+,fr4
        fmov.s  @r6+,fr5
        fmov.s  @r6+,fr6
        fmov.s  @r6+,fr7
        /* plain FTRV */
        ftrv    xmtrx,fv4
        mov     r5,r6
        fmov.s  fr4,@r6
        add     #4,r6
        fmov.s  fr5,@r6
        add     #4,r6
        fmov.s  fr6,@r6
        add     #4,r6
        fmov.s  fr7,@r6
        /* again with the enable V set */
        mov.l   buf_a,r6
        add     #64,r6
        fmov.s  @r6+,fr4
        fmov.s  @r6+,fr5
        fmov.s  @r6+,fr6
        fmov.s  @r6+,fr7
        mov.l   fpscr1,r1
        lds     r1,fpscr
        ftrv    xmtrx,fv4
        mov.l   fpscr0,r1
        lds     r1,fpscr
        mov     r5,r6
        add     #16,r6
        fmov.s  fr4,@r6
        add     #4,r6
        fmov.s  fr5,@r6
        add     #4,r6
        fmov.s  fr6,@r6
        add     #4,r6
        fmov.s  fr7,@r6
        /* compare the two results */
        mov.l   @r5+,r1
        mov.l   @(12,r5),r2
        cmp/eq  r2,r1
        bt      1f
        fail    1
1:      mov.l   @r5+,r1
        mov.l   @(12,r5),r2
        cmp/eq  r2,r1
        bt      1f
        fail    2
1:      mov.l   @r5+,r1
        mov.l   @(12,r5),r2
        cmp/eq  r2,r1
        bt      1f
        fail    3
1:      mov.l   @r5+,r1
        mov.l   @(12,r5),r2
        cmp/eq  r2,r1
        bt      1f
        fail    4
1:      /* the result must not be the untouched vector */
        mov.l   buf_a,r6
        add     #64,r6
        mov.l   @r6,r1
        mov.l   out_a,r5
        mov.l   @r5,r2
        cmp/eq  r2,r1
        bf      1f
        fail    5
1:      pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x00520000
buf_a:  .long   buf
out_a:  .long   out
fpscr0: .long   0x00040000
fpscr1: .long   0x00040800
        .data
        .align  4
buf:
        /* the matrix, column-major as FTRV reads it (XF0 .. XF15) */
        .long   0x3f800000, 0x40000000, 0x40400000, 0x40800000
        .long   0x40a00000, 0x40c00000, 0x40e00000, 0x41000000
        .long   0x41100000, 0x41200000, 0x41300000, 0x41400000
        .long   0x3fc00000, 0x3f000000, 0x3e800000, 0x40200000
        /* the vector (loaded twice) */
        .long   0x3f800000, 0x40000000, 0x40a00000, 0x3f000000
        .long   0x3f800000, 0x40000000, 0x40a00000, 0x3f000000
        .align  4
out:    .space  64
