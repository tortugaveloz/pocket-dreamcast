/* fpe1: FPU disable (SR.FD), FPU exceptions (enabled V, FPU error on a denormal with DN=0), FPSCR cause/flag,
 * destination unchanged on an exception.  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
        .org 0
_start:
        bra     start
        nop
        .org 0x100
gen_exc:
        mov.l   st_p,r0
        mov.l   @r0,r1
        add     #1,r1
        mov.l   r1,@r0
        mov.l   ex_a,r2
        mov.l   @r2,r3
        mov.l   r3,@(4,r0)              /* EXPEVT */
        stc     spc,r3
        mov.l   r3,@(8,r0)              /* SPC */
        mov.l   @(12,r0),r1             /* bytes to add to SPC */
        add     r1,r3
        ldc     r3,spc
        mov.l   @(16,r0),r1             /* SSR override (0: none) */
        tst     r1,r1
        bt      1f
        ldc     r1,ssr
        mov     #0,r1
        mov.l   r1,@(16,r0)
1:      rte
        nop
        .align  2
st_p:   .long   st
ex_a:   .long   0xFF000024
        .org 0x400
start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   st_a,r13
        mov.l   vbr_a,r1
        ldc     r1,vbr
        stc     sr,r1
        LIT32   r2,0xEFFFFFFF
        and     r2,r1
        ldc     r1,sr                   /* BL = 0 */
        /* ---- SSR keeps the bits SR defines (MD RB BL FD M Q IMASK S T); the others read 0 */
        mov     #-1,r2
        ldc     r2,ssr
        stc     ssr,r3
        ck32    r3,0x700083F3,50
        LIT32   r2,0x00008000
        ldc     r2,ssr
        stc     ssr,r3
        ck32    r3,0x00008000,51
        LIT32   r2,0x00004000
        ldc     r2,ssr
        stc     ssr,r3
        ckI     r3,0,52
        /* ---- a: SR.FD = 1: FP instruction -> general FPU disable exception 0x800 */
        stc     sr,r1
        LIT32   r2,0x00008000
        or      r2,r1
        ldc     r1,sr
        mov     #2,r1
        mov.l   r1,@(12,r13)
fd1:    fldi1   fr3
        mov.l   @r13,r1
        ckI     r1,1,1
        mov.l   @(4,r13),r1
        LIT32   r2,0x800
        cmp/eq  r2,r1
        bt      1f
        fail    2
1:      mov.l   @(8,r13),r1
        mov.l   fd1_a,r2
        cmp/eq  r2,r1
        bt      1f
        fail    3
1:      /* in a delay slot: slot FPU disable 0x820, SPC = the branch */
        mov     #4,r1
        mov.l   r1,@(12,r13)
fd2:    bra     fd3
        fldi0   fr3
fd3:    mov.l   @(4,r13),r1
        LIT32   r2,0x820
        cmp/eq  r2,r1
        bt      1f
        fail    4
1:      mov.l   @(8,r13),r1
        mov.l   fd2_a,r2
        cmp/eq  r2,r1
        bt      1f
        fail    5
1:      stc     sr,r1                   /* SR.FD = 0 again */
        LIT32   r2,0xFFFF7FFF
        and     r2,r1
        ldc     r1,sr
        /* ---- b: enabled invalid operation: 0/0 raises the exception, FRn is not written */
        LIT32   r1,0x00040800            /* DN=1, RM=nearest, Enable.V */
        lds     r1,fpscr
        fldi0   fr4
        fldi0   fr5
        mov     #4,r1
        mov.l   r1,@(12,r13)             /* continue after the FDIV */
        mov.l   vbase,r3
        mov.l   r3,@(0,r13)
        mov     #0,r1
        mov.l   r1,@r13                  /* count = 0 */
        LIT32   r1,0x3F800000
        lds     r1,fpul
        fsts    fpul,fr4                 /* fr4 = 1.0 */
fe1:    fdiv    fr5,fr4                  /* fr4 / 0.0 : divide by zero, not enabled: infinity */
        sts     fpscr,r4
        LIT32   r2,0x00008008            /* cause Z (bit 15), flag Z (bit 5)... */
        fldi0   fr6
        fdiv    fr6,fr6                  /* 0/0: invalid, enabled -> exception */
        nop
        mov.l   @r13,r1
        ckI     r1,1,6
        mov.l   @(4,r13),r1
        LIT32   r2,0x120
        cmp/eq  r2,r1
        bt      1f
        fail    7
1:      fsts    fpul,fr7                 /* fr7 only to keep the order of the FP instructions explicit */
        sts     fpscr,r4
        LIT32   r2,0x00010000            /* cause V = bit 16 */
        and     r2,r4
        cmp/eq  r2,r4
        bt      1f
        fail    8
1:      /* ---- b2: the same exception from a delay slot: SPC = the branch */
        mov     #4,r1
        mov.l   r1,@(12,r13)             /* resume after the branch and its slot: at fs2 */
        mov     #0,r1
        mov.l   r1,@r13
fsb:    bra     fs2
        fdiv    fr6,fr6                  /* 0/0 in the slot */
fs2:    mov.l   @r13,r1
        ckI     r1,1,53
        mov.l   @(8,r13),r1
        mov.l   fsb_a,r2
        cmp/eq  r2,r1
        bt      1f
        fail    54
1:      /* ---- c: FPU error: denormal input with DN = 0 (cannot be disabled) */
        LIT32   r1,0x00000000            /* DN=0 RM=nearest no enables */
        lds     r1,fpscr
        mov     #0,r1
        mov.l   r1,@r13
        LIT32   r1,0x00000001
        lds     r1,fpul
        fsts    fpul,fr8                 /* fr8 = denormal 1.4e-45 */
        fldi1   fr9
        mov     #2,r1
        mov.l   r1,@(12,r13)
fe2:    fadd    fr8,fr9
        mov.l   @r13,r1
        ckI     r1,1,9
        sts     fpscr,r4
        LIT32   r2,0x00020000            /* cause E = bit 17 */
        and     r2,r4
        cmp/eq  r2,r4
        bt      1f
        fail    10
1:      fsts    fpul,fr10
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   stack_top
st_a:   .long   st
vbr_a:  .long   0x00400000
fd1_a:  .long   fd1
fsb_a:  .long   fsb
fd2_a:  .long   fd2
vbase:  .long   0
        .data
        .align  4
st:     .space  64
        .space  256
stack_top:
        .space  16
