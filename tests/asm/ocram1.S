/* TBARGS: +cache */
/* ocram1: the operand cache as RAM (CCR.ORA = 1): 0x7C000000-0x7FFFFFFF is an 8 KB RAM, the offset being {addr[13] (OIX = 0) or addr[25]
 * (OIX = 1), addr[11:0]}; the program's stack is there (the license code of a disc puts it at 0x7E001000). Exit code 0 = pass. */
#include "sys.inc"
#define CCR_A   0xFF00001C
#define OCRAM   0x7C000000
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        /* CCR: the testbench has the caches on; add ORA (bit 5) */
        LIT32   r1,CCR_A
        mov.l   @r1,r2
        mov     #0x20,r3
        or      r3,r2
        mov.l   r2,@r1
        /* 1. a word and its aliases: bit 12 and the bits 25:14 do not count (OIX = 0), bit 13 does */
        LIT32   r1,OCRAM
        LIT32   r3,0x12345678
        mov.l   r3,@r1
        mov.l   @r1,r4
        ck32    r4,0x12345678,1
        LIT32   r2,OCRAM+0x1000
        mov.l   @r2,r4
        ck32    r4,0x12345678,2                      /* the alias at +0x1000 */
        LIT32   r2,OCRAM+0x02000000
        mov.l   @r2,r4
        ck32    r4,0x12345678,3                      /* the alias 32 MB up */
        LIT32   r2,OCRAM+0x2000
        LIT32   r3,0x9ABCDEF0
        mov.l   r3,@r2                               /* bit 13: the other 4 KB */
        mov.l   @r1,r4
        ck32    r4,0x12345678,4
        mov.l   @r2,r4
        ck32    r4,0x9ABCDEF0,5
        LIT32   r2,OCRAM+0x3000
        mov.l   @r2,r4
        ck32    r4,0x9ABCDEF0,6                      /* its alias */
        /* 2. bytes and words */
        mov     #0x5A,r0
        mov.b   r0,@(1,r1)
        mov.l   @r1,r4
        ck32    r4,0x12345A78,7
        LIT32   r0,0x0000BEEF
        mov.w   r0,@(2,r1)
        mov.l   @r1,r4
        ck32    r4,0xBEEF5A78,8
        mov.w   @(2,r1),r0
        extu.w  r0,r4
        ck32    r4,0xBEEF,9
        mov.b   @(1,r1),r0
        extu.b  r0,r4
        ck32    r4,0x5A,10
        /* 3. the stack there: push 600 words, pop them back and check them (the cache would have lost lines to the other traffic) */
        mov     r15,r13                              /* the real stack, if any */
        LIT32   r15,OCRAM+0x02001800                 /* the license code's stack is 0x7E001000: a mirror */
        LIT32   r5,0x01010101
        mov     r5,r6
        LIT32   r7,600
1:      mov.l   r6,@-r15
        add     r5,r6
        dt      r7
        bf      1b
        LIT32   r7,600
        LIT32   r6,0x01010101
        LIT32   r8,OCRAM+0x02001800
        mov     r8,r9
2:      add     #-4,r9
        mov.l   @r9,r4
        cmp/eq  r4,r6
        bt      3f
        fail    11
3:      add     r5,r6
        dt      r7
        bf      2b
        cmp/eq  r8,r15                               /* r15 went down 600 words */
        bf      4f
        fail    12
4:      mov     r13,r15
        /* 4. loads that follow a store at once, in all sizes, through the same word */
        LIT32   r1,OCRAM+0x40
        LIT32   r3,0x0F0E0D0C
        mov.l   r3,@r1
        mov.b   @(2,r1),r0
        extu.b  r0,r4
        ck32    r4,0x0E,13
        mov.w   @r1,r0
        extu.w  r0,r4
        ck32    r4,0x0D0C,14
        mov     #0x77,r0
        mov.b   r0,@(3,r1)
        mov.l   @r1,r4
        ck32    r4,0x770E0D0C,15
        pass
        .align  2
exit_a: .long   0x1FFF0000
