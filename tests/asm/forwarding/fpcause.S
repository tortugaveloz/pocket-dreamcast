/* SH-4 FPSCR Cause describes the most recent arithmetic op. Flag
 * keeps all sticky exceptions. Exercise out-of-order completions.
 * TBARGS: +cache +bgap=4 */
#include "sys.inc"
        .text
        .globl _start
_start:
        LIT32 r14,EXITA
        LIT32 r1,0x00040000
        LIT32 r4,0x40000000
        LIT32 r5,0x40800000
        LIT32 r6,0x33000000
        LIT32 r7,0x3f800001
        LIT32 r8,0x7f800000
        mov #8,r11
loop:
        lds r1,fpscr
        lds r4,fpul
        fsts fpul,fr2
        fldi1 fr0
        fldi1 fr1
        fsqrt fr2
        fadd fr0,fr1
        sts fpscr,r3
        ck32 r3,0x00040004,1

        lds r1,fpscr
        lds r5,fpul
        fsts fpul,fr2
        lds r6,fpul
        fsts fpul,fr0
        fldi1 fr1
        fsqrt fr2
        fadd fr0,fr1
        sts fpscr,r3
        ck32 r3,0x00041004,2

        lds r1,fpscr
        lds r7,fpul
        fsts fpul,fr4
        fsts fpul,fr5
        fldi0 fr1
        fldi1 fr0
        fmul fr4,fr5
        fcmp/gt fr1,fr0
        sts fpscr,r3
        ck32 r3,0x00040004,3

        lds r1,fpscr
        lds r4,fpul
        fsts fpul,fr2
        fldi0 fr1
        fldi1 fr0
        fsqrt fr2
        fcmp/gt fr1,fr0
        sts fpscr,r3
        ck32 r3,0x00040004,4

        /* FLDI makes the compare issue one clock sooner with forwarding.
         * 0 times infinity sets Flag.V. The younger FCMP clears Cause. */
        lds r1,fpscr
        lds r8,fpul
        fsts fpul,fr1
        fldi0 fr2
        fmul fr2,fr1
        nop
        nop
        fldi1 fr3
        fcmp/eq fr3,fr3
        sts fpscr,r3
        ck32 r3,0x00040040,5

        dt r11
        bt done
        bra loop
        nop
done:
        pass
