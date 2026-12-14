/* uncached load test: r4 = P2 alias (0xA0000000 | srcbuf) of a word; the testbench changes the memory at cycle N (+poke): a P2 load must return the CURRENT memory each time (it never hits the cache),
   a P0 load of the same address returns the cached (old) value. Polls the P2 alias until the value changes, counts the loads (r1), then stores: P2 value (r2), P0 value (r3), the number of loads (r1).
   tools/bu2_uc.sh builds and runs it and compares the number of single bus reads (U lines of the testbench) with the number of loads. */
#include "../bench/inc.S"
        .text
kernel: mov.l   @r4,r0          ! P0: caches the line (value 0)
        mov.l   ucm,r7
        or      r7,r4           ! P2 alias
        mov     #0,r1
1:      mov.l   @r4,r2          ! P2: every load reads the memory
        add     #1,r1
        tst     r2,r2
        bt      1b
        mov.l   @r5,r0          ! (dummy: dst line)
        mov.l   p0a,r6
        mov.l   @r6,r3          ! P0: still the old value (cached)
        mov.l   r2,@r5
        mov.l   r3,@(4,r5)
        mov.l   r1,@(8,r5)
4:      bra     4b
        nop
        .align  2
ucm:    .long   0xA0000000
p0a:    .long   srcbuf
