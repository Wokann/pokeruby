SecretBase_Text_TreeCanBeClimbed: @ 81A1948
	.string "Wenn einige Äste herunterhängen, kann\n"
	.string "man auf den Baum klettern.$"

SecretBase_Text_TreeUseSecretPower: @ 81A197B
	.string "Wenn einige Äste herunterhängen, kann\n"
	.string "man auf den Baum klettern.\p"
	.string "Möchtest du GEHEIMPOWER einsetzen?$"

SecretBase_Text_VineDroppedDown: @ 81A19C4
	.string "Ein dicker Ast fällt herunter!$"

SecretBase_Text_MakeBaseHere1: @ 81A19DF
	.string "Möchtest du hier deine GEHEIMBASIS\n"
	.string "einrichten?$"

SecretBase_Text_ClumpOfGrass: @ 81A1A03
	.string "Dieser Busch kann bewegt werden,\n"
	.string "so dass man hineinklettern kann.$"

SecretBase_Text_ClumpUseSecretPower: @ 81A1A4B
	.string "Dieser Busch kann bewegt werden,\n"
	.string "so dass man hineinklettern kann.\p"
	.string "Möchtest du GEHEIMPOWER einsetzen?$"

SecretBase_Text_DiscoveredSmallEntrance: @ 81A1AA9
	.string "Ein kleiner Eingang wird sichtbar.$"

SecretBase_Text_MakeBaseHere2: @ 81A1AC6
	.string "Möchtest du hier deine GEHEIMBASIS\n"
	.string "einrichten?$"

	.include "data/text/secret_base_trainers.inc"

SecretBase_EventScript_CheckEntrance:: @ 81A2C51
	special GetSecretBaseTypeInFrontOfPlayer
	special CheckPlayerHasSecretBase
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_AlreadyHasSecretBase
	checkpartymove MOVE_SECRET_POWER
	setfieldeffectargument 0, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_SECRET_POWER
	goto_if_eq VAR_0x8007, SECRET_BASE_RED_CAVE, SecretBase_EventScript_Cave
	goto_if_eq VAR_0x8007, SECRET_BASE_BROWN_CAVE, SecretBase_EventScript_Cave
	goto_if_eq VAR_0x8007, SECRET_BASE_BLUE_CAVE, SecretBase_EventScript_Cave
	goto_if_eq VAR_0x8007, SECRET_BASE_YELLOW_CAVE, SecretBase_EventScript_Cave
	goto_if_eq VAR_0x8007, SECRET_BASE_TREE, SecretBase_EventScript_Tree
	goto_if_eq VAR_0x8007, SECRET_BASE_SHRUB, SecretBase_EventScript_Shrub
	end

SecretBase_EventScript_Cave::
	lockall
	goto_if_eq VAR_RESULT, PARTY_SIZE, SecretBase_EventScript_CaveNoSecretPower
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox SecretBase_Text_IndentUseSecretPower, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_CancelOnEntrance
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	dofieldeffect FLDEFF_USE_SECRET_POWER_CAVE
	waitstate
	goto SecretBase_EventScript_CaveEnter
	end

SecretBase_EventScript_CaveUseSecretPower:: @ 81A2CE6
	lockall
	dofieldeffect FLDEFF_USE_SECRET_POWER_CAVE
	waitstate
	goto SecretBase_EventScript_CaveEnter
	end

SecretBase_EventScript_CaveNoSecretPower::
	msgbox SecretBase_Text_SmallIndentInWall, MSGBOX_SIGN
	end

SecretBase_EventScript_CaveEnter::
	msgbox SecretBase_Text_DiscoveredSmallCavern, MSGBOX_DEFAULT
	goto SecretBase_EventScript_InitSecretBase
	end

SecretBase_EventScript_Tree::
	lockall
	goto_if_eq VAR_RESULT, PARTY_SIZE, SecretBase_EventScript_TreeNoSecretPower
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox SecretBase_Text_TreeUseSecretPower, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_CancelOnEntrance
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	dofieldeffect FLDEFF_USE_SECRET_POWER_TREE
	waitstate
	goto SecretBase_EventScript_TreeEnter
	end

SecretBase_EventScript_TreeUseSecretPower:: @ 81A2D3E
	lockall
	dofieldeffect FLDEFF_USE_SECRET_POWER_TREE
	waitstate
	goto SecretBase_EventScript_TreeEnter
	end

