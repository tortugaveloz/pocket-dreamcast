        .text
        .globl _start
_start:
        mov     #5,r1
        mov     #7,r2
        add     r1,r2
        mov.l   res_addr,r3
        mov.l   r2,@r3
        mov     #0,r4
        mov.l   exit_addr,r5
        mov.l   r4,@r5
1:      bra     1b
        nop
        .align  2
res_addr:  .long 0x00500000
exit_addr: .long 0x1FFF0000
