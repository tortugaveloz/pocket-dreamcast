/* FSCHG toggles SZ for an immediately following FPSCR read, including
 * delay slots and both forms of STS. TBARGS: +cache +bgap=4 */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exitptr,r14
        mov.l   stack,r15
        LIT32   r1,0x00040000
        lds     r1,fpscr
        LIT32   r3,0x00100000
        mov     #8,r10
        .align  4
again:
        fschg
        sts     fpscr,r1
        and     r3,r1
        ck32    r1,0x00100000,1

        fschg
        nop
        sts     fpscr,r1
        and     r3,r1
        ck32    r1,0,2

        bra     target
        fschg
target:
        sts     fpscr,r1
        and     r3,r1
        ck32    r1,0x00100000,3

        fschg
        sts.l   fpscr,@-r15
        mov.l   @r15+,r1
        and     r3,r1
        ck32    r1,0,4

        fschg
        fschg
        sts     fpscr,r1
        and     r3,r1
        ck32    r1,0,5

        dt      r10
        bt      finish
        bra     again
        nop
finish:
        pass
        .align  2
exitptr:.long   EXITA
stack:  .long   0x00520000
