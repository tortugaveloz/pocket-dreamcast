/* TBARGS: +cache */
/* cache2: a replayed instruction resumes at the micro-op that missed. MAC.L / MAC.W load from two addresses that map to the
 * same line of the direct-mapped operand cache (16 KiB apart): replaying from the first load would evict each operand with the
 * other for ever. Once in a normal position and once in a delay slot. Exit code 0 = pass. */
#include "sys.inc"
#define A0  0x00500000
#define B0  0x00504000
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r1,A0
        LIT32   r2,B0
        mov     #3,r0
        mov.l   r0,@r1
        mov     #5,r0
        mov.l   r0,@r2
        mov     #7,r0
        mov.l   r0,@(4,r1)
        mov     #11,r0
        mov.l   r0,@(4,r2)
        clrmac
        mov     r1,r4
        mov     r2,r5
        mac.l   @r4+,@r5+
        sts     macl,r6
        ckI     r6,15,1
        mac.l   @r4+,@r5+
        sts     macl,r6
        ckI     r6,92,2                      /* 15 + 7 * 11 */
        /* the same pair in a delay slot */
        clrmac
        mov     r1,r4
        mov     r2,r5
        bra     1f
        mac.l   @r4+,@r5+
        fail    3
1:      sts     macl,r6
        ckI     r6,15,4
        /* MAC.W */
        clrmac
        mov     r1,r4
        mov     r2,r5
        mac.w   @r4+,@r5+
        sts     macl,r6
        ckI     r6,15,5
        pass
        .align  2
exit_a: .long   0x1FFF0000