SecretBase_EventScript_TreeNoSecretPower::
	msgbox SecretBase_Text_TreeCanBeClimbed, MSGBOX_SIGN
	end

SecretBase_EventScript_TreeEnter::
	msgbox SecretBase_Text_VineDroppedDown, MSGBOX_DEFAULT
	goto SecretBase_EventScript_InitSecretBase
	end

SecretBase_EventScript_Shrub::
	lockall
	goto_if_eq VAR_RESULT, PARTY_SIZE, SecretBase_EventScript_ShrubNoSecretPower
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox SecretBase_Text_ClumpUseSecretPower, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_CancelOnEntrance
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	dofieldeffect FLDEFF_USE_SECRET_POWER_SHRUB
	waitstate
	goto SecretBase_EventScript_ShrubEnter
	end

SecretBase_EventScript_ShrubUseSecretPower:: @ 81A2D96
	lockall
	dofieldeffect FLDEFF_USE_SECRET_POWER_SHRUB
	waitstate
	goto SecretBase_EventScript_ShrubEnter
	end

SecretBase_EventScript_ShrubNoSecretPower::
	msgbox SecretBase_Text_ClumpOfGrass, MSGBOX_SIGN
	end

SecretBase_EventScript_ShrubEnter::
	msgbox SecretBase_Text_DiscoveredSmallEntrance, MSGBOX_DEFAULT
	goto SecretBase_EventScript_InitSecretBase
	end

SecretBase_EventScript_InitSecretBase::
	closemessage
	playse SE_EXIT
	setvar VAR_INIT_SECRET_BASE, 0
	setflag FLAG_HIDE_SECRET_BASE_TRAINER
	special SetPlayerSecretBase
	special EnterSecretBase
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 0
	special InitSecretBaseDecorationSprites
	setvar VAR_SECRET_BASE_INITIALIZED, 1
	waitstate
	end

SecretBase_EventScript_FirstEntrance:: @ 81A2DDE
	applywaitmovement LOCALID_PLAYER, SecretBase_Movement_EnterBase
	setvar VAR_INIT_SECRET_BASE, 1
	msgbox SecretBase_Text_WantToMakeYourSecretBaseHere, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SecretBase_EventScript_SetAsBase
	closemessage
	playse SE_EXIT
	special ClearAndLeaveSecretBase
	end

SecretBase_EventScript_SetAsBase:: @ 81A2E08
	closemessage
	setflag FLAG_RECEIVED_SECRET_POWER
	special EnterNewlyCreatedSecretBase
	end

SecretBase_Movement_EnterBase: @ 81A2E11
	walk_up
	walk_up
	step_end

SecretBase_EventScript_Enter:: @ 81A2E14
	lockall
	setvar VAR_INIT_SECRET_BASE, 1
	playse SE_EXIT
	special IsCurSecretBaseOwnedByAnotherPlayer
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_EnterPlayersBase
	clearflag FLAG_HIDE_SECRET_BASE_TRAINER
	special EnterSecretBase
	setvar VAR_SECRET_BASE_INITIALIZED, 0
	waitstate
	end

SecretBase_EventScript_EnterPlayersBase::
	setflag FLAG_HIDE_SECRET_BASE_TRAINER
	special EnterSecretBase
	setvar VAR_SECRET_BASE_INITIALIZED, 0
	waitstate
	end

SecretBase_EventScript_AlreadyHasSecretBase::
	checkpartymove MOVE_SECRET_POWER
	goto_if_eq VAR_RESULT, PARTY_SIZE, SecretBase_EventScript_NoSecretPower
	setfieldeffectargument 0, VAR_RESULT
	setorcopyvar VAR_0x8004, VAR_RESULT
	lockall
	special GetSecretBaseNearbyMapName
	msgbox SecretBase_Text_WouldYouLikeToMoveBases, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_CancelOnEntrance
	msgbox SecretBase_Text_AllDecorationsWillBeReturned, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_CancelOnEntrance
	fadescreen FADE_TO_BLACK
	special MoveOutOfSecretBaseFromOutside
	closemessage
	fadescreen FADE_FROM_BLACK
	msgbox SecretBase_Text_MovingCompletedUseSecretPower, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_CancelOnEntrance
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	buffermovename STR_VAR_2, MOVE_SECRET_POWER
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	closemessage
	goto_if_eq VAR_0x8007, SECRET_BASE_RED_CAVE, SecretBase_EventScript_CaveUseSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_BROWN_CAVE, SecretBase_EventScript_CaveUseSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_BLUE_CAVE, SecretBase_EventScript_CaveUseSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_YELLOW_CAVE, SecretBase_EventScript_CaveUseSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_TREE, SecretBase_EventScript_TreeUseSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_SHRUB, SecretBase_EventScript_ShrubUseSecretPower
	releaseall
	end

