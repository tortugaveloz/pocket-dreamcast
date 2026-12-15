/* TBARGS: +cache */
/* pop2: 15 back-to-back `mov.l @r15+,rN` (R0-R14) from a COLD data cache at every word offset of the line, the frame written by stores just before (the interrupt epilogue): each register gets its own
 * word (every pop is two micro-operations: the load and the pointer update, the next pop's address is the updated pointer). Exit code = a mask of the registers that got a wrong word, 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   ccr_a,r13
        mov.l   ccrv_a,r0
        mov.l   r0,@r13
        nop
        nop
        nop
        nop
        mov.l   rnd_a,r1
        mov     #0,r0
        mov.l   r0,@r1                  /* round = 0 */
1:      mov.l   rnd_a,r1
        mov.l   @r1,r9                  /* the frame starts at word offset r9 of the line */
        mov.l   buf_a,r15
        mov     r9,r0
        shll2   r0
        add     r0,r15                  /* r15 = frame start */
        mov     r15,r11
        mov     #15,r10
        mov.l   m1_a,r8
        mov     #1,r7
2:      mov     r7,r0
        mul.l   r0,r8
        sts     macl,r0
        add     r9,r0
        mov.l   r0,@r11
        add     #4,r11
        add     #1,r7
        dt      r10
        bf      2b
        mov     r15,r1
        ocbi    @r1
        add     #32,r1
        ocbi    @r1
        add     #32,r1
        ocbi    @r1
        nop
        nop
        nop
        mov.l   @r15+,r0
        mov.l   @r15+,r1
        mov.l   @r15+,r2
        mov.l   @r15+,r3
        mov.l   @r15+,r4
        mov.l   @r15+,r5
        mov.l   @r15+,r6
        mov.l   @r15+,r7
        mov.l   @r15+,r8
        mov.l   @r15+,r9
        mov.l   @r15+,r10
        mov.l   @r15+,r11
        mov.l   @r15+,r12
        mov.l   @r15+,r13
        mov.l   @r15+,r14
        mov.l   res_a,r15
        mov.l   r0,@-r15
        mov.l   r1,@-r15
        mov.l   r2,@-r15
        mov.l   r3,@-r15
        mov.l   r4,@-r15
        mov.l   r5,@-r15
        mov.l   r6,@-r15
        mov.l   r7,@-r15
        mov.l   r8,@-r15
        mov.l   r9,@-r15
        mov.l   r10,@-r15
        mov.l   r11,@-r15
        mov.l   r12,@-r15
        mov.l   r13,@-r15
        mov.l   r14,@-r15
        mov.l   rnd_a,r1
        mov.l   @r1,r9
        mov.l   buf_a,r12
        mov     r9,r0
        shll2   r0
        add     r0,r12                  /* the frame again (cached or not: the words are in memory) */
        mov     #0,r6
        mov     #15,r10
        mov     #0,r7                   /* register number */
        mov.l   @(0,r12),r11
        mov.l   @(56,r15),r2
        cmp/eq  r11,r2
        bt      Lc0
        mov     #1,r3
        or      r3,r6
Lc0:
        mov.l   @(4,r12),r11
        mov.l   @(52,r15),r2
        cmp/eq  r11,r2
        bt      Lc1
        mov     #2,r3
        or      r3,r6
Lc1:
        mov.l   @(8,r12),r11
        mov.l   @(48,r15),r2
        cmp/eq  r11,r2
        bt      Lc2
        mov     #4,r3
        or      r3,r6
Lc2:
        mov.l   @(12,r12),r11
        mov.l   @(44,r15),r2
        cmp/eq  r11,r2
        bt      Lc3
        mov     #8,r3
        or      r3,r6
Lc3:
        mov.l   @(16,r12),r11
        mov.l   @(40,r15),r2
        cmp/eq  r11,r2
        bt      Lc4
        mov     #16,r3
        or      r3,r6
Lc4:
        mov.l   @(20,r12),r11
        mov.l   @(36,r15),r2
        cmp/eq  r11,r2
        bt      Lc5
        mov     #32,r3
        or      r3,r6
Lc5:
        mov.l   @(24,r12),r11
        mov.l   @(32,r15),r2
        cmp/eq  r11,r2
        bt      Lc6
        mov     #64,r3
        or      r3,r6
Lc6:
        mov.l   @(28,r12),r11
        mov.l   @(28,r15),r2
        cmp/eq  r11,r2
        bt      Lc7
        mov     #64,r3
        or      r3,r6
Lc7:
        mov.l   @(32,r12),r11
        mov.l   @(24,r15),r2
        cmp/eq  r11,r2
        bt      Lc8
        mov     #64,r3
        or      r3,r6
Lc8:
        mov.l   @(36,r12),r11
        mov.l   @(20,r15),r2
        cmp/eq  r11,r2
        bt      Lc9
        mov     #64,r3
        or      r3,r6
Lc9:
        mov.l   @(40,r12),r11
        mov.l   @(16,r15),r2
        cmp/eq  r11,r2
        bt      Lc10
        mov     #64,r3
        or      r3,r6
Lc10:
        mov.l   @(44,r12),r11
        mov.l   @(12,r15),r2
        cmp/eq  r11,r2
        bt      Lc11
        mov     #64,r3
        or      r3,r6
Lc11:
        mov.l   @(48,r12),r11
        mov.l   @(8,r15),r2
        cmp/eq  r11,r2
        bt      Lc12
        mov     #64,r3
        or      r3,r6
Lc12:
        mov.l   @(52,r12),r11
        mov.l   @(4,r15),r2
        cmp/eq  r11,r2
        bt      Lc13
        mov     #64,r3
        or      r3,r6
Lc13:
        mov.l   @(56,r12),r11
        mov.l   @(0,r15),r2
        cmp/eq  r11,r2
        bt      Lc14
        mov     #64,r3
        or      r3,r6
Lc14:
        tst     r6,r6
        bt      5f
        mov.l   exit_a,r14
        mov     r6,r0
        mov.l   r0,@r14
99:     bra     99b
        nop
5:      add     #1,r9
        mov     r9,r0
        mov.l   rnd_a,r1
        mov.l   r0,@r1
        mov     #17,r2
        cmp/eq  r2,r9
        bf      1b
        mov.l   exit_a,r14
        mov     #0,r0
        mov.l   r0,@r14
98:     bra     98b
        nop
        .align  2
exit_a: .long   EXITA
ccr_a:  .long   0xFF00001C
ccrv_a: .long   0x00000909
m1_a:   .long   0x1111
buf_a:  .long   0x8C601FE0
res_a:  .long   0x8C700000
rnd_a:  .long   0x8C710000
