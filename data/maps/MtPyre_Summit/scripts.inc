MtPyre_Summit_MapScripts:: @ 815D4B1
	map_script MAP_SCRIPT_ON_TRANSITION, MtPyre_Summit_OnTransition
	.byte 0

MtPyre_Summit_OnTransition:: @ 815D4B7
	call Common_EventScript_SetupEvilTeamGfxIds
	end

MtPyre_Summit_EventScript_EvilTeamTrigger0:: @ 815D4BD
	lockall
	setvar VAR_0x8008, 0
	goto MtPyre_Summit_EventScript_EvilTeamExits
	end

MtPyre_Summit_EventScript_EvilTeamTrigger1:: @ 815D4C9
	lockall
	setvar VAR_0x8008, 1
	goto MtPyre_Summit_EventScript_EvilTeamExits
	end

MtPyre_Summit_EventScript_EvilTeamTrigger2:: @ 815D4D5
	lockall
	setvar VAR_0x8008, 2
	goto MtPyre_Summit_EventScript_EvilTeamExits
	end

MtPyre_Summit_EventScript_EvilTeamExits:: @ 815D4E1
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, Common_Movement_WalkInPlaceFasterDown
	delay 50
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_LeaderFacePlayer0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_LeaderFacePlayer1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_LeaderFacePlayer2
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_ArchieWeGotTheOrbLetsGo, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_MaxieWeGotTheOrbLetsGo, MSGBOX_DEFAULT
	.endif
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MT_PYRE_SUMMIT_LEADER
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_1
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_2
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_3
	setflag FLAG_HIDE_LEADER_MT_PYRE_SUMMIT
	setflag FLAG_HIDE_GRUNTS_MT_PYRE_SUMMIT
	fadescreen FADE_FROM_BLACK
	delay 20
	call MtPyre_Summit_EventScript_SetOrbStolenStoryState
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_OldLadyApproachPlayer0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_OldLadyApproachPlayer1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_OldLadyApproachPlayer2
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_RedOrbTakenTakeBlueOrb, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_BlueOrbTakenTakeRedOrb, MSGBOX_DEFAULT
	.endif
	giveitem ITEM_RED_OR_BLUE_ORB
	setflag FLAG_RECEIVED_RED_OR_BLUE_ORB
	releaseall
	end

MtPyre_Summit_EventScript_SetOrbStolenStoryState:: @ 815D57A
	setflag FLAG_MT_PYRE_ORB_STOLEN
	setvar VAR_SLATEPORT_CITY_STATE, 1
	clearflag FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY
	setvar VAR_SLATEPORT_HARBOR_STATE, 1
	setvar VAR_MT_PYRE_STATE, 1
	return

MtPyre_Summit_EventScript_LeaderFacePlayer0:: @ 815D593
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, MtPyre_Summit_Movement_LeaderFacePlayer0
	return

MtPyre_Summit_EventScript_LeaderFacePlayer1:: @ 815D59E
	return

MtPyre_Summit_EventScript_LeaderFacePlayer2:: @ 815D59F
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, MtPyre_Summit_Movement_LeaderFacePlayer2
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer0:: @ 815D5AA
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer0
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer1:: @ 815D5BF
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer1
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer2:: @ 815D5CA
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer2
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	return

MtPyre_Summit_Movement_OldLadyApproachPlayer0:: @ 815D5DF
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_OldLadyApproachPlayer1:: @ 815D5E3
	walk_down
	step_end

MtPyre_Summit_Movement_OldLadyApproachPlayer2:: @ 815D5E5
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_LeaderFacePlayer0:: @ 815D5E9
	walk_left
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_LeaderFacePlayer2:: @ 815D5EC
	walk_right
	walk_in_place_faster_down
	step_end

MtPyre_Summit_EventScript_OldMan:: @ 815D5EF
	lock
	faceplayer
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_WillYouHearOutMyTale, MSGBOX_YESNO
	.else
	msgbox MtPyre_Summit_Text_WillYouHearOutMyTaleRuby, MSGBOX_YESNO
	.endif
	call_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_OldManTale
	call_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_DeclineOldManTale
	release
	end

MtPyre_Summit_EventScript_OldManTale:: @ 815D611
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_GroudonKyogreTale, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_GroudonKyogreTaleRuby, MSGBOX_DEFAULT
	.endif
	return