SecretBase_EventScript_NoSecretPower::
	goto_if_eq VAR_0x8007, SECRET_BASE_RED_CAVE, SecretBase_EventScript_CaveNoSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_BROWN_CAVE, SecretBase_EventScript_CaveNoSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_BLUE_CAVE, SecretBase_EventScript_CaveNoSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_YELLOW_CAVE, SecretBase_EventScript_CaveNoSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_TREE, SecretBase_EventScript_TreeNoSecretPower
	goto_if_eq VAR_0x8007, SECRET_BASE_SHRUB, SecretBase_EventScript_ShrubNoSecretPower
	end

SecretBase_EventScript_CancelOnEntrance::
	closemessage
	releaseall
	end

SecretBase_EventScript_SetDecorationFlags:: @ 81A2F3D
	setflag FLAG_DECORATION_1
	setflag FLAG_DECORATION_2
	setflag FLAG_DECORATION_3
	setflag FLAG_DECORATION_4
	setflag FLAG_DECORATION_5
	setflag FLAG_DECORATION_6
	setflag FLAG_DECORATION_7
	setflag FLAG_DECORATION_8
	setflag FLAG_DECORATION_9
	setflag FLAG_DECORATION_10
	setflag FLAG_DECORATION_11
	setflag FLAG_DECORATION_12
	setflag FLAG_DECORATION_13
	setflag FLAG_DECORATION_14
	return

SecretBase_EventScript_InitDecorations:: @ 81A2F68
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 0
	special InitSecretBaseDecorationSprites
	setvar VAR_SECRET_BASE_INITIALIZED, 1
	end

SecretBase_EventScript_SetDecoration:: @ 81A2F7B
	setvar VAR_0x8005, 0
	goto SecretBase_EventScript_SetDecoration2
	end

SecretBase_EventScript_SetDecoration2::
	special SetDecoration
	end

SecretBase_EventScript_PutAwayDecoration:: @ 81A2F8A
	setvar VAR_0x8004, 0
	goto SecretBase_EventScript_PutAwayDecorationLoop
	end

SecretBase_EventScript_PutAwayDecorationLoop::
	special PutAwayDecorationIteration
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_PutAwayDecorationEnd
	addvar VAR_0x8004, 1
	goto_if_eq VAR_0x8005, 0, SecretBase_EventScript_PutAwayDecorationLoop
	removeobject VAR_0x8006
	setflag VAR_0x8005
	goto SecretBase_EventScript_PutAwayDecorationLoop
	end

SecretBase_EventScript_PutAwayDecorationEnd::
	end

SecretBase_EventScript_RecordMixTrainer:: @ 81A2FC0
	special GetSecretBaseOwnerAndState
	goto_if_eq VAR_0x8004, 0, SecretBase_EventScript_Trainer0
	goto_if_eq VAR_0x8004, 1, SecretBase_EventScript_Trainer1
	goto_if_eq VAR_0x8004, 2, SecretBase_EventScript_Trainer2
	goto_if_eq VAR_0x8004, 3, SecretBase_EventScript_Trainer3
	goto_if_eq VAR_0x8004, 4, SecretBase_EventScript_Trainer4
	goto_if_eq VAR_0x8004, 5, SecretBase_EventScript_Trainer5
	goto_if_eq VAR_0x8004, 6, SecretBase_EventScript_Trainer6
	goto_if_eq VAR_0x8004, 7, SecretBase_EventScript_Trainer7
	goto_if_eq VAR_0x8004, 8, SecretBase_EventScript_Trainer8
	goto_if_eq VAR_0x8004, 9, SecretBase_EventScript_Trainer9
	end

