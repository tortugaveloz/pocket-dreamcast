/* smoke.S: dc_top end to end (sim/soc/tb_soc.cpp). Linked at 0x8C010000 (main RAM, cached); the boot ROM model turns
 * the caches on and jumps here. The testbench fills a parameter block, the data the render reads from video memory and (even seeds) interim ISP command packets in main
 * RAM before reset, and checks the frame buffer in video memory against the GPU's C++ models when the program exits.
 *   A  PVR registers (ID, a register, the palette) and SB registers read back
 *   B  video memory: the 64-bit and 32-bit views against each other (single accesses and a cached line fill in the
 *      32-bit view), the texture-memory direct path through a store queue in both views (SB_LMMODE0)
 *   B2 the YUV converter: TA_YUV_TEX_BASE and TA_YUV_TEX_CTRL from the parameter block, the macroblocks at YUVD through
 *      the store queues to 0x10800000 (a burst a PREF); ISTNRM bit 6 when the last one is converted (polled: no
 *      level has it), TA_YUV_TEX_CNT. The testbench checks the texture
 *   C  the PVR set up from the parameter block; IML6NRM = render done (TSP), IML4NRM = V-blank in; interrupts on; the
 *      command packets sent through the store queues to the TA area (64 bytes each: SQ0 then SQ1); the handler (VBR +
 *      0x600) acknowledges in SB_ISTNRM and counts; wait for one render done and two V-blanks
 *      Even seeds (PAR + 0x40 not zero): the scene is the PowerVR2's parameter stream at CMDS, 32 bytes a parameter. The
 *      TA registers are written, TA_LIST_INIT, IML2NRM = the five list ends; the stream goes through the store queues
 *      to 0x10000000 (SQ0, SQ1, then the two PREFs back to back); the program waits for the list-end interrupts (level
 *      2, INTEVT 0x3A0), reads TA_NEXT_OPB and TA_ITP_CURRENT and starts the render with STARTRENDER
 *   D  part of the frame buffer read back through both views into the result block (checked by the testbench)
 *   E  the sound block: words, a half and a byte in the sound RAM read back; a channel register, a fixed register
 *      and the real-time clock (set by the testbench) read; five words of ARM code at 0 of the sound RAM, the sound
 *      CPU let go (0x2C00), its mark at 0x200; the sample interrupt enabled for the main CPU (MCIEB): SB_ISTEXT bit 1
 *      up, and down again when it is disabled. The testbench checks the sound RAM and counts the samples
 *   G  (dc_sys) Maple: a command list for port A's controller (device info, condition) and an empty port, the DMA end in ISTNRM bit 12
 *   H  (dc_sys) the on-chip peripherals through the bus: TMU channel 0 counted down and UNF, IPRA kept, a BSC byte, SCIF's status
 *   J  (dc_sys) the PVR DMA (DMAC channel 2 + Holly) main RAM -> video memory, and the G2 DMA -> sound RAM
 *   F  the boot ROM image read (uncached, and a cached line fill) and, in dc_sys, the flash written and read back
 * Exit: store to physical 0x1FFF0000 (0 = pass, else the number of the failed check).
 */
#include "sys.inc"
#define PAR   0x8C1F0000        /* parameter block (testbench) */
#define CMDS  0x8C200000        /* command packets, 64 bytes each */
#define PALT  0x8C1F1000        /* palette, 1024 words */
#define YUVD  0x8C1F2000        /* YUV420 macroblocks, 384 bytes each */
#define ST    0xAC1E0000        /* state and results, uncached: +0 render-done count, +4 V-blank count, +8 INTEVT seen
                                   (bit 0 = 0x320, bit 1 = 0x360, bit 2 = 0x3A0), +12 an unexpected INTEVT, +16 ISTNRM at
                                   render done, +20 list ends counted, +24 TA_NEXT_OPB, +28 TA_ITP_CURRENT as read,
                                   +32 16 words read in the 64-bit view, +96 8 words read in the 32-bit view */
#define PVR   0xA05F8000
#define SB    0xA05F6800
#define AICA  0xA0700000
#define RTC   0xA0710000
#define SND   0xA0800000

        .macro  WR32 addr, reg          /* store reg to a constant address (r1 clobbered) */
        LIT32   r1,\addr
        mov.l   \reg,@r1
        .endm
        .macro  RD32 addr, reg
        LIT32   r1,\addr
        mov.l   @r1,\reg
        .endm
        .macro  WRI addr, val           /* store a constant (r0, r1 clobbered) */
        LIT32   r0,\val
        WR32    \addr,r0
        .endm
        .macro  CKA addr, val, n        /* the word at addr must be val (r0-r2 clobbered) */
        RD32    \addr,r2
        ck32    r2,\val,\n
        .endm
        .macro  WRB addr, val           /* store a byte (r0, r1 clobbered) */
        LIT32   r1,\addr
        LIT32   r0,\val
        mov.b   r0,@r1
        .endm
        .macro  CKB addr, val, n        /* the byte at addr must be val (r0-r2 clobbered) */
        LIT32   r1,\addr
        mov.b   @r1,r2
        extu.b  r2,r2
        ck32    r2,\val,\n
        .endm
        .macro  FCMD c, a2, v           /* a flash command: 0xAA @ 0x5555, 0x55 @ 0x2AAA, then v at a2 */
        WRB     0xA0205555,0xAA
        WRB     0xA0202AAA,0x55
        WRB     \a2,\v
        .endm

/* Back-to-back PREFs to the two store queues (as KallistiOS's sq_cpy does) were lost by sh4_top before main 7f5e31f (docs/soc.md
 * 5.1). -DSQ_WORKAROUND puts the old uncached load before each PREF; the default is the real sequence. */
