MossdeepCity_MysteryEventsHouse_B1F_MapScripts:: @ 815AE55
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_MysteryEventsHouse_B1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_MysteryEventsHouse_B1F_OnFrame
	.byte 0

MossdeepCity_MysteryEventsHouse_B1F_OnTransition:: @ 815AE60
	special SetEReaderTrainerGfxId
	end

MossdeepCity_MysteryEventsHouse_B1F_OnFrame:: @ 815AE64
	map_script_2 VAR_TEMP_1, 0, MossdeepCity_MysteryEventsHouse_B1F_EventScript_BattleVisitingTrainer
	.2byte 0

MossdeepCity_MysteryEventsHouse_B1F_EventScript_BattleVisitingTrainer:: @ 815AE6E
	lockall
	applywaitmovement LOCALID_PLAYER, MossdeepCity_MysteryEventsHouse_B1F_Movement_PlayerEnterBasement
	special CopyEReaderTrainerGreeting
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, SPECIAL_BATTLE_EREADER
	setvar VAR_0x8005, 0
	special DoSpecialTrainerBattle
	call_if_eq VAR_RESULT, B_OUTCOME_DREW, MossdeepCity_MysteryEventsHouse_B1F_EventScript_BattleTie
	call_if_eq VAR_RESULT, B_OUTCOME_WON, MossdeepCity_MysteryEventsHouse_B1F_EventScript_BattleWon
	call_if_eq VAR_RESULT, B_OUTCOME_LOST, MossdeepCity_MysteryEventsHouse_B1F_EventScript_BattleLost
	closemessage
	special HealPlayerParty
	applywaitmovement LOCALID_PLAYER, MossdeepCity_MysteryEventsHouse_B1F_Movement_PlayerExitBasement
	special LoadPlayerParty
	setvar VAR_TEMP_1, 1
	warp MAP_MOSSDEEP_CITY_MYSTERY_EVENTS_HOUSE_1F, WARP_ID_NONE, 3, 1
	waitstate
	releaseall
	end

MossdeepCity_MysteryEventsHouse_B1F_EventScript_BattleTie:: @ 815AED5
	setvar VAR_MOSSDEEP_MYSTERY_EVENTS_STATE, 3
	msgbox MossdeepCity_MysteryEventsHouse_B1F_Text_MatchEndedUpDraw, MSGBOX_DEFAULT
	return

MossdeepCity_MysteryEventsHouse_B1F_EventScript_BattleWon:: @ 815AEE3
	setvar VAR_MOSSDEEP_MYSTERY_EVENTS_STATE, 1
	special ShowFieldMessageStringVar4
	waitmessage
	waitbuttonpress
	return

MossdeepCity_MysteryEventsHouse_B1F_EventScript_BattleLost:: @ 815AEEE
	setvar VAR_MOSSDEEP_MYSTERY_EVENTS_STATE, 2
	special ShowFieldMessageStringVar4
	waitmessage
	waitbuttonpress
	return

MossdeepCity_MysteryEventsHouse_B1F_Movement_PlayerEnterBasement:: @ 815AEF9
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

MossdeepCity_MysteryEventsHouse_B1F_Movement_PlayerExitBasement:: @ 815AEFF
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	step_end
