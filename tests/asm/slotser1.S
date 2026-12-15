/* TBARGS: +cache */
/* slotser1: a serializing instruction (FSCHG) in the delay slot of RTS (`rts; fschg`, the end of Sega's / KallistiOS's FP copy functions): the call must return to the caller exactly once and SZ must be
 * toggled exactly once.  KNOWN FAILURE of the 200 MHz core (docs/soc-cpu200.md 4.2): the serialization refetches at the branch pc + 2 = the slot again, the slot runs twice, then the code behind the RTS is
 * executed (JSR attract runs into data).  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r15,0x8C700000
        mov     #0,r8
        bsr     fn
        nop
        add     #1,r8                    /* the return lands here, once */
        mov     #2,r0
        cmp/eq  r0,r8
        bt      2f
        fail    1
2:      sts     fpscr,r1
        mov     #1,r0
        shll16  r0
        shll2   r0
        shll2   r0
        and     r0,r1
        tst     r1,r1                    /* SZ (bit 20) must be set: toggled once */
        bf      3f
        fail    2
3:      pass
fn:     mov     #1,r8
        rts
        fschg
        mov     #99,r8                   /* data behind the RTS slot: must never run */
        fail    3
        .align  2
exit_a: .long   EXITA