#ifdef SQ_WORKAROUND
#define SQWAIT  mov.l @r7,r1
#else
#define SQWAIT
#endif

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
/* interrupt: acknowledge everything in ISTNRM, read it back (the clear has landed before RTE), count */
irq_h:  LIT32   r3,SB+0x100
        mov.l   @r3,r4                  /* ISTNRM */
        mov.l   r4,@r3
        mov.l   @r3,r5
        LIT32   r1,0xFF000028
        mov.l   @r1,r2                  /* INTEVT */
        LIT32   r6,ST
        LIT32   r5,0x320
        cmp/eq  r5,r2
        bf      1f
        mov.l   @(8,r6),r0
        or      #1,r0
        bra     3f
        mov.l   r0,@(8,r6)
1:      LIT32   r5,0x360
        cmp/eq  r5,r2
        bf      2f
        mov.l   @(8,r6),r0
        or      #2,r0
        bra     3f
        mov.l   r0,@(8,r6)
2:      LIT32   r5,0x3A0
        cmp/eq  r5,r2
        bf      2f
        mov.l   @(8,r6),r0
        or      #4,r0
        bra     3f
        mov.l   r0,@(8,r6)
2:      mov.l   r2,@(12,r6)
3:      mov     r4,r0
        tst     #4,r0
        bt      4f
        mov.l   @r6,r5
        add     #1,r5
        mov.l   r5,@r6
        mov.l   r4,@(16,r6)
4:      mov     r4,r0
        tst     #8,r0
        bt      5f
        mov.l   @(4,r6),r5
        add     #1,r5
        mov.l   r5,@(4,r6)
5:      mov.l   @(20,r6),r5             /* list ends: ISTNRM bits 7-10 and 21 */
        mov     r4,r0
        tst     #0x80,r0
        bt      6f
        add     #1,r5
6:      shlr8   r0
        tst     #1,r0
        bt      6f
        add     #1,r5
6:      tst     #2,r0
        bt      6f
        add     #1,r5
6:      tst     #4,r0
        bt      6f
        add     #1,r5
6:      shlr8   r0
        tst     #0x20,r0
        bt      6f
        add     #1,r5
6:      mov.l   r5,@(20,r6)
        rte
        nop

        .org 0x800
/* sqcopy: 8 words from r12 to r10, both advanced. r0, r4 clobbered */
sqcopy: mov     #8,r4
1:      mov.l   @r12+,r0
        mov.l   r0,@r10
        add     #4,r10
        dt      r4
        bf      1b
        rts
        nop
/* sqfill: SQ at r10 = 8 words r5 + i ; ckseq: words at r3 (stride 4) must be r5 + i. r0, r2, r4, r6 clobbered */
sqfill: mov     r10,r6
        mov     #8,r4
1:      mov.l   r5,@r6
        add     #1,r5
        add     #4,r6
        dt      r4
        bf      1b
        rts
        nop
ckseq:  mov     #8,r4
1:      mov.l   @r3+,r2
        cmp/eq  r5,r2
        bt      2f
        fail    11
2:      add     #1,r5
        dt      r4
        bf      1b
        rts
        nop


/* ---- the GD-ROM unit's helpers (part I). r8 = a 12-byte packet, r9 = the features byte. r0-r3 clobbered; fail 80 / 81 on a timeout */
ata_pkt:
        LIT32   r2,0xA05F7084
        mov.b   r9,@r2                  /* FEATURES: bit 0 = DMA */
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
/* ata_in: read the data-in phases of a command until its status phase: r5 = the sum of the 16-bit words, r6 = their count, r11 = the last chunk's byte count.
 * r0-r4, r7 clobbered. Fails 83 if a phase is not a data-in one with DRQ */
ata_in: mov     #0,r5
        mov     #0,r6
        sts.l   pr,@-r15
1:      bsr     ata_wait
        nop
        mov     r0,r4                   /* the status */
        cmp/eq  #0x58,r0
        bt      2f
        bra     9f
        nop
2:      LIT32   r2,0xA05F7090
        mov.b   @r2,r0                  /* byte count */
        extu.b  r0,r7
        LIT32   r2,0xA05F7094
        mov.b   @r2,r0
        extu.b  r0,r0
        shll8   r0
        or      r0,r7
        mov     r7,r11                  /* the byte count of the chunk */
        shlr    r7                      /* words */
        LIT32   r2,0xA05F7080
3:      mov.w   @r2,r0
        extu.w  r0,r0
        add     r0,r5
        add     #1,r6
        dt      r7
        bf      3b
        bra     1b
        nop
9:      lds.l   @r15+,pr
        rts
        mov     r4,r0                   /* the final status */

start:  LIT32   r14,0xBFFF0000
        LIT32   r15,0x8C0F0000
        LIT32   r9,PAR
#ifdef RTCNULL
/* -DRTCNULL (the build with the sound block's stub, AICA_NULL; tools/run_anull_sys.sh): only the real-time clock of aica_null is exercised. The testbench
 * sets it to 0x5A5A1234 at cycle 20; it must read back, and count a second after 100 M clocks is not waited for here (bench tb_anull does that) */
        LIT32   r1,RTC
        mov.l   @r1,r2
        ck32    r2,0x5A5A,1
        LIT32   r1,RTC+4
        mov.l   @r1,r2
        ck32    r2,0x1234,2
        LIT32   r1,RTC+8
        mov.l   @r1,r2
        ck32    r2,0,3
        LIT32   r1,RTC+8                      /* enable the write, set the high half: the low half's write follows */
        mov     #1,r0
        mov.l   r0,@r1
        LIT32   r1,RTC
        LIT32   r0,0x4321
        mov.l   r0,@r1
        mov.l   @r1,r2
        ck32    r2,0x4321,4
        LIT32   r1,RTC+4
        mov.l   @r1,r2
        ck32    r2,0x1234,5                   /* (the enable fell with the high half: the low is not taken) */
        pass
#endif
/* ---- A: registers */
        CKA     PVR,0x17FD11DB,1
        mov.l   @(8,r9),r3
        WR32    PVR+0x060,r3
        RD32    PVR+0x060,r2
        cmp/eq  r2,r3
        bt      1f
        fail    2
