/* TBARGS: +cache */
/* icsnoop1: the code that a loop stores BEHIND the loop must be what the CPU runs when it falls out of the loop. The fetch front end runs ahead of a loop whose branch is not yet predicted (the first
 * iterations wait for an uncached load) and fills the instruction line behind the loop with what the RAM holds at that time; the loop then writes the new code there (the Dreamcast boot ROM copies itself to
 * RAM like this and jumps into the copy: docs/soc-cpu200.md 4.1). The SH-4 does not fetch that far, so software does no invalidation: the stores must invalidate the stale line (store snoop in bu2_ifq).
 * Exit 0 = pass, 5 = the old code ran. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        mov.l   tgt_a,r5
        mov.l   newi_a,r4               /* jmp @r13 ; nop */
        mov.l   ubuf_a,r1               /* an uncached word (0): the load is slow */
        mov     #12,r2
        mova    ok,r0
        mov     r0,r13
        bra     loop
        nop
        .align  5
        .space  22
loop:   mov.l   @r1,r3
        add     r3,r2                   /* waits for the load; r3 = 0 */
        mov.l   r4,@r5                  /* the new code behind the loop */
        dt      r2
        bf      loop                    /* the last halfword of the line */
tgt:    mov     #5,r0                   /* the old code: fail 5 */
        mov.l   r0,@r14
1:      bra     1b
        nop
        .align  5
ok:     pass
        .align  2
exit_a: .long   EXITA
tgt_a:  .long   tgt
newi_a: .long   0x00094D2B              /* 4D2B = jmp @r13 ; 0009 = nop */
ubuf_a: .long   ubuf + 0xA0000000
        .data
        .align  2
ubuf:   .long   0
