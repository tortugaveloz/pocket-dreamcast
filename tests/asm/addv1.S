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
	mov.l pbase_l,r8
	mov.l pbase_l,r9
	mov.l pbase_l,r10
	mov.l pbase_l,r11
	ldc r11,gbr
	clrmac
	sett
	clrt
	bra Linit
	nop
	.align 2
r15_init:   .long stack_top
pbase_l:    .long buf + 2048
init0: .long 0x6ef21901
init1: .long 0xfc90219a
init2: .long 0xff053b94
init3: .long 0x07c0a078
init4: .long 0x2ced5aa5
init5: .long 0xf340da39
init6: .long 0x09930986
init7: .long 0x8bcbd946
init12: .long 0xd3578dc4
init13: .long 0xb0114d8e
init14: .long 0x97eb9875
Linit:
L5:
	addv r4,r3
	bra E1
	.align 2
S1_1:	add #1,r1
S1_2:	rts
S1_3:	mov.l r1,@-r15
E1:
#include "epilogue.inc"