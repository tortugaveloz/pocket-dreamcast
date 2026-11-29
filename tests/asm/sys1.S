/* sys1: register banks, SR/SSR/SPC/SGR/VBR, exceptions (illegal, slot illegal, TRAPA, address errors, fetch
 * address error), RTE, user mode and privilege checks, SR.BL manual reset.
 * Exit code 0 = pass, otherwise the number of the failing check.  Expected values come from the SH7750 manual. */
#include "sys.inc"
#define ST_CNT   0
#define ST_EXPEVT 4
#define ST_TEA   8
#define ST_TRA   12
#define ST_SPC   16
#define ST_SSR   20
#define ST_SGR   24
#define ST_SR    28
#define ST_ADV   32
#define ST_SSROV 36
#define ST_INTEVT 40
#define ST_ICNT  44
#define ST_FLAG  48
        .text
        .globl _start
        .org 0
_start:
        bra     start
        nop
        .org 0x100                      /* general exception vector: VBR + 0x100 */
gen_exc:
        mov.l   st_p,r0                 /* R0-R7: exception bank, free to use */
        mov.l   @r0,r1
        add     #1,r1
        mov.l   r1,@r0
        mov.l   ex_a,r2
        mov.l   @r2,r3
        mov.l   r3,@(ST_EXPEVT,r0)
        mov.l   tea_a,r2
        mov.l   @r2,r3
        mov.l   r3,@(ST_TEA,r0)
        mov.l   tra_a,r2
        mov.l   @r2,r3
        mov.l   r3,@(ST_TRA,r0)
        stc     spc,r3
        mov.l   r3,@(ST_SPC,r0)
        stc     ssr,r3
        mov.l   r3,@(ST_SSR,r0)
        stc     sgr,r3
        mov.l   r3,@(ST_SGR,r0)
        stc     sr,r3
        mov.l   r3,@(ST_SR,r0)
        mov.l   @(ST_ADV,r0),r1
        stc     spc,r3
        add     r1,r3
        ldc     r3,spc
        mov.l   @(ST_SSROV,r0),r1
        tst     r1,r1
        bt      1f
        ldc     r1,ssr
        mov     #0,r1
        mov.l   r1,@(ST_SSROV,r0)
1:      rte
        nop
        .align  2
st_p:   .long   st
ex_a:   .long   0xFF000024
tea_a:  .long   0xFF00000C
tra_a:  .long   0xFF000020
        .org 0x600                      /* interrupt vector: VBR + 0x600 */
irq_h:
        mov.l   st_p2,r0
        mov.l   ev_a,r2
        mov.l   @r2,r3
        mov.l   r3,@(ST_INTEVT,r0)
        mov.l   @(ST_ICNT,r0),r1
        add     #1,r1
        mov.l   r1,@(ST_ICNT,r0)
        rte
        nop
        .align  2
st_p2:  .long   st
ev_a:   .long   0xFF000028
        .org 0x800
start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   st_a,r13                /* r13: state block */
        mov.l   vbr_a,r1
        ldc     r1,vbr
        mov.l   @(ST_FLAG,r13),r1
        tst     r1,r1
        bt      first
        /* second entry after the manual reset of check 20 */
        mov.l   ex2_a,r2
        mov.l   @r2,r3
        ckI     r3,0x20,40
        LIT32   r2,0xFF00000C
        mov.l   @r2,r3
        LIT32   r4,0x12345678
        cmp/eq  r4,r3
        bt      2f
        fail    43                      /* TEA was written by the manual reset */
2:
        stc     sr,r3
        LIT32   r5,0xFFFFFFFC
        and     r5,r3
        LIT32   r4,0x700000F0
        cmp/eq  r4,r3
        bt      1f
        fail    41
1:      pass
        .align  2
first:
        /* check 1: reset value of SR */
        clrt
        stc     sr,r1
        LIT32   r2,0x700000F0
        cmp/eq  r2,r1
        bt      1f
        fail    1
