@ FIQ and IRQ go high after the same instruction, both enabled: the FIQ is taken first; its entry sets I, so the IRQ
@ waits for the FIQ handler's return and is then taken before the interrupted instruction runs (the same link value).
@ fiq=5
@ irq=5
@ expect r0=00000001
@ expect r1=00000001
@ expect r2=00000044
@ expect r3=00000013
@ expect r4=00000002
@ expect r5=00000044
@ expect r6=00000002
@ expect r7=00000013
@ expect r9=00d10000
@ expect r9_fiq=000000d1
@ expect r10=00000092
.include "arm_test.inc"
    VECTORS
und_h:
swi_h:
    b bad
reset:                              @ 0x30
    msr CPSR_f, #0
    mov r0, #0
    mov r6, #0
    msr CPSR_c, #0x13               @ the fifth instruction with the reset vector's branch
    add r0, r0, #1                  @ 0x40
    HALT
fiq_h:
    add r6, r6, #1
    mov r1, r6
    mov r2, lr
    mrs r3, SPSR
    mrs r9, CPSR                    @ r8 and r9 of the FIQ bank
    mov r8, #0x8000
    str r9, [r8, #1]                @ an unaligned store goes to the word
    FIQ_OFF
    subs pc, lr, #4
irq_h:
    add r6, r6, #1
    mov r4, r6
    mov r5, lr
    mrs r7, SPSR
    mrs r10, CPSR
    mov r9, #0x8000
    ldr r9, [r9, #2]                @ what the FIQ handler stored, rotated by 16
    IRQ_OFF
    subs pc, lr, #4
.ltorg
