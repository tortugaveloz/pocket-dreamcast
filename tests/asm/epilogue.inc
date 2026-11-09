/* Common test epilogue: dumps r0-r15, macl, mach, pr, t, gbr and the data buffer; QEMU: write+exit, RTL: store to 0x1FFF0000. */
#ifndef DBUF_LEN
#define DBUF_LEN (dbuf_end - dbuf)
#endif

	mov.l r0,@-r15
	mov.l dump_addr,r0
	mov.l r1,@(4,r0)
	mov.l r2,@(8,r0)
	mov.l r3,@(12,r0)
	mov.l r4,@(16,r0)
	mov.l r5,@(20,r0)
	mov.l r6,@(24,r0)
	mov.l r7,@(28,r0)
	mov.l r8,@(32,r0)
	mov.l r9,@(36,r0)
	mov.l r10,@(40,r0)
	mov.l r11,@(44,r0)
	mov.l r12,@(48,r0)
	mov.l r13,@(52,r0)
	mov.l r14,@(56,r0)
	mov.l r15,@(60,r0)
	mov.l @r15+,r1
	mov.l r1,@r0
	add #60,r0
	sts macl,r1
	mov.l r1,@(4,r0)
	sts mach,r1
	mov.l r1,@(8,r0)
	sts pr,r1
	mov.l r1,@(12,r0)
	movt r1
	mov.l r1,@(16,r0)
	stc gbr,r1
	mov.l r1,@(20,r0)
#ifdef QEMU
	mov #4,r3
	mov #1,r4
	mov.l dump_start,r5
	mov.l dump_len,r6
	trapa #0x13
	mov #1,r3
	mov #0,r4
	trapa #0x11
#else
	mov.l exit_addr,r0
	mov #0,r1
	mov.l r1,@r0
1:	bra 1b
	nop
#endif
	.align 2
dump_addr:  .long dump
dump_start: .long dbuf
dump_len:   .long DBUF_LEN
exit_addr:  .long 0x1FFF0000

	.data
	.align 4
dbuf:
buf:  .space 4096
stackb: .space 256
stack_top: .space 16
dump: .space 96
dbuf_end:
