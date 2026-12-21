SeafloorCavern_Room9_MapScripts:: @ 815DAE6
	map_script MAP_SCRIPT_ON_TRANSITION, SeafloorCavern_Room9_OnTransition
	.byte 0

SeafloorCavern_Room9_OnTransition:: @ 815DAEC
	call Common_EventScript_SetupEvilTeamGfxIds
	call Common_EventScript_SetupLegendaryGfxIds
	.ifdef SAPPHIRE
	setmaplayoutindex LAYOUT_SEAFLOOR_CAVERN_ROOM9
	.else
	setmaplayoutindex LAYOUT_SEAFLOOR_CAVERN_ROOM9_LAVA
	.endif
	end

SeafloorCavern_Room9_EventScript_AwakenLegendary:: @ 815DAFA
	lockall
	setvar VAR_0x8004, LOCALID_SEAFLOOR_CAVERN_EVIL_LEADER
	setvar VAR_0x8005, LOCALID_SEAFLOOR_CAVERN_OTHER_LEADER
	setvar VAR_0x8006, LOCALID_SEAFLOOR_CAVERN_GRUNT_1
	setvar VAR_0x8007, LOCALID_SEAFLOOR_CAVERN_GRUNT_2
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applywaitmovement LOCALID_PLAYER, SeafloorCavern_Room9_Movement_Delay32
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieHoldItRightThere, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieHoldItRightThere, MSGBOX_DEFAULT
	.endif
	closemessage
	addobject VAR_0x8004
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applywaitmovement VAR_0x8004, SeafloorCavern_Room9_Movement_EvilLeaderApproachPlayer
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieSoItWasYou, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieSoItWasYou, MSGBOX_DEFAULT
	.endif
	applywaitmovement VAR_0x8004, Common_Movement_WalkInPlaceFasterUp
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieBeholdKyogre, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieBeholdGroudon, MSGBOX_DEFAULT
	.endif
	applywaitmovement VAR_0x8004, Common_Movement_FacePlayer
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieYouMustDisappear, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieYouMustDisappear, MSGBOX_DEFAULT
	.endif
	.ifdef SAPPHIRE
	trainerbattle_no_intro TRAINER_SEAFLOOR_CAVERN_LEADER, SeafloorCavern_Room9_Text_ArchieDefeat
	.else
	trainerbattle_no_intro TRAINER_SEAFLOOR_CAVERN_LEADER, SeafloorCavern_Room9_Text_MaxieDefeat
	.endif
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieWithThisRedOrb, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieWithThisBlueOrb, MSGBOX_DEFAULT
	.endif
	setweather WEATHER_NONE
	doweather
	special Script_FadeOutMapMusic
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_RedOrbShinesByItself, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_BlueOrbShinesByItself, MSGBOX_DEFAULT
	.endif
	special WaitWeather
	.ifdef SAPPHIRE
	setvar VAR_RESULT, 1
	.else
	setvar VAR_RESULT, 0
	.endif
	playse SE_M_DETECT
	dofieldeffectsparkle 16, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	.ifdef SAPPHIRE
	setvar VAR_RESULT, 0
	.else
	setvar VAR_RESULT, 1
	.endif
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_NONE
	delay 150
	removeobject LOCALID_SEAFLOOR_CAVERN_LEGENDARY_SLEEPING
	addobject LOCALID_SEAFLOOR_CAVERN_LEGENDARY
	waitstate
	delay 60
	applywaitmovement LOCALID_SEAFLOOR_CAVERN_LEGENDARY, SeafloorCavern_Room9_Movement_LegendaryApproach
	special FadeOutOrbEffect
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	special ShakeCamera
	waitstate
	applywaitmovement LOCALID_SEAFLOOR_CAVERN_LEGENDARY, SeafloorCavern_Room9_Movement_LegendaryExit
	removeobject LOCALID_SEAFLOOR_CAVERN_LEGENDARY
	delay 4
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	special ShakeCamera
	waitstate
	delay 30
	setvar VAR_0x8004, LOCALID_SEAFLOOR_CAVERN_EVIL_LEADER
	setvar VAR_0x8005, LOCALID_SEAFLOOR_CAVERN_OTHER_LEADER
	setvar VAR_0x8006, LOCALID_SEAFLOOR_CAVERN_GRUNT_1
	setvar VAR_0x8007, LOCALID_SEAFLOOR_CAVERN_GRUNT_2
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieWhereDidKyogreGo, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieWhereDidGroudonGo, MSGBOX_DEFAULT
	.endif
	playse SE_PC_LOGIN
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieAMessageFromOutside, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieAMessageFromOutside, MSGBOX_DEFAULT
	.endif
	closemessage
	applywaitmovement VAR_0x8004, SeafloorCavern_Room9_Movement_EvilLeaderListenMessage
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieWhatRainingTooHard, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieWhatSunTooHot, MSGBOX_DEFAULT
	.endif
	closemessage
	playse SE_PC_OFF
	delay 20
	applywaitmovement VAR_0x8004, Common_Movement_WalkInPlaceFasterDown
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieWhyDidKyogreDisappear, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieWhyDidGroudonDisappear, MSGBOX_DEFAULT
	.endif
	closemessage
	addobject VAR_0x8005
	addobject VAR_0x8006
	addobject VAR_0x8007
	applymovement VAR_0x8007, SeafloorCavern_Room9_Movement_GruntArrive
	applymovement VAR_0x8006, SeafloorCavern_Room9_Movement_GruntArrive
	applymovement VAR_0x8005, SeafloorCavern_Room9_Movement_OtherLeaderArrive
	waitmovement LOCALID_NONE
	applywaitmovement VAR_0x8004, Common_Movement_WalkInPlaceFasterLeft
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_MaxieWhatHaveYouWrought, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_ArchieWhatHaveYouWrought, MSGBOX_DEFAULT
	.endif
	playse SE_PIN
	applywaitmovement VAR_0x8004, Common_Movement_ExclamationMark
	applywaitmovement VAR_0x8004, Common_Movement_Delay48
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_ArchieRedOrbShouldControlKyogre, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_MaxieBlueOrbShouldControlGroudon, MSGBOX_DEFAULT
	.endif
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_MaxieWeDontHaveTimeToArgue, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_ArchieWeDontHaveTimeToArgue, MSGBOX_DEFAULT
	.endif
	closemessage
	applymovement VAR_0x8005, SeafloorCavern_Room9_Movement_OtherLeaderExit
	applymovement VAR_0x8004, SeafloorCavern_Room9_Movement_EvilLeaderExit
	waitmovement LOCALID_NONE
	.ifdef SAPPHIRE
	msgbox SeafloorCavern_Room9_Text_MaxieComeOnPlayer, MSGBOX_DEFAULT
	.else
	msgbox SeafloorCavern_Room9_Text_ArchieComeOnPlayer, MSGBOX_DEFAULT
	.endif
	setvar VAR_ROUTE128_STATE, 1
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_ENTRANCE_WOMAN_1
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_ENTRANCE_WOMAN_2
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	setvar VAR_SOOTOPOLIS_CITY_STATE, 1
	clearflag FLAG_HIDE_ROUTE_128_EVIL_LEADER
	clearflag FLAG_HIDE_ROUTE_128_GOOD_LEADER
	setflag FLAG_SYS_WEATHER_CTRL
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_LEGEND_ESCAPED_SEAFLOOR_CAVERN
	setflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN
	setvar VAR_STEVENS_HOUSE_STATE, 1
	setvar VAR_SEAFLOOR_CAVERN_STATE, 1
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_EVIL_LEADER
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_OTHER_LEADER
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_OTHER_TEAM_GRUNTS
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_LEGENDARY_AWAKE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_EVIL_GRUNTS_AND_ADMIN
	warp MAP_ROUTE128, WARP_ID_NONE, 38, 22
	waitstate
	releaseall
	end

