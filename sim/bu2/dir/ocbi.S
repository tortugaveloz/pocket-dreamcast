/* OCBI / OCBP coherence test: a word is cached, the memory behind the cache changes (tb +poke), then a load still returns the OLD value
   (write-through cache: nothing invalidates it) and after OCBI / OCBP @Rn (-DOP=ocbi / ocbp) the load returns the NEW value.
   Stores r2 (stale) and r3 (fresh) to dstbuf. tools/bu2_ocbi.sh builds and runs it. */
#include "../bench/inc.S"
        .text
kernel: mov.l   @r4,r0          ! r4 = srcbuf: caches the line (value 0)
        mov.l   w_n,r6
1:      dt      r6              ! wait for the poke of the testbench
        bf      1b
        nop
        mov.l   @r4,r2          ! stale: still the old value
        OP      @r4
        mov.l   @r4,r3          ! after the maintenance micro-op: the new value
        mov.l   r2,@r5
        mov.l   r3,@(4,r5)
4:      bra     4b
        nop
        .align  2
w_n:    .long   1000