1:      WRI     PVR+0x1000+28,0x12345678
        CKA     PVR+0x1000+28,0x12345678,3
        WRI     SB+0x130,0x00000004     /* IML6NRM */
        CKA     SB+0x130,0x00000004,4
        WRI     SB+0x120,0xFFFFFFFF     /* IML4NRM: 22 bits */
        CKA     SB+0x120,0x003FFFFF,5
        WRI     SB+0x120,0
        CKA     SB+0x104,0,6            /* ISTEXT */
/* ---- B: video memory views */
        WRI     0xA5000040,0x11111111   /* 32-bit view, bank 0 */
        WRI     0xA5400040,0x22222222   /* 32-bit view, bank 1 */
        CKA     0xA4000080,0x11111111,7
        CKA     0xA4000084,0x22222222,8
        WRI     0xA4000100,0x33333333
        CKA     0xA5000080,0x33333333,9
        /* eight words in the 64-bit view (bank 0), read back through the cached 32-bit view: one line fill */
        LIT32   r3,0xA4000200
        mov     #0,r4
1:      LIT32   r0,0x100
        add     r4,r0
        mov.l   r0,@r3
        add     #8,r3
        add     #1,r4
        mov     #8,r0
        cmp/eq  r0,r4
        bf      1b
        LIT32   r3,0x85000100
        mov     #0,r4
2:      mov.l   @r3+,r2
        LIT32   r0,0x100
        add     r4,r0
        cmp/eq  r0,r2
        bt      3f
        fail    10
3:      add     #1,r4
        mov     #8,r0
        cmp/eq  r0,r4
        bf      2b
        /* texture-memory direct path, 64-bit view: SQ0 -> 0x11000300 */
        WRI     0xFF000038,0x10         /* QACR0: area 4 */
        WRI     0xFF00003C,0x10         /* QACR1 */
        LIT32   r10,0xE1000300
        bsr     sqfill
        mov     #0x20,r5                /* values 0x20 + i (delay slot) */
        pref    @r10
        LIT32   r3,0xA4000300
        bsr     ckseq
        mov     #0x20,r5
        /* the same path in the 32-bit view (SB_LMMODE0 = 1): SQ0 -> 0x11000400, read through 0x05000400 */
        WRI     SB+0x084,1
        LIT32   r10,0xE1000400
        bsr     sqfill
        mov     #0x40,r5
        pref    @r10
        WRI     SB+0x084,0
        LIT32   r3,0xA5000400
        bsr     ckseq
        mov     #0x40,r5
        CKA     0xA4000800,0x40,12      /* 32-bit view 0x400 is byte 0x800 of the 64-bit view */
        CKA     0xA4000808,0x41,13
/* ---- B2: the YUV converter */
        LIT32   r8,PAR+0x84
        mov.l   @(0,r8),r3
        WR32    PVR+0x148,r3            /* TA_YUV_TEX_BASE */
        mov.l   @(4,r8),r3
        WR32    PVR+0x14C,r3            /* TA_YUV_TEX_CTRL */
        LIT32   r12,YUVD
        LIT32   r10,0xE0800000          /* TA FIFO, YUV area */
        mov.l   @(8,r8),r11             /* bursts of 32 bytes */
20:     bsr     sqcopy
        nop
        mov     r10,r3
        add     #-32,r3
        pref    @r3
        dt      r11
        bf      20b
        LIT32   r3,100000
21:     RD32    SB+0x100,r0
        tst     #0x40,r0                /* ISTNRM bit 6: the last macroblock is in the texture */
        bf      22f
        dt      r3
        bf      21b
        fail    14
22:     WRI     SB+0x100,0x40
        RD32    SB+0x100,r0
        tst     #0x40,r0
        bt      23f
        fail    15
23:     RD32    PVR+0x150,r2            /* TA_YUV_TEX_CNT */
        mov.l   @(12,r8),r3
        cmp/eq  r2,r3
        bt      24f
        fail    16
24:
/* ---- C: render, with interrupts */
        mov.l   @(0,r9),r3
        WR32    PVR+0x048,r3            /* FB_W_CTRL */
        mov.l   @(4,r9),r3
        WR32    PVR+0x04C,r3            /* FB_W_LINESTRIDE */
        LIT32   r2,PAR+0x70
        mov.l   @r2,r3
        WR32    PVR+0x068,r3            /* FB_X_CLIP (resets to 0: nothing would be written) */
        mov.l   @(4,r2),r3
        WR32    PVR+0x06C,r3            /* FB_Y_CLIP */
        mov.l   @(8,r2),r3
        WR32    PVR+0x020,r3            /* PARAM_BASE (the background plane's megabyte) */
        mov.l   @(12,r9),r3
        WR32    PVR+0x088,r3            /* ISP_BACKGND_D */
        mov.l   @(16,r9),r3
        WR32    PVR+0x08C,r3            /* ISP_BACKGND_T */
        mov.l   @(20,r9),r3
        WR32    PVR+0x0E4,r3            /* TEXT_CONTROL: stride */
        mov.l   @(24,r9),r3
        WR32    PVR+0x108,r3            /* PAL_RAM_CTRL */
        mov.l   @(28,r9),r3
        WR32    PVR+0x0B0,r3            /* FOG_COL_RAM */
        LIT32   r2,PAR+0x7C
        mov.l   @r2,r3
        WR32    PVR+0x0B4,r3            /* FOG_COL_VERT */
        mov.l   @(4,r2),r3
        WR32    PVR+0x0B8,r3            /* FOG_DENSITY */
        LIT32   r3,PAR+0xC00            /* FOG_TABLE: 128 entries */
        LIT32   r4,PVR+0x200
        LIT32   r5,128
30:     mov.l   @r3+,r0
        mov.l   r0,@r4
        add     #4,r4
        dt      r5
        bf      30b
        mov.l   @(32,r9),r3
        WR32    PVR+0x11C,r3            /* PT_ALPHA_REF */
        LIT32   r2,PAR+0x94
        mov.l   @r2,r3
        WR32    PVR+0x074,r3            /* FPU_SHAD_SCALE (the modifier volumes' shadow) */
        /* the palette (1024 entries through the register port) */
        LIT32   r3,PALT
        LIT32   r4,PVR+0x1000
        LIT32   r5,1024
