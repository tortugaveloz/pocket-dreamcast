@ top_prog.S : the sound CPU's program in sim/aica/tb_top.cpp (its words are copied there):
@   arm-none-eabi-as -march=armv3 -o t.o top_prog.S && arm-none-eabi-objcopy -O binary t.o t.bin
@ It counts the sample's interrupts at 0x8000 and fills 0x1000-0x17ff with words that come from its own stores and loads
@ of words and bytes and from two registers, then writes 1 at 0x8004 and stays there.
        b       start
        .org    0x1c
fiq:    mov     r8, #0x800000
        orr     r8, r8, #0x2800
        mov     r9, #0x400
        str     r9, [r8, #0xa4]         @ SCIRE: the sample's request cleared
        mov     r10, #0x8000
        ldr     r9, [r10]
        add     r9, r9, #1
        str     r9, [r10]
        subs    pc, lr, #4
start:  mov     r4, #0x800000
        orr     r4, r4, #0x2800
        mov     r1, #0x400
        str     r1, [r4, #0xa4]
        str     r1, [r4, #0x9c]         @ SCIEB: the sample's interrupt
        mrs     r0, cpsr
        bic     r0, r0, #0x40
        msr     cpsr, r0                @ FIQ let in
        mov     r0, #0x1000
        mov     r1, #0
loop:   str     r1, [r0], #4            @ a word
        strb    r1, [r0, #-3]           @ its second byte
        ldr     r2, [r0, #-4]
        ldrb    r3, [r0, #-2]           @ its third byte
        add     r2, r2, r3, lsl #3
        ldr     r3, [r4, #8]            @ 0x2808: 0x0900
        add     r2, r2, r3
        ldrb    r3, [r4]                @ 0x2800: the version, 0x10
        add     r2, r2, r3
        str     r2, [r0], #4
        add     r1, r2, r1, ror #5
        cmp     r0, #0x1800
        bne     loop
        mov     r1, #1
        mov     r0, #0x8000
        str     r1, [r0, #4]
        b       .
