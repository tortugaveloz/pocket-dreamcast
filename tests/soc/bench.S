/* bench.S: CPU-bound kernels on dc_top (sim/soc/tb_soc.cpp: the boot stub turns the caches on and jumps here), to compare the CPUs by the 100 MHz clocks to the exit store
 * (docs/soc-cpu200.md).  Assemble with -DKERNEL=n:  0 dependent integer chain, 1 cached loads / stores (8 KB), 2 calls + stack (fib), 3 FP (FMAC chain + FIPR), 4 streaming copy
 * (256 KB through the caches: main RAM bound), 5 write 256 KB and read it back through the cache, compare (exit 77 = a word differs).  The exit store (physical 0x1FFF0000) ends the run; the testbench's picture check fails (no render was set up): only the cycles count.
 */
#include "sys.inc"
#ifndef KERNEL
#define KERNEL 0
#endif
#define ARR  0x8C800000
        .text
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
#if KERNEL == 0
        mov     #1,r1
        mov     #3,r2
        mov     #5,r3
        LIT32   r5,60000
1:      add     r1,r2
        xor     r2,r3
        shll2   r3
        add     r3,r1
        rotl    r1
        sub     r2,r3
        dt      r5
        bf      1b
        mov     r1,r0
#elif KERNEL == 1
        LIT32   r4,ARR
        mov     #20,r6
2:      mov     r4,r5
        LIT32   r7,2048
1:      mov.l   @r5,r0
        add     #1,r0
        mov.l   r0,@r5
        add     #4,r5
        dt      r7
        bf      1b
        dt      r6
        bf      2b
#elif KERNEL == 2
        LIT32   r15,0x8C7F0000
        mov     #20,r4
        mov.l   .Lfib,r1
        jsr     @r1
        nop
        bra     9f
        nop
        .align  2
.Lfib:  .long   fib
fib:    mov     #2,r0
        cmp/ge  r0,r4
        bt      1f
        rts
        mov     r4,r0
1:      sts.l   pr,@-r15
        mov.l   r4,@-r15
        add     #-1,r4
        bsr     fib
        nop
        mov.l   @r15,r4
        mov.l   r0,@r15
        add     #-2,r4
        bsr     fib
        nop
        mov.l   @r15+,r1
        add     r1,r0
        lds.l   @r15+,pr
        rts
        nop
9:
#elif KERNEL == 3
        fldi1   fr1
        fldi0   fr2
        fldi1   fr3
        fadd    fr1,fr3
        LIT32   r5,20000
1:      fmac    fr0,fr3,fr2
        fmac    fr0,fr1,fr2
        dt      r5
        bf      1b
        fldi1   fr4
        fldi1   fr5
        fldi1   fr6
        fldi1   fr7
        fldi1   fr8
        fldi1   fr9
        fldi1   fr10
        fldi1   fr11
        LIT32   r5,5000
2:      fipr    fv4,fv8
        fmov    fr11,fr12
        dt      r5
        bf      2b
#elif KERNEL == 6
        /* 4000 loads that miss: a load of the next line (stride 32) whose address depends on the previous load (the array holds zeros: the loaded word is added to the pointer) */
        LIT32   r4,ARR
        LIT32   r7,4000
1:      mov.l   @r4,r0
        add     r0,r4
        add     #32,r4
        dt      r7
        bf      1b
#elif KERNEL == 7
        /* 4000 loads that miss, each behind a store to another line and a PREF (a store queue burst) */
        LIT32   r4,ARR
        LIT32   r6,0xE0000000
        LIT32   r7,4000
1:      mov.l   r4,@r6
        mov.l   @r4,r0
        add     r0,r4
        add     #32,r4
        dt      r7
        bf      1b
#elif KERNEL == 5
        LIT32   r4,ARR
        LIT32   r5,0x9E3779B9
        mov     r4,r6
        LIT32   r7,65536                 /* 256 KB: more than the operand cache holds */
        mov     r5,r1
1:      mov.l   r1,@r6
        add     #4,r6
        add     r5,r1
        dt      r7
        bf      1b
        mov     r4,r6
        LIT32   r7,65536
        mov     r5,r1
2:      mov.l   @r6,r2
        cmp/eq  r1,r2
        bt      3f
        mov     #77,r0
        mov.l   r0,@r14
98:     bra     98b
        nop
3:      add     #4,r6
        add     r5,r1
        dt      r7
        bf      2b
#else
        LIT32   r4,ARR
        LIT32   r5,ARR+0x100000
        mov     #1,r6
        LIT32   r7,65536
1:      mov.l   @r4+,r0
        mov.l   r0,@r5
        add     #4,r5
        dt      r7
        bf      1b
#endif
        mov     #0,r0
        mov.l   r0,@r14
99:     bra     99b
        nop
