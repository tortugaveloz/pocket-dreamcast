@ arm_test.inc: the test ports of the ARM testbench and of tools/arm_iss.py, and the vector table of a directed test.
@   HALT: end of the test.   FIQ_OFF / IRQ_OFF: take the interrupt line low (what a handler does first).
@ They use r12.
.macro HALT
    ldr r12, =0xF00000
    str r12, [r12]
.endm
.macro FIQ_OFF
    ldr r12, =0xF00004
    str r12, [r12]
.endm
.macro IRQ_OFF
    ldr r12, =0xF00008
    str r12, [r12]
.endm
.macro VECTORS
    b reset
    b und_h
    b swi_h
    b bad
    b bad
    b bad
    b irq_h
    b fiq_h
bad:
    ldr r0, =0xbadbad
    HALT
.endm
