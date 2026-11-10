@ SWI and the undefined instruction trap from user mode: the link register is the instruction's address + 4, the SPSR
@ is the user's CPSR, the entry sets I and leaves F and the flags. User mode cannot change the control field of the
@ CPSR, and the old TEQP form (a compare with r15 as destination) does nothing there.
@ expect r0=90000010
@ expect r1=90000010
@ expect r2=20000010
@ expect r3=20000010
@ expect r4=00000064
@ expect r5=20000010
@ expect r6=20000093
@ expect r7=ef001234
@ expect r8=00000055
@ expect r9=00000066
@ expect r10=00000074
@ expect r11=00000002
@ expect r13_und=2000009b
@ expect r14_und=00000074
@ expect r14_svc=00000064
@ expect spsr_und=20000010
@ expect spsr_svc=20000010
@ expect cpsr=20000010
.include "arm_test.inc"
    VECTORS
irq_h:
fiq_h:
    b bad
reset:                              @ 0x30
    mov r11, #0
    adr lr, user
    msr SPSR_c, #0x10
    msr SPSR_f, #0x90000000
    movs pc, lr                     @ to user mode, N and V set, interrupts enabled
user:                               @ 0x44
    mrs r0, CPSR
    msr CPSR_c, #0xd3               @ nothing: user mode
    mrs r1, CPSR
    msr CPSR_f, #0x20000000         @ the flags are the user's to write
    mrs r2, CPSR
    .word 0xe13ff000                @ teqp pc, r0
    mrs r3, CPSR
    swi 0x1234                      @ 0x60
    mov r8, #0x55
    .word 0xe7f000f0                @ 0x68: undefined
    mov r9, #0x66
    .word 0xee010f10                @ 0x70: a coprocessor instruction: undefined too
    HALT
swi_h:
    mov r4, lr
    mrs r5, SPSR
    mrs r6, CPSR
    ldr r7, [lr, #-4]
    movs pc, lr
und_h:
    add r11, r11, #1
    mov r10, lr
    mrs sp, CPSR
    movs pc, lr
.ltorg
