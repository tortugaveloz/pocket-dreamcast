@ An IRQ taken while the program is in IRQ mode itself: the mode's link register is overwritten (the program's own
@ value is lost) and its SPSR takes the CPSR of the moment. The random programs never do this (tools/gen_arm.py keeps
@ I set while the body is in IRQ mode).
@ irq=7
@ expect r0=00000002
@ expect r1=0000004c
@ expect r2=0000004c
@ expect r3=60000052
@ expect r4=600000d2
@ expect r14_irq=0000004c
@ expect spsr_irq=60000052
@ expect cpsr=60000052
.include "arm_test.inc"
    VECTORS
und_h:
swi_h:
fiq_h:
    b bad
reset:                              @ 0x30
    msr CPSR_c, #0xd2               @ IRQ mode
    msr CPSR_f, #0x60000000         @ Z and C
    mov lr, #0x1200
    mov r0, #0
    msr CPSR_c, #0x52               @ I clear
    add r0, r0, #1                  @ the seventh instruction with the reset vector's branch: the line goes high after it
    add r0, r0, #1                  @ 0x48: the IRQ comes before this one
    mov r1, lr
    HALT
irq_h:
    mov r2, lr
    mrs r3, SPSR
    mrs r4, CPSR
    IRQ_OFF
    subs pc, lr, #4
.ltorg
