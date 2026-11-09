/* Interrupt test skeleton: vector at VBR+0x600 counts interrupts and records INTEVT.
 * The testbench raises the request (TBARGS of the including test). */
#include "sys.inc"
        .text
        .globl _start
        .org 0
_start:
        bra     start
        nop
        .org 0x100
ex_spin: bra     ex_spin                 /* unexpected exception: spin (the run times out = fail) */
        nop
        .org 0x600
irq_h:
        mov.l   st_p2,r0
        mov.l   ev_a,r2
        mov.l   @r2,r3
        mov.l   r3,@(4,r0)              /* INTEVT */
        stc     spc,r3
        mov.l   r3,@(8,r0)              /* SPC */
        stc     sr,r3
        mov.l   r3,@(12,r0)             /* SR in the handler */
        mov.l   @r0,r1
        add     #1,r1
        mov.l   r1,@r0
        rte
        nop
        .align  2
st_p2:  .long   st
ev_a:   .long   0xFF000028
        .org 0x800
        .data
        .align 4
st:     .space  32
        .space  256
stack_top:
        .space  16
        .text
