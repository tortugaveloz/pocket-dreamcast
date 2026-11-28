/* TBARGS: +cache */
/* cacheaa1: the operand cache's address array (P4, 0xF4000000 + entry * 32; Sonic Adventure's cache flush at 0x8c02e754 writes 0 to all 512 entries after a GD-ROM DMA).
 * A word is read through the cache (the line is filled), changed behind the cache through the uncached alias (what a DMA does), read again through the cache (stale: the
 * premise), the entry is invalidated by writing 0 to its address array slot, and the word is read once more (it must be the new one). Exit 0 = pass. */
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
        mov.l   buf_a,r2                ! the word, cached (P0)
        mov.l   @r2,r3
        ck32    r3,0x11111111,1
        mov.l   bufu_a,r4               ! the same word through the uncached alias (P2)
        LIT32   r5,0x22222222
        mov.l   r5,@r4
        nop
        nop
        nop
        nop
        mov.l   @r2,r3                  ! still the old word: the line is in the cache
        ck32    r3,0x11111111,2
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
        mov.l   @r2,r3                  ! the line is refilled: the new word
        ck32    r3,0x22222222,3
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x00480000
ccr_a:  .long   0xFF00001C
ccrv_a: .long   0x00000101
buf_a:  .long   buf
bufu_a: .long   buf + 0xA0000000
        .data
        .space  0x800                   /* (away from the cache entries the code's literals use) */
buf:    .long   0x11111111
        .long   0,0,0,0,0,0,0
