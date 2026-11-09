/* FP latency/throughput kernel: N iterations of the instruction(s) below, FPSCR = DN, round to zero */
#ifndef N
#define N 400
#endif
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        mov.l   src_a,r4
        mov.l   dst_a,r5
        mov.l   n_a,r6
        mov.l   one,r1
        lds     r1,fpul
        fsts    fpul,fr1
        fsts    fpul,fr2
        fsts    fpul,fr0
        fldi1   fr4
        fldi1   fr5
        fldi1   fr6
        fldi1   fr7
        fldi1   fr8
        fldi1   fr9
        fldi1   fr10
        fldi1   fr11
        mov.l   fpscr_a,r1
        lds     r1,fpscr
1:
        fmov.s @r4+,fr2
        fmov.s fr2,@r5
        add #4,r5
        dt      r6
        bf      1b
        mov     #0,r0
        mov.l   r0,@r14
2:      bra     2b
        nop
        .align  2
exit_a: .long   0x1FFF0000
src_a:  .long   srcbuf
dst_a:  .long   dstbuf
n_a:    .long   N
one:    .long   0x3F800001
fpscr_a: .long  0x00040001
        .data
        .align  4
srcbuf: .space  16384
dstbuf: .space  16384
