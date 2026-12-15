/* TBARGS: +cache */
/* fppair1: FMOV pair moves (FPSCR.SZ = 1: a load / store of 64 bits = two micro-operations) across a cache line boundary, on lines that are not in the data cache: load of the pair (the second word
 * misses and starts a line fill, the instruction replays), store of a register pair to the same address, load of the pair again right behind.  The replay of a pair must not repeat the FPU
 * command of the micro-operation that had already completed, and a load that hits under the line fill must not complete before its pair (found by the random FP mixes with the hit under fill of the
 * data cache miss path, docs/soc-cpu200.md 13.1).  Eight rounds in lines never touched before, the pair at words 31 / 0 of two lines (even rounds) or 15 / 16 (odd). Exit 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   ccr_a,r13
        mov.l   ccrv_a,r0
        mov.l   r0,@r13                 /* CCR: OCE, ICE */
        nop
        nop
        nop
        nop
        mov     #0,r10                  /* round */
1:      mov.l   buf_a,r1
        mov     r10,r0
        shll8   r0
        add     r0,r1                   /* r1 = block base (0x100 bytes per round) */
        mov.l   pat_a,r2
        mov     r10,r0
        shll8   r0
        add     r0,r2                   /* word i of the block = pat + 0x100 * round + i, written behind the cache (stores do not allocate) */
        mov     r1,r3
        mov     #64,r4
2:      mov.l   r2,@r3
        add     #4,r3
        add     #1,r2
        dt      r4
        bf      2b
        mov.l   src_a,r5
        mov     r10,r0
        shll2   r0
        shll    r0
        add     r0,r5                   /* r5 = the two source words of the round */
        mov.l   sv_a,r2
        add     r10,r2
        add     r10,r2
        mov.l   r2,@r5
        add     #1,r2
        mov.l   r2,@(4,r5)
        mov     r1,r9
        mov     #0x7c,r0
        add     r0,r9                   /* pair at byte 0x7c / 0x80 of the block */
        mov     #31,r11                 /* word index of the first word */
        mov     r10,r0
        tst     #1,r0
        bt      3f
        add     #-0x40,r9               /* odd rounds: 0x3c / 0x40 */
        mov     #15,r11
3:      fschg
        fmov    @r5,xd6                 /* xd6 / xd7 = the source words */
        fmov    @r9,dr14                /* the pair: the second word misses */
        fmov    xd6,@r9                 /* stored over it */
        fmov    @r9,dr2                 /* and loaded again */
        fschg
        fmov.s  fr2,@-r15
        fmov.s  fr3,@-r15
        fmov.s  fr14,@-r15
        fmov.s  fr15,@-r15
        mov.l   @r15+,r7                /* fr15 */
        mov.l   @r15+,r6                /* fr14 */
        mov.l   @r15+,r4                /* fr3 */
        mov.l   @r15+,r3                /* fr2 */
        mov.l   pat_a,r2
        mov     r10,r0
        shll8   r0
        add     r0,r2
        add     r11,r2                  /* expected fr14 */
        cmp/eq  r2,r6
        bt      4f
        fail    1
4:      add     #1,r2
        cmp/eq  r2,r7
        bt      5f
        fail    2
5:      mov.l   @r5,r2
        cmp/eq  r2,r3                   /* fr2 = the first source word */
        bt      6f
        fail    3
6:      mov.l   @(4,r5),r2
        cmp/eq  r2,r4
        bt      7f
        fail    4
7:      mov.l   @r9,r2                  /* memory holds the store */
        mov.l   @r5,r3
        cmp/eq  r2,r3
        bt      8f
        fail    5
8:      mov.l   @(4,r9),r2
        mov.l   @(4,r5),r3
        cmp/eq  r2,r3
        bt      9f
        fail    6
9:      add     #1,r10
        mov     #8,r0
        cmp/eq  r0,r10
        bf      1b
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x8C700000
ccr_a:  .long   0xFF00001C
ccrv_a: .long   0x00000909
buf_a:  .long   0x8C600000
pat_a:  .long   0x11110000
src_a:  .long   0x8C610000
sv_a:   .long   0xA5000101
