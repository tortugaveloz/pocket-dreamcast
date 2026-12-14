/* bu2 benchmark skeleton: kernel is `kernel`, r6 = iterations, r4 = src (256 bytes), r5 = dst (256 bytes); runs forever (the testbench stops after n instructions) */
        .text
        .globl _start
_start:
        mov.l   src_a,r4
        mov.l   dst_a,r5
        mov.l   n_a,r6
        mov     #0,r3
        bra     kernel
        nop
        .align  2
src_a:  .long   srcbuf
dst_a:  .long   dstbuf
n_a:    .long   100000
        .data
        .align  4
srcbuf: .space  256
dstbuf: .space  256