31:     mov.l   @r3+,r0
        mov.l   r0,@r4
        add     #4,r4
        dt      r5
        bf      31b
        /* the regions of video memory the render reads: TSP records, a texture; for the walker also the ISP records,
           the object lists and the region array. Table at PAR + 0x100: destination (P2: the texture in the 64-bit view,
           the rest in the 32-bit view), source, words */
        mov.l   @(60,r9),r6
        LIT32   r7,PAR+0x100
32:     mov.l   @r7+,r4
        mov.l   @r7+,r3
        mov.l   @r7+,r5
33:     mov.l   @r3+,r0
        mov.l   r0,@r4
        add     #4,r4
        dt      r5
        bf      33b
        dt      r6
        bf      32b
        WRI     PVR+0x0D8,0x003B0063    /* SPG_LOAD: 100 x 60 (a short frame: 24,000 clocks) */
        WRI     PVR+0x0CC,0x0014000A    /* SPG_VBLANK_INT: in at line 10, out at 20 */
        /* the read-out on while the frame is rendered: 60 x 26 pixels of 565 from the texture block (not checked pixel
         * by pixel here: that it shows something and never lacks a pixel, sharing the read channel with the render) */
        WRI     PVR+0x0D4,0x000A005A    /* SPG_HBLANK: from 90 to 10 */
        WRI     PVR+0x0DC,0x00030032    /* SPG_VBLANK: from line 50 to line 3 */
        WRI     PVR+0x0EC,0x0000000C    /* VO_STARTX */
        WRI     PVR+0x0F0,0x00040004    /* VO_STARTY */
        WRI     PVR+0x0E8,0x00000000    /* VO_CONTROL */
        WRI     PVR+0x050,0x002C0000    /* FB_R_SOF1: the block this program wrote (64-bit view 0x580000: its words of bank 0) */
        WRI     PVR+0x05C,0x0010641D    /* FB_R_SIZE: 30 words by 26 lines, modulus 1 */
        WRI     PVR+0x044,0x00800005    /* FB_R_CTRL: enable, 565, the fast pixel clock */
        WRI     SB+0x100,0xFFFFFFFF     /* ISTNRM: clear */
        WRI     SB+0x130,0x00000004     /* IML6NRM: render done (TSP) */
        WRI     SB+0x120,0x00000008     /* IML4NRM: V-blank in */
        LIT32   r0,0x8C010000
        ldc     r0,vbr
        LIT32   r0,0x40000000           /* MD = 1, BL = 0, IMASK = 0 */
        ldc     r0,sr
        /* the tile accelerator: its registers, the parameter stream through the store queues, the list ends */
        LIT32   r8,PAR+0x40
        mov.l   @(0,r8),r0
        tst     r0,r0
        bf      40f
        bra     49f
        nop
40:     mov.l   @(8,r8),r3
        WR32    PVR+0x124,r3            /* TA_OL_BASE */
        mov.l   @(12,r8),r3
        WR32    PVR+0x128,r3            /* TA_ISP_BASE */
        mov.l   @(16,r8),r3
        WR32    PVR+0x12C,r3            /* TA_OL_LIMIT */
        mov.l   @(20,r8),r3
        WR32    PVR+0x130,r3            /* TA_ISP_LIMIT */
        mov.l   @(24,r8),r3
        WR32    PVR+0x13C,r3            /* TA_GLOB_TILE_CLIP */
        mov.l   @(28,r8),r3
        WR32    PVR+0x140,r3            /* TA_ALLOC_CTRL */
        mov.l   @(32,r8),r3
        WR32    PVR+0x164,r3            /* TA_NEXT_OPB_INIT */
        WRI     SB+0x110,0x00200780     /* IML2NRM: the five list ends */
        WRI     PVR+0x144,0x80000000    /* TA_LIST_INIT */
        LIT32   r12,CMDS
        LIT32   r10,0xE0000000          /* TA FIFO, polygon area */
        mov.l   @(4,r8),r11             /* parameters, 32 bytes each */
        mov     r11,r6
        RD32    PAR+0xB0,r3
        tst     r3,r3
        bt      46f                     /* 0: the store queues; else (dc_sys, some seeds) the PVR DMA sends the stream to the TA */
        WRI     0xFFA00040,0x8201       /* DMAOR */
        WRI     0xFFA00020,0x0C200000   /* SAR2: the parameters (CMDS) */
        LIT32   r1,0xFFA00028
        mov.l   r6,@r1                  /* DMATCR2: one unit of 32 bytes a parameter */
        WRI     0xFFA0002C,0x12C1
        WRI     0xA05F6800,0x10000000   /* the TA polygon FIFO */
        mov     r6,r2
        shll2   r2
        shll2   r2
        shll    r2
        LIT32   r1,0xA05F6804
        mov.l   r2,@r1                  /* the length in bytes */
        WRI     0xA05F6808,1
        bra     43f
        nop
46:
        shlr    r11                     /* pairs: SQ0 and SQ1 filled, then the two PREFs back to back */
        tst     r11,r11
        bt      42f
41:     bsr     sqcopy
        nop
        bsr     sqcopy
        nop
        mov     r10,r3
        add     #-64,r3
        mov     r10,r13
        add     #-32,r13
        pref    @r3
        pref    @r13
        dt      r11
        bf      41b
42:     mov     r6,r0
        tst     #1,r0
        bt      43f
        bsr     sqcopy                  /* an odd parameter at the end */
        nop
        mov     r10,r3
        add     #-32,r3
        pref    @r3
43:     LIT32   r13,ST
        LIT32   r3,300000
        mov.l   @(36,r8),r4             /* list ends expected */
44:     mov.l   @(20,r13),r0
        cmp/eq  r0,r4
        bt      45f
        dt      r3
        bf      44b
        fail    30
