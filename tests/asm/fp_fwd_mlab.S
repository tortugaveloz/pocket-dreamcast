/* TBARGS: +cache +bgap=4 */
/* Exercise load, quick and arithmetic dependencies, both FP banks,
 * the third FMAC source and a store while the source is being produced. */
#include "sys.inc"
        .text
        .globl _start
_start:
        LIT32   r14,EXITA
        mov.l   data_addr,r4
        mov.l   dest_addr,r5
        fmov.s  @r4,fr0
        fmov    fr0,fr1
        fadd    fr0,fr1
        fmov.s  fr1,@r5
        mov.l   @r5,r7
        ck32    r7,0x40800000,1

        fldi1   fr2
        fldi1   fr0
        fmac    fr0,fr1,fr2
        fneg    fr2
        fmov.s  fr2,@r5
        mov.l   @r5,r7
        ck32    r7,0xc0a00000,2

        frchg
        fldi1   fr2
        fmul    fr2,fr2
        flds    fr2,fpul
        sts     fpul,r7
        ck32    r7,0x3f800000,3
        frchg
        flds    fr2,fpul
        sts     fpul,r7
        ck32    r7,0xc0a00000,4
        pass
        .align  2
data_addr: .long source
dest_addr: .long dest
        .data
        .balign 32
source: .long 0x40000000
        .balign 32
dest:   .long 0
