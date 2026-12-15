/* TBARGS: +cache */
/* pop1: the epilogue of Sega's interrupt handler: back-to-back `lds.l @r15+,macl; lds.l @r15+,mach; ldc.l @r15+,vbr; ldc.l @r15+,gbr; lds.l @r15+,pr; ldc.l @r15+,spc; ldc.l @r15+,ssr` (pointer
 * update loads in a row, special register targets), the frame at every word offset of a cache line (the misses at a line boundary replay): every register must get its own word (found by the JSR attract
 * of the whole-SoC simulation: the VBR pop got the word of the pop before it, docs/soc-cpu200.md 4.3). Exit 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   ccr_a,r13
        mov.l   ccrv_a,r0
        mov.l   r0,@r13                 /* CCR: OCE, ICE */
        nop
        nop
        nop
        nop
        mov     #0,r9                   /* round */
        mov.l   buf_a,r8
1:      /* the frame: seven words 0x1000 * k + round at buf + 4 * (round + 3 * k) ... filled behind the cache with stores */
        mov     r8,r1
        mov     r9,r0
        shll2   r0
        add     r0,r1                   /* frame start = buf + 4 * round */
        mov     r1,r2
        mov     #1,r3
        mov.l   m1_a,r5                 /* 0x1111 */
        mov     #7,r6
2:      mov     r3,r4
        mul.l   r4,r5
        sts     macl,r4
        add     r9,r4
        mov.l   r4,@r2
        add     #4,r2
        add     #1,r3
        dt      r6
        bf      2b
        mov     r1,r15                  /* pops from here */
        lds.l   @r15+,macl
        lds.l   @r15+,mach
        ldc.l   @r15+,vbr
        ldc.l   @r15+,gbr
        lds.l   @r15+,pr
        ldc.l   @r15+,spc
        ldc.l   @r15+,ssr
        mov     r15,r12
        sts     macl,r0
        mov.l   @r1,r2
        cmp/eq  r2,r0
        bt      3f
        fail    1
3:      sts     mach,r0
        mov.l   @(4,r1),r2
        cmp/eq  r2,r0
        bt      4f
        fail    2
4:      stc     vbr,r0
        mov.l   @(8,r1),r2
        cmp/eq  r2,r0
        bt      5f
        fail    3
5:      stc     gbr,r0
        mov.l   @(12,r1),r2
        cmp/eq  r2,r0
        bt      6f
        fail    4
6:      sts     pr,r0
        mov.l   @(16,r1),r2
        cmp/eq  r2,r0
        bt      7f
        fail    5
7:      stc     spc,r0
        mov.l   @(20,r1),r2
        cmp/eq  r2,r0
        bt      8f
        fail    6
8:      stc     ssr,r0
        mov.l   @(24,r1),r2
        mov.l   ssrm_a,r3               /* (SSR holds only the bits SR defines) */
        and     r3,r0
        and     r3,r2
        cmp/eq  r2,r0
        bt      9f
        fail    7
9:      mov     r1,r0
        add     #28,r0
        cmp/eq  r0,r12
        bt      10f
        fail    8
10:     mov.l   sp_a,r15
        add     #1,r9
        mov     #17,r0
        cmp/eq  r0,r9
        bf      1b
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x8C700000
ccr_a:  .long   0xFF00001C
ccrv_a: .long   0x00000909
m1_a:   .long   0x1111
ssrm_a: .long   0x700083F3
buf_a:  .long   0x8C601FF0
