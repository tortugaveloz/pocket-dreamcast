@ Both interrupt lines high from reset. Reset leaves I and F set (supervisor mode), so the start-up runs; each
@ interrupt is taken when its bit is cleared, before the instruction that follows, and the handler's link register is
@ that instruction's address + 4.
@ fiq=0
@ irq=0
@ expect r0=000000d3
@ expect r1=00000003
@ expect r2=00000054
@ expect r3=00000013
@ expect r4=00000092
@ expect r8_fiq=0000004c
@ expect r9_fiq=00000093
@ expect r10_fiq=000000d1
@ expect spsr_fiq=00000093
@ expect spsr_irq=00000013
@ expect cpsr=00000013
.include "arm_test.inc"
    VECTORS
und_h:
swi_h:
    b bad
reset:                              @ 0x30
    msr CPSR_f, #0
    mrs r0, CPSR
    mov r1, #1
    mov r2, #0
    mov r3, #0
    msr CPSR_c, #0x93               @ F clear
    add r1, r1, #1                  @ 0x48: the FIQ comes before this one
    msr CPSR_c, #0x13               @ I clear
    add r1, r1, #1                  @ 0x50: the IRQ comes before this one
    HALT
fiq_h:
    mov r8, lr
    mrs r9, SPSR
    mrs r10, CPSR
    FIQ_OFF
    subs pc, lr, #4
irq_h:
    mov r2, lr
    mrs r3, SPSR
    mrs r4, CPSR
    IRQ_OFF
    subs pc, lr, #4
.ltorg