1:      /* clear BL so that exceptions are taken normally */
        LIT32   r3,0xEFFFFFFF
        and     r3,r1
        ldc     r1,sr                   /* MD=1 RB=1 BL=0 IMASK=F */
        /* ---- banks (RB=1 now) */
        mov     #11,r0
        mov     #12,r1
        mov     #13,r7
        stc     sr,r2
        LIT32   r3,0xDFFFFFFF
        and     r3,r2
        ldc     r2,sr                   /* RB=0: bank 0 visible */
        mov     #21,r0
        mov     #22,r1
        mov     #23,r7
        stc     r0_bank,r4
        ckI     r4,11,2
        stc     r1_bank,r4
        ckI     r4,12,3
        stc     r7_bank,r4
        ckI     r4,13,4
        mov     #99,r5
        ldc     r5,r3_bank
        stc     sr,r2
        LIT32   r3,0x20000000
        or      r3,r2
        ldc     r2,sr                   /* RB=1 again */
        mov     r3,r6                   /* bank-1 r3 was written through LDC r5,r3_bank above */
        ckI     r6,99,5
        stc     r0_bank,r4              /* bank 0's r0: left at 13 by the last ckI */
        ckI     r4,13,6
        stc     r7_bank,r4
        ckI     r4,23,7
        /* ---- illegal instruction (check 10..14) */
        mov     #0,r1
        mov.l   r1,@r13                 /* count = 0 */
        mov     #2,r1
        mov.l   r1,@(ST_ADV,r13)
        clrt
        stc     sr,r8                   /* SR the handler will find in SSR */
        mov     r15,r9
ill1:   .word   0xFFFD
        mov.l   @r13,r1
        ckI     r1,1,10
        mov.l   @(ST_EXPEVT,r13),r1
        LIT32   r2,0x180
        cmp/eq  r2,r1
        bt      1f
        fail    11
1:      mov.l   @(ST_SPC,r13),r1
        mov.l   ill1_a,r2
        cmp/eq  r2,r1
        bt      1f
        fail    12
1:      mov.l   @(ST_SSR,r13),r1
        cmp/eq  r8,r1
        bt      1f
        fail    13
1:      mov.l   @(ST_SGR,r13),r1
        cmp/eq  r9,r1
        bt      1f
        fail    14
        /* SR inside the handler: MD RB BL set, rest unchanged (IMASK=F) */
        mov.l   @(ST_SR,r13),r1
        LIT32   r2,0x700000F0
        cmp/eq  r2,r1
        bt      1f
        fail    15
1:      /* RTE restored SR (BL clear) */
        stc     sr,r1
        LIT32   r3,0xFFFFFFFC
        and     r3,r1                   /* T/S are scratch here */
        LIT32   r2,0x600000F0
        cmp/eq  r2,r1
        bt      1f
        fail    16
1:      /* ---- slot illegal instruction: a branch in a delay slot (check 17..) */
        mov     #4,r1
        mov.l   r1,@(ST_ADV,r13)        /* resume after the two branches */
slot1:  bra     slot_t
        bra     slot_t
slot_t: mov.l   @(ST_EXPEVT,r13),r1
        LIT32   r2,0x1A0
        cmp/eq  r2,r1
        bt      1f
        fail    17
1:      mov.l   @(ST_SPC,r13),r1
        mov.l   slot1_a,r2
        cmp/eq  r2,r1                   /* SPC = address of the delayed branch */
        bt      1f
        fail    18
1:      /* ---- TRAPA */
        mov     #0,r1
        mov.l   r1,@(ST_ADV,r13)
trap1:  trapa   #0x23
        mov.l   @(ST_EXPEVT,r13),r1
        LIT32   r2,0x160
        cmp/eq  r2,r1
        bt      1f
        fail    19
1:      mov.l   @(ST_TRA,r13),r1
        LIT32   r2,0x8C
        cmp/eq  r2,r1
        bt      1f
        fail    20
1:      mov.l   @(ST_SPC,r13),r1
        mov.l   trap1_a,r2
        add     #2,r2
        cmp/eq  r2,r1                   /* completion type: SPC = next instruction */
        bt      1f
        fail    21
1:      /* ---- data address errors */
        mov     #2,r1
        mov.l   r1,@(ST_ADV,r13)
        mov.l   odd_a,r4
ae1:    mov.l   @r4,r2                  /* longword read from an odd address */
        mov.l   @(ST_EXPEVT,r13),r1
        LIT32   r2,0xE0
        cmp/eq  r2,r1
        bt      1f
        fail    22
1:      mov.l   @(ST_TEA,r13),r1
        cmp/eq  r4,r1
        bt      1f
        fail    23
1:      mov.l   @(ST_SPC,r13),r1
        mov.l   ae1_a,r2
        cmp/eq  r2,r1
        bt      1f
        fail    24
