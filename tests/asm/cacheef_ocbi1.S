/* TBARGS: +cache +bgap=4 */
/* cacheef_ocbi1: an OCBI that commits while a line fill runs beside the core (DCACHE_EF: the core is released after the first beat).
 * Line B is in the cache, memory behind it changes through the uncached alias (as a store-queue burst or a DMA would change it), then
 * a load misses on another line A and OCBI B commits 0..12 clocks later, during A's beats or at its last one. B must then be read from
 * memory. Before the fix the OCBI was lost while the fill owned the tag port: the Dreamcast BIOS logo (OCBI, a vertex written by a
 * store queue, the vertex loaded back) read the stale line. On a build without the early fill the test passes the same way.
 * Exit code 0 = pass. */
#include "sys.inc"
#define L0  0x00510000
        .text
        .globl _start
_start:
        LIT32   r14,0x1FFF0000
        /* memory: the words from L0 + 0x3000 (lines B0..B12, 0x40 apart) = 0x200 + k, from L0 + 0x3400 (lines A0..A12) = 0x300 + k; cache indexes away from the code, whose literals are loaded through the cache too */
        LIT32   r1,L0+0x3000
        LIT32   r3,0x200
        mov     #13,r4
1:      mov.l   r3,@r1
        add     #64,r1
        add     #1,r3
        dt      r4
        bf      1b
        LIT32   r1,L0+0x3400
        LIT32   r3,0x300
        mov     #13,r4
1:      mov.l   r3,@r1
        add     #64,r1
        add     #1,r3
        dt      r4
        bf      1b
        LIT32   r9,0xA0000000+L0
        mov.l   @r9,r0                  /* (an uncached read: the stores have reached memory) */

        .macro trial k
        LIT32   r6,L0+0x3000+\k*64       /* B */
        LIT32   r7,L0+0x3400+\k*64       /* A */
        LIT32   r9,0xA0000000+L0+0x3000+\k*64
        LIT32   r3,0x9900+\k
        mov.l   @r6,r0                  /* B in the cache */
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        mov.l   @r6,r5
        ck32    r5,0x200+\k,(20+\k)
        mov.l   r3,@r9                  /* memory behind B changes, the cached line does not */
        mov.l   @r9,r0                  /* (uncached: the store has reached memory) */
        mov.l   @r6,r5                  /* B is still the cached (stale) line */
        ck32    r5,0x200+\k,(80+\k)
        mov.l   @r7,r2                  /* miss on A: its fill runs while the core goes on */
        .rept   \k
        nop
        .endr
        ocbi    @r6
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        mov.l   @r6,r5                  /* B again: from memory */
        ck32    r5,0x9900+\k,(40+\k)
        ck32    r2,0x300+\k,(60+\k)
        .endm

        trial   0
        trial   1
        trial   2
        trial   3
        trial   4
        trial   5
        trial   6
        trial   7
        trial   8
        trial   9
        trial   10
        trial   11
        trial   12
        pass
