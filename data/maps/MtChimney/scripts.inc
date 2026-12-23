MtChimney_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtChimney_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtChimney_OnTransition
	.byte 0

MtChimney_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 1
	call Common_EventScript_SetupEvilTeamGfxIds
	end

MtChimney_OnResume:
	setstepcallback STEP_CB_ASH
	end

MtChimney_EventScript_LavaCookieLady::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox MtChimney_Text_LavaCookiesJust200, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_DeclineLavaCookie
	checkmoney 200
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_NotEnoughMoney
	msgbox MtChimney_Text_ThankYouDear, MSGBOX_DEFAULT
	checkitemspace ITEM_LAVA_COOKIE
	call_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RemoveMoney
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	hidemoneybox 0, 0
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox 0, 0
	release
	end

MtChimney_EventScript_RemoveMoney::
	removemoney 200
	updatemoneybox 0, 0
	return

MtChimney_EventScript_DeclineLavaCookie::
	msgbox MtChimney_Text_OhFineThen, MSGBOX_DEFAULT
	hidemoneybox 0, 0
	release
	end

MtChimney_EventScript_NotEnoughMoney::
	msgbox MtChimney_Text_YouveNotGotTheMoney, MSGBOX_DEFAULT
	hidemoneybox 0, 0
	release
	end

MtChimney_Movement_GoodLeaderApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

MtChimney_Movement_GoodLeaderExitEast:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_GoodLeaderApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

MtChimney_Movement_GoodLeaderExitNorth:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused2:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused3:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused4:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused5:
	delay_16
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused6:
	delay_16
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused7:
	delay_16
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused8:
	delay_16
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

MtChimney_Movement_Unused9:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused10:
	walk_down
	step_end

MtChimney_Movement_Unused11:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused12:
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused13:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused14:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_right
	step_end

MtChimney_Movement_Unused15:
	walk_left
	walk_in_place_faster_right
	delay_16
	step_end

MtChimney_EventScript_BusyGoodGrunt1::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_AquaOutnumbersUs, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_MagmaOutnumbersUs, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_BusyGoodGrunt2::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_LessHabitatForPokemonAndPeople, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_LessHabitatForWaterPokemon, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_BusyGoodGrunt3::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_AquaExpandingSeaIsInsane, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_MagmaExpandingLandIsInsane, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_EvilTeamAdmin::
	.ifdef SAPPHIRE
	trainerbattle_single TRAINER_MT_CHIMNEY_ADMIN, MtChimney_Text_MattIntro, MtChimney_Text_MattDefeat
	msgbox MtChimney_Text_MattPostBattle, MSGBOX_AUTOCLOSE
	.else
	trainerbattle_single TRAINER_MT_CHIMNEY_ADMIN, MtChimney_Text_TabithaIntro, MtChimney_Text_TabithaDefeat
	msgbox MtChimney_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	.endif
	end

MtChimney_EventScript_Grunt2::
	.ifdef SAPPHIRE
	trainerbattle_single TRAINER_MT_CHIMNEY_GRUNT_2, MtChimney_Text_AquaGrunt2Intro, MtChimney_Text_AquaGrunt2Defeat
	msgbox MtChimney_Text_AquaGrunt2PostBattle, MSGBOX_AUTOCLOSE
	.else
	trainerbattle_single TRAINER_MT_CHIMNEY_GRUNT_2, MtChimney_Text_Grunt2Intro, MtChimney_Text_Grunt2Defeat
	msgbox MtChimney_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	.endif
	end

MtChimney_EventScript_BusyEvilGrunt1::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_TeamMagmaAlwaysMessingWithPlans, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_TeamAquaAlwaysMessingWithPlans, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_BusyEvilGrunt2:
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_MeteoritesPackAmazingPowerSapphire, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_MeteoritesPackAmazingPower, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_BusyEvilGrunt3::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_StompTeamMagmaExpandSea, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_StompTeamAquaExpandLand, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_BusyEvilGrunt4::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_StayOutOfWayExpandingSea, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_StayOutOfWayExpandingLand, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_BusyEvilGrunt5::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_HoseThemDown, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_DouseThemInFire, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_EvilTeamPoochyena::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_BushaaSapphire, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_Bufoh, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_GoodTeamPoochyena::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_BufohSapphire, MSGBOX_SIGN
	.else
	msgbox MtChimney_Text_Bushaa, MSGBOX_SIGN
	.endif
	end

