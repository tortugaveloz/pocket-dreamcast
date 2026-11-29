/* TBARGS: +cache */
/* icache2: the instruction cache is 2-way (LRU, an invalid way first). Three functions in the same set (0x2000 apart: the same sets of 8 KiB
 * 2-way, of 16 KiB 2-way and of 8 KiB direct mapped), patched through the uncached alias: which of them still run the old code shows which lines are in the cache.
 * Exit code 0 = pass, otherwise the number of the failing check. */
#include "sys.inc"
#define CCR_A   0xFF00001C
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r8,CCR_A
        LIT32   r10,f0
        LIT32   r11,f1
        LIT32   r12,f2
        /* A: f0, f1 fill both ways of the set */
        jsr     @r10
        nop
        ckI     r0,10,1
        jsr     @r11
        nop
        ckI     r0,11,2
        /* B: patch f0 -> 20 and f1 -> 21 through P2 */
        LIT32   r3,0xE014               /* mov #20,r0 */
        LIT32   r4,0xA0000000
        or      r10,r4
        mov.w   r3,@r4
        LIT32   r3,0xE015
        LIT32   r4,0xA0000000
        or      r11,r4
        mov.w   r3,@r4
        LIT32   r3,0xE016               /* f2 -> 22, before its first call */
        LIT32   r4,0xA0000000
        or      r12,r4
        mov.w   r3,@r4
        mov.l   @r4,r5                  /* (the stores have been issued) */
        /* C: both still stale: two ways */
        jsr     @r10
        nop
        ckI     r0,10,3
        jsr     @r11
        nop
        ckI     r0,11,4
        /* D: f2 is new code (never cached), fills the way of the least recently used (f0) */
        jsr     @r12
        nop
        ckI     r0,22,5
        /* E: f1 still cached (stale), then f0 was evicted: new code */
        jsr     @r11
        nop
        ckI     r0,11,6
        jsr     @r10
        nop
        ckI     r0,20,7                 /* evicted f2's way (LRU after E); f0 is fetched again, new */
        /* G: f1 (older) is still there: stale, f0 now cached with the new code */
        jsr     @r11
        nop
        ckI     r0,11,8
        jsr     @r10
        nop
        ckI     r0,20,9
        /* H: ICI drops everything: f1 new */
        mov.l   @r8,r0
        mov     r0,r9
        mov.l   ici_v,r0
        or      r9,r0
        mov.l   r0,@r8
        nop
        nop
        nop
        nop
        jsr     @r11
        nop
        ckI     r0,21,10
        pass
        .align  2
exit_a: .long   EXITA
ici_v:  .long   0x00000800
        /* the functions, 0x2000 apart */
        .org    0x2000
f0:     mov     #10,r0
        rts
        nop
        .org    0x4000
f1:     mov     #11,r0
        rts
        nop
        .org    0x6000
f2:     mov     #12,r0
        rts
        nop