MtPyre_Summit_EventScript_DeclineOldManTale:: @ 815D61A
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_WellThatTooIsFine, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_WellThatTooIsFineRuby, MSGBOX_DEFAULT
	.endif
	return

MtPyre_Summit_EventScript_OldLady:: @ 815D623
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_RED_OR_BLUE_ORB, MtPyre_Summit_EventScript_OldLadyAfterOrbsReturned
	goto_if_set FLAG_LEGENDARY_BATTLE_COMPLETED, MtPyre_Summit_EventScript_AskToReturnOrb
	goto_if_set FLAG_LEGEND_ESCAPED_SEAFLOOR_CAVERN, MtPyre_Summit_EventScript_OldLadyLegendariesAwake
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_BlueOrbAndStolenRedOrb, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_RedOrbAndStolenBlueOrb, MSGBOX_DEFAULT
	.endif
	release
	end

MtPyre_Summit_EventScript_AskToReturnOrb:: @ 815D64A
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_AskToReturnBlueOrb, MSGBOX_YESNO
	.else
	msgbox MtPyre_Summit_Text_AskToReturnRedOrb, MSGBOX_YESNO
	.endif
	goto_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_ReturnOrb
	goto_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_AskAgainToReturnOrb
	end

MtPyre_Summit_EventScript_ReturnOrb:: @ 815D669
	setvar VAR_0x8004, ITEM_RED_OR_BLUE_ORB
	call Common_EventScript_PlayerHandedOverTheItem
	closemessage
	applywaitmovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterUp
	delay 40
	applywaitmovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	delay 10
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_BlueOrbReturned, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_RedOrbReturned, MSGBOX_DEFAULT
	.endif
	setflag FLAG_RETURNED_RED_OR_BLUE_ORB
	release
	end

MtPyre_Summit_EventScript_AskAgainToReturnOrb:: @ 815D69B
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_AskAgainToReturnBlueOrb, MSGBOX_YESNO
	.else
	msgbox MtPyre_Summit_Text_AskAgainToReturnRedOrb, MSGBOX_YESNO
	.endif
	goto_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_ReturnOrb
	goto_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_AskAgainToReturnOrb
	end

MtPyre_Summit_EventScript_OldLadyLegendariesAwake:: @ 815D6BA
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_KyogreAwakened, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_GroudonAwakened, MSGBOX_DEFAULT
	.endif
	release
	end

MtPyre_Summit_EventScript_OldLadyAfterOrbsReturned:: @ 815D6C4
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_KyogreTaughtUs, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_GroudonTaughtUs, MSGBOX_DEFAULT
	.endif
	release
	end

MtPyre_Summit_EventScript_TriggerLeaderReturnsOrbLeft:: @ 815D6CE
	lockall
	setvar VAR_0x8008, 0
	goto MtPyre_Summit_EventScript_LeaderReturnsOrbScene
	end

MtPyre_Summit_EventScript_TriggerLeaderReturnsOrbCenter:: @ 815D6DA
	lockall
	setvar VAR_0x8008, 1
	goto MtPyre_Summit_EventScript_LeaderReturnsOrbScene
	end

MtPyre_Summit_EventScript_TriggerLeaderReturnsOrbRight:: @ 815D6E6
	lockall
	setvar VAR_0x8008, 2
	goto MtPyre_Summit_EventScript_LeaderReturnsOrbScene
	end

MtPyre_Summit_EventScript_LeaderReturnsOrbScene:: @ 815D6F2
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, Common_Movement_WalkInPlaceFasterDown
	delay 50
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_LeaderFaceOrbReturnPlayerLeft
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_LeaderStayFacingOrbReturnPlayerCenter
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_LeaderFaceOrbReturnPlayerRight
	.ifdef SAPPHIRE
	msgbox MtPyre_Summit_Text_ArchieReturnsRedOrb, MSGBOX_DEFAULT
	.else
	msgbox MtPyre_Summit_Text_MaxieReturnsBlueOrb, MSGBOX_DEFAULT
	.endif
	closemessage
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_LeaderExitAfterOrbReturnLeftTrigger
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_LeaderExitAfterOrbReturnCenterTrigger
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_LeaderExitAfterOrbReturnRightTrigger
	removeobject LOCALID_MT_PYRE_SUMMIT_LEADER
	setvar VAR_MT_PYRE_STATE, 3
	releaseall
	end

