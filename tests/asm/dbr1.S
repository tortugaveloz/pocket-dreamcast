/* TBARGS: +cache */
/* dbr1: LDC Rm,DBR / STC DBR,Rn (the debug base register, privileged): written and read back, independent of the other system registers and of the FPU commands in between.  Exit code 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        LIT32   r1,0x8C123456
        ldc     r1,dbr
        fldi1   fr1
        fadd    fr1,fr1
        stc     dbr,r2
        ck32    r2,0x8C123456,1
        LIT32   r3,0x00000001
        ldc     r3,dbr
        ldc     r1,vbr
        stc     dbr,r4
        ck32    r4,0x00000001,2
        stc     vbr,r5
        ck32    r5,0x8C123456,3
        mov     #0,r1
        ldc     r1,vbr
        stc     dbr,r6
        ck32    r6,0x00000001,4
        pass
        .align  2
exit_a: .long   EXITA
