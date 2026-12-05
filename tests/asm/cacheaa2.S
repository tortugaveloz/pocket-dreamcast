/* TBARGS: +cache */
/* cacheaa2: the address array with lines 16 KiB apart (the same entry of a 16 KiB cache, two lines of a 32 KiB one: DCACHE32). Two words 16 KiB apart are
 * read through the cache, both changed behind it through the uncached alias, the entry is invalidated by writing 0 to its address array slot (as Sonic
 * Adventure's flush does for all 512 entries), and both words are read again: both must be the new ones. Exit 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
        .org 0
_start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   ccr_a,r1
        mov.l   ccrv_a,r0
        mov.l   r0,@r1                  ! CCR: OCE (the operand cache on), ICE
        nop
        nop
        nop
        nop
        mov.l   buf_a,r2                ! the two words, cached (P0)
        mov.l   buf2_a,r8
        mov.l   @r2,r3
        ck32    r3,0x11111111,1
        mov.l   @r8,r3
        ck32    r3,0x33333333,2
        mov.l   bufu_a,r4               ! both through the uncached alias (P2)
        LIT32   r5,0x22222222
        mov.l   r5,@r4
        mov.l   bufu2_a,r4
        LIT32   r5,0x44444444
        mov.l   r5,@r4
        nop
        nop
        nop
        nop
        mov     r2,r6                   ! the entry's slot in the address array: 0xF4000000 + (address & 0x3FE0)
        LIT32   r7,0x3FE0
        and     r7,r6
        LIT32   r7,0xF4000000
        or      r7,r6
        mov     #0,r0
        mov.l   r0,@r6                  ! V = 0
        nop
        nop
        nop
        nop
        mov.l   @r2,r3                  ! the new words
        ck32    r3,0x22222222,3
        mov.l   @r8,r3
        ck32    r3,0x44444444,4
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x00480000
ccr_a:  .long   0xFF00001C
ccrv_a: .long   0x00000101
buf_a:  .long   buf
buf2_a: .long   buf + 0x4000
bufu_a: .long   buf + 0xA0000000
bufu2_a: .long  buf + 0x4000 + 0xA0000000
        .data
        .space  0x800                   /* (away from the cache entries the code's literals use) */
buf:    .long   0x11111111
        .long   0,0,0,0,0,0,0
        .space  0x4000 - 32
        .long   0x33333333
        .long   0,0,0,0,0,0,0