SecretBase_EventScript_Trainer0:: @ 81A3032
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer0PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer0PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer0Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer0DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer0DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer0AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer0PreChampion:: @ 81A3086
	msgbox SecretBase_Text_Trainer0PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer0DeclineBattle:: @ 81A308F
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer0DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer0PostBattle:: @ 81A30A5
	msgbox SecretBase_Text_Trainer0PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer1:: @ 81A30AE
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer1PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer1PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer1Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer1DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer1DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer1AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer1PreChampion:: @ 81A3102
	msgbox SecretBase_Text_Trainer1PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer1DeclineBattle:: @ 81A310B
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer1DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer1PostBattle:: @ 81A3121
	msgbox SecretBase_Text_Trainer1PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer2:: @ 81A312A
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer2PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer2PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer2Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer2DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer2DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer2AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer2PreChampion:: @ 81A317E
	msgbox SecretBase_Text_Trainer2PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer2DeclineBattle:: @ 81A3187
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer2DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer2PostBattle:: @ 81A319D
	msgbox SecretBase_Text_Trainer2PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer3:: @ 81A31A6
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer3PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer3PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer3Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer3DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer3DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer3AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer3PreChampion:: @ 81A31FA
	msgbox SecretBase_Text_Trainer3PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer3DeclineBattle:: @ 81A3203
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer3DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer3PostBattle:: @ 81A3219
	msgbox SecretBase_Text_Trainer3PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer4:: @ 81A3222
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer4PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer4PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer4Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer4DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer4DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer4AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer4PreChampion:: @ 81A3276
	msgbox SecretBase_Text_Trainer4PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer4DeclineBattle:: @ 81A327F
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer4DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer4PostBattle:: @ 81A3295
	msgbox SecretBase_Text_Trainer4PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer5:: @ 81A329E
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer5PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer5PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer5Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer5DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer5DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer5AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer5PreChampion:: @ 81A32F2
	msgbox SecretBase_Text_Trainer5PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer5DeclineBattle:: @ 81A32FB
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer5DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer5PostBattle:: @ 81A3311
	msgbox SecretBase_Text_Trainer5PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer6:: @ 81A331A
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer6PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer6PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer6Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer6DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer6DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer6AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer6PreChampion:: @ 81A336E
	msgbox SecretBase_Text_Trainer6PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer6DeclineBattle:: @ 81A3377
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer6DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer6PostBattle:: @ 81A338D
	msgbox SecretBase_Text_Trainer6PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer7:: @ 81A3396
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer7PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer7PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer7Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer7DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer7DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer7AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer7PreChampion:: @ 81A33EA
	msgbox SecretBase_Text_Trainer7PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer7DeclineBattle:: @ 81A33F3
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer7DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer7PostBattle:: @ 81A3409
	msgbox SecretBase_Text_Trainer7PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer8:: @ 81A3412
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer8PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer8PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer8Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer8DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer8DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer8AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer8PreChampion:: @ 81A3466
	msgbox SecretBase_Text_Trainer8PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer8DeclineBattle:: @ 81A346F
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer8DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer8PostBattle:: @ 81A3485
	msgbox SecretBase_Text_Trainer8PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer9:: @ 81A348E
	goto_if_unset FLAG_SYS_GAME_CLEAR, SecretBase_EventScript_Trainer9PreChampion
	goto_if_eq VAR_RESULT, TRUE, SecretBase_EventScript_Trainer9PostBattle
	lock
	faceplayer
	msgbox SecretBase_Text_Trainer9Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SecretBase_EventScript_Trainer9DeclineBattle
	setvar VAR_RESULT, TRUE
	special SetBattledOwnerFromResult
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, SecretBase_EventScript_Trainer9DeclineBattle
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer9AcceptBattle, MSGBOX_DEFAULT
	goto SecretBase_EventScript_BattleTrainer
	end

SecretBase_EventScript_Trainer9PreChampion:: @ 81A34E2
	msgbox SecretBase_Text_Trainer9PreChampion, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer9DeclineBattle:: @ 81A34EB
	setvar VAR_RESULT, FALSE
	special SetBattledOwnerFromResult
	erasebox 0, 0, 15, 10
	msgbox SecretBase_Text_Trainer9DeclineBattle, MSGBOX_NPC
	end

