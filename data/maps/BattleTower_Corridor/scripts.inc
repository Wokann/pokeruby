BattleTower_Corridor_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BattleTower_Corridor_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTower_Corridor_OnFrame
	.byte 0

BattleTower_Corridor_OnLoad:
	goto_if_eq VAR_0x8006, 1, BattleTower_Corridor_EventScript_OpenFarDoor
	setmetatile 12, 0, METATILE_BattleTower_CorridorOpenDoor_Top, FALSE
	setmetatile 12, 1, METATILE_BattleTower_CorridorOpenDoor_Bottom, FALSE
	end

BattleTower_Corridor_EventScript_OpenFarDoor::
	setmetatile 15, 0, METATILE_BattleTower_CorridorOpenDoor_Top, FALSE
	setmetatile 15, 1, METATILE_BattleTower_CorridorOpenDoor_Bottom, FALSE
	end

BattleTower_Corridor_OnFrame:
	map_script_2 VAR_TEMP_0, 0, BattleTower_Corridor_EventScript_EnterCorridor
	.2byte 0

BattleTower_Corridor_EventScript_EnterCorridor::
	setvar VAR_TEMP_0, 1
	goto_if_eq VAR_0x8006, 1, BattleTower_Corridor_EventScript_WalkToFarDoor
	applymovement LOCALID_TOWER_CORRIDOR_ATTENDANT, BattleTower_Corridor_Movement_AttendantWalkToDoor
	applymovement LOCALID_PLAYER, BattleTower_Corridor_Movement_PlayerWalkToDoor
	waitmovement LOCALID_NONE
	goto BattleTower_Corridor_EventScript_WarpToBattleRoom

BattleTower_Corridor_EventScript_WalkToFarDoor::
	applymovement LOCALID_TOWER_CORRIDOR_ATTENDANT, BattleTower_Corridor_Movement_AttendantWalkToFarDoor
	applymovement LOCALID_PLAYER, BattleTower_Corridor_Movement_PlayerWalkToFarDoor
	waitmovement LOCALID_NONE

BattleTower_Corridor_EventScript_WarpToBattleRoom::
	setvar VAR_TEMP_0, 0
	warp MAP_BATTLE_TOWER_BATTLE_ROOM, WARP_ID_NONE, 4, 8
	waitstate
	end

BattleTower_Corridor_Movement_PlayerWalkToFarDoor:
	walk_right

BattleTower_Corridor_Movement_AttendantWalkToFarDoor:
	walk_right
	walk_right

BattleTower_Corridor_Movement_PlayerWalkToDoor:
	walk_right

BattleTower_Corridor_Movement_AttendantWalkToDoor:
	walk_right
	walk_right
	walk_right
	walk_up
	set_invisible
	step_end