1:ae2:  mov.w   r1,@r4                  /* word write to an odd address */
        mov.l   @(ST_EXPEVT,r13),r1
        LIT32   r2,0x100
        cmp/eq  r2,r1
        bt      1f
        fail    25
1:      mov.b   @r4,r2                  /* a byte access at an odd address is fine */
        /* ---- instruction fetch from an odd address: JMP @r4 then ... */
        mov.l   cont_a,r5
        sub     r4,r5                   /* adv = continuation - odd target */
        mov.l   r5,@(ST_ADV,r13)
jmp1:   jmp     @r4
        nop
cont:   mov.l   @(ST_EXPEVT,r13),r1
        LIT32   r2,0xE0
        cmp/eq  r2,r1
        bt      1f
        fail    26
1:      mov.l   @(ST_SPC,r13),r1
        cmp/eq  r4,r1                   /* SPC = the odd target */
        bt      1f
        fail    27
1:      /* ---- user mode (SR.RB = 1 in user mode must still select bank 0) */
        mov     #77,r1
        ldc     r1,r5_bank              /* bank 0's r5 = 77 (RB=1 now: bank 0 is the "other" bank) */
        mov.l   usr_sr,r1
        ldc     r1,ssr
        mov.l   usr_pc,r1
        ldc     r1,spc
        mov     #0,r1
        mov.l   r1,@r13                 /* count = 0 */
        mov     #2,r1
        mov.l   r1,@(ST_ADV,r13)
        mov     #0,r1
        mov.l   r1,@(ST_SSROV,r13)
        rte
        nop
        .align  2
usr_code:
        ckI     r5,77,36                /* user code runs on bank 0 whatever RB says (clobbers r0 of bank 0) */
        stc     sr,r0                   /* privileged -> illegal instruction, skipped */
        mov.l   @(ST_CNT,r13),r1
        ckI     r1,1,30
        mov.l   @(ST_EXPEVT,r13),r1
        LIT32   r2,0x180
        cmp/eq  r2,r1
        bt      1f
        fail    31
1:      ldc     r13,gbr                 /* GBR is not privileged */
        stc     gbr,r2
        cmp/eq  r13,r2
        bt      1f
        fail    32
1:      mov.l   u_hi,r4
        mov.l   @r4,r2                  /* user access to the privileged area: address error */
        mov.l   @(ST_EXPEVT,r13),r1
        LIT32   r2,0xE0
        cmp/eq  r2,r1
        bt      1f
        fail    33
1:      mov.l   @(ST_SSR,r13),r1        /* SSR saved the user SR: MD clear */
        LIT32   r2,0x40000000
        and     r2,r1
        tst     r1,r1
        bt      1f
        fail    34
1:      /* return to privileged mode with TRAPA; the handler restores SSR from ST_SSROV */
        mov.l   priv_sr,r1
        mov.l   r1,@(ST_SSROV,r13)
        mov     #0,r1
        mov.l   r1,@(ST_ADV,r13)
        trapa   #1
        /* back in privileged mode */
        stc     sr,r1
        LIT32   r2,0x60000000
        and     r2,r1
        cmp/eq  r2,r1
        bt      1f
        fail    35
1:      /* ---- exception with SR.BL = 1 resets: EXPEVT = 0x20, PC = 0xA0000000 */
        mov     #1,r1
        mov.l   r1,@(ST_FLAG,r13)
        stc     sr,r1
        LIT32   r2,0x10000000
        or      r2,r1
        ldc     r1,sr
        LIT32   r2,0xFF00000C           /* TEA, marked: a manual reset (an exception with BL = 1) does not write it */
        LIT32   r3,0x12345678
        mov.l   r3,@r2
        LIT32   r4,0x00500101
        mov.l   @r4,r5                  /* address error with BL = 1: the manual reset */
        fail    42                      /* not reached */
        .align  2
exit_a: .long   EXITA
sp_a:   .long   stack_top
st_a:   .long   st
vbr_a:  .long   0x00400000
ex2_a:  .long   0xFF000024
ill1_a: .long   ill1
slot1_a:.long   slot1
trap1_a:.long   trap1
ae1_a:  .long   ae1
odd_a:  .long   0x00500101
cont_a: .long   cont
usr_sr: .long   0x20000000              /* MD=0, RB=1 */
usr_pc: .long   usr_code
priv_sr:.long   0x600000F0
u_hi:   .long   0x80000000
        .data
        .align  4
st:     .space  64
        .space  256
stack_top:
        .space  16