SeafloorCavern_Room9_Movement_EvilLeaderApproachPlayer:: @ 815DD36
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SeafloorCavern_Room9_Movement_Unused1: @ 815DD3E
	walk_left
	walk_left
	step_end

SeafloorCavern_Room9_Movement_EvilLeaderListenMessage:: @ 815DD41
	walk_left
	delay_16
	step_end

SeafloorCavern_Room9_Movement_Unused2: @ 815DD44
	walk_right
	step_end

SeafloorCavern_Room9_Movement_EvilLeaderExit:: @ 815DD46
	face_up
	lock_facing_direction
	walk_down
	unlock_facing_direction
	walk_in_place_faster_right
	step_end

SeafloorCavern_Room9_Movement_LegendaryApproach:: @ 815DD4C
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	step_end

SeafloorCavern_Room9_Movement_LegendaryExit:: @ 815DD57
	slide_up
	slide_up
	step_end

SeafloorCavern_Room9_Movement_OtherLeaderArrive:: @ 815DD5A
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

SeafloorCavern_Room9_Movement_OtherLeaderExit:: @ 815DD60
	walk_right
	walk_right
	step_end

SeafloorCavern_Room9_Movement_GruntArrive:: @ 815DD63
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

SeafloorCavern_Room9_Movement_Delay32:: @ 815DD68
	delay_16
	delay_16
	step_end
