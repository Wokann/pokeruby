VictoryRoad_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VictoryRoad_1F_OnTransition
	.byte 0

VictoryRoad_1F_OnTransition:
	call_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, VictoryRoad_1F_EventScript_HideWally
	end

VictoryRoad_1F_EventScript_HideWally::
	setflag FLAG_HIDE_VICTORY_ROAD_BATTLE_WALLY
	return

VictoryRoad_1F_EventScript_WallyBattleTrigger0::
	lockall
	addobject LOCALID_VICTORY_ROAD_BATTLE_WALLY
	applywaitmovement LOCALID_VICTORY_ROAD_BATTLE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer0
	goto VictoryRoad_1F_EventScript_WallyBattle
	end

VictoryRoad_1F_EventScript_WallyBattleTrigger1::
	lockall
	addobject LOCALID_VICTORY_ROAD_BATTLE_WALLY
	applywaitmovement LOCALID_VICTORY_ROAD_BATTLE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer1
	goto VictoryRoad_1F_EventScript_WallyBattle
	end

VictoryRoad_1F_EventScript_WallyBattleTrigger2::
	lockall
	addobject LOCALID_VICTORY_ROAD_BATTLE_WALLY
	applywaitmovement LOCALID_VICTORY_ROAD_BATTLE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer2
	goto VictoryRoad_1F_EventScript_WallyBattle
	end

VictoryRoad_1F_EventScript_WallyBattle::
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	msgbox VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_VR_1, VictoryRoad_1F_Text_WallyBattleDefeat
	msgbox VictoryRoad_1F_Text_WallyPostInitialBattle, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_VICTORY_ROAD_BATTLE_WALLY
	copyobjectxytoperm LOCALID_VICTORY_ROAD_BATTLE_WALLY
	setflag FLAG_DEFEATED_WALLY_VICTORY_ROAD
	setvar VAR_VICTORY_ROAD_1F_STATE, 1
	releaseall
	end

VictoryRoad_1F_Movement_WallyApproachPlayer0:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

VictoryRoad_1F_Movement_WallyApproachPlayer1:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

VictoryRoad_1F_Movement_WallyApproachPlayer2:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

@ This Wally appears near the exit for the first battle and is hidden on reentry after his defeat
VictoryRoad_1F_EventScript_BattleWally::
	msgbox VictoryRoad_1F_Text_WallyPostInitialBattle, MSGBOX_NPC
	end

@ This Wally appears and remains at the exit after the Hall of Fame is entered
VictoryRoad_1F_EventScript_ExitWally::
	trainerbattle_single TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, VictoryRoad_1F_EventScript_RematchWally
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_RematchWally::
	trainerbattle_rematch TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Edgar::
	trainerbattle_single TRAINER_EDGAR, VictoryRoad_1F_Text_EdgarIntro, VictoryRoad_1F_Text_EdgarDefeat
	msgbox VictoryRoad_1F_Text_EdgarPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Albert::
	trainerbattle_single TRAINER_ALBERT, VictoryRoad_1F_Text_AlbertIntro, VictoryRoad_1F_Text_AlbertDefeat
	msgbox VictoryRoad_1F_Text_AlbertPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Hope::
	trainerbattle_single TRAINER_HOPE, VictoryRoad_1F_Text_HopeIntro, VictoryRoad_1F_Text_HopeDefeat
	msgbox VictoryRoad_1F_Text_HopePostBattle, MSGBOX_AUTOCLOSE
	end
