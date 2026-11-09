/* bank2: LDC Rm,Rn_BANK then switch RB: the value is visible in the other bank */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        mov     #77,r1
        ldc     r1,r5_bank
        stc     sr,r2
        LIT32   r3,0xDFFFFFFF
        and     r3,r2
        ldc     r2,sr
        ckI     r5,77,1
        pass
        .align  2
exit_a: .long   EXITA
