/* TBARGS: +cache +bgap=4 */
/* cacheef1: the operand cache's early fill (DCACHE_EF: the missing beat first, the core released while the rest of the line arrives, beats
 * spaced as the SDRAM controller's). A store to the line being filled (to a beat already in, or still to come), and stores that hit another
 * line while beats are written, must leave the cache and memory consistent: the store's word reads back right after and once the fill is over.
 * On a build without the early fill the test passes the same way. Exit code 0 = pass. */
#include "sys.inc"
#define L0  0x00510000
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r1,L0
        /* memory: the 64 words from L0 = 0x100, 0x101, ... (the lines at L0, + 0x40, + 0x80, + 0xC0 start with 0x100, 0x110, 0x120, 0x130; stores do not allocate) */
        mov     r1,r2
        LIT32   r3,0x100
        mov     #64,r4
1:      mov.l   r3,@r2
        add     #4,r2
        add     #1,r3
        dt      r4
        bf      1b
        LIT32   r9,0xA0000000
        or      r1,r9
        mov.l   @r9,r0                  /* (an uncached read: the stores have reached memory) */

        /* A: a load of word 3 (the second beat first), a store to word 6 (the last beat) right behind it */
        LIT32   r3,0x5555
        mov.l   @(12,r1),r2
        mov.l   r3,@(24,r1)
        mov.l   @(24,r1),r4
        ck32    r2,0x103,1
        ck32    r4,0x5555,2
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        mov.l   @(24,r1),r5
        ck32    r5,0x5555,3
        mov.l   @(28,r1),r5
        ck32    r5,0x107,4
        mov.l   @(0,r1),r5
        ck32    r5,0x100,5

        /* B: a load of word 0, a store to word 1 (the beat already in) right behind it */
        mov     r1,r6
        add     #64,r6
        LIT32   r3,0x6666
        mov.l   @(0,r6),r2
        mov.l   r3,@(4,r6)
        mov.l   @(4,r6),r4
        ck32    r2,0x110,6
        ck32    r4,0x6666,7
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        mov.l   @(4,r6),r5
        ck32    r5,0x6666,8
        mov.l   @(20,r6),r5
        ck32    r5,0x115,9

        /* C: line M (L0 + 0x80) in the cache, then a miss on L0 + 0xC0 followed by stores that hit M while its beats arrive */
        mov     r1,r7
        add     #127,r7
        add     #1,r7                   /* r7 = L0 + 0x80 */
        mov     r7,r8
        add     #64,r8                  /* r8 = L0 + 0xC0 */
        mov.l   @(0,r7),r0              /* M in the cache */
        LIT32   r3,0x7777
        mov.l   @(8,r8),r2              /* miss */
        mov.l   r3,@(0,r7)
        mov.l   r3,@(4,r7)
        mov.l   r3,@(8,r7)
        mov.l   r3,@(12,r7)
        mov.l   r3,@(16,r7)
        mov.l   r3,@(20,r7)
        ck32    r2,0x132,10
        mov.l   @(0,r7),r5
        ck32    r5,0x7777,11
        mov.l   @(20,r7),r5
        ck32    r5,0x7777,12
        mov.l   @(24,r7),r5
        ck32    r5,0x126,13
        mov.l   @(0,r8),r5
        ck32    r5,0x130,14
        mov.l   @(28,r8),r5
        ck32    r5,0x137,15
        nop
        nop
        nop
        nop
        mov.l   @(12,r8),r5
        ck32    r5,0x133,16
        pass
        .align  2
exit_a: .long   0x1FFF0000