45:     RD32    PVR+0x134,r0            /* TA_NEXT_OPB */
        mov.l   r0,@(24,r13)
        RD32    PVR+0x138,r0            /* TA_ITP_CURRENT */
        mov.l   r0,@(28,r13)
49:
        mov.l   @(40,r9),r11            /* packets (none when the walker is used) */
        tst     r11,r11
        bf      34f
        bra     35f
        nop
34:
        LIT32   r12,CMDS
        LIT32   r10,0xE0000000          /* TA FIFO, polygon area */
        mov     r10,r13
        add     #32,r13
        LIT32   r7,ST
4:      mov.l   @r12+,r0
        mov.l   r0,@(0,r10)
        mov.l   @r12+,r0
        mov.l   r0,@(4,r10)
        mov.l   @r12+,r0
        mov.l   r0,@(8,r10)
        mov.l   @r12+,r0
        mov.l   r0,@(12,r10)
        mov.l   @r12+,r0
        mov.l   r0,@(16,r10)
        mov.l   @r12+,r0
        mov.l   r0,@(20,r10)
        mov.l   @r12+,r0
        mov.l   r0,@(24,r10)
        mov.l   @r12+,r0
        mov.l   r0,@(28,r10)
        mov.l   @r12+,r0
        mov.l   r0,@(0,r13)
        mov.l   @r12+,r0
        mov.l   r0,@(4,r13)
        mov.l   @r12+,r0
        mov.l   r0,@(8,r13)
        mov.l   @r12+,r0
        mov.l   r0,@(12,r13)
        mov.l   @r12+,r0
        mov.l   r0,@(16,r13)
        mov.l   @r12+,r0
        mov.l   r0,@(20,r13)
        mov.l   @r12+,r0
        mov.l   r0,@(24,r13)
        mov.l   @r12+,r0
        mov.l   r0,@(28,r13)
        SQWAIT
        pref    @r10                    /* first 32 bytes */
        SQWAIT
        pref    @r13                    /* last 32 bytes: address bit 5 set, the packet ends */
        dt      r11
        bf      4b
35:     mov.l   @(48,r9),r0             /* the object-list walker: region array, parameter config, STARTRENDER */
        tst     r0,r0
        bt      36f
        mov.l   @(52,r9),r3
        WR32    PVR+0x02C,r3            /* REGION_BASE */
        mov.l   @(56,r9),r3
        WR32    PVR+0x07C,r3            /* FPU_PARAM_CFG (region array type) */
        WRI     PVR+0x014,0xFFFFFFFF    /* STARTRENDER */
36:
        /* wait for one render done and two V-blanks */
        LIT32   r13,ST
        LIT32   r3,300000
5:      mov.l   @r13,r0
        tst     r0,r0
        bt      6f
        mov.l   @(4,r13),r0
        mov     #2,r1
        cmp/ge  r1,r0
        bt      7f
6:      dt      r3
        bf      5b
        fail    20
7:      LIT32   r0,0x40000000|0xF0      /* IMASK = 15 */
        ldc     r0,sr
        mov.l   @(8,r13),r0
        mov.l   @(0,r8),r1
        shll2   r1
        add     #3,r1                   /* levels taken: INTEVT 0x320 and 0x360, and 0x3A0 with the tile accelerator */
        cmp/eq  r1,r0
        bt      71f
        fail    21
71:
        mov.l   @(12,r13),r0
        ckI     r0,0,22                 /* nothing else */
        mov.l   @r13,r0
        ckI     r0,1,23                 /* one render done */
        mov.l   @(16,r13),r0
        and     #7,r0
        ckI     r0,7,24                 /* render done: video, ISP and TSP bits */
/* ---- D: frame buffer read back */
        mov.l   @(36,r9),r3             /* the first tile's first pixel, its word in the 64-bit view (P2): 16 words */
        mov     r13,r4
        add     #32,r4
        mov     #16,r5
8:      mov.l   @r3+,r0
        mov.l   r0,@r4
        add     #4,r4
        dt      r5
        bf      8b
        mov.l   @(44,r9),r3             /* the same pixel where the render wrote it, the 32-bit view (P2): 8 words */
        mov     #8,r5
9:      mov.l   @r3+,r0
        mov.l   r0,@r4
        add     #4,r4
        dt      r5
        bf      9b
/* ---- E: the sound block */
        WRI     SND+0x100,0x11223344
        WRI     SND+0x104,0x55667788
        LIT32   r1,SND+0x105
        mov     #0x5A,r0
        mov.b   r0,@r1
        LIT32   r1,SND+0x102
        LIT32   r0,0xBEEF
        mov.w   r0,@r1
        CKA     SND+0x100,0xBEEF3344,40
        CKA     SND+0x104,0x55665A88,41
        LIT32   r1,SND+0x106
        mov.w   @r1,r2
        ck32    r2,0x5566,42
        WRI     AICA+0x108,0x1234       /* channel 2, register 2 */
        CKA     AICA+0x108,0x1234,43
        CKA     AICA+0x2808,0x0900,44
        CKA     RTC+0,0x5A5A,45
        CKA     RTC+4,0x1234,46
        WRI     SND+0x00,0xE3A01C02     /* mov r1, #0x200 */
        WRI     SND+0x04,0xE59F0004     /* ldr r0, [pc, #4] */
        WRI     SND+0x08,0xE5810000     /* str r0, [r1] */
        WRI     SND+0x0C,0xEAFFFFFE     /* b . */
        WRI     SND+0x10,0xC0DE0001
        WRI     AICA+0x2C00,0
        LIT32   r3,2000
1:      RD32    SND+0x200,r2
        LIT32   r0,0xC0DE0001
        cmp/eq  r0,r2
        bt      2f
        dt      r3
        bf      1b
        fail    47
2:      WRI     AICA+0x28BC,0x7FF       /* MCIRE: nothing pending */
        WRI     AICA+0x28B4,0x400       /* MCIEB: the sample interrupt */
        LIT32   r3,2000
