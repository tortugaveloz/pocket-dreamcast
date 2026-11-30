/* TBARGS: +cache */
/* icache2: the instruction cache is 2-way (LRU, an invalid way first). Three functions in the same set (0x2000 apart: the same sets of 8 KiB
 * 2-way, of 16 KiB 2-way and of 8 KiB direct mapped), patched through the uncached alias: which of them still run the old code shows which lines are in the cache.
 * Exit code 0 = pass, otherwise the number of the failing check. */
#include "sys.inc"
#define CCR_A   0xFF00001C
        .macro CK val, n
        mov     r0,r4
        ckI     r4,\val,\n
        .endm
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
        CK      10,1
        jsr     @r11
        nop
        CK      11,2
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
        /* C: both still stale (two ways); f0 is used last, so f1 is the least recently used */
        jsr     @r10
        nop
        CK      10,3
        jsr     @r11
        nop
        CK      11,4
        jsr     @r10
        nop
        CK      10,5
        /* D: f2 is new code (never cached): it fills the way of f1 */
        jsr     @r12
        nop
        CK      22,6
        /* E: f0 is still cached (stale); f1 was evicted: its new code (and f2, the least recently used, goes) */
        jsr     @r10
        nop
        CK      10,7
        jsr     @r11
        nop
        CK      21,8
        /* F: f0 and f1 are cached; f2 misses again and takes f0's way (f1 was used last) */
        jsr     @r10
        nop
        CK      10,9
        jsr     @r11
        nop
        CK      21,11
        jsr     @r12
        nop
        CK      22,12
        /* G: f0 was evicted: new code */
        jsr     @r10
        nop
        CK      20,13
        /* H: f0 (in the second way) is patched again, then ICI drops everything: f0 shows the patch, f1 is new */
        LIT32   r3,0xE01E               /* mov #30,r0 */
        LIT32   r4,0xA0000000
        or      r10,r4
        mov.w   r3,@r4
        mov.l   @r4,r5
        LIT32   r3,0xE01F               /* mov #31,r0 */
        LIT32   r4,0xA0000000
        or      r11,r4
        mov.w   r3,@r4
        LIT32   r3,0xE020               /* mov #32,r0 */
        LIT32   r4,0xA0000000
        or      r12,r4
        mov.w   r3,@r4
        mov.l   @r4,r5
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
        CK      31,14
        jsr     @r10
        nop
        CK      30,15
        jsr     @r12
        nop
        CK      32,16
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
