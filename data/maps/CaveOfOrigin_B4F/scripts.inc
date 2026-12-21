CaveOfOrigin_B4F_MapScripts:: @ 815DDAC
	map_script MAP_SCRIPT_ON_RESUME, CaveOfOrigin_B4F_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, CaveOfOrigin_B4F_OnTransition
	.byte 0

CaveOfOrigin_B4F_OnResume:: @ 815DDB7
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, CaveOfOrigin_B4F_EventScript_RemoveLegendary
	end

CaveOfOrigin_B4F_EventScript_RemoveLegendary:: @ 815DDC1
	removeobject LOCALID_CAVE_OF_ORIGIN_LEGENDARY
	return

CaveOfOrigin_B4F_OnTransition:: @ 815DDC5
	.ifdef SAPPHIRE
	setmaplayoutindex LAYOUT_CAVE_OF_ORIGIN_B4F
	.else
	setmaplayoutindex LAYOUT_CAVE_OF_ORIGIN_B4F_LAVA
	.endif
	call Common_EventScript_SetupLegendaryGfxIds
	call_if_set FLAG_LEGENDARY_BATTLE_COMPLETED, CaveOfOrigin_EventScript_DisableTriggers
	end

CaveOfOrigin_B4F_EventScript_LegendaryBattle:: @ 815DDD7
	lockall
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	.ifdef SAPPHIRE
	msgbox CaveOfOrigin_B4F_Text_BlueOrbGlows, MSGBOX_DEFAULT
	.else
	msgbox CaveOfOrigin_B4F_Text_RedOrbGlows, MSGBOX_DEFAULT
	.endif
	closemessage
	setweather WEATHER_NONE
	doweather
	special WaitWeather
	playse SE_M_DETECT
	dofieldeffectsparkle 9, 13, 0
	waitfieldeffect FLDEFF_SPARKLE
	.ifdef SAPPHIRE
	setvar VAR_RESULT, 3
	.else
	setvar VAR_RESULT, 2
	.endif
	playse SE_ORB
	special DoOrbEffect
	waitstate
	special FadeOutOrbEffect
	applywaitmovement LOCALID_CAVE_OF_ORIGIN_LEGENDARY, CaveOfOrigin_B4F_Movement_LegendaryApproachPlayer
	delay 60
	setwildbattle SPECIES_GROUDON_OR_KYOGRE, 45, ITEM_NONE
	waitse
	playmoncry SPECIES_GROUDON_OR_KYOGRE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartGroudonKyogreBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_WON, CaveOfOrigin_B4F_EventScript_LegendarySettlesIntoSleep
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_ENTRANCE_WOMAN_1
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_ENTRANCE_WOMAN_2
	clearflag FLAG_HIDE_SOOTOPOLIS_GYM_WALLACE
	setvar VAR_CAVE_OF_ORIGIN_B4F_STATE, 1
	setflag FLAG_LEGENDARY_BATTLE_COMPLETED
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	clearflag FLAG_SYS_WEATHER_CTRL
	setvar VAR_MT_PYRE_STATE, 2
	clearflag FLAG_HIDE_MT_PYRE_SUMMIT_LEADER
	releaseall
	end

CaveOfOrigin_B4F_EventScript_LegendarySettlesIntoSleep:: @ 815DE73
	.ifdef SAPPHIRE
	msgbox CaveOfOrigin_B4F_Text_KyogreSettlesIntoSleep, MSGBOX_DEFAULT
	.else
	msgbox CaveOfOrigin_B4F_Text_GroudonSettlesIntoSleep, MSGBOX_DEFAULT
	.endif
	closemessage
	return

CaveOfOrigin_B4F_Movement_LegendaryApproachPlayer:: @ 815DE7D
	init_affine_anim
	walk_down_start_affine
	delay_16
	delay_16
	walk_down_affine
	step_end