3:      RD32    SB+0x104,r0
        tst     #2,r0
        bf      4f
        dt      r3
        bf      3b
        fail    48
4:      WRI     AICA+0x28B4,0
        RD32    SB+0x104,r0
        RD32    SB+0x104,r0
        tst     #2,r0
        bt      5f
        fail    49
5:
/* ---- F: the boot ROM image (the stub's literals: uncached, and a line fill through the cache) and, in dc_sys (PAR + 0x98
 * not zero), the flash: words written and read back */
        CKA     0xA0000020,0xFF00001C,50
        CKA     0xA0000028,0x8C010000,51
        CKA     0x80000020,0xFF00001C,52
        CKA     0x80000024,0x00000909,53
        CKA     0x80000028,0x8C010000,54
        RD32    PAR+0x98,r3
        tst     r3,r3
        bf      7001f
        LIT32   r2,6f                         /* (the block below is long: a far jump) */
        jmp     @r2
        nop
7001:   /* the flash is a chip (dc_sys): a write outside a command sequence changes nothing; a byte is programmed after 0xAA, 0x55, 0xA0; a sector erase
         * (0x80, 0xAA, 0x55, 0x30) makes it 0xFF and leaves the others; the factory's sector (0x1A000) is never programmed or erased; 0x90 makes the
         * next read the chip's identity */
        WRB     0xA0200020,0x77                /* no command: ignored (the image starts as zero) */
        CKB     0xA0200020,0x00,55
        FCMD    0,0xA0205555,0xA0              /* program 0x5A at 0x10 and 0x3C at 0x10008 (sector 1) and 0x11 at 0x1C010 (sector 4) */
        WRB     0xA0200010,0x5A
        FCMD    0,0xA0205555,0xA0
        WRB     0xA0210008,0x3C
        FCMD    0,0xA0205555,0xA0
        WRB     0xA021C010,0x11
        CKB     0xA0200010,0x5A,56
        CKB     0xA0210008,0x3C,57
        CKB     0xA021C010,0x11,58
        CKB     0xA0205555,0x00,60             /* the command bytes went to no memory */
        CKB     0xA0202AAA,0x00,61
        FCMD    0,0xA0205555,0xA0              /* the factory's sector: not programmed */
        WRB     0xA021A010,0x66
        CKB     0xA021A010,0x00,62
        FCMD    0,0xA0205555,0x80              /* erase sector 0 (0x00000-0x0FFFF) */
        WRB     0xA0205555,0xAA
        WRB     0xA0202AAA,0x55
        WRB     0xA0200000,0x30
        CKB     0xA0200010,0xFF,63
        CKB     0xA020FFF8,0xFF,64
        CKB     0xA0210008,0x3C,65             /* sector 1 untouched */
        CKB     0xA021C010,0x11,66             /* sector 4 untouched */
        FCMD    0,0xA0205555,0x80              /* the factory's sector: an erase is ignored */
        WRB     0xA0205555,0xAA
        WRB     0xA0202AAA,0x55
        WRB     0xA021A000,0x30
        FCMD    0,0xA0205555,0xA0
        WRB     0xA0200030,0x00
        FCMD    0,0xA0205555,0x80              /* erase sector 4 (0x1C000-0x1FFFF) */
        WRB     0xA0205555,0xAA
        WRB     0xA0202AAA,0x55
        WRB     0xA021C000,0x30
        CKB     0xA021C010,0xFF,67
        CKB     0xA0210008,0x3C,68
        CKB     0xA021A010,0x00,150            /* the factory's sector is still as it was */
        WRB     0xA0200100,0xAA                /* 0xAA at an address that is not the command's: no sequence starts */
        WRB     0xA0202AAA,0x55
        WRB     0xA0205555,0xA0
        WRB     0xA0200040,0x7E
        CKB     0xA0200040,0xFF,151
        FCMD    0,0xA0205555,0x90              /* the identity: the next read, then the data again */
        CKB     0xA0200000,0x04,69
        CKB     0xA0200001,0xFF,70             /* (the image's byte, erased: the mode is over) */
        FCMD    0,0xA0205555,0x90
        CKB     0xA0200001,0xB0,71
        FCMD    0,0xA0205555,0x90
        CKB     0xA0200004,0x04,152             /* (the same in the high half of the beat) */
        CKB     0xA0210008,0x3C,72
        CKA     0xA0000020,0xFF00001C,59      /* the ROM next to the flash is not touched */
        CKA     0xA05F689C,0x0B,160           /* SB_SBREV: the game leaves for the BIOS when it is below 10 */
        CKA     0xA05F7880,0x12,161           /* SB_G2ID */
        WRI     0xA05F689C,0x00000000
        CKA     0xA05F689C,0x0B,162           /* read only */
/* ---- G: Maple (dc_sys): four descriptors at 0x0C1D0000: device info of port A's controller, its condition (the
 * testbench holds buttons 0x0014, triggers 0x11 / 0x22, sticks 0x70 / 0x90), a request to port B (no unit), and the memory
 * information of the card in the controller's slot (the aux space holds no card: the system blocks of an empty card are written there first) */
        WRI     0xAC1D0000,0x00000000         /* A: no parameter words, port 0 */
        WRI     0xAC1D0004,0x0C1D1000         /*    the answer's address */
        WRI     0xAC1D0008,0x00002001         /*    command 1, to 0x20 (port A's unit), from 0 */
        WRI     0xAC1D000C,0x00000001         /* B: one parameter word */
        WRI     0xAC1D0010,0x0C1D2000
        WRI     0xAC1D0014,0x01002009         /*    command 9, one word */
        WRI     0xAC1D0018,0x01000000         /*    the controller function */
        WRI     0xAC1D001C,0x00010000         /* C: port 1 */
        WRI     0xAC1D0020,0x0C1D3000
        WRI     0xAC1D0024,0x00406001         /*    command 1, to 0x60 (port B's unit), from 0x40 */
        WRI     0xAC1D0028,0x80000002         /* D: two parameter words, port 0, the last */
        WRI     0xAC1D002C,0x0C1D4000
        WRI     0xAC1D0030,0x0200010A         /*    command 10, to 0x01 (the card in slot 1) */
        WRI     0xAC1D0034,0x02000000         /*    the storage function */
        WRI     0xAC1D0038,0x00000000         /*    partition 0 */
        WRI     0xAC1D1000,0x12345678
        WRI     0xAC1D3000,0x12345678
        WRI     0xA05F6C14,1                  /* the bus on */
        WRI     0xA05F6C04,0x0C1D0000
        WRI     0xA05F6900,0x1000             /* ISTNRM bit 12 (Maple DMA end) cleared */
        WRI     0xA05F6C18,1
        LIT32   r3,200000
