; vmu_test_game.s : the "program in flash" of the test firmware: a clean-room mini-game that runs from the flash (EXT = flash).  It fills the lower half of
; the LCD with a pattern, sets RAM 0x30 = 0x77, and waits for MODE; then it switches back to the ROM (not1 ext,0 / jmpf 0x0200).
        .org 0
        jmp   gstart
        .org 0x1B
        clr1  btcr, 1
        reti
        .org 0x4B
        clr1  p3int, 1
        reti
        .org 0x200
gstart: mov   #0x01, xbnk
        mov   #0x80, 0x02
        mov   #8, b
g1:     mov   #12, c
g2:     mov   #0xa5, @r2
        inc   0x02
        dbnz  c, g2
        ld    0x02
        add   #4
        st    0x02
        dbnz  b, g1
        mov   #0x00, xbnk
        mov   #0x77, 0x30
        mov   #0x99, 0x182              ; "the game runs"
gw:     ld    p3
        xor   #0xff
        and   #0x40
        bz    gw
        mov   #0x00, 0x182
        not1  ext, 0
        jmpf  0x0200
