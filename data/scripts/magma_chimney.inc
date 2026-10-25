MtChimney_EventScript_1B2C95:: @ 81B2C95
	lock
	faceplayer
	call_if_unset FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_1B2CB9
	call_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_1B2CC2
	closemessage
	applymovement 1, Common_Movement_FaceOriginalDirection
	waitmovement LOCALID_NONE
	setflag FLAG_EVIL_LEADER_PLEASE_STOP
	release
	end

MtChimney_EventScript_1B2CB9:: @ 81B2CB9
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_1B350B, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_ArchieGoStopTeamMagma, MSGBOX_DEFAULT
	.endif
	return

MtChimney_EventScript_1B2CC2:: @ 81B2CC2
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_1B3598, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_ArchieIHaveMyHandsFull, MSGBOX_DEFAULT
	.endif
	return

MtChimney_EventScript_1B2CCB:: @ 81B2CCB
	lockall
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_1B2DEE, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_MeteoriteWillActivateVolcano, MSGBOX_DEFAULT
	.endif
	applymovement 2, Common_Movement_FacePlayer
	waitmovement LOCALID_NONE
	playse SE_PIN
	applymovement 2, Common_Movement_ExclamationMark
	waitmovement LOCALID_NONE
	applymovement 2, Common_Movement_Delay48
	waitmovement LOCALID_NONE
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_1B2ED9, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_MaxieIntro, MSGBOX_DEFAULT
	.endif
	.ifdef SAPPHIRE
	trainerbattle_no_intro TRAINER_MT_CHIMNEY_GRUNT_3, MtChimney_Text_1B3099
	.else
	trainerbattle_no_intro TRAINER_MT_CHIMNEY_GRUNT_3, MtChimney_Text_MaxieDefeat
	.endif
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_1B30C2, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_MaxieYouHaventSeenLastOfMagma, MSGBOX_DEFAULT
	.endif
	closemessage
	delay 30
	fadescreen FADE_TO_BLACK
	removeobject 2
	removeobject 3
	removeobject 22
	setflag FLAG_HIDE_EVIL_TEAM_MT_CHIMNEY
	fadescreen FADE_FROM_BLACK
	setobjectxyperm 1, 10, 12
	addobject 1
	compare VAR_FACING, DIR_EAST
	call_if_eq MtChimney_EventScript_1B2D7D
	compare VAR_FACING, DIR_NORTH
	call_if_eq MtChimney_EventScript_1B2D88
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_NONE
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_1B3608, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_ArchieThankYou, MSGBOX_DEFAULT
	.endif
	closemessage
	compare VAR_FACING, DIR_EAST
	call_if_eq MtChimney_EventScript_1B2D93
	compare VAR_FACING, DIR_NORTH
	call_if_eq MtChimney_EventScript_1B2D9E
	removeobject 1
	setflag FLAG_HIDE_OTHER_TEAM_MT_CHIMNEY
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	releaseall
	end

MtChimney_EventScript_1B2D7D:: @ 81B2D7D
	applymovement 1, MtChimney_Movement_15D025
	waitmovement LOCALID_NONE
	return

MtChimney_EventScript_1B2D88:: @ 81B2D88
	applymovement 1, MtChimney_Movement_15D036
	waitmovement LOCALID_NONE
	return

MtChimney_EventScript_1B2D93:: @ 81B2D93
	applymovement 1, MtChimney_Movement_15D02D
	waitmovement LOCALID_NONE
	return

MtChimney_EventScript_1B2D9E:: @ 81B2D9E
	applymovement 1, MtChimney_Movement_15D03E
	waitmovement LOCALID_NONE
	return