MtPyre_Summit_EventScript_LeaderFaceOrbReturnPlayerLeft:: @ 815D75E
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, MtPyre_Summit_Movement_LeaderFaceOrbReturnPlayerLeft
	return

MtPyre_Summit_EventScript_LeaderStayFacingOrbReturnPlayerCenter:: @ 815D769
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, MtPyre_Summit_Movement_LeaderStayFacingOrbReturnPlayerCenter
	return

MtPyre_Summit_EventScript_LeaderFaceOrbReturnPlayerRight:: @ 815D774
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, MtPyre_Summit_Movement_LeaderFaceOrbReturnPlayerRight
	return

MtPyre_Summit_EventScript_LeaderExitAfterOrbReturnLeftTrigger:: @ 815D77F
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, MtPyre_Summit_Movement_LeaderExitAfterOrbReturnLeftTrigger
	return

MtPyre_Summit_EventScript_LeaderExitAfterOrbReturnCenterTrigger:: @ 815D78A
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, MtPyre_Summit_Movement_LeaderExitAfterOrbReturnCenterTrigger
	return

MtPyre_Summit_EventScript_LeaderExitAfterOrbReturnRightTrigger:: @ 815D795
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_LEADER, MtPyre_Summit_Movement_LeaderExitAfterOrbReturnRightTrigger
	return

MtPyre_Summit_Movement_LeaderFaceOrbReturnPlayerLeft:: @ 815D7A0
	walk_left
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_LeaderStayFacingOrbReturnPlayerCenter:: @ 815D7A3
	step_end

MtPyre_Summit_Movement_LeaderFaceOrbReturnPlayerRight:: @ 815D7A4
	walk_right
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_LeaderExitAfterOrbReturnLeftTrigger:: @ 815D7A7
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtPyre_Summit_Movement_LeaderExitAfterOrbReturnCenterTrigger:: @ 815D7B0
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtPyre_Summit_Movement_LeaderExitAfterOrbReturnRightTrigger:: @ 815D7B9
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ Emitted later in data/event_scripts.s to preserve the original ROM order.
	.macro MtPyre_Summit_GruntScripts
MtPyre_Summit_EventScript_Grunt1:: @ 81B2DA9
	.ifdef SAPPHIRE
	trainerbattle_single TRAINER_MT_PYRE_SUMMIT_GRUNT_1, MtPyre_Summit_Text_Grunt1Intro, MtPyre_Summit_Text_Grunt1Defeat
	msgbox MtPyre_Summit_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	.else
	trainerbattle_single TRAINER_MT_PYRE_SUMMIT_GRUNT_1, MtPyre_Summit_Text_MagmaGrunt1Intro, MtPyre_Summit_Text_MagmaGrunt1Defeat
	msgbox MtPyre_Summit_Text_MagmaGrunt1PostBattle, MSGBOX_AUTOCLOSE
	.endif
	end

MtPyre_Summit_EventScript_Grunt2:: @ 81B2DC0
	.ifdef SAPPHIRE
	trainerbattle_single TRAINER_MT_PYRE_SUMMIT_GRUNT_2, MtPyre_Summit_Text_Grunt2Intro, MtPyre_Summit_Text_Grunt2Defeat
	msgbox MtPyre_Summit_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	.else
	trainerbattle_single TRAINER_MT_PYRE_SUMMIT_GRUNT_2, MtPyre_Summit_Text_MagmaGrunt2Intro, MtPyre_Summit_Text_MagmaGrunt2Defeat
	msgbox MtPyre_Summit_Text_MagmaGrunt2PostBattle, MSGBOX_AUTOCLOSE
	.endif
	end

MtPyre_Summit_EventScript_Grunt3:: @ 81B2DD7
	.ifdef SAPPHIRE
	trainerbattle_single TRAINER_MT_PYRE_SUMMIT_GRUNT_3, MtPyre_Summit_Text_Grunt3Intro, MtPyre_Summit_Text_Grunt3Defeat
	msgbox MtPyre_Summit_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	.else
	trainerbattle_single TRAINER_MT_PYRE_SUMMIT_GRUNT_3, MtPyre_Summit_Text_MagmaGrunt3Intro, MtPyre_Summit_Text_MagmaGrunt3Defeat
	msgbox MtPyre_Summit_Text_MagmaGrunt3PostBattle, MSGBOX_AUTOCLOSE
	.endif
	end
	.endm
