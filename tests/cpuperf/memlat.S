/* memlat.S: micro-benchmarks of the CPU's memory side on dc_sys (sim/soc tb_cm.cpp, docs/cpu-perf.md). Linked at 0x8C010000,
 * entered with the caches on. Each test is a loop whose body PC is logged (label t<N>_loop); the cycles between two retirements of
 * that PC is the iteration time. Tests end with a marker label (t<N>_end) and the next test starts.
 *   t1  loads that hit (stride 0)                 t2  loads that miss, stride 32 (a new line each time, rows open)
 *   t3  loads that miss, stride 4128 (new row)    t4  as t2 with a store right before each load (write buffer not empty)
 *   t5  code: 4 KiB of nops executed twice        t6  uncached loads (P2)
 *   t7  eight stores to one line, repeated        t8  store-queue bursts (8 words + PREF)
 *   t9  loads that miss, stride 32, with 4 ALU instructions between (the miss behind independent work)
 *   t11 a stream of loads, one line (8 words) an iteration, over fresh memory
 *   t10 two routines of one line each, 8 KiB apart, called in turn (instruction-cache conflicts)
 */
        .text
        .global _start
_start:
        mov.l   a_ram, r4
        mov     #0, r6
        mov.l   c_n256, r5
        mov     #0, r1
/* t1: hit loop */
        .global t1_loop
        mov.l   @r4, r0          /* warm the line */
t1_loop:
        mov.l   @r4, r0
        add     r0, r1
        add     r6, r4
        dt      r5
        bf      t1_loop
        .global t1_end
t1_end:
        nop
/* t2: sequential lines */
        mov.l   a_ram2, r4
        mov     #32, r6
        mov.l   c_n256, r5
        .global t2_loop
t2_loop:
        mov.l   @r4, r0
        add     r0, r1
        add     r6, r4
        dt      r5
        bf      t2_loop
        .global t2_end
t2_end:
        nop
/* t3: a new row every access */
        mov.l   a_ram3, r4
        mov.l   c_4128, r6
        mov.l   c_n256, r5
        .global t3_loop
t3_loop:
        mov.l   @r4, r0
        add     r0, r1
        add     r6, r4
        dt      r5
        bf      t3_loop
        .global t3_end
t3_end:
        nop
/* t4: a store before each load (distinct lines for the stores: the line of r7) */
        mov.l   a_ram4, r4
        mov.l   a_ram5, r7
        mov     #32, r6
        mov.l   c_n256, r5
        .global t4_loop
t4_loop:
        mov.l   r1, @r7
        mov.l   @r4, r0
        add     r0, r1
        add     r6, r4
        dt      r5
        bf      t4_loop
        .global t4_end
t4_end:
        nop
/* t5: 4 KiB of code twice */
        mov.l   a_code, r2
        .global t5_a
t5_a:
        jsr     @r2
        nop
        .global t5_b
t5_b:
        jsr     @r2
        nop
        .global t5_end
t5_end:
        nop
/* t6: uncached loads */
        mov.l   a_p2, r4
        mov     #0, r6
        mov.l   c_n64, r5
        .global t6_loop
t6_loop:
        mov.l   @r4, r0
        add     r0, r1
        add     r6, r4
        dt      r5
        bf      t6_loop
        .global t6_end
t6_end:
        nop
/* t7: stores to one line, 8 per iteration */
        mov.l   a_ram6, r4
        mov.l   c_n64, r5
        .global t7_loop
t7_loop:
        mov.l   r1, @(0,r4)
        mov.l   r1, @(4,r4)
        mov.l   r1, @(8,r4)
        mov.l   r1, @(12,r4)
        mov.l   r1, @(16,r4)
        mov.l   r1, @(20,r4)
        mov.l   r1, @(24,r4)
        mov.l   r1, @(28,r4)
        dt      r5
        bf      t7_loop
        .global t7_end
t7_end:
        nop
/* t8: store-queue bursts: 8 words to SQ0 then PREF */
        mov.l   a_sq, r4
        mov.l   c_n64, r5
        .global t8_loop
t8_loop:
        mov.l   r1, @(0,r4)
        mov.l   r1, @(4,r4)
        mov.l   r1, @(8,r4)
        mov.l   r1, @(12,r4)
        mov.l   r1, @(16,r4)
        mov.l   r1, @(20,r4)
        mov.l   r1, @(24,r4)
        mov.l   r1, @(28,r4)
        pref    @r4
        dt      r5
        bf      t8_loop
        .global t8_end
t8_end:
        nop
/* t9: miss behind independent work */
        mov.l   a_ram7, r4
        mov     #32, r6
        mov.l   c_n256, r5
        .global t9_loop
t9_loop:
        mov.l   @r4, r0
        add     #1, r2
        add     #2, r3
        add     #3, r8
        add     #4, r9
        add     r0, r1
        add     r6, r4
        dt      r5
        bf      t9_loop
        .global t9_end
t9_end:
        nop
/* t10: two routines 0x2000 apart (the same set in an 8 KiB direct-mapped cache), called in turn */
        mov.l   a_fa, r2
        mov.l   a_fb, r3
        mov.l   c_n256, r5
        .global t10_loop
t10_loop:
        jsr     @r2
        nop
        jsr     @r3
        nop
        dt      r5
        bf      t10_loop
        .global t10_end
t10_end:
        nop
/* t11: a stream of loads, a line (8 words) a iteration, over fresh memory (next-line prefetch) */
        mov.l   a_ram8, r4
        mov.l   c_n128, r5
        .global t11_loop
t11_loop:
        mov.l   @r4+, r0
        add     r0, r1
        mov.l   @r4+, r0
        add     r0, r1
        mov.l   @r4+, r0
        add     r0, r1
        mov.l   @r4+, r0
        add     r0, r1
        mov.l   @r4+, r0
        add     r0, r1
        mov.l   @r4+, r0
        add     r0, r1
        mov.l   @r4+, r0
        add     r0, r1
        mov.l   @r4+, r0
        add     r0, r1
        dt      r5
        bf      t11_loop
        .global t11_end
t11_end:
        nop
/* exit */
        mov.l   a_exit, r0
        mov     #0, r1
        mov.l   r1, @r0
1:      bra     1b
        nop
        .align 4
a_ram:  .long 0x8C100000
a_ram2: .long 0x8C120000
a_ram3: .long 0x8C200000
a_ram4: .long 0x8C140000
a_ram5: .long 0x8C160000
a_ram6: .long 0x8C170000
a_ram7: .long 0x8C180000
a_ram8: .long 0x8C1C0000
c_n128: .long 128
a_p2:   .long 0xAC190000
a_sq:   .long 0xE0000000
a_exit: .long 0xBFFF0000
c_n256: .long 256
c_n64:  .long 64
c_4128: .long 4128
a_code: .long code4k
a_fa:   .long fa
a_fb:   .long fb
/* 4 KiB of code in the same file, aligned to a line */
        .align 5
code4k:
        .rept 2047
        nop
        .endr
        rts
        nop

/* the two routines of t10: 8 KiB apart (the same set of an 8 KiB direct-mapped cache; 4 KiB of two-way) */
        .org 0x4000
fa:     .rept 14
        nop
        .endr
        rts
        nop
        .org 0x6000
fb:     .rept 14
        nop
        .endr
        rts
        nop
