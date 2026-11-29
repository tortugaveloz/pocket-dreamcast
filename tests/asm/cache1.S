/* TBARGS: +cache */
/* cache1: operand cache write-through / no write-allocate / OCBI / OCI, instruction cache stale code and ICI, uncached
 * (P2) aliases, store queues with PREF. The testbench enables both caches before the program starts (+cache).
 * Exit code 0 = pass, otherwise the number of the failing check. */
#include "sys.inc"
#define CCR_A   0xFF00001C
#define QACR0_A 0xFF000038
#define DBUF    0x00501000          /* cached alias */
#define DBUFU   0xA0501000          /* the same memory, uncached */
#define EBUF    0x00501400
#define EBUFU   0xA0501400
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        /* 1. write-through: a store through the cached alias reaches memory (seen through P2) */
        LIT32   r1,DBUF
        LIT32   r2,DBUFU
        LIT32   r3,0x11111111
        mov.l   r3,@r1
        mov.l   @r2,r4
        ck32    r4,0x11111111,1
        /* 2. a load fills the line; a store through the P2 alias is then not seen through the cached alias (no snoop) */
        mov.l   @r1,r4
        ck32    r4,0x11111111,2
        LIT32   r3,0x22222222
        mov.l   r3,@r2
        mov.l   @r2,r4
        ck32    r4,0x22222222,3
        mov.l   @r1,r4
        ck32    r4,0x11111111,4              /* stale: still the cached line */
        /* 3. OCBI drops the line */
        ocbi    @r1
        mov.l   @r1,r4
        ck32    r4,0x22222222,5
        /* 4. a store that hits updates the line and memory */
        LIT32   r3,0x33333333
        mov.l   r3,@r1
        mov.l   @r1,r4
        ck32    r4,0x33333333,6
        mov.l   @r2,r4
        ck32    r4,0x33333333,7
        mov     r3,r0
        mov.w   r0,@(6,r1)                   /* sub-word store into the line */
        mov.l   @(4,r1),r4                   /* (the word at +4 is in the same line: loads it from memory first) */
        mov.l   @(4,r2),r5
        cmp/eq  r4,r5
        bt      1f
        fail    8
1:      /* 5. no write-allocate: a store to an absent line does not bring it in */
        LIT32   r6,EBUF
        LIT32   r7,EBUFU
        LIT32   r3,0x44444444
        mov.l   r3,@r6                       /* miss: write-through only */
        LIT32   r3,0x55555555
        mov.l   r3,@r7                       /* memory changes behind the cache */
        mov.l   @r6,r4
        ck32    r4,0x55555555,9              /* had the store allocated, this would read 0x44444444 */
        /* 6. CCR.OCI invalidates the operand cache */
        LIT32   r3,0x66666666
        mov.l   r3,@r7
        mov.l   @r6,r4
        ck32    r4,0x55555555,10             /* stale line */
        LIT32   r8,CCR_A
        mov.l   @r8,r0
        ck32    r0,0x00000101,11             /* OCE | ICE */
        mov     r0,r9
        mov     #8,r0
        or      r9,r0                        /* OCI */
        mov.l   r0,@r8
        nop
        nop
        nop
        nop
        mov.l   @r6,r4
        ck32    r4,0x66666666,12
        /* 7. instruction cache: patched code stays stale until ICI */
        LIT32   r10,fn
        jsr     @r10
        nop
        mov     r0,r4
        ckI     r4,1,13
        LIT32   r11,fn
        LIT32   r12,0xA0000000
        or      r12,r11                      /* uncached alias of the function */
        mov.l   w2_a,r3
        mov.w   r3,@r11
        mov.l   @r11,r4                      /* (make sure the store has been issued) */
        jsr     @r10
        nop
        mov     r0,r4
        ckI     r4,1,14                      /* the old instruction is still in the I-cache */
        mov.l   @r8,r0
        mov     r0,r9
        mov.l   ici_v,r0
        or      r9,r0
        mov.l   r0,@r8                       /* ICI */
        nop
        nop
        nop
        nop
        jsr     @r10
        nop
        mov     r0,r4
        ckI     r4,2,15
        /* 8. store queue: eight words to SQ0, PREF, then read the destination through P2 */
        LIT32   r1,0xE0500200
        LIT32   r3,0x1000
        mov     #8,r5
2:      mov.l   r3,@r1
        add     #4,r1
        add     #1,r3
        dt      r5
        bf      2b
        LIT32   r8,QACR0_A
        mov     #0,r0
        mov.l   r0,@r8
        LIT32   r1,0xE0500200
        pref    @r1
        LIT32   r2,0xA0500200
        LIT32   r3,0x1000
        mov     #8,r5
3:      mov.l   @r2,r4
        cmp/eq  r3,r4
        bt      4f
        fail    16
4:      add     #4,r2
        add     #1,r3
        dt      r5
        bf      3b
        /* 9. QACR0 / QACR1 keep the AREA field (bits 4:2) only: the reserved bits read 0 */
        LIT32   r8,QACR0_A
        mov     #-1,r1
        mov.l   r1,@r8
        mov.l   @r8,r4
        ckI     r4,0x1C,17
        mov     #0x14,r1
        mov.l   r1,@r8
        mov.l   @r8,r4
        ckI     r4,0x14,20
        mov     #-1,r1
        mov.l   r1,@r8
        LIT32   r9,QACR0_A+4
        mov     #0x2D,r1
        mov.l   r1,@r9
        mov.l   @r9,r4
        ckI     r4,0x0C,18
        mov.l   @r8,r4
        ckI     r4,0x1C,19                   /* QACR0 unchanged by the QACR1 write */
        pass

        .align  3
fn:     mov     #1,r0
        rts
        nop
        .align  2
exit_a: .long   0x1FFF0000
w2_a:   .long   0x0000E002                   /* mov #2,r0 */
ici_v:  .long   0x00000800
