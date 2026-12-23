/* TBARGS: +cache +bgap=4 */
/* Single precision, DN set, no enables. Check signaling NaN, both FPSCR
 * read forms, T, sticky I and V, and skipped and delay-slot compares. */
#include "sys.inc"
        .text
        .globl _start
_start:
        LIT32 r14,EXITA
        LIT32 r15,0x00500800
        LIT32 r1,0x00040000
        LIT32 r2,0x7fc00001
        LIT32 r3,0x3f800001
        LIT32 r4,0x40000000
        mov #6,r10
        .align 5
loop:
        lds r1,fpscr
        lds r2,fpul
        fsts fpul,fr0
        fldi1 fr1
        fcmp/eq fr0,fr1
        sts fpscr,r8
        movt r9
        ck32 r8,0x00050040,1
        ckI r9,0,2
        fcmp/eq fr1,fr1
        sts.l fpscr,@-r15
        movt r9
        mov.l @r15+,r8
        ck32 r8,0x00040040,3
        ckI r9,1,4
        lds r1,fpscr
        lds r3,fpul
        fsts fpul,fr2
        fsts fpul,fr3
        fmul fr3,fr2
        fcmp/gt fr1,fr0
        sts fpscr,r8
        ck32 r8,0x00050044,5
        lds r1,fpscr
        lds r4,fpul
        fsts fpul,fr4
        fsqrt fr4
        fcmp/eq fr0,fr1
        sts.l fpscr,@-r15
        mov.l @r15+,r8
        ck32 r8,0x00050044,6
        lds r1,fpscr
        lds r3,fpul
        fsts fpul,fr2
        fsts fpul,fr3
        sett
        fmul fr3,fr2
        bt skip
        fcmp/gt fr1,fr0
skip:   sts fpscr,r8
        ck32 r8,0x00041004,7
        lds r1,fpscr
        lds r4,fpul
        fsts fpul,fr4
        fsqrt fr4
        bra taken
        fcmp/eq fr0,fr1
taken:  sts fpscr,r8
        ck32 r8,0x00050044,8
        dt r10
        bt done
        bra loop
        nop
done:   pass
