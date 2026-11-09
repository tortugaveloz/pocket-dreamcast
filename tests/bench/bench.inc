/* Benchmark skeleton: the kernel is `kernel` (N iterations in r6); exit by storing to 0x1FFF0000.
 * N is -DN=<iterations>. Data buffers are in .data (src 16 KiB, dst 16 KiB). */
#ifndef N
#define N 1000
#endif
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        mov.l   src_a,r4
        mov.l   dst_a,r5
        mov.l   n_a,r6
        mov     #0,r3
        bra     kernel
        nop
        .align  2
exit_a: .long   0x1FFF0000
src_a:  .long   srcbuf
dst_a:  .long   dstbuf
n_a:    .long   N
done:
        mov     #0,r0
        mov.l   r0,@r14
1:      bra     1b
        nop
        .data
        .align  4
srcbuf: .space  16384
dstbuf: .space  16384
