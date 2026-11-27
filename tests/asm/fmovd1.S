/* fmovd1: FMOV with SZ=1 (64-bit moves) in little-endian mode.  The word at the lower address goes to the even register (FR2k) and the
 * one at the higher address to the odd register (FR2k+1), the way a Dreamcast game needs it (Sonic Adventure's vertex code loads
 * `fmov @r7,dr12` and adds FR12 as a float bias; with the pair the other way round FR12 is a denormal and, with FPSCR.DN = 0, the
 * FADD is an FPU error).  Loads (@Rm, @Rm+, @(R0,Rm)) and stores (@Rn, @-Rn, @(R0,Rn)).  Exit code 0 = pass. */
#include "sys.inc"
        .macro PUT reg, off
        mov     r5,r9
        add     #\off,r9
        fmov.s  \reg,@r9
        .endm
        .text
        .globl _start
        .org 0
_start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        stc     sr,r1
        LIT32   r2,0xEFFFFFFF
        and     r2,r1
        ldc     r1,sr                   /* BL = 0 */
        mov.l   buf_a,r4
        mov.l   out_a,r5
        /* SZ = 1 */
        fschg
        /* ---- @Rm: DR2 = (r4) : FR2 <- [r4], FR3 <- [r4+4] */
        fmov    @r4,dr2
        fschg                           /* back to SZ = 0 to look at the halves */
        PUT     fr2,0
        PUT fr3,4
        mov.l   @r5,r1
        LIT32   r2,0x11111111
        cmp/eq  r2,r1
        bt      1f
        fail    1
1:      mov.l   @(4,r5),r1
        LIT32   r2,0x22222222
        cmp/eq  r2,r1
        bt      1f
        fail    2
1:      /* ---- @Rm+ */
        mov     r4,r6
        add     #8,r6
        fschg
        fmov    @r6+,dr4                /* the pair at buf+8: FR4 <- 0x33333333, FR5 <- 0x44444444 ; r6 += 8 */
        fschg
        PUT fr4,8
        PUT fr5,12
        mov.l   @(8,r5),r1
        LIT32   r2,0x33333333
        cmp/eq  r2,r1
        bt      1f
        fail    3
1:      mov.l   @(12,r5),r1
        LIT32   r2,0x44444444
        cmp/eq  r2,r1
        bt      1f
        fail    4
1:      mov     r4,r7
        add     #16,r7
        cmp/eq  r6,r7
        bt      1f
        fail    5
1:      /* ---- @(R0,Rm) */
        mov     #8,r0
        fschg
        fmov    @(r0,r4),dr6
        fschg
        PUT fr6,16
        PUT fr7,20
        mov.l   @(16,r5),r1
        LIT32   r2,0x33333333
        cmp/eq  r2,r1
        bt      1f
        fail    6
1:      mov.l   @(20,r5),r1
        LIT32   r2,0x44444444
        cmp/eq  r2,r1
        bt      1f
        fail    7
1:      /* ---- stores: FR8 = 0xAAAA0001, FR9 = 0xBBBB0002 */
        mov.l   @(24,r4),r1
        mov.l   @(28,r4),r2
        lds     r1,fpul
        fsts    fpul,fr8
        lds     r2,fpul
        fsts    fpul,fr9
        mov     r5,r6
        add     #32,r6
        fschg
        fmov    dr8,@r6                 /* [r6] <- FR8, [r6+4] <- FR9 */
        fschg
        mov.l   @r6,r1
        mov.l   @(24,r4),r3
        cmp/eq  r3,r1
        bt      1f
        fail    8
1:      mov.l   @(4,r6),r1
        mov.l   @(28,r4),r3
        cmp/eq  r3,r1
        bt      1f
        fail    9
1:      /* @-Rn */
        mov     r5,r6
        add     #56,r6
        fschg
        fmov    dr8,@-r6                /* r6 -= 8 ; [r6] <- FR8, [r6+4] <- FR9 */
        fschg
        mov.l   @r6,r1
        mov.l   @(24,r4),r3
        cmp/eq  r3,r1
        bt      1f
        fail    10
1:      mov.l   @(4,r6),r1
        mov.l   @(28,r4),r3
        cmp/eq  r3,r1
        bt      1f
        fail    11
1:      /* @(R0,Rn) */
        mov     #8,r0
        mov     r5,r6
        add     #64,r6
        fschg
        fmov    dr8,@(r0,r6)
        fschg
        mov.l   @(8,r6),r1
        mov.l   @(24,r4),r3
        cmp/eq  r3,r1
        bt      1f
        fail    12
1:      mov.l   @(12,r6),r1
        mov.l   @(28,r4),r3
        cmp/eq  r3,r1
        bt      1f
        fail    13
1:      pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x00520000
buf_a:  .long   buf
out_a:  .long   out
        .data
        .align  4
buf:    .long   0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x55555555, 0x66666666, 0xAAAA0001, 0xBBBB0002
out:    .space  128
