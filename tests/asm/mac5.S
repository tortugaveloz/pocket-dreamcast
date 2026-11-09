/* mac5: MAC.L with S = 1 (48-bit saturating accumulate) on negative accumulators. The manual's MAC.L: with S = 1 the
 * accumulator is the 48-bit signed value MACH[15:0]:MACL, the sum is clamped to 0xFFFF8000_00000000..0x00007FFF_FFFFFFFF,
 * MACH[31:16] are kept. Exit code 0 = pass. */
#include "sys.inc"
#define A0  0x00500000
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r1,A0
        mov     #-1,r0
        mov.l   r0,@r1                       /* A0+0:  -1 */
        mov     #1,r0
        mov.l   r0,@(4,r1)                   /* A0+4:  1 */
        mov     #3,r0
        mov.l   r0,@(8,r1)                   /* A0+8:  3 */
        mov     #-5,r0
        mov.l   r0,@(12,r1)                  /* A0+12: -5 */
        LIT32   r0,0x40000000
        mov.l   r0,@(16,r1)                  /* A0+16: 2^30 */
        sets
        /* 1. 0 + (-1)(1) = -1: MACH = 0000FFFF, MACL = FFFFFFFF */
        clrmac
        mov     r1,r4
        mov     r1,r5
        add     #4,r5
        mac.l   @r4+,@r5+
        sts     macl,r6
        sts     mach,r7
        ckI     r6,-1,1
        ck32    r7,0x0000FFFF,2
        /* 2. -1 + (1)(3) = 2 (a negative accumulator plus a positive product) */
        mac.l   @r4+,@r5+
        sts     macl,r6
        sts     mach,r7
        ckI     r6,2,3
        ckI     r7,0,4
        /* 3. -6 + (1)(1)... : accumulate -5 * 1 twice from 0, then + 3 * 1 = -7 */
        clrmac
        mov     r1,r4
        add     #12,r4                       /* -5 */
        mov     r1,r5
        add     #4,r5                        /* 1 */
        mac.l   @r4+,@r5+                    /* -5 */
        add     #-4,r4
        add     #-4,r5
        mac.l   @r4+,@r5+                    /* -10 */
        mov     r1,r4
        add     #8,r4                        /* 3 */
        mov     r1,r5
        add     #4,r5                        /* 1 */
        mac.l   @r4+,@r5+                    /* -7 */
        sts     macl,r6
        sts     mach,r7
        ckI     r6,-7,5
        ck32    r7,0x0000FFFF,6
        /* 4. MACH[31:16] are kept: MACH = 12340000 (acc 0) + (-1)(1) -> MACH = 1234FFFF, then + (2^30)(2^30) saturates
         *    to 00007FFF_FFFFFFFF in the low 48 bits */
        LIT32   r0,0x12340000
        lds     r0,mach
        mov     #0,r0
        lds     r0,macl
        mov     r1,r4
        mov     r1,r5
        add     #4,r5
        mac.l   @r4+,@r5+
        sts     mach,r7
        ck32    r7,0x1234FFFF,7
        mov     r1,r4
        add     #16,r4
        mov     r4,r5
        mac.l   @r4+,@r5+                    /* -1 + 2^60 > 2^47 - 1 */
        sts     macl,r6
        sts     mach,r7
        ckI     r6,-1,8
        ck32    r7,0x12347FFF,9
        /* 5. the negative limit: acc = -2^47 + 1, + (-1)(1) = -2^47 (exact), + (-1)(1) saturates */
        LIT32   r0,0x00008000
        lds     r0,mach
        mov     #1,r0
        lds     r0,macl
        mov     r1,r4
        mov     r1,r5
        add     #4,r5
        mac.l   @r4+,@r5+
        sts     macl,r6
        sts     mach,r7
        ckI     r6,0,10
        ck32    r7,0x00008000,11
        mov     r1,r4
        mov     r1,r5
        add     #4,r5
        mac.l   @r4+,@r5+
        sts     macl,r6
        sts     mach,r7
        ckI     r6,0,12
        ck32    r7,0x00008000,13
        clrs
        pass
        .align  2
exit_a: .long   0x1FFF0000
