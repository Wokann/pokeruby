	@ Get a Battle Tower property. See BattleTowerUtil for the supported BATTLE_TOWER_FUNC_* values.
	.macro tower_get data:req
	setvar VAR_0x8004, \data
	special BattleTowerUtil
	.endm

	@ Set a Battle Tower property or perform an action. See SetBattleTowerProperty for the supported BATTLE_TOWER_FUNC_* values.
	.macro tower_set data:req, val=0xFFFF
	setvar VAR_0x8004, \data
	.if \val != 0xFFFF
	setvar VAR_0x8005, \val
	.endif
	special SetBattleTowerProperty
	.endm
