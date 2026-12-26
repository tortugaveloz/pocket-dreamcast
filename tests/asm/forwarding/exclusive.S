/* SH-4 FSQRT, FSRRA, exact double compares next to conversions, skipped operation and replay. */
#include "sys.inc"
        .text
        .globl _start
_start:
        LIT32 r14,EXITA
        LIT32 r1,0x00040000
        LIT32 r2,0x000c0000
        LIT32 r3,0x3ff00000
        LIT32 r4,0x40200000
        LIT32 r5,0x40000000
        LIT32 r6,0x7fc00001
        mov.l ptr,r10
        mov #3,r11
        .align 5
loop:
        lds r1,fpscr
        lds r6,fpul
        fsts fpul,fr7
        fmov.s @r10,fr2
        .word 0xf27d              /* FSRRA FR2, 1 / sqrt(4) */
        flds fr2,fpul
        sts fpul,r8
        ck32 r8,0x3f000000,1
        fmov.s @r10,fr2
        sett
        bt skip
        .word 0xf27d
skip:   fsqrt fr2
        flds fr2,fpul
        sts fpul,r8
        ck32 r8,0x40000000,2
        fldi0 fr3
        .word 0xf37d              /* First pass yields zero, second divides one by zero */
        sts fpscr,r8
        ck32 r8,0x00048020,3
        flds fr3,fpul
        sts fpul,r8
        ck32 r8,0x7f800000,4
        lds r4,fpul
        fsts fpul,fr0
        fldi0 fr1
        lds r5,fpul
        fsts fpul,fr2
        fldi0 fr3
        lds r3,fpul
        fsts fpul,fr4
        fsts fpul,fr6
        mov #1,r7
        lds r7,fpul
        fsts fpul,fr5
        fldi0 fr7
        lds r2,fpscr
        fdiv dr2,dr0
        fsqrt dr0
        fcmp/eq dr2,dr0
        movt r8
        ckI r8,1,5
        fcnvds dr0,fpul
        fcmp/gt dr6,dr4           /* differ in the bottom bit of the double */
        movt r8
        ckI r8,1,6
        sts fpul,r8
        ck32 r8,0x40000000,7
        bra target
        fcmp/eq dr4,dr6
target: movt r8
        ckI r8,0,8
        dt r11
        bt done
        bra loop
        nop
done:   pass
        .align 2
ptr:    .long data
        .data
        .balign 32
data:   .long 0x40800000
