/* TBARGS: +cache */
/* fpfill1: a store (FP FMOV or integer MOV) to a word of a data cache line while the line is being filled, at every delay from the miss: the store must reach the line (the next load of the word gets the
 * stored value, by an integer load and by an FP load).  Cold lines (never touched before), the miss is an FMOV load or an integer load of the first word of the line, then d dependent adds (0 .. 39: the store arrives during the
 * request, the fill, the tag write and the clocks behind it), a store of word 0 / 3 / 7 of the line, then the loads of the same word.  Found by the random FP mixes with the hit under fill of the data
 * cache miss path (docs/soc-cpu200.md 13.1): the FP store (a cache maintenance micro-operation in the data cache) did not reach the fill's dirty logic, and the tag was written as valid in the clock
 * of a store that had just been seen.  Exit 0 = pass. */
#include "sys.inc"
        .macro  BLK d, kind, woff, mk, mo
        add     #1,r2                   /* the value to store (distinct per block) */
        lds     r2,fpul
        fsts    fpul,fr7
        mov     r8,r9
        add     #\woff,r9              /* the word */
        .if     \mk
        mov.l   @(\mo,r8),r3                  /* the miss: starts the fill of the line (integer load) */
        .else
        mov     r8,r7
        .if     \mo
        add     #\mo,r7
        .endif
        fmov.s  @r7,fr14                /* the miss: starts the fill of the line (FP load) */
        .endif
        .rept   \d
        add     #1,r1                   /* (dependent: one clock each) */
        .endr
        .if     \kind
        mov.l   r2,@r9                  /* integer store */
        .else
        fmov.s  fr7,@r9                 /* FP store */
        .endif
        mov.l   @r9,r4                  /* load back, integer */
        fmov.s  @r9,fr3                 /* load back, FP */
        flds    fr3,fpul
        sts     fpul,r6
        cmp/eq  r2,r4
        bt      1f
        fail    1
1:      cmp/eq  r2,r6
        bt      2f
        fail    2
2:      mov.l   @r9,r4                  /* and once more, later */
        cmp/eq  r2,r4
        bt      3f
        fail    3
3:      add     #32,r8                  /* next cold line */
        .endm
        .text
        .globl _start
_start:
        LIT32   r14,EXITA
        LIT32   r15,0x8C700000
        LIT32   r13,0xFF00001C
        mov     #9,r0
        shll8   r0
        add     #9,r0                   /* 0x909: OCE, ICE */
        mov.l   r0,@r13
        nop
        nop
        nop
        nop
        LIT32   r8,0x8C600000           /* line pointer */
        LIT32   r2,0xC0DE0001
        .irp    d,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39
        .irp    w,0,12,28
        BLK     \d,0,\w,0,0
        BLK     \d,1,\w,0,0
        BLK     \d,0,\w,1,0
        BLK     \d,1,\w,1,0
        BLK     \d,0,\w,0,28
        BLK     \d,1,\w,0,28
        BLK     \d,0,\w,1,28
        BLK     \d,1,\w,1,28
        .endr
        .endr
        pass
