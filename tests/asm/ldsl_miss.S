/* TBARGS: +cache */
/* ldsl_miss: LDS.L @Rm+,FPUL / FPSCR (and LDC.L @Rm+,SR) from lines that are NOT in the data cache: the loads miss and are replayed; the missing attempt must not write SR, FPUL or FPSCR.
 * (An interrupt handler's epilogue returned to user mode with the stale data of the miss.)  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r4,0xAC600000            /* P2: never in the cache */
        LIT32   r1,0x12345678
        mov.l   r1,@(0,r4)
        LIT32   r1,0x00040000
        mov.l   r1,@(4,r4)
        LIT32   r1,0x700000F0
        mov.l   r1,@(8,r4)
        mov.l   @(8,r4),r0
        LIT32   r5,0x8C600000            /* the same words through P1: misses */
        mov     #0,r2
        lds     r2,fpul
        stc     sr,r8                    /* SR as it is now */
        lds.l   @r5+,fpul
        lds.l   @r5+,fpscr
        ldc.l   @r5+,sr
        stc     sr,r2
        LIT32   r3,0x700000F0
        cmp/eq  r3,r2
        bt      1f
        fail    1
1:      sts     fpul,r2
        ck32    r2,0x12345678,2
        sts     fpscr,r2
        ck32    r2,0x00040000,3
        pass
        .align  2
exit_a: .long   EXITA