MtChimney_EventScript_MeteoriteMachine::
	lockall
	goto_if_unset FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, MtChimney_EventScript_MachineOn
	goto_if_set FLAG_RECEIVED_METEORITE, MtChimney_EventScript_MachineOff
	msgbox MtChimney_Text_RemoveTheMeteorite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_LeaveMeteoriteAlone
	msgbox MtChimney_Text_PlayerRemovedMeteorite, MSGBOX_DEFAULT
	giveitem ITEM_METEORITE
	setflag FLAG_RECEIVED_METEORITE
	releaseall
	end

MtChimney_EventScript_LeaveMeteoriteAlone::
	msgbox MtChimney_Text_PlayerLeftMeteorite, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOff::
	msgbox MtChimney_Text_MachineMakesNoResponse, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOn::
	msgbox MtChimney_Text_MeteoriteFittedOnMachine, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_RouteSign::
	msgbox MtChimney_Text_RouteSign, MSGBOX_SIGN
	end

MtChimney_EventScript_Shelby::
	trainerbattle_single TRAINER_SHELBY_1, MtChimney_Text_ShelbyIntro, MtChimney_Text_ShelbyDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RematchShelby
	msgbox MtChimney_Text_ShelbyPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_RematchShelby::
	trainerbattle_rematch TRAINER_SHELBY_1, MtChimney_Text_ShelbyRematchIntro, MtChimney_Text_ShelbyRematchDefeat
	msgbox MtChimney_Text_ShelbyPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Melissa::
	trainerbattle_single TRAINER_MELISSA, MtChimney_Text_MelissaIntro, MtChimney_Text_MelissaDefeat
	msgbox MtChimney_Text_MelissaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sheila::
	trainerbattle_single TRAINER_SHEILA, MtChimney_Text_SheilaIntro, MtChimney_Text_SheilaDefeat
	msgbox MtChimney_Text_SheilaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Shirley::
	trainerbattle_single TRAINER_SHIRLEY, MtChimney_Text_ShirleyIntro, MtChimney_Text_ShirleyDefeat
	msgbox MtChimney_Text_ShirleyPostBattle, MSGBOX_AUTOCLOSE
	end

@ Emitted later in data/event_scripts.s to preserve the original ROM order.
	.macro MtChimney_LeaderScripts
MtChimney_EventScript_GoodLeader::
	lock
	faceplayer
	call_if_unset FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_GoodLeaderGoStopEvilTeam
	call_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_GoodLeaderBusyFighting
	closemessage
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, Common_Movement_FaceOriginalDirection
	setflag FLAG_EVIL_LEADER_PLEASE_STOP
	release
	end

MtChimney_EventScript_GoodLeaderGoStopEvilTeam::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_MaxieGoStopTeamAqua, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_ArchieGoStopTeamMagma, MSGBOX_DEFAULT
	.endif
	return

MtChimney_EventScript_GoodLeaderBusyFighting::
	.ifdef SAPPHIRE
	msgbox MtChimney_Text_MaxieIHaveMyHandsFull, MSGBOX_DEFAULT
	.else
	msgbox MtChimney_Text_ArchieIHaveMyHandsFull, MSGBOX_DEFAULT
	.endif
	return

MtChimney_EventScript_EvilLeader::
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
	setflag FLAG_HIDE_MT_CHIMNEY_EVIL_TEAM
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
	setflag FLAG_HIDE_MT_CHIMNEY_GOOD_TEAM
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	releaseall
	end

MtChimney_EventScript_GoodLeaderApproachPlayerEast::
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, MtChimney_Movement_GoodLeaderApproachPlayerEast
	return

MtChimney_EventScript_GoodLeaderApproachPlayerNorth::
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, MtChimney_Movement_GoodLeaderApproachPlayerNorth
	return

MtChimney_EventScript_GoodLeaderExitEast::
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, MtChimney_Movement_GoodLeaderExitEast
	return

MtChimney_EventScript_GoodLeaderExitNorth::
	applywaitmovement LOCALID_MT_CHIMNEY_GOOD_LEADER, MtChimney_Movement_GoodLeaderExitNorth
	return
	.endm
