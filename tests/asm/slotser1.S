/* TBARGS: +cache */
/* slotser1: a serializing instruction (FSCHG, FRCHG: the FPSCR write squashes the instructions behind it and refetches them) in a DELAY SLOT (`rts; fschg` ends Sega's / KallistiOS's FP copy functions):
 * the refetch behind the slot must go where the branch goes (found by the JSR attract of the whole-SoC simulation, docs/soc-cpu200.md 4.2: it went to branch pc + 2 = the slot again, so FSCHG ran twice and the code
 * behind the RTS (here: fail) ran).  Every case: the branch lands exactly once and the FPSCR bit toggles exactly once (SZ = bit 20 for FSCHG, FR = bit 21 for FRCHG).
 *   1  six calls of `rts; fschg` (the first ones unpredicted, the following ones predicted by the return address stack): SZ must be back at 0
 *   2  one more call: SZ must be 1, the return landed once
 *   3  bra with FSCHG in the slot, jmp @Rn with FRCHG in the slot, bsr with FSCHG in the slot, jsr with FRCHG
 *   4  bt/s taken, bt/s not taken, bf/s taken, bf/s not taken, each with FSCHG / FRCHG in the slot (first run and repeated: predicted)
 * Exit code 0 = pass. */
#include "sys.inc"
        .macro  ckbit mask, set, n          /* FPSCR & mask must be (set ? mask : 0) */
        sts     fpscr,r1
        mov.l   \mask,r2
        and     r2,r1
        .if \set
        cmp/eq  r2,r1
        bt      .LLd\@
        fail    \n
        .else
        tst     r1,r1
        bt      .LLd\@
        fail    \n
        .endif
.LLd\@:
        .endm
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r15,0x8C700000
        mov     #0,r8
        mov     #6,r9
1:      bsr     fn
        nop
        add     #1,r8                    /* the return lands here, once per call */
        dt      r9
        bf      1b
        ckI     r8,6,1
        ckbit   szm_a,0,2                /* six toggles: SZ is 0 again */
        bsr     fn
        nop
        ckbit   szm_a,1,3                /* seven: SZ = 1 */
        fschg                            /* SZ back to 0 */
        /* 3: unconditional branches */
        mov     #0,r8
        bra     L3a
        fschg                            /* SZ = 1 */
        fail    4
L3a:    ckbit   szm_a,1,5
        mova    L3b,r0
        mov     r0,r1
        jmp     @r1
        frchg                            /* FR = 1 */
        fail    6
        .align  2
L3b:    ckbit   frm_a,1,7
        bsr     L3c
        fschg                            /* SZ = 0 */
        fail    8
L3c:    ckbit   szm_a,0,9
        mova    L3d,r0
        sts     pr,r13
        jsr     @r0
        frchg                            /* FR = 0 */
        fail    10
        .align  2
L3d:    ckbit   frm_a,0,11
        /* 4: conditional delayed branches, three runs each (the prediction changes) */
        mov     #3,r9
4:      mov     #1,r0
        tst     r0,r0                    /* T = 0 */
        bf/s    L4a                      /* taken */
        fschg                            /* SZ = 1 */
        fail    12
L4a:    ckbit   szm_a,1,13
        bt/s    L4b                      /* not taken */
        fschg                            /* SZ = 0 */
        nop
L4b:    ckbit   szm_a,0,14
        mov     #0,r0
        tst     r0,r0                    /* T = 1 */
        bt/s    L4c                      /* taken */
        frchg                            /* FR = 1 */
        fail    15
L4c:    ckbit   frm_a,1,16
        bf/s    L4d                      /* not taken */
        frchg                            /* FR = 0 */
        nop
L4d:    ckbit   frm_a,0,17
        dt      r9
        bf      4b
        pass
fn:     mov     #1,r7
        rts
        fschg
        mov     #99,r8                   /* data behind the RTS slot: must never run */
        fail    18
        .align  2
exit_a: .long   EXITA
szm_a:  .long   0x00100000
frm_a:  .long   0x00200000