SecretBase_EventScript_Trainer9PostBattle:: @ 81A3501
	msgbox SecretBase_Text_Trainer9PostBattle, MSGBOX_NPC
	end

SecretBase_EventScript_BattleTrainer:: @ 81A350A
	special PrepSecretBaseBattle
	setvar VAR_0x8004, SPECIAL_BATTLE_SECRET_BASE
	setvar VAR_0x8005, 0
	special DoSpecialTrainerBattle
	special HealPlayerParty
	release
	end

	.include "data/scripts/secret_power_tm.inc"

SecretBase_Text_AllDecorationsWillBeReturned: @ 81A38FB
	.string "Alle Dekorationsgegenstände und das\n"
	.string "Mobiliar aus deiner GEHEIMBASIS werden\l"
	.string "auf deinen PC gesendet.\p"
	.string "Einverstanden?$"

SecretBase_Text_WantToRegisterSecretBase: @ 81A3958
	.string "Möchtest du GEHEIMBASIS von\n"
	.string "{STR_VAR_1} eintragen?$"

SecretBase_Text_AlreadyRegisteredDelete: @ 81A3982
	.string "Diese Daten wurden bereits\n"
	.string "eingetragen. Möchtest du sie löschen?$"

SecretBase_Text_TooManyBasesDeleteSome: @ 81A39C0
	.string "Bis zu 10 Orte können eingetragen\n"
	.string "werden.\p"
	.string "Lösche einen Ort, um einen neuen\n"
	.string "eintragen zu können.$"

SecretBase_Text_RegistrationCompleted: @ 81A3A22
	.string "Registrierung abgeschlossen.$"

SecretBase_Text_DataUnregistered: @ 81A3A3A
	.string "Daten wurden aus der Registrierung\n"
	.string "genommen.$"

SecretBase_Text_ThereAreNoDecorations: @ 81A3A56
	.string "Es sind keine Dekorationen vorhanden.$"

SecretBase_Text_BootUpPC: @ 81A3A72
	.string "{PLAYER} schaltet den PC ein.$"

SecretBase_Text_WhatWouldYouLikeToDo: @ 81A3A87
	.string "Was möchtest du tun?$"

SecretBase_Text_RegistryInfo: @ 81A3AA2
	.string "Die eingetragene GEHEIMBASIS bleibt\n"
	.string "erhalten, bis der Eigentümer umzieht.\p"
	.string "Wird sie aus dem Grundbuch ent-\n"
	.string "fernt, kann eine andere GEHEIMBASIS\l"
	.string "diesen Platz einnehmen.\p"
	.string "Bis zu 10 Orte können eingetragen\n"
	.string "werden.{PAUSE_UNTIL_PRESS}$"

SecretBase_Text_BattleTowerShield: @ 81A3B5B
	.string "Ein Schild aus {STR_VAR_2}, welches zeigt,\n"
	.string "dass {STR_VAR_1}-mal hintereinander im\l"
	.string "DUELLTURM ein Kampf gewonnen wurde.$"

SecretBase_Text_ToyTV: @ 81A3BA4
	.string "Ein sehr realistischer Spielzeug-\n"
	.string "Fernseher. Man könnte ihn glatt mit\l"
	.string "einem echten Gerät verwechseln.$"

SecretBase_Text_SeedotTV: @ 81A3BE8
	.string "Ein Spielzeug-Fernseher, der aussieht\n"
	.string "wie ein SAMURZEL. Er scheint von\l"
	.string "alleine davonrollen zu wollen...$"

SecretBase_Text_SkittyTV: @ 81A3C31
	.string "Ein Spielzeug-Fernseher, der aussieht\n"
	.string "wie ein ENECO. Es scheint, als wolle\l"
	.string "er sich langsam davonschleichen ...$"

SecretBase_Text_WouldYouLikeToMoveBases: @ 81A3C71
	.string "Du kannst dir nur eine GEHEIMBASIS\n"
	.string "einrichten.\p"
	.string "Möchtest du deine GEHEIMBASIS in der\n"
	.string "Nähe von {STR_VAR_1} hierher\l"
	.string "verlegen?$"

SecretBase_Text_MovingCompletedUseSecretPower: @ 81A3CC9
	.string "Umzug wurde abgeschlossen.\p"
	.string "Möchtest du GEHEIMPOWER einsetzen?$"
