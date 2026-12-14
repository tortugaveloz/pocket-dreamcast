/* rte_wp1: the RTE of an exception handler behind a taken BT that was predicted not taken (the instructions in between LDC SSR with a zero register, on the wrong path): the wrong-path
 * RTE must not redirect (it reads the SSR of the wrong-path LDC SSR through the bypass: 0) and the user mode must be restored from the real SSR: two privileged instructions in user mode
 * are two illegal instruction exceptions. Found with sys1 (a wrong-path indirect branch redirected behind the recovery of a mispredicted branch). Exit 0 = pass. */
#include "sys.inc"
        .text
        .globl _start
_start:
        mov.l   exit_a,r14
        mov.l   sp_a,r15
        mov.l   st_a,r13
        mov     #0,r1
        mov.l   r1,@r13                 /* count = 0 */
        mov.l   r1,@(4,r13)             /* SSR override = 0 */
        mov.l   vbr_a,r1
        ldc     r1,vbr
        mov.l   ssr_v,r1
        ldc     r1,ssr                  /* SSR = user mode, RB = 1 */
        mov.l   spc_v,r1
        ldc     r1,spc
        rte
        nop
user:   stc     sr,r0                   /* illegal in user mode: exception 1 */
        stc     sr,r0                   /* illegal in user mode: exception 2 */
        mov.l   @r13,r1
        mov     #2,r0
        cmp/eq  r0,r1
        bt      1f
        mov     #1,r0
        mov.l   r0,@r14
2:      bra     2b
        nop
1:      pass
        .align  2
exit_a: .long   EXITA
sp_a:   .long   0x00480000
st_a:   .long   0x00500000
vbr_a:  .long   0x00400000
ssr_v:  .long   0x20000000
spc_v:  .long   user
        .org 0x100
handler:
        mov.l   hst_a,r0
        mov.l   @r0,r1
        add     #1,r1
        mov.l   r1,@r0
        stc     spc,r3
        add     #2,r3
        ldc     r3,spc
        mov.l   @(4,r0),r1
        tst     r1,r1
        bt      1f
        ldc     r1,ssr
        mov     #0,r1
        mov.l   r1,@(4,r0)
1:      rte
        nop
        .align  2
hst_a:  .long   0x00500000
