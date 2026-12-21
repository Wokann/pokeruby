.ifdef ITALIAN
	.include "data/text/italian/secret_power_tm.inc"
.else
.ifdef FRENCH
	.include "data/text/french/secret_power_tm.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/secret_power_tm.inc"
.else
.ifdef GERMAN
	.include "data/text/german/secret_power_tm.inc"
.else
	.include "data/text/secret_power_tm.inc"
.endif
.endif
.endif
.endif

Route111_EventScript_SecretPowerMan:: @ 81A3858
	lock
	faceplayer
	msgbox Route111_Text_MakingRoomUseTMToMakeYourOwn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route111_EventScript_GiveSecretPower
	msgbox Route111_Text_DontWantThis, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_GiveSecretPower:: @ 81A3877
	giveitem ITEM_TM_SECRET_POWER
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_NoRoomForSecretPower
	msgbox Route111_Text_ExplainSecretPower, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_RECEIVED_SECRET_POWER
	clearflag FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN
	call_if_eq VAR_FACING, DIR_WEST, Route111_EventScript_SecretPowerManExit
	call_if_eq VAR_FACING, DIR_EAST, Route111_EventScript_SecretPowerManExit
	call_if_eq VAR_FACING, DIR_NORTH, Route111_EventScript_SecretPowerManExitNorth
	removeobject VAR_LAST_TALKED
	release
	end

Route111_EventScript_SecretPowerManExit:: @ 81A38C3
	applywaitmovement VAR_LAST_TALKED, Route111_Movement_SecretPowerManExit
	return

Route111_EventScript_SecretPowerManExitNorth:: @ 81A38CE
	applywaitmovement VAR_LAST_TALKED, Route111_Movement_SecretPowerManExitNorth
	return

Route111_EventScript_NoRoomForSecretPower:: @ 81A38D9
	msgbox Route111_Text_DontHaveAnyRoom, MSGBOX_DEFAULT
	release
	end

Route111_Movement_SecretPowerManExit: @ 81A38E3
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

Route111_Movement_SecretPowerManExitNorth: @ 81A38EF
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end
