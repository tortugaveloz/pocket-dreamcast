	.text
	.globl _start
_start:
	mov.l r15_init,r15
	mov.l init0,r0
	mov.l init1,r1
	mov.l init2,r2
	mov.l init3,r3
	mov.l init4,r4
	mov.l init5,r5
	mov.l init6,r6
	mov.l init7,r7
	mov.l init12,r12
	mov.l init13,r13
	mov.l init14,r14
	mov.l pbase_l,r11
	ldc r11,gbr
	clrmac
	bra Linit
	nop
	.align 2
r15_init:   .long stack_top
pbase_l:    .long buf + 2048
init0: .long 0x71dd7a2e
init1: .long 0xa8ff8829
init2: .long 0x61e7ec1e
init3: .long 0xbbeb02a7
init4: .long 0x93f61751
init5: .long 0x96334d74
init6: .long 0x74fe7aa6
init7: .long 0x3f3a46c0
init12: .long 0x690589ef
init13: .long 0xb5e568f8
init14: .long 0x7d342462
Linit:
	mov.l L3p,r10
	rotr r1
	bt/s L5
	div1 r14,r5
L5:
	bra E1
	.align 2
L3p: .long buf + 2048
S1_1:	add #1,r1
S1_2:	rts
S1_3:	mov.l r1,@-r15
E1:
#include "epilogue.inc"