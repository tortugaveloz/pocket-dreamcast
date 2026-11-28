/* TBARGS: +cache */
/* cacheoci1: a CCR write with OCI (the operand cache's flush, which Sonic Adventure's cache routine at 0xac5fc0ac does after every GD-ROM DMA: 0x10d) right behind loads
 * that miss (a line fill running or starting in the same clock) must not be dropped. A line is filled, changed behind the cache through the uncached alias, then the flush is
 * written straight after a load of another line (a miss) and a store; the word must then read as the new one. Repeated for 8 different lines. Exit 0 = pass. */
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
        mov.l   oth_a,r7                ! other lines, each loaded once (always a miss)
        mov.l   ocir_a,r6               ! CCR | OCI
        mov     #8,r9                   ! rounds
        LIT32   r10,0x10000000          ! the word's value, changed every round
1:      mov.l   @r2,r3                  ! (re)fill the line
        mov.l   r10,@r4                 ! the new value, behind the cache
        add     #1,r10
        mov.l   r10,@r4                 ! (twice: the last one is the one that counts)
        nop
        nop
        nop
        mov.l   @r2,r3                  ! stale: the old (round before) value or the first one of this round
        mov.l   @r7,r8                  ! a miss: a line fill
        mov.l   r6,@r13                 ! the flush, straight behind
        mov.l   @r2,r3                  ! must be the new value
        cmp/eq  r10,r3
        bt      2f
        fail    1
2:      add     #64,r7                  ! the next other line
        add     #1,r10
        dt      r9
        bf      1b
        pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x00480000
ccr_a:  .long   0xFF00001C
ccrv_a: .long   0x00000101
ocir_a: .long   0x00000109
buf_a:  .long   buf
bufu_a: .long   buf + 0xA0000000
oth_a:  .long   oth
        .data
        .space  0x800
buf:    .long   0x11111111
        .long   0,0,0,0,0,0,0
        .space  0x400
oth:    .space  0x800
