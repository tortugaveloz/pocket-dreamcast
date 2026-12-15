/* TBARGS: +cache */
/* ldcsr_miss: LDC.L @Rm+,SR (and LDC Rm,SR through a load) whose data cache line is NOT in the cache: the load misses and is replayed; the SR write of the missing attempt must be cancelled (it wrote the stale
 * data of the miss: MD = 0 or FD = 1: the Ninja kernel's interrupt handler returned to user mode with garbage and re-entered itself for ever).  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r4,0xAC600000            /* the word in P2 (uncached): never in the cache */
        LIT32   r1,0x700000F0            /* the SR to load: MD RB BL, IMASK 15 */
        mov.l   r1,@r4
        mov.l   @r4,r0                   /* (the store has left the write buffer) */
        LIT32   r5,0x8C600000            /* the same word through P1 (cached): a miss */
        mov     #0,r2
        mov     #0,r3
        ldc.l   @r5+,sr
        stc     sr,r2
        LIT32   r3,0x700000F0
        cmp/eq  r3,r2
        bt      1f
        fail    1
1:      LIT32   r6,0x8C600000
        add     #-4,r5
        cmp/eq  r6,r5
        bt      2f
        fail    2
2:      pass
        .align  2
exit_a: .long   EXITA
