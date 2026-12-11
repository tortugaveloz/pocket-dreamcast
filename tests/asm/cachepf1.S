/* TBARGS: +cache +bgap=4 */
/* cachepf1: a demand miss while a prefetch runs (the miss is queued and its fill starts when the prefetch ends). The prefetch's own state (its victim
 * already invalidated, a store that spoiled it) must not leak into that fill: with the prefetch's pf_invd still set the fill never invalidated its victim,
 * the beats of line B went into the data RAM under line A's valid tag, and A read back B's words (Jet Set Radio's stack, docs/prof-cpu.md).
 * Builds without the PREF-driven prefetch (macro PREF_PF) or the next-line one run the same code and pass trivially. Exit code 0 = pass. */
#include "sys.inc"
#define LA  0x00510000          /* line A: words 0x100 ...                                                                       */
#define LB  0x00518000          /* line B: the same index as A in the 16 KiB and in the 32 KiB cache, words 0x200 ...             */
#define LC  0x00512000          /* line C (another index): in the cache, stores to it hit while the beats of B arrive */
#define LP  0x00511000          /* the prefetched line P (another index): words 0x300 ...                                       */
        .macro  round n, nops
        /* A in the cache; PREF P; some clocks (the prefetch starts and runs); a load of B (a miss behind the prefetch); then A and B must read back right */
        mov.l   @(0,r4),r0              /* C in the cache */
        mov.l   @(0,r1),r0              /* A */
        pref    @r3                     /* P (cacheable, not in the store queue area) */
        .rept   \nops
        nop
        .endr
        mov.l   @(0,r2),r5              /* B: a miss; with the prefetch running it waits for it */
        mov.l   r5,@(0,r4)              /* stores that hit C while the rest of B's beats arrive: one of them takes the data RAM's port from a beat, B's line is then not made valid */
        mov.l   r5,@(4,r4)
        mov.l   r5,@(8,r4)
        mov.l   r5,@(12,r4)
        mov.l   r5,@(16,r4)
        mov.l   r5,@(20,r4)
        mov.l   r5,@(24,r4)
        mov.l   r5,@(28,r4)
        ck32    r5,0x200,(\n)
        mov.l   @(4,r1),r6              /* A: gone from the cache or still there with its own words, never B's */
        ck32    r6,0x101,(\n + 20)
        mov.l   @(28,r1),r6
        ck32    r6,0x107,(\n + 40)
        mov.l   @(28,r2),r6
        ck32    r6,0x207,(\n + 60)
        .endm
        .text
        .globl _start
_start:
        LIT32   r14,EXITA
        LIT32   r1,LA
        LIT32   r2,LB
        LIT32   r3,LP
        /* memory: A = 0x100 ..., B = 0x200 ..., P = 0x300 ... (8 words each; stores do not allocate) */
        LIT32   r8,0x100
        mov     r1,r4
        mov     #8,r7
1:      mov.l   r8,@r4
        add     #4,r4
        add     #1,r8
        dt      r7
        bf      1b
        LIT32   r8,0x200
        mov     r2,r4
        mov     #8,r7
1:      mov.l   r8,@r4
        add     #4,r4
        add     #1,r8
        dt      r7
        bf      1b
        LIT32   r8,0x300
        mov     r3,r4
        mov     #8,r7
1:      mov.l   r8,@r4
        add     #4,r4
        add     #1,r8
        dt      r7
        bf      1b
        LIT32   r9,0xA0000000
        or      r1,r9
        mov.l   @r9,r0                  /* (an uncached read: the stores have reached memory) */
        LIT32   r4,LC
        round   1, 0
        round   2, 1
        round   3, 2
        round   4, 3
        round   5, 4
        round   6, 5
        round   7, 6
        round   8, 7
        round   9, 8
        round   10, 9
        round   11, 10
        round   12, 11
        round   13, 12
        round   14, 14
        round   15, 16
        round   16, 18
        round   17, 20
        round   18, 24
        round   19, 28
        round   20, 32
        pass
