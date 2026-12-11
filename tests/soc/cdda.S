/* cdda.S: CD-DA through the whole console (dc_sys, macro CDDA; sim/soc/tb_cdsys.cpp, tools/cdda_sys.sh). Linked at 0x8C010000 like smoke.S.
 * The sound block gets its master volume (MVOL 15) and the CD inputs' levels and pans as the games set them (left: level 15, pan 0x1f; right: level 15, pan 0x0f);
 * CD_PLAY (FAD 2000, six sectors, no repeat) goes to the GD-ROM unit as the BIOS sends packets; REQ_STAT is polled until the drive leaves PLAY.
 * The testbench (its disc: raw sector f byte i = (f * 131 + i * 7 + (i >> 8) * 13 + (i >> 4) * 5) & 255) compares the samples that come out of the sound block
 * (aud_l, aud_r: the CD's left and right samples as they are, one a sample period) with the disc's. Exit: store to physical 0x1FFF0000 (0 = pass).
 *   1  CD_PLAY did not end well (status 0x40)    2  REQ_STAT never showed PLAY (status 3)    3  the range never ended (status 1)    4  REQ_STAT's repeat count was not 0
 *   5  the drive's status register did not follow (3 while playing)    6  after the end the sector-number register still showed PLAY */
#include "sys.inc"
        .macro  CALL f                  /* a call out of the range of bsr; r13 clobbered */
        LIT32   r13,\f
        jsr     @r13
        nop
        .endm
        .macro  PKT l0, l1, l2          /* the packet at 0xAC1C0000 (r8) from three longwords; r0 clobbered */
        LIT32   r8,0xAC1C0000
        LIT32   r0,\l0
        mov.l   r0,@r8
        LIT32   r0,\l1
        mov.l   r0,@(4,r8)
        LIT32   r0,\l2
        mov.l   r0,@(8,r8)
        .endm
        .text
        .globl _start
        .org 0
_start: bra     start
        nop
        .org 0x100
        fail    90                      /* unexpected exception */
        .org 0x400
        fail    91
        .org 0x600
        fail    92
ata_pkt:                                /* r8 = a 12-byte packet, r9 = the features byte; r0-r3 clobbered; fails 80 on a timeout */
        LIT32   r2,0xA05F7084
        mov.b   r9,@r2
        LIT32   r2,0xA05F709C
        mov     #-96,r0                 /* 0xA0: PACKET */
        mov.b   r0,@r2
        LIT32   r3,400000
1:      LIT32   r2,0xA05F7018
        mov.b   @r2,r0
        extu.b  r0,r0
        and     #0x88,r0
        cmp/eq  #8,r0                   /* BSY clear, DRQ set */
        bt      2f
        dt      r3
        bf      1b
        fail    80
2:      LIT32   r2,0xA05F7080
        mov     #6,r3
3:      mov.w   @r8+,r0
        mov.w   r0,@r2
        dt      r3
        bf      3b
        rts
        nop
ata_wait:                               /* until BSY is clear: the alternate status in r0 */
        LIT32   r3,2000000
1:      LIT32   r2,0xA05F7018
        mov.b   @r2,r0
        extu.b  r0,r0
        tst     #0x80,r0
        bt      2f
        dt      r3
        bf      1b
        fail    81
2:      rts
        nop
start:  LIT32   r14,0xBFFF0000
        LIT32   r15,0x8C0F0000
        LIT32   r1,0xA0702800           /* MVOL = 15 */
        mov     #15,r0
        mov.l   r0,@r1
        LIT32   r1,0xA0702040           /* the CD's left input: level 15, pan 0x1f (the left output only) */
        LIT32   r0,0x0F1F
        mov.l   r0,@r1
        LIT32   r1,0xA0702044           /* the right one: level 15, pan 0x0f (the right output only) */
        LIT32   r0,0x0F0F
        mov.l   r0,@r1
        PKT     0x07000120,0x000000D0,0x00D60700        /* CD_PLAY, type 1: FAD 2000 (0x7D0), repeats 0, end FAD 2006 */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_wait
        mov     r0,r2
        ck32    r2,0x40,1
        mov     #0,r10                  /* r10: 1 once PLAY (3) has been seen */
        LIT32   r11,100000              /* polls */
poll:   PKT     0x00000010,0x0000000A,0                 /* REQ_STAT, ten bytes */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_wait
        LIT32   r2,0xA05F7080
        mov.w   @r2,r0                  /* byte 0: the status; byte 1: disc format and repeats */
        extu.w  r0,r4
        mov     #4,r3
1:      mov.w   @r2,r0
        dt      r3
        bf      1b
        CALL    ata_wait
        LIT32   r2,0xA05F708C           /* the sector-number register: the status nibble */
        mov.b   @r2,r0
        extu.b  r0,r5
        mov     #0x0F,r0
        and     r4,r0
        cmp/eq  #3,r0
        bf      2f
        mov     #1,r10                  /* playing: the register says so too */
        mov     #0x0F,r0
        and     r5,r0
        cmp/eq  #3,r0
        bt      9f
        fail    5
2:      mov     #0x0F,r0
        and     r4,r0
        cmp/eq  #1,r0
        bf      9f                      /* neither: keep polling */
        mov     #0x0F,r0                /* PAUSE: the range is over (it must have been seen playing) */
        and     r5,r0
        cmp/eq  #1,r0
        bt      3f
        fail    6
3:      tst     r10,r10
        bf      4f
        fail    2
4:      mov     r4,r0
        shlr8   r0
        and     #0x0F,r0                /* the repeats left */
        tst     r0,r0
        bt      5f
        fail    4
5:      pass
9:      LIT32   r3,3000
8:      dt      r3
        bf      8b
        dt      r11
        bf      poll
        fail    3
