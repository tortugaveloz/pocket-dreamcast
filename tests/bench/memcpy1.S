/* memcpy of N longwords, naive one-word loop (load, store, increment) */
#include "bench.inc"
        .text
kernel:
1:      mov.l   @r4+,r0
        mov.l   r0,@r5
        add     #4,r5
        dt      r6
        bf      1b
        bra     done
        nop
