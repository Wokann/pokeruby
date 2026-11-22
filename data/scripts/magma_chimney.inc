MtChimney_EventScript_GoodLeader:: @ 81B2C95
	lock
	faceplayer
	call_if_unset FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_GoodLeaderGoStopEvilTeam
	call_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_GoodLeaderBusyFighting
	closemessage
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, Common_Movement_FaceOriginalDirection
	setflag FLAG_EVIL_LEADER_PLEASE_STOP
	release
	end

MtChimney_EventScript_GoodLeaderGoStopEvilTeam:: @ 81B2CB9
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_MaxieGoStopTeamAqua, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_ArchieGoStopTeamMagma, MSGBOX_DEFAULT
	.endif
	return

MtChimney_EventScript_GoodLeaderBusyFighting:: @ 81B2CC2
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_MaxieIHaveMyHandsFull, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_ArchieIHaveMyHandsFull, MSGBOX_DEFAULT
	.endif
	return

MtChimney_EventScript_EvilLeader:: @ 81B2CCB
	lockall
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_MeteoriteWillDeactivateVolcano, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_MeteoriteWillActivateVolcano, MSGBOX_DEFAULT
	.endif
	applywaitmovement LOCALID_MT_CHIMNEY_EVIL_LEADER, Common_Movement_FacePlayer
	playse SE_PIN
	applywaitmovement LOCALID_MT_CHIMNEY_EVIL_LEADER, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_MT_CHIMNEY_EVIL_LEADER, Common_Movement_Delay48
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_ArchieIntro, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_MaxieIntro, MSGBOX_DEFAULT
	.endif
	.ifdef SAPPHIRE
	trainerbattle_no_intro TRAINER_MT_CHIMNEY_LEADER, MtChimney_Text_ArchieDefeat
	.else
	trainerbattle_no_intro TRAINER_MT_CHIMNEY_LEADER, MtChimney_Text_MaxieDefeat
	.endif
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_ArchieAquaWillPrevail, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_MaxieYouHaventSeenLastOfMagma, MSGBOX_DEFAULT
	.endif
	closemessage
	delay 30
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MT_CHIMNEY_EVIL_LEADER
	removeobject LOCALID_MT_CHIMNEY_EVIL_ADMIN
	removeobject LOCALID_MT_CHIMNEY_EVIL_GRUNT_2
	setflag FLAG_HIDE_EVIL_TEAM_MT_CHIMNEY
	fadescreen FADE_FROM_BLACK
	setobjectxyperm LOCALID_MT_CHIMNEY_GOOD_LEADER, 10, 12
	addobject LOCALID_MT_CHIMNEY_GOOD_LEADER
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_GoodLeaderApproachPlayerEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_GoodLeaderApproachPlayerNorth
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_MaxieThankYou, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_ArchieThankYou, MSGBOX_DEFAULT
	.endif
	closemessage
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_GoodLeaderExitEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_GoodLeaderExitNorth
	removeobject LOCALID_MT_CHIMNEY_GOOD_LEADER
	setflag FLAG_HIDE_OTHER_TEAM_MT_CHIMNEY
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	releaseall
	end

MtChimney_EventScript_GoodLeaderApproachPlayerEast:: @ 81B2D7D
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, MtChimney_Movement_GoodLeaderApproachPlayerEast
	return

MtChimney_EventScript_GoodLeaderApproachPlayerNorth:: @ 81B2D88
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, MtChimney_Movement_GoodLeaderApproachPlayerNorth
	return

MtChimney_EventScript_GoodLeaderExitEast:: @ 81B2D93
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, MtChimney_Movement_GoodLeaderExitEast
	return

MtChimney_EventScript_GoodLeaderExitNorth:: @ 81B2D9E
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, MtChimney_Movement_GoodLeaderExitNorth
	return
