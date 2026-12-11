; a few facts of the instruction set, checked by sim/iss_selftest.cpp and by the RTL bench (sim/tb_vmu.cpp, "selftest")
        .org 0
        jmp   start
        .org 0x100
start:  mov   #0x7f, sp
        mov   #0x10, acc
        add   #0x20
        st    0x20                ; 0x30
        mov   #5, acc
        sub   #5
        st    0x21                ; 0
        mov   #0, acc
        mov   #0x10, c
        mov   #2, b
        mul
        ld    c
        st    0x22                ; 0x20
        mov   #0, acc
        mov   #0, psw
        mov   #100, c
        mov   #8, b
        div
        ld    c
        st    0x23                ; 12
        mov   #0x80, acc            ; 0x8000 * 2 = 0x10000: the product's third byte is 1 (OV set), 0xFFFF / 1 and a divide by zero
        mov   #0x00, c
        mov   #2, b
        mul
        mov   #0xff, acc
        mov   #0xff, c
        mov   #1, b
        div
        mov   #0x12, acc
        mov   #0x34, c
        mov   #0, b
        div
        mov   #0x20, acc
        mov   #0, c
        callf sub1
        st    0x24                ; 0x77
        mov   #0x40, 0x00
        mov   #0x5a, @r0
        ld    @r0
        st    0x25                ; 0x5a
        ; the flash program protocol of the BIOS: unlock with FPR.1, 3 stores, lock, 128-byte page
        mov   #2, fpr
        mov   #0x55, trh
        mov   #0x55, trl
        mov   #0xaa, acc
        stf
        mov   #0x2a, trh
        mov   #0xaa, trl
        mov   #0x55, acc
        stf
        mov   #0x55, trh
        mov   #0x55, trl
        mov   #0xa0, acc
        stf
        mov   #0, fpr
        mov   #0, trh
        mov   #0, trl
        mov   #0xa5, acc
        stf
        inc   trl
        mov   #0x5a, acc
        stf
        ; the 129th byte of a page is refused (the program state ends after 128 bytes), a 130th too
        mov   #126, b
st1:    inc   trl
        ld    trl
        stf
        dbnz  b, st1
        inc   trl
        mov   #0x33, acc
        stf
        ; indirect addressing through the pointer bank selected by PSW bits 4:3
        mov   #0x08, psw                ; IRBK = 01: the pointers are cells 4..7
        mov   #0x50, 0x04
        mov   #0x66, @r0                ; writes RAM 0x50
        mov   #0x00, psw
        ld    0x50
        st    0x26                      ; 0x66
        mov   #0x10, psw                ; IRBK = 10: cells 8..11
        mov   #0x51, 0x08
        mov   #0x77, @r0
        mov   #0x00, psw
        ld    0x51
        st    0x27                      ; 0x77
        ; the work RAM through VTRBF with the auto-increment (VSEL.4)
        mov   #0x10, vsel
        mov   #0, vrmad1
        mov   #0, vrmad2
        mov   #0x11, vtrbf
        mov   #0x22, vtrbf
        mov   #0, vrmad1
        ld    vtrbf
        st    0x28                      ; 0x11
        ld    vtrbf
        st    0x29                      ; 0x22
        ld    vrmad1
        st    0x2a                      ; 2
        ; PSW.0 is the parity of ACC (read only)
        mov   #0x07, acc
        ld    psw
        st    0x2e                      ; bit 0 = 1
        mov   #0x03, acc
        ld    psw
        st    0x2f                      ; bit 0 = 0
        ; port 3: with the latch at 1 and no key down every pin reads 1
        mov   #0xff, p3
        ld    p3
        st    0x30
        ; a game in the flash: EXT switched by NOT1 EXT, the JMPF is fetched from the old source, the program comes back the same way
        not1  ext, 0
        jmpf  0x0300
sub1:   mov   #0x77, acc
        ret
        .org 0x400
back:   ld    0x2b
        st    0x2c
        jmp   fin
        .org 0xff0
fin:    br    fin
