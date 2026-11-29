/* bench.S: what the CPU's clock and the bus crossing cost (docs/cpu-perf.md, section clock). Run on dc_sys like smoke.S
 * (the Vdc_sys of sim/soc bench.bin): the cycles it prints end at the exit write, so a build is measured as the difference of two runs
 * with different counts. Assemble with -DKIND=<k> -DN=<count>:
 *   KIND 0  N iterations of an ALU loop that stays in the caches (no data traffic)
 *   KIND 1  N loads, 32 bytes apart over 2 MiB of main RAM (every load a line fill: the data cache is 16 KiB)
 *   KIND 2  N iterations over 8 KiB that fits: load, add, store (cache hits, write-through stores to RAM)
 *   KIND 3  N reads of an uncached register (SB_ISTNRM): the cost of a register read
 * (the testbench other checks fail at the exit: only the cycle count is of interest) */
#include "sys.inc"
        .globl _start
        .org 0
_start: bra     start
        nop
        .org 0x100
        fail    90
        .org 0x400
        fail    91
        .org 0x600
        fail    92
        .org 0x800
start:  LIT32   r14,0xBFFF0000
        LIT32   r15,0x8C0F0000
        LIT32   r4,N
#if KIND == 0
1:      add     #1,r1
        add     r1,r2
        xor     r2,r3
        dt      r4
        bf      1b
        nop
#elif KIND == 1
        LIT32   r5,0x8C400000
1:      mov.l   @r5,r1
        add     #32,r5
        add     r1,r2
        dt      r4
        bf      1b
        nop
#elif KIND == 2
        LIT32   r5,0x8C400000
        mov     r5,r6
        LIT32   r7,0x8C402000
1:      mov.l   @r6,r1
        add     #1,r1
        mov.l   r1,@r6
        add     #4,r6
        cmp/eq  r7,r6
        bf      2f
        mov     r5,r6
2:      dt      r4
        bf      1b
        nop
#else
        LIT32   r5,0xA05F6900
1:      mov.l   @r5,r1
        dt      r4
        bf      1b
        nop
#endif
        pass
