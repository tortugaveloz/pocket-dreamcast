; the flash side of selftest.s: a few instructions run from the flash, then back to the ROM
        .org 0x300
        mov   #0x5a, 0x2b
        ld    0x2b
        add   #1
        st    0x2d
        not1  ext, 0
        jmpf  0x0400                    ; (back in selftest.s)