7:      RD32    0xA05F6900,r0
        LIT32   r2,0x1000
        tst     r2,r0
        bf      8f
        dt      r3
        bf      7b
        fail    60
8:      CKA     0xA05F6C18,0,61               /* the DMA is over */
        CKA     0xAC1D1000,0x1C210005,62      /* device info: code 5, from 0x21 (a unit in slot 1), 28 words */
        CKA     0xAC1D1004,0x01000000,63
        CKA     0xAC1D1008,0xFE060F00,64
        CKA     0xAC1D1014,0x724400FF,65      /* area 0xFF, direction 0, "Dr" */
        CKA     0xAC1D2000,0x03210008,66      /* condition: code 8, three words */
        CKA     0xAC1D2004,0x01000000,67
        CKA     0xAC1D2008,0x1122FFEB,68      /* triggers 0x11 0x22, buttons active low */
        CKA     0xAC1D200C,0x80809070,69
        CKA     0xAC1D3000,0xFFFFFFFF,70      /* no unit on port B */
        CKA     0xAC1D4000,0x07010008,163     /* the card's memory information: code 8, from 0x01, seven words */
        CKA     0xAC1D4004,0x02000000,164
        CKA     0xAC1D4008,0x000000FF,165     /* last block 255 (the root block's bytes 0x40 on, as formatted) */
        CKA     0xAC1D4014,0x0005000D,166     /* directory size 13, icon 5 */
        CKA     0xAC1D401C,0x00800000,167
/* ---- H: the CPU's on-chip peripherals through the bus (dc_sys): TMU channel 0 counts down from 64 at Pphi/4 and sets UNF,
 * the interrupt priority register keeps a 16-bit write, a byte write lands in the right lane of a BSC register, SCIF's status */
        WRI     0xFFD80008,0x00000040         /* TCOR0 */
        WRI     0xFFD8000C,0x00000040         /* TCNT0 */
        WRI     0xFFD80010,0                  /* TCR0: Pphi/4, no interrupt */
        LIT32   r1,0xFFD80004
        mov     #1,r0
        mov.b   r0,@r1                        /* TSTR: channel 0 runs */
        LIT32   r3,100000
9:      LIT32   r1,0xFFD80010
        mov.w   @r1,r0
        extu.w  r0,r0
        LIT32   r2,0x100
        tst     r2,r0
        bf      10f
        dt      r3
        bf      9b
        fail    71
10:     LIT32   r1,0xFFD80004
        mov     #0,r0
        mov.b   r0,@r1                        /* TSTR: stopped */
        CKA     0xFFD80008,0x00000040,72
        WRI     0xFFD80010,0                  /* UNF cleared by a 0 */
        LIT32   r1,0xFFD80010
        mov.w   @r1,r2
        extu.w  r2,r2
        ck32    r2,0,73
        LIT32   r1,0xFFD00004
        LIT32   r0,0x9000
        mov.w   r0,@r1                        /* IPRA: TMU0 at level 9 */
        mov.w   @r1,r2
        extu.w  r2,r2
        ck32    r2,0x9000,74
        WRI     0xFF800000,0x01234567         /* BCR1 */
        LIT32   r1,0xFF800001
        mov     #0x77,r0
        mov.b   r0,@r1
        CKA     0xFF800000,0x01237767,75
        CKA     0xFFE80010,0x00000060,76      /* SCFSR2: TDFE and TEND */
/* ---- I: the GD-ROM unit (dc_sys, the testbench's disc): the drive's status in the sector-number register, TEST UNIT READY,
 * REQ_MODE, REQ_SES, GET_TOC, CD_READ of two sectors by PIO and of two by DMA (to 0x0C100000). The expected sums are
 * the testbench's (PAR + 0xA0: the TOC, 0xAC: the high-density TOC, 0xA4: sectors 150-151, 0xA8: sectors 152-153; sums of the 16-bit words) */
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
        LIT32   r1,0xA05F708C
        mov.b   @r1,r0
        extu.b  r0,r2
        ck32    r2,0x82,90                    /* a GD-ROM disc, ready */
        PKT     0,0,0                         /* TEST UNIT READY */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_wait
        mov     r0,r2
        ck32    r2,0x40,91                    /* DRDY alone, as the reference emulator reports it after a command */
        LIT32   r1,0xA05F7088
        mov.b   @r1,r0
        extu.b  r0,r2
        ck32    r2,3,92                       /* the status phase */
        PKT     0x00120011,8,0                /* REQ_MODE, address 18, length 8: "Rev 5.07" */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,4,93
        ck32    r11,8,107
        ck32    r5,0xEB2D,94
        PKT     0x00010015,6,0                /* REQ_SES, session 1 */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,3,95
        ck32    r5,0x04A5,96
        PKT     0x00000013,10,0               /* REQ_ERROR: F0 and nine zeros */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,5,140
        ck32    r5,0xF0,141
        PKT     0x00000071,6,0                /* 0x71 (the BIOS sends it at start): six bytes; the drive has spun up: PAUSE, as the reference emulator reports */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,3,142
        LIT32   r1,0xA05F708C
        mov.b   @r1,r0
        extu.b  r0,r2
        ck32    r2,0x81,143                   /* a GD-ROM disc, paused */
        PKT     0x00000140,10,0               /* CD_SCD, format 1 with a length the drive does not know: an error */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_wait
        mov     r0,r2
        ck32    r2,0x51,136
        PKT     0x00000140,14,0               /* CD_SCD, format 1: 14 bytes, the header's last byte is the length */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,7,130
        ck32    r11,14,131
        ck32    r5,0x0E00,132
        PKT     0x00000040,100,0              /* CD_SCD, format 0: 100 bytes (Q bits as bytes 0x3F / 0x7F, the CRC's ones) */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,50,133
        ck32    r11,100,134
        ck32    r5,0xE41D0,135
        PKT     0x00000014,0,0                /* GET_TOC, the low-density area: 408 bytes */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,204,97
        ck32    r11,408,108
        RD32    PAR+0xA0,r2
        cmp/eq  r2,r5
        bt      7f
        fail    98
