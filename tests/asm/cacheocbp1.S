/* TBARGS: +cache */
/* cacheocbp1: OCBP (purge: write back, then invalidate the line) must drop a line the cache holds, as OCBI does: a line is filled, changed behind the cache through the
 * uncached alias, then purged; the word must then read as the new one (the cache routines of the games use OCBP on DMA buffers). OCBWB must keep the line (write back only):
 * the same sequence with OCBWB still reads the old word. Exit 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
        .org 0
_start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   ccr_a,r13
        mov.l   ccrv_a,r0
        mov.l   r0,@r13                 ! CCR: OCE, ICE
        nop
        nop
        nop
        nop
        mov.l   buf_a,r2                ! the word, cached (P0)
        mov.l   bufu_a,r4               ! the same word, uncached (P2)
        mov     #8,r9                   ! rounds
        LIT32   r10,0x10000000
1:      mov.l   @r2,r3                  ! (re)fill the line
        add     #1,r10
        mov.l   r10,@r4                 ! the new value, behind the cache
        nop
        nop
        nop
        mov.l   @r2,r3                  ! still the old one (the line is cached)
        cmp/eq  r10,r3
        bf      2f
        fail    1                       ! it read the new one: the line was not cached
2:      ocbp    @r2                     ! purge
        nop
        nop
        mov.l   @r2,r3                  ! must be the new one
        cmp/eq  r10,r3
        bt      3f
        fail    2
3:      mov.l   @r2,r3                  ! the line is cached again
        add     #1,r10
        mov.l   r10,@r4                 ! changed behind it once more
        nop
        nop
        ocbwb   @r2                     ! write back only: the line stays valid
        nop
        nop
        mov.l   @r2,r3                  ! still the old one
        cmp/eq  r10,r3
        bf      4f
        fail    3
4:      ocbi    @r2                     ! drop it for the next round
        dt      r9
        bf      1b
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x00480000
ccr_a:  .long   0xFF00001C
ccrv_a: .long   0x00000101
buf_a:  .long   buf
bufu_a: .long   buf + 0xA0000000
        .data
        .space  0x800
buf:    .long   0x11111111
        .long   0,0,0,0,0,0,0
        .space  0x400
