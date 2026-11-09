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
init0: .long 0x071ce204
init1: .long 0x0f8f0f4b
init2: .long 0x342fcf83
init3: .long 0x1193205e
init4: .long 0xd6372436
init5: .long 0xa7dbc54a
init6: .long 0x1da33c30
init7: .long 0xc25b8b05
init12: .long 0x0481e0d8
init13: .long 0x2958b54b
init14: .long 0xf382f42c
Linit:
L5:
L6:
L7:
	bra E1
	.align 2
S1_1:	add #1,r1
S1_2:	rts
S1_3:	mov.l r1,@-r15
E1:
L12:
L13:
	bra E2
	.align 2
S2_1:	add #1,r1
S2_2:	rts
S2_3:	mov.l r1,@-r15
E2:
L18:
L19:
L20:
	bra E3
	.align 2
S3_1:	add #1,r1
S3_2:	rts
S3_3:	mov.l r1,@-r15
E3:
L26:
L27:
L28:
	bra E4
	.align 2
S4_1:	add #1,r1
S4_2:	rts
S4_3:	mov.l r1,@-r15
E4:
L33:
L35:
	bra E5
	.align 2
S5_1:	add #1,r1
S5_2:	rts
S5_3:	mov.l r1,@-r15
E5:
L40:
L41:
L42:
L43:
	bra E6
	.align 2
S6_1:	add #1,r1
S6_2:	rts
S6_3:	mov.l r1,@-r15
E6:
L48:
L49:
L50:
	bra E7
	.align 2
S7_1:	add #1,r1
S7_2:	rts
S7_3:	mov.l r1,@-r15
E7:
L55:
L57:
L58:
	bra E8
	.align 2
S8_1:	add #1,r1
S8_2:	rts
S8_3:	mov.l r1,@-r15
E8:
L63:
L64:
L65:
L66:
L67:
	mov.l L68p,r12
	bra E9
	.align 2
L68p: .long S9_1
S9_1:	add #1,r1
S9_2:	rts
S9_3:	mov.l r1,@-r15
E9:
L73:
	bra E10
	.align 2
S10_1:	add #1,r1
S10_2:	rts
S10_3:	mov.l r1,@-r15
E10:
L78:
	mov.l L81p,r13
L80:
L79:
	bra E11
	.align 2
L81p: .long L79 - L80 - 4
S11_1:	add #1,r1
S11_2:	rts
S11_3:	mov.l r1,@-r15
E11:
	lds r4,macl
	clrmac
L87:
L88:
L89:
	bra E12
	.align 2
S12_1:	add #1,r1
S12_2:	rts
S12_3:	mov.l r1,@-r15
E12:
	mov.l L96p,r13
L95:
L94:
L97:
L98:
	bra E13
	.align 2
L96p: .long L94 - L95 - 4
S13_1:	add #1,r1
S13_2:	rts
S13_3:	mov.l r1,@-r15
E13:
	mov.l L105p,r13
L104:
	bsrf r13
	or #132,r0
L103:
L106:
L108:
L109:
	jsr @r12
	tst #192,r0
	bra E14
	.align 2
L105p: .long L103 - L104 - 4
S14_1:	add #1,r1
S14_2:	rts
S14_3:	mov.l r1,@-r15
E14:
L115:
L116:
	bra E15
	.align 2
S15_1:	add #1,r1
S15_2:	rts
S15_3:	mov.l r1,@-r15
E15:
L121:
L122:
L124:
	bra E16
	.align 2
S16_1:	add #1,r1
S16_2:	rts
S16_3:	mov.l r1,@-r15
E16:
L129:
L130:
L131:
	bra E17
	.align 2
S17_1:	add #1,r1
S17_2:	rts
S17_3:	mov.l r1,@-r15
E17:
L136:
L137:
	bra E18
	.align 2
S18_1:	add #1,r1
S18_2:	rts
S18_3:	mov.l r1,@-r15
E18:
L142:
L143:
L144:
L145:
	bra E19
	.align 2
S19_1:	add #1,r1
S19_2:	rts
S19_3:	mov.l r1,@-r15
E19:
L152:
L151:
L154:
L155:
	bra E20
	.align 2
S20_1:	add #1,r1
S20_2:	rts
S20_3:	mov.l r1,@-r15
E20:
L160:
L161:
L162:
L163:
	bra E21
	.align 2
S21_1:	add #1,r1
S21_2:	rts
S21_3:	mov.l r1,@-r15
E21:
L168:
L170:
	bra E22
	.align 2
S22_1:	add #1,r1
S22_2:	rts
S22_3:	mov.l r1,@-r15
E22:
L175:
L177:
L176:
	bra E23
	.align 2
S23_1:	add #1,r1
S23_2:	rts
S23_3:	mov.l r1,@-r15
E23:
L183:
L184:
L185:
	bra E24
	.align 2
S24_1:	add #1,r1
S24_2:	rts
S24_3:	mov.l r1,@-r15
E24:
L190:
L191:
L192:
L193:
L195:
L194:
	bra E25
	.align 2
S25_1:	add #1,r1
S25_2:	rts
S25_3:	mov.l r1,@-r15
E25:
L202:
L201:
L204:
	bra E26
	.align 2
S26_1:	add #1,r1
S26_2:	rts
S26_3:	mov.l r1,@-r15
E26:
L209:
	bra E27
	.align 2
S27_1:	add #1,r1
S27_2:	rts
S27_3:	mov.l r1,@-r15
E27:
L215:
L214:
L217:
L218:
L219:
L221:
L223:
L222:
	bra E28
	.align 2
S28_1:	add #1,r1
S28_2:	rts
S28_3:	mov.l r1,@-r15
E28:
L230:
L229:
L232:
	bra E29
	.align 2
S29_1:	add #1,r1
S29_2:	rts
S29_3:	mov.l r1,@-r15
E29:
L237:
	bra E30
	.align 2
S30_1:	add #1,r1
S30_2:	rts
S30_3:	mov.l r1,@-r15
E30:
#include "epilogue.inc"