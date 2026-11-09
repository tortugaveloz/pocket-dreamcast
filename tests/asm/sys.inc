/* Helpers for the self-checking system tests (run on the RTL only; expected values come from the manual).
 *   fail n   : exit code n (non-zero) ; pass : exit code 0
 *   r14 = address of the exit register, set by SYS_START
 *   ck32 reg,val,n : if reg != val -> fail n   (clobbers r0 and T)
 *   LIT32 reg,val  : load a 32-bit constant into reg (inline literal, skipped by a branch)
 */
#define EXITA 0x1FFF0000
        .macro LIT32 reg, val
        mov.l   .LLa\@,\reg
        bra     .LLb\@
        nop
        .align  2
.LLa\@: .long   \val
.LLb\@:
        .endm
        .macro fail n
        mov     #\n,r0
        mov.l   r0,@r14
99:     bra     99b
        nop
        .endm
        .macro pass
        mov     #0,r0
        mov.l   r0,@r14
99:     bra     99b
        nop
        .endm
        .macro ck32 reg, val, n
        LIT32   r0,\val
        cmp/eq  r0,\reg
        bt      .LLc\@
        fail    \n

.LLc\@:
        .endm
        .macro ckI reg, val, n
        mov     #\val,r0
        cmp/eq  r0,\reg
        bt      .LLc\@
        fail    \n

.LLc\@:
        .endm
