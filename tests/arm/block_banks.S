@ The registers a block load with S writes: the user ones without r15 in the list; with r15 the ones of the mode it
@ runs in, and then the CPSR from the SPSR. A rotation by a register amount that is a multiple of 32 leaves the value
@ and takes C from bit 31; an amount whose low byte is zero leaves C.
@ expect r0=00000001
@ expect r1=00000011
@ expect r2=00001002
@ expect r3=00001001
@ expect r4=60000010
@ expect r7=80000000
@ expect r9=a0000010
@ expect r10=00000001
@ expect r11=00000010
@ expect r8=00000011
@ expect r13=00001001
@ expect r14=00001002
@ expect r8_fiq=00002001
@ expect r14_fiq=00002002
@ expect r14_svc=00000033
@ expect spsr_fiq=60000010
@ expect cpsr=20000010
.include "arm_test.inc"
    VECTORS
und_h:
swi_h:
irq_h:
fiq_h:
    b bad
reset:                              @ supervisor mode
    adr r0, data
    mov r8, #0x11                   @ the r8 of every mode but FIQ
    ldmia r0, {sp, lr}^             @ the user's r13 and r14
    mov r0, r0
    mov lr, #0x33                   @ the supervisor's r14
    msr CPSR_c, #0xd1               @ FIQ mode
    adr r0, data + 8
    msr SPSR_c, #0x10
    msr SPSR_f, #0x60000000
    ldmia r0, {r8, lr, pc}^         @ the FIQ mode's r8 and r14, and to user mode with Z and C
    b bad
user:
    mov r1, r8
    mov r2, lr
    mov r3, sp
    mrs r4, CPSR
    msr CPSR_f, #0
    mov r5, #0x80000000
    mov r6, #32
    movs r7, r5, ror r6             @ the value, N, and C from bit 31
    mrs r9, CPSR
    mov r5, #1
    mov r6, #64
    movs r10, r5, ror r6            @ C from bit 31: clear
    mrs r11, CPSR
    msr CPSR_f, #0x20000000
    mov r6, #0x100
    movs r0, r5, ror r6             @ an amount of zero: C stays
    HALT
data:
    .word 0x1001, 0x1002, 0x2001, 0x2002, user
.ltorg
