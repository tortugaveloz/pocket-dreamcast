; vmu_test_rom.s : a clean-room test firmware for the VMU core (written for this core; it is NOT Sega's BIOS and contains none of it).
; It does what the real firmware does at the hardware level, in the same way the public documentation describes it: set up the clocks, the base timer,
; the buttons and the LCD, show a counter and the keys, beep, program a flash page with the unlock protocol and start the program in flash.
;   LCD, bank 0: 0x180 = half-second counter, 0x181 = keys pressed (bit 0 up .. bit 7 sleep), 0x182 = flash test (0xA5 passed, 0x5A failed, 0 not run),
;                0x183 = 0xFF while the ROM runs; lines 1 and 2 hold fixed patterns; bank 1: a frame; bank 2: the "file" and "clock" icons
;   A held: the buzzer sounds (Timer 1 pulse output on P1.7).   MODE: programs flash page 0x12C00 (128 bytes: TRL ^ 0xA5) and verifies it with LDF.
;   SLEEP: starts the program in flash (EXT = flash, JMPF 0); the program comes back with its own "not1 ext,0 / jmpf 0x0200".
; Use it with a card you do not mind: MODE overwrites block 150.
        .org 0
        jmp   start
        .org 0x1B                       ; INT3: the base timer
        clr1  btcr, 1
        inc   0x20
        reti
        .org 0x4B                       ; P3: a key
        clr1  p3int, 1
        reti
        .org 0x100
start:  mov   #0x7f, sp
        mov   #0xa3, ocr                ; the quartz, divided by 6 (the real firmware's setting)
        mov   #0x00, psw
        mov   #0x80, p1ddr
        mov   #0xbf, p1fcr
        set1  p1, 7
        mov   #0x00, p3ddr
        mov   #0x05, p3int
        mov   #0xff, p3
        mov   #0x00, 0x20
        mov   #0x00, 0x22
        mov   #0x00, 0x24
        mov   #0x41, btcr               ; base timer on, 0.5 s request enabled
        mov   #0x02, ip
        mov   #0x80, ie
        mov   #0x09, mcr
        mov   #0x80, vccr
        mov   #0x00, xbnk
        callf clrbank
        mov   #0x01, xbnk
        callf clrbank
        ; the frame in bank 1 (the lower half of the picture): top row, bottom row, the sides
        mov   #0xff, 0x180
        mov   #0xff, 0x181
        mov   #0xff, 0x182
        mov   #0xff, 0x183
        mov   #0xff, 0x184
        mov   #0xff, 0x185
        mov   #0x80, 0x1f0
        mov   #0x01, 0x1f5
        mov   #0xff, 0x1f6
        mov   #0xff, 0x1f7
        mov   #0xff, 0x1f8
        mov   #0xff, 0x1f9
        mov   #0xff, 0x1fa
        mov   #0xff, 0x1fb
        mov   #0x00, xbnk
        mov   #0xaa, 0x186
        mov   #0x55, 0x187
        mov   #0xaa, 0x188
        mov   #0x55, 0x189
        mov   #0xaa, 0x18a
        mov   #0x55, 0x18b
        mov   #0xf0, 0x190
        mov   #0x0f, 0x191
        mov   #0xcc, 0x192
        mov   #0x33, 0x193
        mov   #0x81, 0x194
        mov   #0x42, 0x195
        mov   #0xff, 0x183
        mov   #0x02, xbnk
        mov   #0x40, 0x181              ; the file icon
        mov   #0x04, 0x183              ; the clock icon
        mov   #0x00, xbnk
loop:   ld    p3
        xor   #0xff
        st    0x21
        st    0x181
        ld    0x20
        st    0x180
        ld    0x21                      ; A: the buzzer
        and   #0x10
        bz    noa
        ld    0x24
        bnz   chkm
        callf beep_on
        mov   #1, 0x24
        br    chkm
noa:    ld    0x24
        bz    chkm
        callf beep_off
        mov   #0, 0x24
chkm:   ld    0x21                      ; MODE (a new press): the flash test
        and   #0x40
        bz    chks
        ld    0x22
        and   #0x40
        bnz   chks
        callf flashtest
chks:   ld    0x21                      ; SLEEP: the program in flash
        and   #0x80
        bz    fin
        not1  ext, 0
        jmpf  0x0000
        .org 0x200
back:   jmp   fin                       ; the program in flash comes back here
fin:    ld    0x21
        st    0x22
        jmp   loop

clrbank: mov  #0x80, 0x02               ; @R2 = 0x180 + ...: eight blocks of twelve bytes, the four after each are not there
        mov   #8, b
cb1:    mov   #12, c
cb2:    mov   #0, @r2
        inc   0x02
        dbnz  c, cb2
        ld    0x02
        add   #4
        st    0x02
        dbnz  b, cb1
        ret

beep_on: mov  #0x00, t1cnt
        clr1  p1, 7
        mov   #0xfe, t1lc
        mov   #0xfc, t1lr
        mov   #0x50, t1cnt              ; T1L running, compare data load enabled
        ret
beep_off: set1 p1, 7
        mov   #0xff, t1lr
        mov   #0xff, t1lc
        mov   #0x00, t1cnt
        ret

; page programming as the real firmware does it: FPR.1 + the three unlock writes (0xAA at 0x5555, 0x55 at 0x2AAA, 0xA0 at 0x5555), then 128 bytes
flashtest: mov #0x03, fpr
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
        mov   #0x01, fpr                ; unlock off, address bit 16 = 1: block 150 is at 0x12C00
        mov   #0x2c, trh
        mov   #0x00, trl
        mov   #128, b
ft1:    ld    trl
        xor   #0xa5
        stf
        inc   trl
        dbnz  b, ft1
        ; verify with LDF
        mov   #0x2c, trh
        mov   #0x00, trl
        mov   #128, b
ft2:    ldf
        xor   #0xa5
        be    trl, ft3
        br    ftbad
ft3:    inc   trl
        dbnz  b, ft2
        mov   #0xa5, 0x182
        mov   #0x00, fpr
        ret
ftbad:  mov   #0x5a, 0x182
        mov   #0x00, fpr
        ret
