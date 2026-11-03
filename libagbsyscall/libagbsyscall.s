	.include "../constants/gba_constants.inc"
	.include "../asm/macros/function.inc"
	.syntax unified

	.text

	.ifdef NO_GRANULAR_AGBSYSCALL
	.set L_ArcTan2, 1
	.set L_BgAffineSet, 1
	.set L_CpuFastSet, 1
	.set L_CpuSet, 1
	.set L_LZ77UnCompVram, 1
	.set L_LZ77UnCompWram, 1
	.set L_ObjAffineSet, 1
	.set L_RLUnCompVram, 1
	.set L_RLUnCompWram, 1
	.set L_RegisterRamReset, 1
	.set L_SoftReset, 1
	.set L_Sqrt, 1
	.set L_VBlankIntrWait, 1
	.endif

	.ifdef L_ArcTan2
	thumb_func_start ArcTan2
ArcTan2:
	svc #10
	bx lr
	thumb_func_end ArcTan2
	.endif

	.ifdef L_BgAffineSet
	thumb_func_start BgAffineSet
BgAffineSet:
	svc #14
	bx lr
	thumb_func_end BgAffineSet
	.endif

	.ifdef L_CpuFastSet
	thumb_func_start CpuFastSet
CpuFastSet:
	svc #12
	bx lr
	thumb_func_end CpuFastSet
	.endif

	.ifdef L_CpuSet
	thumb_func_start CpuSet
CpuSet:
	svc #11
	bx lr
	thumb_func_end CpuSet
	.endif

	.ifdef L_LZ77UnCompVram
	thumb_func_start LZ77UnCompVram
LZ77UnCompVram:
	svc #18
	bx lr
	thumb_func_end LZ77UnCompVram
	.endif

	.ifdef L_LZ77UnCompWram
	thumb_func_start LZ77UnCompWram
LZ77UnCompWram:
	svc #17
	bx lr
	thumb_func_end LZ77UnCompWram
	.endif

	.ifdef L_ObjAffineSet
	thumb_func_start ObjAffineSet
ObjAffineSet:
	svc #15
	bx lr
	thumb_func_end ObjAffineSet
	.endif

	.ifdef L_RLUnCompVram
	thumb_func_start RLUnCompVram
RLUnCompVram:
	svc #21
	bx lr
	thumb_func_end RLUnCompVram
	.endif

	.ifdef L_RLUnCompWram
	thumb_func_start RLUnCompWram
RLUnCompWram:
	svc #20
	bx lr
	thumb_func_end RLUnCompWram
	.endif

	.ifdef L_RegisterRamReset
	thumb_func_start RegisterRamReset
RegisterRamReset:
	svc #1
	bx lr
	thumb_func_end RegisterRamReset
	.endif

	.ifdef L_SoftReset
	thumb_func_start SoftReset
SoftReset:
	ldr r3, =REG_IME
	movs r2, #0
	strb r2, [r3, #0]
	ldr r1, =0x3007f00
	mov sp, r1
	svc #1
	svc #0
	.pool
	thumb_func_end SoftReset
	.endif

	.ifdef L_Sqrt
	thumb_func_start Sqrt
Sqrt:
	svc #8
	bx lr
	thumb_func_end Sqrt
	.endif

	.ifdef L_VBlankIntrWait
	thumb_func_start VBlankIntrWait
VBlankIntrWait:
	movs r2, #0
	svc #5
	bx lr
	thumb_func_end VBlankIntrWait
	.endif

	.align 2, 0 @ Don't pad with nop.
