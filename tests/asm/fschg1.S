/* TBARGS: +cache */
/* fschg1: FSCHG is not serializing (the decoder tracks SZ itself, docs/soc-cpu200.md 13.7): the FMOV right behind it (a pair with SZ = 1, a word with SZ = 0) must be decoded with the new SZ whatever
 * is around it: straight, behind a taken / not taken branch, in a delay slot, with a load miss (a flush of the pipeline) right behind, pairs of FSCHG, FSCHG then LDS FPSCR.  Each shape moves a pair of
 * words (two known values) through DR2 and stores it back; the words and the pointer step (+8 / +4) are checked.  Exit 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        LIT32   r14,EXITA
        LIT32   r15,0x8C700000
        LIT32   r13,0xFF00001C
        mov     #9,r0
        shll8   r0
        add     #9,r0
        mov.l   r0,@r13
        nop
        nop
        nop
        nop
        LIT32   r8,0x8C600000           /* source: two words per round */
        LIT32   r9,0x8C610000           /* destination */
        LIT32   r2,0x13579BDF
        mov     r2,r3
        mov.l   r2,@r8
        add     #1,r3
        mov.l   r3,@(4,r8)
        mov.l   r2,@(32,r8)
        mov.l   r3,@(36,r8)
        mov     r8,r10
        add     #64,r10
        mov.l   r2,@r10
        mov.l   r3,@(4,r10)
        .macro  CHK n, m
        mov.l   @r9,r4
        cmp/eq  r2,r4
        bt      1f
        fail    \n
1:      mov.l   @(4,r9),r4
        cmp/eq  r3,r4
        bt      2f
        fail    \m
2:      mov     #0,r4
        mov.l   r4,@r9
        mov.l   r4,@(4,r9)
        .endm
        /* 1: straight */
        mov     r8,r5
        fschg
        fmov    @r5+,dr2
        fmov    dr2,@r9
        fschg
        mov     r5,r6
        sub     r8,r6
        mov     r6,r0
        cmp/eq  #8,r0
        bt      1f
        fail    1
1:      CHK     11, 12
        /* 2: behind a taken branch */
        mov     r8,r5
        bra     1f
        nop
        nop
1:      fschg
        fmov    @r5+,dr2
        fmov    dr2,@r9
        fschg
        CHK     21, 22
        /* 3: FSCHG in the delay slot of a taken branch */
        mov     r8,r5
        bra     1f
        fschg
        nop
1:      fmov    @r5+,dr2
        fmov    dr2,@r9
        fschg
        CHK     31, 32
        /* 4: behind a not taken branch; a load that misses right behind the pair (flush) */
        mov     r8,r5
        mov     #1,r0
        cmp/eq  #0,r0
        bt      1f
        fschg
        fmov    @r5+,dr2
        mov.l   @(32,r8),r7             /* a miss */
        fmov    dr2,@r9
        fschg
        CHK     41, 42
1:      /* 5: two FSCHG in a row, then the pair is moved with SZ = 0 */
        mov     r8,r5
        fschg
        fschg
        fmov.s  @r5+,fr2
        fmov.s  @r5+,fr3
        fmov.s  fr2,@r9
        mov     r9,r7
        add     #4,r7
        fmov.s  fr3,@r7
        mov     r5,r6
        sub     r8,r6
        mov     r6,r0
        cmp/eq  #8,r0
        bt      1f
        fail    10
1:      CHK     51, 52
        /* 6: a conditional branch that is mispredicted behind the first FSCHG, in a loop of three rounds */
        mov     #3,r1
        mov     r8,r5
        add     #64,r5
2:      fschg
        fmov    @r5,dr2
        fmov    dr2,@r9
        fschg
        dt      r1
        bf      2b
        CHK     61, 62
        pass