7:      PKT     0x00000114,0,0                /* GET_TOC, the high-density area */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,204,105
        RD32    PAR+0xAC,r2
        cmp/eq  r2,r5
        bt      1f
        fail    106
1:      PKT     0x00002030,0x96,0x00020000    /* CD_READ, sectors 150 and 151, user data, PIO */
        mov     #0,r9
        CALL    ata_pkt
        CALL    ata_in
        ck32    r6,2048,99
        ck32    r11,512,109
        RD32    PAR+0xA4,r2
        cmp/eq  r2,r5
        bt      2f
        fail    100
2:      WRI     0xA05F6900,0x4000             /* CD_READ, sectors 152 and 153, by DMA */
        WRI     0xA05F7404,0x0C100000
        WRI     0xA05F7408,4096
        WRI     0xA05F740C,1
        WRI     0xA05F7414,1
        PKT     0x00002030,0x98,0x00020000
        mov     #1,r9
        CALL    ata_pkt
        WRI     0xA05F7418,1                  /* start */
        LIT32   r3,2000000
3:      RD32    0xA05F6900,r0
        LIT32   r2,0x4000
        tst     r2,r0
        bf      4f
        dt      r3
        bf      3b
        fail    101
4:      CALL    ata_wait
        mov     r0,r2
        ck32    r2,0x40,102
        CKA     0xA05F7418,0,103              /* the DMA is over */
        CKA     0xA05F7408,4096,137           /* the length register keeps what was written */
        CKA     0xA05F74F8,4096,138           /* GDLEND: the bytes transferred */
        CKA     0xA05F74F4,0x0C101000,139     /* GDSTARD: the address after them */
        LIT32   r1,0xAC100000
        LIT32   r3,2048
        mov     #0,r5
5:      mov.w   @r1+,r0
        extu.w  r0,r0
        add     r0,r5
        dt      r3
        bf      5b
        RD32    PAR+0xA8,r2
        cmp/eq  r2,r5
        bt      8f
        fail    104
8:
/* ---- J: the PVR DMA (SH-4 DMAC channel 2 + Holly's three registers) from main RAM to video memory, and the G2 DMA to the sound RAM.
 * 64 bytes of a pattern at 0x0C180000 go to video memory 0x04000100 (64-bit view) and to the sound RAM at 0x00804000 */
        LIT32   r1,0xAC180000
        LIT32   r2,0x10203040
        LIT32   r4,0x01010101
        mov     #16,r3
11:     mov.l   r2,@r1
        add     #4,r1
        add     r4,r2
        dt      r3
        bf      11b
        WRI     0xFFA00040,0x8201             /* DMAOR: DDT, priority, DME */
        WRI     0xFFA00020,0x0C180000         /* SAR2 */
        WRI     0xFFA00028,2                  /* DMATCR2: two units of 32 bytes */
        WRI     0xA05F6900,0x80000            /* ISTNRM bit 19 cleared */
        WRI     0xFFA0002C,0x12C1             /* CHCR2: SM 1, RS 2, TM burst, TS 32 bytes, DE */
        WRI     0xA05F6800,0x04000100
        WRI     0xA05F6804,64
        WRI     0xA05F6808,1
        LIT32   r3,2000000
12:     RD32    0xA05F6900,r0
        LIT32   r2,0x80000
        tst     r2,r0
        bf      13f
        dt      r3
        bf      12b
        fail    110
13:     CKA     0xA05F6808,0,111              /* not busy */
        CKA     0xFFA00028,0,112              /* DMATCR2 = 0 */
        CKA     0xFFA00020,0x0C180040,118     /* SAR2 advanced by the 64 bytes */
        RD32    0xFFA0002C,r2
        LIT32   r0,0x2
        and     r0,r2
        ck32    r2,2,113                      /* TE */
        LIT32   r1,0xA4000100
        LIT32   r2,0x10203040
        LIT32   r4,0x01010101
        mov     #16,r3
14:     mov.l   @r1+,r0
        cmp/eq  r2,r0
        bt      15f
        fail    114
15:     add     r4,r2
        dt      r3
        bf      14b
        WRI     0xA05F6900,0x8000             /* ISTNRM bit 15 cleared */
        WRI     0xA05F7800,0x00804000
        WRI     0xA05F7804,0x0C180000
        WRI     0xA05F7808,0x80000040
        WRI     0xA05F780C,0
        WRI     0xA05F7810,5
        WRI     0xA05F7814,1
        WRI     0xA05F7818,1
        LIT32   r3,2000000
16:     RD32    0xA05F6900,r0
        LIT32   r2,0x8000
        tst     r2,r0
        bf      17f
        dt      r3
        bf      16b
        fail    115
17:     CKA     0xA05F7814,0,116              /* the enable fell (size bit 31) */
        LIT32   r1,0xA0804000
        LIT32   r2,0x10203040
        LIT32   r4,0x01010101
        mov     #16,r3
18:     mov.l   @r1+,r0
        cmp/eq  r2,r0
        bt      19f
        fail    117
19:     add     r4,r2
        dt      r3
        bf      18b
6:
        pass

