/* TBARGS: +cache */
/* fetchcarry1: a redirect to the last 8-byte window of a 256-byte block (address bits 7:3 all ones): the line after the target carries
 * into bit 8 (sh4_core.sv, the fetch address after a redirect). Each target is followed by straight-line code over the block boundary;
 * the sum of the instructions executed must be exact (a repeated or lost line changes it); three passes, so that the lines hit in the instruction cache from the second on. Taken by BRA (DEC), by JMP (ISS), a delayed
 * and a conditional branch to the next block. Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start: mov.l   exit_a,r14
        mov     #0,r1
        mov     #0,r6
        bra     t0
        nop
        .align  2
exit_a: .long   EXITA
        .balign 256
        .space  0xF8
t0:
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        bra     t1
        nop
        .balign 256
        .space  0xF8
t1:
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        mov.l   lit1,r3
        jmp     @r3
        nop
        .align  2
lit1:    .long   t2
        .balign 256
        .space  0xF8
t2:
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        mov     #0,r0
        cmp/eq  #0,r0
        bt      c2
        nop
        add     #100,r1
c2:     bra     t3
        add     #1,r1
        .balign 256
        .space  0xF8
t3:
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        bra     t4
        nop
        .balign 256
        .space  0xF8
t4:
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        mov.l   lit4,r3
        jmp     @r3
        nop
        .align  2
lit4:    .long   t5
        .balign 256
        .space  0xF8
t5:
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        mov     #0,r0
        cmp/eq  #0,r0
        bt      c5
        nop
        add     #100,r1
c5:     bra     t6
        add     #1,r1
        .balign 256
        .space  0xF8
t6:
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        add     #1,r1
        ckI     r1,86,1
        add     #1,r6
        mov     #3,r0
        cmp/eq  r0,r6
        bt      fin
        mov     #0,r1
        bra     t0
        nop
fin:    mov     #0,r0
        mov.l   r0,@r14
99:     bra     99b
        nop
