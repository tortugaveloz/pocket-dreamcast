@ The cases the data sheet leaves to the implementation and this core fixes (docs/aica.md):
@   a load with write-back to the register it loads: the loaded word wins;
@   a store of r15: the instruction's address + 12;
@   STM with the base in the list and write-back: the original base if it is the first of the list, the new one otherwise;
@   LDM with the base in the list: the loaded word wins;
@   a word access at an unaligned address: the store goes to the word, the load rotates it.
@ expect r1=11111111
@ expect r2=00000050
@ expect r3=00008048
@ expect r5=00008040
@ expect r6=00008040
@ expect r7=00000044
@ expect r8=00008068
@ expect r9=11443322
@ expect r11=44332211
.include "arm_test.inc"
    VECTORS
und_h:
swi_h:
irq_h:
fiq_h:
    b bad
reset:                              @ 0x30
    mov r10, #0x8000
    ldr r0, =0x11111111
    str r0, [r10]
    mov r1, r10
    .word 0xe4911004                @ ldr r1, [r1], #4
    .word 0xe58af008                @ 0x44: str pc, [r10, #8]
    ldr r2, [r10, #8]
    add r3, r10, #0x40
    mov r4, #0x44
    .word 0xe8a30018                @ stmia r3!, {r3, r4}
    ldr r5, [r10, #0x40]
    add r6, r10, #0x40
    .word 0xe8b600c0                @ ldmia r6!, {r6, r7}
    add r4, r10, #0x60
    .word 0xe8a40018                @ stmia r4!, {r3, r4}
    ldr r8, [r10, #0x64]
    ldr r0, =0x44332211
    str r0, [r10, #0x12]
    ldr r9, [r10, #0x11]
    ldr r11, [r10, #0x10]
    HALT
.ltorg
