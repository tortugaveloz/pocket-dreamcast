/* fpovl1: an exception taken while FP operations are in flight (overlapped FPU).  An FMUL is started, then an FP load with a misaligned address (data address error,
 * the load is killed, the register it was to write must not stay "busy"), then an FADD that reads that register: the handler skips the load; the FMUL's result must have
 * landed and the FADD must have used the register's old value.  A second round does the same with an FP store of the FMUL's result.  Exit code 0 = pass. */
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
        add     #2,r3                   /* skip the faulting instruction */
        ldc     r3,spc
        rte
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
        LIT32   r1,0x00040000
        lds     r1,fpscr                /* PR = 0, DN = 1 */
        LIT32   r1,0x40000000
        lds     r1,fpul
        fsts    fpul,fr1                /* 2.0 */
        LIT32   r1,0x40400000
        lds     r1,fpul
        fsts    fpul,fr2                /* 3.0 */
        LIT32   r1,0x3FC00000
        lds     r1,fpul
        fsts    fpul,fr5                /* 1.5 */
        LIT32   r1,0x3F000000
        lds     r1,fpul
        fsts    fpul,fr6                /* 0.5 */
        mov.l   bad_a,r4                /* a misaligned address */
        mov     #0,r1
        mov.l   r1,@r13
        /* round 1: fmul in flight, the load faults, the fadd reads the register the load was to write */
        fmul    fr1,fr2                 /* fr2 = 6.0 */
f1:     fmov.s  @r4,fr5                 /* data address error: skipped */
        fadd    fr5,fr6                 /* fr6 = 1.5 + 0.5 = 2.0 */
        mov.l   @r13,r1
        ckI     r1,1,1
        mov.l   @(4,r13),r1
        LIT32   r2,0x000000E0
        cmp/eq  r2,r1
        bt      1f
        fail    2
1:      flds    fr2,fpul
        sts     fpul,r1
        ck32    r1,0x40C00000,3         /* the fmul landed: 6.0 */
        flds    fr6,fpul
        sts     fpul,r1
        ck32    r1,0x40000000,4         /* 2.0 */
        flds    fr5,fpul
        sts     fpul,r1
        ck32    r1,0x3FC00000,5         /* the register the killed load was to write is unchanged */
        /* round 2: an FP store of the fmul's result to a misaligned address */
        fmul    fr1,fr2                 /* fr2 = 12.0 */
f2:     fmov.s  fr2,@r4                 /* faults: skipped */
        fadd    fr2,fr6                 /* fr6 = 12.0 + 2.0 = 14.0 */
        mov.l   @r13,r1
        ckI     r1,2,6
        flds    fr6,fpul
        sts     fpul,r1
        ck32    r1,0x41600000,7         /* 14.0 */
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   stack_top
st_a:   .long   st
vbr_a:  .long   0x00400000
bad_a:  .long   0x00500002
        .data
        .align 4
st:     .space  64
        .space  256
stack_top:
        .space  16
