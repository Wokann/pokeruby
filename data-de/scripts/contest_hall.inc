VerdanturfTown_ContestLobby_EventScript_SpeakToContestReceptionist:: @ 81A4E92
FallarborTown_ContestLobby_EventScript_SpeakToContestReceptionist:: @ 81A4E92
SlateportCity_ContestLobby_EventScript_SpeakToContestReceptionist:: @ 81A4E92
LilycoveCity_ContestLobby_EventScript_SpeakToContestReceptionist:: @ 81A4E92
	lock
	faceplayer
	checkitem ITEM_CONTEST_PASS, 1
	call_if_eq VAR_RESULT, FALSE, ContestLobby_EventScript_ClearGreetingFlag
	goto_if_ne VAR_CONTEST_PRIZE_PICKUP, 0, ContestLobby_EventScript_PickUpPrize
	goto_if_set FLAG_TEMP_1, ContestLobby_EventScript_AskEnterContest
	bufferstdstring STR_VAR_1, VAR_0x800B
	msgbox ContestLobby_Text_ContestReception, MSGBOX_DEFAULT
	checkitem ITEM_CONTEST_PASS, 1
	goto_if_eq VAR_RESULT, FALSE, ContestLobby_EventScript_HandleMissingContestPass
	setflag FLAG_TEMP_1
	goto ContestLobby_EventScript_AskEnterContest
	end

ContestLobby_EventScript_ClearGreetingFlag:: @ 81A4EDD
	clearflag FLAG_TEMP_1
	return

ContestLobby_EventScript_HandleMissingContestPass:: @ 81A4EE1
	goto_if_eq VAR_CONTEST_RANK, CONTEST_RANK_NORMAL, ContestLobby_EventScript_OfferContestPass
	msgbox ContestLobby_Text_GetContestPassInVerdanturf, MSGBOX_DEFAULT
	releaseall
	end

ContestLobby_EventScript_OfferContestPass:: @ 81A4EF6
	msgbox ContestLobby_Text_OfferContestPass, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, ContestLobby_EventScript_IssueContestPass
	msgbox ContestLobby_Text_ComeBackToEnterContest, MSGBOX_DEFAULT
	releaseall
	end

ContestLobby_EventScript_IssueContestPass:: @ 81A4F13
	goto_if_set FLAG_RECEIVED_CONTEST_PASS, ContestLobby_EventScript_AlreadyIssuedContestPass
	msgbox ContestLobby_Text_HereIsYourContestPass, MSGBOX_DEFAULT
	giveitem ITEM_CONTEST_PASS
	setflag FLAG_RECEIVED_CONTEST_PASS
	setflag FLAG_TEMP_1
	msgbox ContestLobby_Text_ExplainContests, MSGBOX_DEFAULT
	goto ContestLobby_EventScript_AskEnterContest
	end

ContestLobby_EventScript_AlreadyIssuedContestPass:: @ 81A4F44
	msgbox ContestLobby_Text_AlreadyIssuedContestPass, MSGBOX_DEFAULT
	releaseall
	end

VerdanturfTown_ContestLobby_EventScript_PickUpPrize:: @ 81A4F4E
FallarborTown_ContestLobby_EventScript_PickUpPrize:: @ 81A4F4E
SlateportCity_ContestLobby_EventScript_PickUpPrize:: @ 81A4F4E
LilycoveCity_ContestLobby_EventScript_PickUpPrize:: @ 81A4F4E
ContestLobby_EventScript_PickUpPrize:: @ 81A4F4E
	msgbox ContestLobby_Text_PokemonWonWeHavePrize, MSGBOX_DEFAULT
	switch VAR_CONTEST_PRIZE_PICKUP
	case 4, ContestLobby_EventScript_GiveLuxuryBallAtCounter
	end

VerdanturfTown_ContestLobby_EventScript_GiveLuxuryBallAtCounter:: @ 81A4F67
FallarborTown_ContestLobby_EventScript_GiveLuxuryBallAtCounter:: @ 81A4F67
SlateportCity_ContestLobby_EventScript_GiveLuxuryBallAtCounter:: @ 81A4F67
LilycoveCity_ContestLobby_EventScript_GiveLuxuryBallAtCounter:: @ 81A4F67
ContestLobby_EventScript_GiveLuxuryBallAtCounter:: @ 81A4F67
	giveitem ITEM_LUXURY_BALL
	goto_if_eq VAR_RESULT, FALSE, ContestLobby_EventScript_NoRoomForLuxuryBallAtCounter
	setvar VAR_CONTEST_PRIZE_PICKUP, 0
	closemessage
	release
	end

VerdanturfTown_ContestLobby_EventScript_NoRoomForLuxuryBallAtCounter:: @ 81A4F86
FallarborTown_ContestLobby_EventScript_NoRoomForLuxuryBallAtCounter:: @ 81A4F86
SlateportCity_ContestLobby_EventScript_NoRoomForLuxuryBallAtCounter:: @ 81A4F86
LilycoveCity_ContestLobby_EventScript_NoRoomForLuxuryBallAtCounter:: @ 81A4F86
ContestLobby_EventScript_NoRoomForLuxuryBallAtCounter:: @ 81A4F86
	msgbox ContestLobby_Text_ComeBackForPrizeLater, MSGBOX_NPC
	end

VerdanturfTown_ContestLobby_EventScript_AskEnterContest:: @ 81A4F8F
FallarborTown_ContestLobby_EventScript_AskEnterContest:: @ 81A4F8F
SlateportCity_ContestLobby_EventScript_AskEnterContest:: @ 81A4F8F
LilycoveCity_ContestLobby_EventScript_AskEnterContest:: @ 81A4F8F
ContestLobby_EventScript_AskEnterContest:: @ 81A4F8F
	message ContestLobby_Text_EnterContest1
	waitmessage
	multichoice 0, 0, MULTI_ENTERINFO, FALSE
	switch VAR_RESULT
	case 0, ContestLobby_EventScript_ChooseContestType
	case 1, ContestLobby_EventScript_ContestInfo
	case 2, ContestLobby_EventScript_CancelEnterContest
	case MULTI_B_PRESSED, ContestLobby_EventScript_CancelEnterContest
	end

VerdanturfTown_ContestLobby_EventScript_ContestInfo:: @ 81A4FCC
FallarborTown_ContestLobby_EventScript_ContestInfo:: @ 81A4FCC
SlateportCity_ContestLobby_EventScript_ContestInfo:: @ 81A4FCC
LilycoveCity_ContestLobby_EventScript_ContestInfo:: @ 81A4FCC
ContestLobby_EventScript_ContestInfo:: @ 81A4FCC
	message ContestLobby_Text_WhichTopic1
	waitmessage
	multichoice 0, 0, MULTI_CONTEST_INFO, FALSE
	switch VAR_RESULT
	case 0, ContestLobby_EventScript_ExplainContests
	case 1, ContestLobby_EventScript_ExplainContestTypes
	case 2, ContestLobby_EventScript_ExplainContestRanks
	case 3, ContestLobby_EventScript_AskEnterContest
	case MULTI_B_PRESSED, ContestLobby_EventScript_AskEnterContest
	end

VerdanturfTown_ContestLobby_EventScript_ExplainContests:: @ 81A5014
FallarborTown_ContestLobby_EventScript_ExplainContests:: @ 81A5014
SlateportCity_ContestLobby_EventScript_ExplainContests:: @ 81A5014
LilycoveCity_ContestLobby_EventScript_ExplainContests:: @ 81A5014
ContestLobby_EventScript_ExplainContests:: @ 81A5014
	msgbox ContestLobby_Text_ExplainContests, MSGBOX_DEFAULT
	goto ContestLobby_EventScript_ContestInfo
	end

VerdanturfTown_ContestLobby_EventScript_ExplainContestTypes:: @ 81A5022
FallarborTown_ContestLobby_EventScript_ExplainContestTypes:: @ 81A5022
SlateportCity_ContestLobby_EventScript_ExplainContestTypes:: @ 81A5022
LilycoveCity_ContestLobby_EventScript_ExplainContestTypes:: @ 81A5022
ContestLobby_EventScript_ExplainContestTypes:: @ 81A5022
	msgbox ContestLobby_Text_ExplainContestTypes, MSGBOX_DEFAULT
	goto ContestLobby_EventScript_ContestInfo
	end

VerdanturfTown_ContestLobby_EventScript_ExplainContestRanks:: @ 81A5030
FallarborTown_ContestLobby_EventScript_ExplainContestRanks:: @ 81A5030
SlateportCity_ContestLobby_EventScript_ExplainContestRanks:: @ 81A5030
LilycoveCity_ContestLobby_EventScript_ExplainContestRanks:: @ 81A5030
ContestLobby_EventScript_ExplainContestRanks:: @ 81A5030
	msgbox ContestLobby_Text_ExplainContestRanks, MSGBOX_DEFAULT
	goto ContestLobby_EventScript_ContestInfo
	end

VerdanturfTown_ContestLobby_EventScript_CancelEnterContest:: @ 81A503E
FallarborTown_ContestLobby_EventScript_CancelEnterContest:: @ 81A503E
SlateportCity_ContestLobby_EventScript_CancelEnterContest:: @ 81A503E
LilycoveCity_ContestLobby_EventScript_CancelEnterContest:: @ 81A503E
ContestLobby_EventScript_CancelEnterContest:: @ 81A503E
	msgbox ContestLobby_Text_ParticipateAnotherTime, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_ContestLobby_EventScript_ChooseContestMon:: @ 81A5048
FallarborTown_ContestLobby_EventScript_ChooseContestMon:: @ 81A5048
SlateportCity_ContestLobby_EventScript_ChooseContestMon:: @ 81A5048
LilycoveCity_ContestLobby_EventScript_ChooseContestMon:: @ 81A5048
ContestLobby_EventScript_ChooseContestMon:: @ 81A5048
	msgbox ContestLobby_Text_EnterWhichPokemon1, MSGBOX_DEFAULT
	choosecontestmon
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, ContestLobby_EventScript_ChooseContestType
	special TryEnterContestMon
	goto_if_eq VAR_RESULT, CANT_ENTER_CONTEST, ContestLobby_EventScript_CantEnterLowRank
	goto_if_eq VAR_RESULT, CAN_ENTER_CONTEST_EQUAL_RANK, ContestLobby_EventScript_ConfirmEntry
	goto_if_eq VAR_RESULT, CAN_ENTER_CONTEST_HIGH_RANK, ContestLobby_EventScript_ConfirmEntryAlreadyWon
	goto_if_eq VAR_RESULT, CANT_ENTER_CONTEST_EGG, ContestLobby_EventScript_CantEnterEgg
	goto_if_eq VAR_RESULT, CANT_ENTER_CONTEST_FAINTED, ContestLobby_EventScript_CantEnterFainted
	end

VerdanturfTown_ContestLobby_EventScript_ChooseContestType:: @ 81A5097
FallarborTown_ContestLobby_EventScript_ChooseContestType:: @ 81A5097
SlateportCity_ContestLobby_EventScript_ChooseContestType:: @ 81A5097
LilycoveCity_ContestLobby_EventScript_ChooseContestType:: @ 81A5097
ContestLobby_EventScript_ChooseContestType:: @ 81A5097
	message ContestLobby_Text_EnterWhichContest1
	waitmessage
	multichoice 0, 0, MULTI_CONTEST_TYPE, FALSE
	switch VAR_RESULT
	case 5, ContestLobby_EventScript_CancelEnterContest
	case MULTI_B_PRESSED, ContestLobby_EventScript_CancelEnterContest
	copyvar VAR_CONTEST_CATEGORY, VAR_RESULT
	goto ContestLobby_EventScript_ChooseContestMon
	end

FallarborTown_ContestLobby_EventScript_CantEnterLowRank:: @ 81A50C8
SlateportCity_ContestLobby_EventScript_CantEnterLowRank:: @ 81A50C8
LilycoveCity_ContestLobby_EventScript_CantEnterLowRank:: @ 81A50C8
ContestLobby_EventScript_CantEnterLowRank:: @ 81A50C8
	msgbox ContestLobby_Text_MonNotQualifiedForRank, MSGBOX_DEFAULT
	goto ContestLobby_EventScript_ChooseContestMon
	release
	end

VerdanturfTown_ContestLobby_EventScript_ConfirmEntry:: @ 81A50D7
FallarborTown_ContestLobby_EventScript_ConfirmEntry:: @ 81A50D7
SlateportCity_ContestLobby_EventScript_ConfirmEntry:: @ 81A50D7
LilycoveCity_ContestLobby_EventScript_ConfirmEntry:: @ 81A50D7
ContestLobby_EventScript_ConfirmEntry:: @ 81A50D7
	msgbox ContestLobby_Text_ConfirmContestMon, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, ContestLobby_EventScript_ChooseContestMon
	case YES, ContestLobby_EventScript_EnterMon
	end

VerdanturfTown_ContestLobby_EventScript_ConfirmEntryAlreadyWon:: @ 81A50FB
FallarborTown_ContestLobby_EventScript_ConfirmEntryAlreadyWon:: @ 81A50FB
SlateportCity_ContestLobby_EventScript_ConfirmEntryAlreadyWon:: @ 81A50FB
LilycoveCity_ContestLobby_EventScript_ConfirmEntryAlreadyWon:: @ 81A50FB
ContestLobby_EventScript_ConfirmEntryAlreadyWon:: @ 81A50FB
	msgbox ContestLobby_Text_AlreadyWonEnterAnyway, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, ContestLobby_EventScript_ChooseContestMon
	case YES, ContestLobby_EventScript_EnterMon
	end

VerdanturfTown_ContestLobby_EventScript_CantEnterEgg:: @ 81A511F
FallarborTown_ContestLobby_EventScript_CantEnterEgg:: @ 81A511F
SlateportCity_ContestLobby_EventScript_CantEnterEgg:: @ 81A511F
LilycoveCity_ContestLobby_EventScript_CantEnterEgg:: @ 81A511F
ContestLobby_EventScript_CantEnterEgg:: @ 81A511F
	msgbox ContestLobby_Text_EggCannotTakePart, MSGBOX_DEFAULT
	goto ContestLobby_EventScript_ChooseContestMon
	release
	end

VerdanturfTown_ContestLobby_EventScript_CantEnterFainted:: @ 81A512E
FallarborTown_ContestLobby_EventScript_CantEnterFainted:: @ 81A512E
SlateportCity_ContestLobby_EventScript_CantEnterFainted:: @ 81A512E
LilycoveCity_ContestLobby_EventScript_CantEnterFainted:: @ 81A512E
ContestLobby_EventScript_CantEnterFainted:: @ 81A512E
	msgbox ContestLobby_Text_MonInNoConditionForContest, MSGBOX_DEFAULT
	goto ContestLobby_EventScript_ChooseContestMon
	release
	end

VerdanturfTown_ContestLobby_EventScript_EnterMon:: @ 81A513D
FallarborTown_ContestLobby_EventScript_EnterMon:: @ 81A513D
SlateportCity_ContestLobby_EventScript_EnterMon:: @ 81A513D
LilycoveCity_ContestLobby_EventScript_EnterMon:: @ 81A513D
ContestLobby_EventScript_EnterMon:: @ 81A513D
	msgbox ContestLobby_Text_YourMonIsEntryNum4, MSGBOX_DEFAULT
	closemessage
	releaseall
	setvar VAR_CONTEST_HALL_STATE, 1
	return

ContestHall_EventScript_DoContest:: @ 81A514D
	setvar VAR_0x8006, 0
	lockall
	applywaitmovement LOCALID_CONTESTANT_4, ContestHall_Movement_Player4FaceUp
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_MCWalkDown
	releaseall
	call ContestHall_EventScript_GetContestRankStringId
	call ContestHall_EventScript_GetContestCategory
	call ContestHall_EventScript_ContestGettingStarted
	call ContestHall_EventScript_ShowContestMons
	call ContestHall_EventScript_DoContestAppeals
	call ContestHall_EventScript_ContestResults
	call ContestHall_EventScript_GetWinnerObjEventId
	call ContestHall_EventScript_CongratulateWinner
	call ContestHall_EventScript_AudienceLookAround
	call ContestHall_EventScript_GiveWinnerPrize
	setvar VAR_CONTEST_HALL_STATE, 2
	return

ContestHall_EventScript_GetContestRankStringId:: @ 81A51A0
	switch VAR_CONTEST_RANK
	case CONTEST_RANK_NORMAL, ContestHall_EventScript_GetNormalStringId
	case CONTEST_RANK_SUPER, ContestHall_EventScript_GetSuperStringId
	case CONTEST_RANK_HYPER, ContestHall_EventScript_GetHyperStringId
	case CONTEST_RANK_MASTER, ContestHall_EventScript_GetMasterStringId
	return

ContestHall_EventScript_GetNormalStringId:: @ 81A51D2
	setvar VAR_0x8009, STDSTRING_NORMAL
	return

ContestHall_EventScript_GetSuperStringId:: @ 81A51D8
	setvar VAR_0x8009, STDSTRING_SUPER
	return

ContestHall_EventScript_GetHyperStringId:: @ 81A51DE
	setvar VAR_0x8009, STDSTRING_HYPER
	return

ContestHall_EventScript_GetMasterStringId:: @ 81A51E4
	setvar VAR_0x8009, STDSTRING_MASTER
	return

ContestHall_EventScript_GetContestCategory:: @ 81A51EA
	switch VAR_CONTEST_CATEGORY
	case CONTEST_CATEGORY_COOL, ContestHall_EventScript_GetCategoryCool
	case CONTEST_CATEGORY_BEAUTY, ContestHall_EventScript_GetCategoryBeauty
	case CONTEST_CATEGORY_CUTE, ContestHall_EventScript_GetCategoryCute
	case CONTEST_CATEGORY_SMART, ContestHall_EventScript_GetCategorySmart
	case CONTEST_CATEGORY_TOUGH, ContestHall_EventScript_GetCategoryTough
	return

ContestHall_EventScript_GetCategoryCool:: @ 81A5227
	setvar VAR_0x8008, CONTEST_CATEGORY_COOL
	return

ContestHall_EventScript_GetCategoryBeauty:: @ 81A522D
	setvar VAR_0x8008, CONTEST_CATEGORY_BEAUTY
	return

ContestHall_EventScript_GetCategoryCute:: @ 81A5233
	setvar VAR_0x8008, CONTEST_CATEGORY_CUTE
	return

ContestHall_EventScript_GetCategorySmart:: @ 81A5239
	setvar VAR_0x8008, CONTEST_CATEGORY_SMART
	return

ContestHall_EventScript_GetCategoryTough:: @ 81A523F
	setvar VAR_0x8008, CONTEST_CATEGORY_TOUGH
	return

ContestHall_EventScript_ContestGettingStarted:: @ 81A5245
	bufferstdstring STR_VAR_2, VAR_0x8008
	bufferstdstring STR_VAR_3, VAR_0x8009
	call ContestHall_EventScript_GettingStarted
	lockall
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_MCBackUp
	releaseall
	return

ContestHall_EventScript_GettingStarted:: @ 81A525F
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_GettingStartedLink
	msgbox ContestHall_Text_GettingStartedParticipantsAsFollows, MSGBOX_SIGN
	return

ContestHall_EventScript_GettingStartedLink:: @ 81A5273
	messageautoscroll ContestHall_Text_GettingStartedParticipantsAsFollowsLink
	waitmessage
	return

ContestHall_EventScript_ShowContestMons:: @ 81A527A
	call ContestHall_EventScript_ContestantWalkToCenter
	call ContestHall_EventScript_ShowContestMonPic
	call ContestHall_EventScript_AudienceHeartEmotes
	call ContestHall_EventScript_AudienceReactToContestant
	call ContestHall_EventScript_ContestantReturn
	addvar VAR_0x8006, 1
	goto_if_ne VAR_0x8006, CONTESTANT_COUNT, ContestHall_EventScript_ShowContestMons
	call ContestHall_EventScript_AudienceVote
	setvar VAR_TEMP_1, 6
	return

ContestHall_EventScript_ContestantWalkToCenter:: @ 81A52AE
	goto_if_eq VAR_0x8006, 0, ContestHall_EventScript_Player1WalkToCenter
	goto_if_eq VAR_0x8006, 1, ContestHall_EventScript_Player2WalkToCenter
	goto_if_eq VAR_0x8006, 2, ContestHall_EventScript_Player3WalkToCenter
	goto_if_eq VAR_0x8006, 3, ContestHall_EventScript_Player4WalkToCenter
	return

ContestHall_EventScript_Player1WalkToCenter:: @ 81A52DB
	lockall
	applywaitmovement LOCALID_CONTESTANT_1, ContestHall_Movement_Player1WalkToCenter
	releaseall
	setvar VAR_0x800B, LOCALID_CONTESTANT_1
	return

ContestHall_EventScript_Player2WalkToCenter:: @ 81A52ED
	lockall
	applywaitmovement LOCALID_CONTESTANT_2, ContestHall_Movement_Player2WalkToCenter
	releaseall
	setvar VAR_0x800B, LOCALID_CONTESTANT_2
	return

ContestHall_EventScript_Player3WalkToCenter:: @ 81A52FF
	lockall
	applywaitmovement LOCALID_CONTESTANT_3, ContestHall_Movement_Player3WalkToCenter
	releaseall
	setvar VAR_0x800B, LOCALID_CONTESTANT_3
	return

ContestHall_EventScript_Player4WalkToCenter:: @ 81A5311
	lockall
	applywaitmovement LOCALID_CONTESTANT_4, ContestHall_Movement_Player4WalkToCenter
	releaseall
	setvar VAR_0x800B, LOCALID_CONTESTANT_4
	return

ContestHall_EventScript_ShowContestMonPic:: @ 81A5323
	special BufferContestTrainerAndMonNames
	addvar VAR_0x8006, 1
	buffernumberstring STR_VAR_2, VAR_0x8006
	lockall
	applywaitmovement VAR_0x800B, ContestHall_Movement_ContestantDelay32
	releaseall
	addobject LOCALID_CONTEST_POKEBALL
	playse SE_LEDGE
	lockall
	applywaitmovement VAR_0x800B, ContestHall_Movement_ContestantDelay32
	releaseall
	addvar VAR_0x8006, -1
	playse SE_BALL_OPEN
	special ShowContestEntryMonPic
	call ContestHall_EventScript_EntryXTrainersMon
	return

ContestHall_EventScript_EntryXTrainersMon:: @ 81A535E
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_EntryXTrainersMonLink
	message ContestHall_Text_EntryXTrainersMon
	waitmessage
	return

ContestHall_EventScript_EntryXTrainersMonLink:: @ 81A5370
	messageautoscroll ContestHall_Text_EntryXTrainersMon
	waitmessage
	return

ContestHall_EventScript_AudienceVote:: @ 81A5377
	call ContestHall_EventScript_AudienceWillVote
	call ContestHall_EventScript_VotingUnderWay
	playse SE_M_ENCORE2
	waitmessage
	call ContestHall_EventScript_AudienceLookAround
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_MCFaceJudge2
	applywaitmovement LOCALID_CONTEST_JUDGE, ContestHall_Movement_JudgeFaceMC
	delay 20
	applymovement LOCALID_CONTEST_MC, ContestHall_Movement_FaceContestants
	applymovement LOCALID_CONTEST_JUDGE, ContestHall_Movement_FaceContestants
	waitmovement LOCALID_NONE
	return

ContestHall_EventScript_AudienceWillVote:: @ 81A53B3
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_AudienceWillVoteLink
	msgbox ContestHall_Text_SeenContestantsAudienceWillVote, MSGBOX_DEFAULT
	return

ContestHall_EventScript_AudienceWillVoteLink:: @ 81A53C7
	messageautoscroll ContestHall_Text_SeenContestantsAudienceWillVote
	waitmessage
	return

ContestHall_EventScript_VotingUnderWay:: @ 81A53CE
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_VotingUnderWayLink
	message ContestHall_Text_VotingUnderWay
	return

ContestHall_EventScript_VotingUnderWayLink:: @ 81A53DF
	messageautoscroll ContestHall_Text_VotingUnderWay
	return

ContestHall_EventScript_AudienceReactToContestant:: @ 81A53E5
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_AudienceMemberLookLeft
	playse SE_M_ENCORE2
	call ContestHall_EventScript_VObjectAudienceLookAround
	applymovement LOCALID_CONTEST_AUDIENCE_5, ContestHall_Movement_AudienceMemberLookRight
	applymovement LOCALID_CONTEST_AUDIENCE_2, ContestHall_Movement_AudienceMemberLookDown
	applymovement LOCALID_CONTEST_AUDIENCE_3, ContestHall_Movement_AudienceMemberLookRight
	waitmovement LOCALID_NONE
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_AudienceMemberLookRight
	applymovement LOCALID_CONTEST_AUDIENCE_6, ContestHall_Movement_AudienceMemberLookLeft
	applymovement LOCALID_CONTEST_AUDIENCE_7, ContestHall_Movement_AudienceMemberLookDown
	applymovement LOCALID_CONTEST_AUDIENCE_1, ContestHall_Movement_AudienceMemberLookUp
	applymovement LOCALID_CONTEST_AUDIENCE_4, ContestHall_Movement_AudienceMemberLookLeft
	waitmovement LOCALID_NONE
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_MCLookAtJudge
	applymovement LOCALID_CONTEST_MC, ContestHall_Movement_MCWalkInPlaceDown
	applymovement LOCALID_CONTEST_JUDGE, ContestHall_Movement_JudgeLookAtMC
	waitmovement LOCALID_NONE
	releaseall
	return

ContestHall_EventScript_AudienceHeartEmotes:: @ 81A5455
	special GetContestMonCondition
	call_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_NORMAL, ContestHall_EventScript_GetNumberOfHeartsNormal
	call_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_SUPER, ContestHall_EventScript_GetNumberOfHeartsSuper
	call_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_HYPER, ContestHall_EventScript_GetNumberOfHeartsHyper
	call_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_MASTER, ContestHall_EventScript_GetNumberOfHeartsMaster
	call_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_GetNumberOfHeartsLink
	setvar VAR_TEMP_1, 9
	setvar VAR_TEMP_2, 9
	setvar VAR_TEMP_3, 9
	setvar VAR_TEMP_4, 9
	setvar VAR_TEMP_5, 9
	setvar VAR_TEMP_6, 9
	setvar VAR_TEMP_7, 9
	setvar VAR_TEMP_8, 9
	call_if_gt VAR_TEMP_0, 0, ContestHall_EventScript_DisplayHearts
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 0
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	setvar VAR_TEMP_5, 0
	setvar VAR_TEMP_6, 0
	setvar VAR_TEMP_7, 0
	setvar VAR_TEMP_8, 0
	return

ContestHall_EventScript_DisplayHearts:: @ 81A54EB
	setvar VAR_RESULT, 8
	special GenerateContestRand
	call_if_eq VAR_RESULT, 0, ContestHall_EventScript_TryDisplayHeartAudienceMember1
	call_if_eq VAR_RESULT, 1, ContestHall_EventScript_TryDisplayHeartAudienceMember2
	call_if_eq VAR_RESULT, 2, ContestHall_EventScript_TryDisplayHeartAudienceMember3
	call_if_eq VAR_RESULT, 3, ContestHall_EventScript_TryDisplayHeartAudienceMember4
	call_if_eq VAR_RESULT, 4, ContestHall_EventScript_TryDisplayHeartAudienceMember5
	call_if_eq VAR_RESULT, 5, ContestHall_EventScript_TryDisplayHeartAudienceMember6
	call_if_eq VAR_RESULT, 6, ContestHall_EventScript_TryDisplayHeartAudienceMember7
	call_if_eq VAR_RESULT, 7, ContestHall_EventScript_TryDisplayHeartAudienceMember8
	goto_if_gt VAR_TEMP_0, 0, ContestHall_EventScript_DisplayHearts
	waitmovement LOCALID_NONE
	return

ContestHall_EventScript_GetNumberOfHeartsNormal:: @ 81A555A
	goto_if_gt VAR_0x8004, 80, ContestHall_EventScript_Set8Hearts
	goto_if_gt VAR_0x8004, 70, ContestHall_EventScript_Set7Hearts
	goto_if_gt VAR_0x8004, 60, ContestHall_EventScript_Set6Hearts
	goto_if_gt VAR_0x8004, 50, ContestHall_EventScript_Set5Hearts
	goto_if_gt VAR_0x8004, 40, ContestHall_EventScript_Set4Hearts
	goto_if_gt VAR_0x8004, 30, ContestHall_EventScript_Set3Hearts
	goto_if_gt VAR_0x8004, 20, ContestHall_EventScript_Set2Hearts
	goto_if_gt VAR_0x8004, 10, ContestHall_EventScript_Set1Heart
	setvar VAR_TEMP_0, 0
	return

ContestHall_EventScript_GetNumberOfHeartsSuper:: @ 81A55B8
	goto_if_gt VAR_0x8004, 230, ContestHall_EventScript_Set8Hearts
	goto_if_gt VAR_0x8004, 210, ContestHall_EventScript_Set7Hearts
	goto_if_gt VAR_0x8004, 190, ContestHall_EventScript_Set6Hearts
	goto_if_gt VAR_0x8004, 170, ContestHall_EventScript_Set5Hearts
	goto_if_gt VAR_0x8004, 150, ContestHall_EventScript_Set4Hearts
	goto_if_gt VAR_0x8004, 130, ContestHall_EventScript_Set3Hearts
	goto_if_gt VAR_0x8004, 110, ContestHall_EventScript_Set2Hearts
	goto_if_gt VAR_0x8004, 90, ContestHall_EventScript_Set1Heart
	setvar VAR_TEMP_0, 0
	return

ContestHall_EventScript_GetNumberOfHeartsHyper:: @ 81A5616
	goto_if_gt VAR_0x8004, 380, ContestHall_EventScript_Set8Hearts
	goto_if_gt VAR_0x8004, 350, ContestHall_EventScript_Set7Hearts
	goto_if_gt VAR_0x8004, 320, ContestHall_EventScript_Set6Hearts
	goto_if_gt VAR_0x8004, 290, ContestHall_EventScript_Set5Hearts
	goto_if_gt VAR_0x8004, 260, ContestHall_EventScript_Set4Hearts
	goto_if_gt VAR_0x8004, 230, ContestHall_EventScript_Set3Hearts
	goto_if_gt VAR_0x8004, 200, ContestHall_EventScript_Set2Hearts
	goto_if_gt VAR_0x8004, 170, ContestHall_EventScript_Set1Heart
	setvar VAR_TEMP_0, 0
	return

ContestHall_EventScript_GetNumberOfHeartsMaster:: @ 81A5674
	goto_if_gt VAR_0x8004, 600, ContestHall_EventScript_Set8Hearts
	goto_if_gt VAR_0x8004, 560, ContestHall_EventScript_Set7Hearts
	goto_if_gt VAR_0x8004, 520, ContestHall_EventScript_Set6Hearts
	goto_if_gt VAR_0x8004, 480, ContestHall_EventScript_Set5Hearts
	goto_if_gt VAR_0x8004, 440, ContestHall_EventScript_Set4Hearts
	goto_if_gt VAR_0x8004, 400, ContestHall_EventScript_Set3Hearts
	goto_if_gt VAR_0x8004, 360, ContestHall_EventScript_Set2Hearts
	goto_if_gt VAR_0x8004, 320, ContestHall_EventScript_Set1Heart
	setvar VAR_TEMP_0, 0
	return

ContestHall_EventScript_GetNumberOfHeartsLink:: @ 81A56D2
	goto_if_gt VAR_0x8004, 600, ContestHall_EventScript_Set8Hearts
	goto_if_gt VAR_0x8004, 550, ContestHall_EventScript_Set7Hearts
	goto_if_gt VAR_0x8004, 500, ContestHall_EventScript_Set6Hearts
	goto_if_gt VAR_0x8004, 450, ContestHall_EventScript_Set5Hearts
	goto_if_gt VAR_0x8004, 400, ContestHall_EventScript_Set4Hearts
	goto_if_gt VAR_0x8004, 300, ContestHall_EventScript_Set3Hearts
	goto_if_gt VAR_0x8004, 200, ContestHall_EventScript_Set2Hearts
	goto_if_gt VAR_0x8004, 100, ContestHall_EventScript_Set1Heart
	setvar VAR_TEMP_0, 0
	return

ContestHall_EventScript_Set1Heart:: @ 81A5730
	setvar VAR_TEMP_0, 1
	return

ContestHall_EventScript_Set2Hearts:: @ 81A5736
	setvar VAR_TEMP_0, 2
	return

ContestHall_EventScript_Set3Hearts:: @ 81A573C
	setvar VAR_TEMP_0, 3
	return

ContestHall_EventScript_Set4Hearts:: @ 81A5742
	setvar VAR_TEMP_0, 4
	return

ContestHall_EventScript_Set5Hearts:: @ 81A5748
	setvar VAR_TEMP_0, 5
	return

ContestHall_EventScript_Set6Hearts:: @ 81A574E
	setvar VAR_TEMP_0, 6
	return

ContestHall_EventScript_Set7Hearts:: @ 81A5754
	setvar VAR_TEMP_0, 7
	return

ContestHall_EventScript_Set8Hearts:: @ 81A575A
	setvar VAR_TEMP_0, 8
	return

ContestHall_EventScript_TryDisplayHeartAudienceMember1:: @ 81A5760
	goto_if_eq VAR_TEMP_1, 1, ContestHall_EventScript_AudienceMember1AlreadyEmoted
	applymovement LOCALID_CONTEST_AUDIENCE_1, ContestHall_Movement_Heart
	playse SE_PIN
	delay 14
	setvar VAR_TEMP_1, 1
	addvar VAR_TEMP_0, -1
	return

ContestHall_EventScript_AudienceMember1AlreadyEmoted:: @ 81A5783
	return

ContestHall_EventScript_TryDisplayHeartAudienceMember2:: @ 81A5784
	goto_if_eq VAR_TEMP_2, 1, ContestHall_EventScript_AudienceMember2AlreadyEmoted
	applymovement LOCALID_CONTEST_AUDIENCE_2, ContestHall_Movement_Heart
	playse SE_PIN
	delay 14
	setvar VAR_TEMP_2, 1
	addvar VAR_TEMP_0, -1
	return

ContestHall_EventScript_AudienceMember2AlreadyEmoted:: @ 81A57A7
	return

ContestHall_EventScript_TryDisplayHeartAudienceMember3:: @ 81A57A8
	goto_if_eq VAR_TEMP_3, 1, ContestHall_EventScript_AudienceMember3AlreadyEmoted
	applymovement LOCALID_CONTEST_AUDIENCE_3, ContestHall_Movement_Heart
	playse SE_PIN
	delay 14
	setvar VAR_TEMP_3, 1
	addvar VAR_TEMP_0, -1
	return

ContestHall_EventScript_AudienceMember3AlreadyEmoted:: @ 81A57CB
	return

ContestHall_EventScript_TryDisplayHeartAudienceMember4:: @ 81A57CC
	goto_if_eq VAR_TEMP_4, 1, ContestHall_EventScript_Audience4MemberAlreadyEmoted
	applymovement LOCALID_CONTEST_AUDIENCE_4, ContestHall_Movement_Heart
	playse SE_PIN
	delay 14
	setvar VAR_TEMP_4, 1
	addvar VAR_TEMP_0, -1
	return

ContestHall_EventScript_Audience4MemberAlreadyEmoted:: @ 81A57EF
	return

ContestHall_EventScript_TryDisplayHeartAudienceMember5:: @ 81A57F0
	goto_if_eq VAR_TEMP_5, 1, ContestHall_EventScript_AudienceMember5AlreadyEmoted
	applymovement LOCALID_CONTEST_AUDIENCE_5, ContestHall_Movement_Heart
	playse SE_PIN
	delay 14
	setvar VAR_TEMP_5, 1
	addvar VAR_TEMP_0, -1
	return

ContestHall_EventScript_AudienceMember5AlreadyEmoted:: @ 81A5813
	return

ContestHall_EventScript_TryDisplayHeartAudienceMember6:: @ 81A5814
	goto_if_eq VAR_TEMP_6, 1, ContestHall_EventScript_AudienceMember6AlreadyEmoted
	applymovement LOCALID_CONTEST_AUDIENCE_6, ContestHall_Movement_Heart
	playse SE_PIN
	delay 14
	setvar VAR_TEMP_6, 1
	addvar VAR_TEMP_0, -1
	return

ContestHall_EventScript_AudienceMember6AlreadyEmoted:: @ 81A5837
	return

ContestHall_EventScript_TryDisplayHeartAudienceMember7:: @ 81A5838
	goto_if_eq VAR_TEMP_7, 1, ContestHall_EventScript_AudienceMember7AlreadyEmoted
	applymovement LOCALID_CONTEST_AUDIENCE_7, ContestHall_Movement_Heart
	playse SE_PIN
	delay 14
	setvar VAR_TEMP_7, 1
	addvar VAR_TEMP_0, -1
	return

ContestHall_EventScript_AudienceMember7AlreadyEmoted:: @ 81A585B
	return

ContestHall_EventScript_TryDisplayHeartAudienceMember8:: @ 81A585C
	goto_if_eq VAR_TEMP_8, 1, ContestHall_EventScript_AudienceMember8AlreadyEmoted
	applymovement LOCALID_CONTEST_ARTIST, ContestHall_Movement_Heart
	playse SE_PIN
	delay 14
	setvar VAR_TEMP_8, 1
	addvar VAR_TEMP_0, -1
	return

ContestHall_EventScript_AudienceMember8AlreadyEmoted:: @ 81A587F
	return

ContestHall_EventScript_ContestantReturn:: @ 81A5880
	closemessage
	release
	removeobject LOCALID_CONTEST_POKEBALL
	special HideContestEntryMonPic
	switch VAR_0x8006
	case 0, ContestHall_EventScript_Player1WalkBack
	case 1, ContestHall_EventScript_Player2WalkBack
	case 2, ContestHall_EventScript_Player3WalkBack
	case 3, ContestHall_EventScript_Player4WalkBack
	return

ContestHall_EventScript_Player1WalkBack:: @ 81A58BA
	lockall
	applywaitmovement VAR_0x800B, ContestHall_Movement_Player1WalkBack
	releaseall
	return

ContestHall_EventScript_Player2WalkBack:: @ 81A58C7
	lockall
	applywaitmovement VAR_0x800B, ContestHall_Movement_Player2WalkBack
	releaseall
	return

ContestHall_EventScript_Player3WalkBack:: @ 81A58D4
	lockall
	applywaitmovement VAR_0x800B, ContestHall_Movement_Player3WalkBack
	releaseall
	return

ContestHall_EventScript_Player4WalkBack:: @ 81A58E1
	lockall
	applywaitmovement VAR_0x800B, ContestHall_Movement_Player4WalkBack
	releaseall
	return

ContestHall_EventScript_DoContestAppeals:: @ 81A58EE
	lockall
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_FaceContestants2
	call ContestHall_EventScript_LetsAppeal
	waitmessage
	applymovement LOCALID_CONTEST_MC, ContestHall_Movement_WalkStageLeft
	applymovement LOCALID_CONTEST_JUDGE, ContestHall_Movement_WalkStageRight
	waitmovement LOCALID_NONE
	releaseall
	setvar VAR_TEMP_9, TRUE
	startcontest
	setvar VAR_TEMP_9, FALSE
	lockall
	applymovement LOCALID_CONTEST_MC, ContestHall_Movement_WalkStageRight
	applymovement LOCALID_CONTEST_JUDGE, ContestHall_Movement_WalkStageLeft
	waitmovement LOCALID_NONE
	releaseall
	return

ContestHall_EventScript_LetsAppeal:: @ 81A5930
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_LetsAppealLink
	msgbox ContestHall_Text_VotingCompleteLetsAppeal, MSGBOX_SIGN
	return

ContestHall_EventScript_LetsAppealLink:: @ 81A5944
	messageautoscroll ContestHall_Text_VotingCompleteLetsAppeal
	return

ContestHall_EventScript_ContestResults:: @ 81A594A
	call ContestHall_EventScript_ThatsItForJudging
	call ContestHall_EventScript_ThankYouForAppeals
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_MCFaceJudge
	call ContestHall_EventScript_JudgeLooksReady
	call ContestHall_EventScript_WeWillDeclareWinner
	applywaitmovement LOCALID_CONTEST_MC, ContestHall_Movement_FaceContestants
	closemessage
	releaseall
	setvar VAR_TEMP_9, TRUE
	showcontestresults
	setvar VAR_TEMP_9, FALSE
	playbgm MUS_CONTEST_WINNER, FALSE
	return

ContestHall_EventScript_ThatsItForJudging:: @ 81A5984
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_ThatsItForJudgingLink
	msgbox ContestHall_Text_ThatsItForJudging, MSGBOX_DEFAULT
	return

ContestHall_EventScript_ThatsItForJudgingLink:: @ 81A5998
	messageautoscroll ContestHall_Text_ThatsItForJudging
	waitmessage
	delay 30
	return

ContestHall_EventScript_ThankYouForAppeals:: @ 81A59A2
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_ThankYouForAppealsLink
	msgbox ContestHall_Text_ThankYouForAppeals, MSGBOX_DEFAULT
	return

ContestHall_EventScript_ThankYouForAppealsLink:: @ 81A59B6
	messageautoscroll ContestHall_Text_ThankYouForAppeals
	waitmessage
	delay 30
	return

ContestHall_EventScript_JudgeLooksReady:: @ 81A59C0
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_JudgeLooksReadyLink
	msgbox ContestHall_Text_JudgeLooksReady, MSGBOX_DEFAULT
	return

ContestHall_EventScript_JudgeLooksReadyLink:: @ 81A59D4
	messageautoscroll ContestHall_Text_JudgeLooksReady
	waitmessage
	delay 30
	return

ContestHall_EventScript_WeWillDeclareWinner:: @ 81A59DE
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_WeWillDeclareWinnerLink
	msgbox ContestHall_Text_WeWillNowDeclareWinner, MSGBOX_DEFAULT
	return

ContestHall_EventScript_WeWillDeclareWinnerLink:: @ 81A59F2
	messageautoscroll ContestHall_Text_WeWillNowDeclareWinner
	waitmessage
	delay 30
	return

ContestHall_EventScript_GetWinnerObjEventId:: @ 81A59FC
	special GetContestWinnerId
	switch VAR_0x8005
	case 0, ContestHall_EventScript_GetPlayer1ObjEventId
	case 1, ContestHall_EventScript_GetPlayer2ObjEventId
	case 2, ContestHall_EventScript_GetPlayer3ObjEventId
	case 3, ContestHall_EventScript_GetPlayer4ObjEventId
	return

ContestHall_EventScript_GetPlayer1ObjEventId:: @ 81A5A31
	setvar VAR_TEMP_3, LOCALID_CONTESTANT_1
	return

ContestHall_EventScript_GetPlayer2ObjEventId:: @ 81A5A37
	setvar VAR_TEMP_3, LOCALID_CONTESTANT_2
	return

ContestHall_EventScript_GetPlayer3ObjEventId:: @ 81A5A3D
	setvar VAR_TEMP_3, LOCALID_CONTESTANT_3
	return

ContestHall_EventScript_GetPlayer4ObjEventId:: @ 81A5A43
	setvar VAR_TEMP_3, LOCALID_CONTESTANT_4
	return

ContestHall_EventScript_CongratulateWinner:: @ 81A5A49
	special BufferContestWinnerTrainerName
	special BufferContestWinnerMonName
	addvar VAR_0x8005, 1
	buffernumberstring STR_VAR_2, VAR_0x8005
	addvar VAR_0x8005, -1
	call ContestHall_EventScript_CongratsWinner
	applywaitmovement VAR_TEMP_3, ContestHall_Movement_WinningPlayerWalkUp
	playse SE_M_ENCORE2
	setvar VAR_TEMP_1, 0
	return

ContestHall_EventScript_CongratsWinner:: @ 81A5A75
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_CongratsWinnerLink
	msgbox ContestHall_Text_CongratsTrainerXandMon, MSGBOX_DEFAULT
	return

ContestHall_EventScript_CongratsWinnerLink:: @ 81A5A89
	messageautoscroll ContestHall_Text_CongratsTrainerXandMon
	waitmessage
	return

ContestHall_EventScript_AudienceLookAround:: @ 81A5A90
	addvar VAR_TEMP_1, 1
	lockall
	call_if_gt VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_NORMAL, ContestHall_EventScript_VObjectAudienceLookAround
	applymovement LOCALID_CONTEST_AUDIENCE_5, ContestHall_Movement_AudienceMemberLookRight
	applymovement LOCALID_CONTEST_AUDIENCE_2, ContestHall_Movement_AudienceMemberLookDown
	applymovement LOCALID_CONTEST_AUDIENCE_3, ContestHall_Movement_AudienceMemberLookRight
	delay 30
	applymovement LOCALID_CONTEST_AUDIENCE_6, ContestHall_Movement_AudienceMemberLookLeft
	applymovement LOCALID_CONTEST_AUDIENCE_7, ContestHall_Movement_AudienceMemberLookDown
	applymovement LOCALID_CONTEST_AUDIENCE_1, ContestHall_Movement_AudienceMemberLookUp
	applymovement LOCALID_CONTEST_AUDIENCE_4, ContestHall_Movement_AudienceMemberLookLeft
	goto_if_ne VAR_TEMP_1, 4, ContestHall_EventScript_AudienceLookAround
	delay 30
	return

ContestHall_EventScript_VObjectAudienceLookAround:: @ 81A5AE4
	turnvobject 0, DIR_SOUTH
	turnvobject 2, DIR_SOUTH
	turnvobject 4, DIR_EAST
	turnvobject 6, DIR_SOUTH
	turnvobject 8, DIR_SOUTH
	turnvobject 10, DIR_SOUTH
	turnvobject 12, DIR_SOUTH
	turnvobject 14, DIR_SOUTH
	turnvobject 16, DIR_SOUTH
	turnvobject 18, DIR_SOUTH
	turnvobject 20, DIR_EAST
	turnvobject 22, DIR_EAST
	turnvobject 25, DIR_EAST
	turnvobject 27, DIR_WEST
	turnvobject 28, DIR_EAST
	delay 10
	turnvobject 0, DIR_EAST
	turnvobject 2, DIR_EAST
	turnvobject 4, DIR_EAST
	turnvobject 6, DIR_EAST
	turnvobject 8, DIR_EAST
	turnvobject 10, DIR_WEST
	turnvobject 12, DIR_WEST
	turnvobject 14, DIR_WEST
	turnvobject 16, DIR_WEST
	turnvobject 18, DIR_WEST
	turnvobject 20, DIR_SOUTH
	turnvobject 22, DIR_SOUTH
	turnvobject 25, DIR_NORTH
	turnvobject 27, DIR_NORTH
	turnvobject 28, DIR_NORTH
	delay 10
	turnvobject 1, DIR_NORTH
	turnvobject 3, DIR_NORTH
	turnvobject 5, DIR_NORTH
	turnvobject 7, DIR_NORTH
	turnvobject 9, DIR_EAST
	turnvobject 11, DIR_NORTH
	turnvobject 15, DIR_NORTH
	turnvobject 13, DIR_NORTH
	turnvobject 17, DIR_NORTH
	turnvobject 19, DIR_NORTH
	turnvobject 21, DIR_WEST
	turnvobject 23, DIR_WEST
	turnvobject 24, DIR_WEST
	turnvobject 26, DIR_EAST
	turnvobject 29, DIR_WEST
	turnvobject 30, DIR_WEST
	delay 10
	turnvobject 1, DIR_EAST
	turnvobject 3, DIR_EAST
	turnvobject 5, DIR_EAST
	turnvobject 7, DIR_EAST
	turnvobject 9, DIR_EAST
	turnvobject 11, DIR_WEST
	turnvobject 15, DIR_WEST
	turnvobject 13, DIR_WEST
	turnvobject 17, DIR_WEST
	turnvobject 19, DIR_WEST
	turnvobject 21, DIR_SOUTH
	turnvobject 23, DIR_SOUTH
	turnvobject 24, DIR_SOUTH
	turnvobject 26, DIR_NORTH
	turnvobject 29, DIR_NORTH
	turnvobject 30, DIR_NORTH
	delay 10
	return

ContestHall_EventScript_GiveWinnerPrize:: @ 81A5BAB
	goto_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_LINK, ContestHall_EventScript_EndLinkContest
	call ContestHall_EventScript_CheckShouldSkipPrize
	goto_if_set FLAG_TEMP_2, ContestHall_EventScript_SkipPrize
	msgbox ContestHall_Text_AcceptYourPrize, MSGBOX_SIGN
	waitmessage
	call ContestHall_EventScript_WinnerApproachForPrize
	call ContestHall_EventScript_GivePrizeIfWinner
	playse SE_M_ENCORE2
	setvar VAR_TEMP_1, 0
	call ContestHall_EventScript_AudienceLookAround
	delay 30
	special ShouldReadyContestArtist
	goto_if_eq VAR_0x8004, TRUE, ContestHall_EventScript_SetReadyForContestArtist
	return

ContestHall_EventScript_SkipPrize:: @ 81A5BF6
	incrementgamestat GAME_STAT_WON_CONTEST
	msgbox ContestHall_Text_CongratsPleaseCompeteAgain, MSGBOX_SIGN
	delay 90
	special ShouldReadyContestArtist
	goto_if_eq VAR_0x8004, TRUE, ContestHall_EventScript_SetReadyForContestArtist
	return

ContestHall_EventScript_CheckShouldSkipPrize:: @ 81A5C12
	specialvar VAR_RESULT, HasMonWonThisContestBefore
	goto_if_eq VAR_RESULT, TRUE, ContestHall_EventScript_CheckPlayerWon
	return

ContestHall_EventScript_CheckPlayerWon:: @ 81A5C23
	special GetContestWinnerId
	goto_if_eq VAR_0x8005, 3, ContestHall_EventScript_CheckRankIsMaster
	return

ContestHall_EventScript_CheckRankIsMaster:: @ 81A5C32
	goto_if_eq VAR_CONTEST_RANK, CONTEST_RANK_MASTER, ContestHall_EventScript_DontSkipPrize
	setflag FLAG_TEMP_2
	return

ContestHall_EventScript_DontSkipPrize:: @ 81A5C41
	return

ContestHall_EventScript_SetSketchFlag:: @ 81A5C42
	setflag FLAG_CONTEST_SKETCH_CREATED
	return

ContestHall_EventScript_SetReadyForContestArtist:: @ 81A5C46
	setvar VAR_LILYCOVE_CONTEST_LOBBY_STATE, 1
	return

ContestHall_EventScript_EndLinkContest:: @ 81A5C4C
	delay 60
	call ContestHall_EventScript_TryRecordLinkContestWin
	special ShouldReadyContestArtist
	goto_if_eq VAR_0x8004, TRUE, ContestHall_EventScript_SetReadyForLinkContestArtist
	closemessage
	return

ContestHall_EventScript_SetReadyForLinkContestArtist:: @ 81A5C64
	setvar VAR_LILYCOVE_CONTEST_LOBBY_STATE, 2
	return

ContestHall_EventScript_TryRecordLinkContestWin:: @ 81A5C6A
	special GetContestPlayerId
	special GetContestWinnerId
	goto_if_eq VAR_0x8004, VAR_0x8005, ContestHall_EventScript_RecordLinkContestWin
	return

ContestHall_EventScript_RecordLinkContestWin:: @ 81A5C7C
	incrementgamestat GAME_STAT_WON_LINK_CONTEST
	return

ContestHall_EventScript_WinnerApproachForPrize:: @ 81A5C7F
	switch VAR_0x8005
	case 0, ContestHall_EventScript_Player1ApproachForPrize
	case 1, ContestHall_EventScript_Player2ApproachForPrize
	case 2, ContestHall_EventScript_Player3ApproachForPrize
	case 3, ContestHall_EventScript_Player4ApproachForPrize
	return

ContestHall_EventScript_Player1ApproachForPrize:: @ 81A5CB1
	lockall
	applywaitmovement VAR_TEMP_3, ContestHall_Movement_Player1ApproachForPrize
	releaseall
	return

ContestHall_EventScript_Player2ApproachForPrize:: @ 81A5CBE
	lockall
	applywaitmovement VAR_TEMP_3, ContestHall_Movement_Player2ApproachForPrize
	releaseall
	return

ContestHall_EventScript_Player3ApproachForPrize:: @ 81A5CCB
	lockall
	applywaitmovement VAR_TEMP_3, ContestHall_Movement_Player3ApproachForPrize
	releaseall
	return

ContestHall_EventScript_Player4ApproachForPrize:: @ 81A5CD8
	lockall
	applywaitmovement VAR_TEMP_3, ContestHall_Movement_Player4ApproachForPrize
	releaseall
	return

ContestHall_EventScript_GivePrizeIfWinner:: @ 81A5CE5
	special GetContestWinnerId
	goto_if_eq VAR_0x8005, 3, ContestHall_EventScript_GiveContestPrizes
	msgbox ContestHall_Text_CongratsPleaseCompeteAgain, MSGBOX_SIGN
	return

ContestHall_EventScript_GiveContestPrizes:: @ 81A5CFC
	call_if_eq VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_SUPER, ContestHall_EventScript_SetSketchFlag
	incrementgamestat GAME_STAT_WON_CONTEST
	specialvar VAR_RESULT, HasMonWonThisContestBefore
	goto_if_eq VAR_RESULT, FALSE, ContestHall_EventScript_ReceiveContestRibbon
	goto_if_eq VAR_CONTEST_RANK, CONTEST_RANK_MASTER, ContestHall_EventScript_GiveLuxuryBall
	msgbox ContestHall_Text_CongratsPleaseCompeteAgain, MSGBOX_SIGN
	return

ContestHall_EventScript_NoRoomForLuxuryBall:: @ 81A5D2D
	msgbox ContestHall_Text_PickUpPrizeAtCounterLater, MSGBOX_SIGN
	setvar VAR_CONTEST_PRIZE_PICKUP, 4
	return

ContestHall_EventScript_GiveLuxuryBall:: @ 81A5D3B
	giveitem ITEM_LUXURY_BALL
	goto_if_eq VAR_RESULT, FALSE, ContestHall_EventScript_NoRoomForLuxuryBall
	msgbox ContestHall_Text_CongratsPleaseCompeteAgain, MSGBOX_SIGN
	return

ContestHall_EventScript_ReceiveContestRibbon:: @ 81A5D5B
	special GiveMonContestRibbon
	incrementgamestat GAME_STAT_RECEIVED_RIBBONS
	setflag FLAG_SYS_RIBBON_GET
	lockall
	msgbox ContestHall_Text_ConferRibbonAsPrize, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	msgbox ContestHall_Text_ReceivedRibbon, MSGBOX_DEFAULT
	waitfanfare
	special BufferContestWinnerMonName
	msgbox ContestHall_Text_PutRibbonOnMon, MSGBOX_DEFAULT
	releaseall
	return

ContestHall_Movement_MCWalkDown:: @ 81A5D85
	walk_down
	step_end

ContestHall_Movement_MCBackUp:: @ 81A5D87
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

ContestHall_Movement_MCFaceJudge:: @ 81A5D8B
	walk_in_place_faster_right
	step_end

ContestHall_Movement_Heart:: @ 81A5D8D
	emote_heart
	step_end

ContestHall_Movement_FaceContestants:: @ 81A5D8F
	walk_in_place_faster_down
	step_end

ContestHall_Movement_WalkStageLeft:: @ 81A5D91
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

ContestHall_Movement_WalkStageRight:: @ 81A5D95
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

ContestHall_Movement_WinningPlayerWalkUp:: @ 81A5D99
	walk_up
	walk_in_place_faster_down
	step_end

ContestHall_Movement_ContestantDelay32:: @ 81A5D9C
	delay_16
	delay_16
	step_end

ContestHall_Movement_MCFaceJudge2:: @ 81A5D9F
	walk_in_place_faster_right
	step_end

ContestHall_Movement_JudgeFaceMC:: @ 81A5DA1
	walk_in_place_faster_left
	step_end

ContestHall_Movement_FaceContestants2:: @ 81A5DA3
	walk_in_place_faster_down
	step_end

ContestHall_Movement_Player3ApproachForPrize:: @ 81A5DA5
	walk_left
	walk_left
	walk_up
	step_end

ContestHall_Movement_Player4ApproachForPrize:: @ 81A5DA9
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

ContestHall_Movement_AudienceMemberLookLeft:: @ 81A5DAF
	face_left
	delay_16
	face_original_direction
	step_end

ContestHall_Movement_AudienceMemberLookUp:: @ 81A5DB3
	face_up
	delay_16
	face_original_direction
	step_end

ContestHall_Movement_AudienceMemberLookRight:: @ 81A5DB7
	face_right
	delay_16
	face_original_direction
	step_end

ContestHall_Movement_AudienceMemberLookDown:: @ 81A5DBB
	face_down
	delay_16
	face_original_direction
	step_end

ContestHall_Movement_Player4FaceUp:: @ 81A5DBF
	face_up
	step_end

ContestHall_Movement_MCLookAtJudge:: @ 81A5DC1
	face_up
	delay_16
	walk_in_place_faster_right
	step_end

ContestHall_Movement_JudgeLookAtMC:: @ 81A5DC5
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

ContestHall_Movement_MCWalkInPlaceDown:: @ 81A5DCA
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

ContestHall_Movement_Player1WalkToCenter:: @ 81A5DCE
	walk_up
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

ContestHall_Movement_Player1WalkBack:: @ 81A5DD4
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_in_place_faster_up
	step_end

ContestHall_Movement_Player2WalkToCenter:: @ 81A5DDA
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

ContestHall_Movement_Player2WalkBack:: @ 81A5DDE
	walk_fast_left
	walk_fast_down
	walk_in_place_faster_up
	step_end

ContestHall_Movement_Player3WalkToCenter:: @ 81A5DE2
	walk_up
	walk_left
	walk_in_place_faster_up
	step_end

ContestHall_Movement_Player3WalkBack:: @ 81A5DE6
	walk_fast_right
	walk_fast_down
	walk_in_place_faster_up
	step_end

ContestHall_Movement_Player4WalkToCenter:: @ 81A5DEA
	walk_up
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

ContestHall_Movement_Player4WalkBack:: @ 81A5DF0
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_in_place_faster_up
	step_end

ContestHall_Movement_Player1ApproachForPrize:: @ 81A5DF6
	walk_right
	walk_right
	walk_up
	step_end

ContestHall_Movement_Player2ApproachForPrize:: @ 81A5DFA
	walk_up
	step_end

VerdanturfTown_ContestLobby_Text_ContestReception:: @ 81A5DFC
FallarborTown_ContestLobby_Text_ContestReception:: @ 81A5DFC
SlateportCity_ContestLobby_Text_ContestReception:: @ 81A5DFC
LilycoveCity_ContestLobby_Text_ContestReception:: @ 81A5DFC
ContestLobby_Text_ContestReception:: @ 81A5DFC
	.string "Hallo! Wir nehmen Anmeldungen für die\n"
	.string "{STR_VAR_1}-KLASSE POKéMON\l"
	.string "WETTBEWERBE entgegen.$"

VerdanturfTown_ContestLobby_Text_EnterContest1:: @ 81A5E46
FallarborTown_ContestLobby_Text_EnterContest1:: @ 81A5E46
SlateportCity_ContestLobby_Text_EnterContest1:: @ 81A5E46
LilycoveCity_ContestLobby_Text_EnterContest1:: @ 81A5E46
ContestLobby_Text_EnterContest1:: @ 81A5E46
	.string "Soll eines deiner POKéMON an einem der\n"
	.string "WETTBEWERBE teilnehmen?$"

VerdanturfTown_ContestLobby_Text_WhichTopic1:: @ 81A5E7C
FallarborTown_ContestLobby_Text_WhichTopic1:: @ 81A5E7C
SlateportCity_ContestLobby_Text_WhichTopic1:: @ 81A5E7C
LilycoveCity_ContestLobby_Text_WhichTopic1:: @ 81A5E7C
ContestLobby_Text_WhichTopic1:: @ 81A5E7C
	.string "Welches Thema möchtest du dir ansehen?$"

VerdanturfTown_ContestLobby_Text_ExplainContests:: @ 81A5E98
FallarborTown_ContestLobby_Text_ExplainContests:: @ 81A5E98
SlateportCity_ContestLobby_Text_ExplainContests:: @ 81A5E98
LilycoveCity_ContestLobby_Text_ExplainContests:: @ 81A5E98
ContestLobby_Text_ExplainContests:: @ 81A5E98
	.string "In einem POKéMON WETTBEWERB zeigen\n"
	.string "4 TRAINER jeweils eines ihrer POKéMON\l"
	.string "einer Jury.\p"
	.string "Der WETTBEWERB besteht aus zwei\n"
	.string "Durchläufen.\p"
	.string "Im ersten Durchlauf wird geprüft, wie\n"
	.string "gut das POKéMON beim Publikum ankommt.\p"
	.string "Im zweiten Durchlauf muss das POKéMON\n"
	.string "mit der Ausdruckskraft seiner Attacken\l"
	.string "überzeugen.\p"
	.string "Die Attacken müssen sorgfältig gewählt\n"
	.string "werden, damit sie dem JUROR ins Auge\l"
	.string "fallen und das Publikum begeistern. Ver-\l"
	.string "suche, die Attacken gut zu platzieren.\p"
	.string "Am Ende werden die Ergebnisse beider\n"
	.string "Durchläufe addiert.\p"
	.string "Das POKéMON mit dem besten Ergebnis\n"
	.string "wird zum Gewinner erklärt.$"

VerdanturfTown_ContestLobby_Text_ExplainContestTypes:: @ 81A609B
FallarborTown_ContestLobby_Text_ExplainContestTypes:: @ 81A609B
SlateportCity_ContestLobby_Text_ExplainContestTypes:: @ 81A609B
LilycoveCity_ContestLobby_Text_ExplainContestTypes:: @ 81A609B
ContestLobby_Text_ExplainContestTypes:: @ 81A609B
	.string "Es gibt fünf verschiedene WETTBEWERBE.\p"
	.string "COOLNESS, SCHÖNHEIT, ANMUT, KLUGHEIT\n"
	.string "und STÄRKE heißen die Kategorien.\p"
	.string "Wähle einen WETTBEWERB, der deinem\n"
	.string "POKéMON am besten liegt.$"

VerdanturfTown_ContestLobby_Text_ExplainContestRanks:: @ 81A613F
FallarborTown_ContestLobby_Text_ExplainContestRanks:: @ 81A613F
SlateportCity_ContestLobby_Text_ExplainContestRanks:: @ 81A613F
LilycoveCity_ContestLobby_Text_ExplainContestRanks:: @ 81A613F
ContestLobby_Text_ExplainContestRanks:: @ 81A613F
	.string "Die POKéMON WETTBEWERBE sind in vier\n"
	.string "Klassen aufgeteilt.\p"
	.string "NORMAL, SUPER, HYPER und MASTER.\p"
	.string "In der NORMAL-KLASSE kann jedes\n"
	.string "POKéMON antreten.\p"
	.string "Jedes POKéMON, das die NORMAL-KLASSE\n"
	.string "gewonnen hat, kann in der SUPER-KLASSE\l"
	.string "derselben Kategorie antreten.\p"
	.string "Genauso kann das POKéMON, das in der\n"
	.string "SUPER-KLASSE gewonnen hat, in der\l"
	.string "HYPER-KLASSE und nach einem Sieg\p"
	.string "dort in der MASTER-KLASSE antreten.\n"
	.string "Immer in derselben Kategorie.\p"
	.string "Ein POKéMON, das in der MASTER-KLASSE\n"
	.string "gewonnen hat, kann sooft es sein\l"
	.string "TRAINER mag, wieder dort antreten.$"

VerdanturfTown_ContestLobby_Text_EnterWhichPokemon1:: @ 81A6319
FallarborTown_ContestLobby_Text_EnterWhichPokemon1:: @ 81A6319
SlateportCity_ContestLobby_Text_EnterWhichPokemon1:: @ 81A6319
LilycoveCity_ContestLobby_Text_EnterWhichPokemon1:: @ 81A6319
ContestLobby_Text_EnterWhichPokemon1:: @ 81A6319
	.string "Welches POKéMON soll teilnehmen?$"

ContestLobby_Text_GetContestPassInVerdanturf:: @ 81A6340
	.string "Jeder, der eine WETTBEWERBSKARTE\n"
	.string "besitzt, darf teilnehmen.\p"
	.string "Du bekommst die WETTBEWERBSKARTE\n"
	.string "kostenlos in der WETTBEWERBSHALLE für\l"
	.string "die NORMAL-KLASSE in WIESENFLUR.\p"
	.string "Bitte hol dir die KARTE dort ab und komm\n"
	.string "dann wieder.$"

LilycoveCity_ContestLobby_Text_RegistrationsFromFourNeedContestPass:: @ 81A63F4
	.string "Ich akzeptiere nur Anmeldungen von\n"
	.string "vier Spielern, die via Link verbunden\l"
	.string "sind und am POKéMON WETTBEWERB\l"
	.string "teilnehmen wollen.\p"
	.string "Jeder, der eine WETTBEWERBSKARTE\n"
	.string "besitzt, darf teilnehmen.\p"
	.string "Du bekommst die WETTBEWERBSKARTE\n"
	.string "kostenlos in der WETTBEWERBSHALLE für\l"
	.string "die NORMAL-KLASSE in WIESENFLUR.\p"
	.string "Bitte hol dir die KARTE dort ab und komm\n"
	.string "dann wieder.$"

ContestLobby_Text_OfferContestPass:: @ 81A64F4
	.string "Jeder, der eine WETTBEWERBSKARTE\n"
	.string "besitzt, darf teilnehmen.\p"
	.string "Wenn du keine hast, kann ich dir sofort\n"
	.string "eine ausstellen.\p"
	.string "Möchtest du eine WETTBEWERBSKARTE\n"
	.string "haben?$"

ContestLobby_Text_HereIsYourContestPass:: @ 81A6583
	.string "Bitte schön!$"

ContestLobby_Text_AlreadyIssuedContestPass:: @ 81A6590
	.string "Oh!\p"
	.string "Aber du besitzt ja bereits eine WETT-\n"
	.string "BEWERBSKARTE, {PLAYER}.\p"
	.string "Bitte bring die KARTE das nächste Mal\n"
	.string "mit.$"

ContestLobby_Text_ComeBackToEnterContest:: @ 81A65EA
	.string "Bitte komm vorbei, wann immer du an\n"
	.string "einem WETTBEWERB teilnehmen möchtest.$"

VerdanturfTown_ContestLobby_Text_EnterWhichContest1:: @ 81A6623
FallarborTown_ContestLobby_Text_EnterWhichContest1:: @ 81A6623
SlateportCity_ContestLobby_Text_EnterWhichContest1:: @ 81A6623
LilycoveCity_ContestLobby_Text_EnterWhichContest1:: @ 81A6623
ContestLobby_Text_EnterWhichContest1:: @ 81A6623
	.string "An welchem WETTBEWERB möchtest du\n"
	.string "teilnehmen?$"

FallarborTown_ContestLobby_Text_MonNotQualifiedForRank:: @ 81A664A
SlateportCity_ContestLobby_Text_MonNotQualifiedForRank:: @ 81A664A
LilycoveCity_ContestLobby_Text_MonNotQualifiedForRank:: @ 81A664A
ContestLobby_Text_MonNotQualifiedForRank:: @ 81A664A
	.string "Tut mir schrecklich Leid, aber dein\n"
	.string "POKéMON kann hier noch nicht\l"
	.string "antreten...$"

VerdanturfTown_ContestLobby_Text_EggCannotTakePart:: @ 81A669F
FallarborTown_ContestLobby_Text_EggCannotTakePart:: @ 81A669F
SlateportCity_ContestLobby_Text_EggCannotTakePart:: @ 81A669F
LilycoveCity_ContestLobby_Text_EggCannotTakePart:: @ 81A669F
ContestLobby_Text_EggCannotTakePart:: @ 81A669F
	.string "Tut mit Leid, aber ein EI kann nicht an\n"
	.string "einem WETTBEWERB teilnehmen.$"

VerdanturfTown_ContestLobby_Text_MonInNoConditionForContest:: @ 81A66DC
FallarborTown_ContestLobby_Text_MonInNoConditionForContest:: @ 81A66DC
SlateportCity_ContestLobby_Text_MonInNoConditionForContest:: @ 81A66DC
LilycoveCity_ContestLobby_Text_MonInNoConditionForContest:: @ 81A66DC
ContestLobby_Text_MonInNoConditionForContest:: @ 81A66DC
	.string "Dein POKéMON ist nicht in der Lage, an\n"
	.string "einem WETTBEWERB teilzunehmen...$"

VerdanturfTown_ContestLobby_Text_AlreadyWonEnterAnyway:: @ 81A6724
FallarborTown_ContestLobby_Text_AlreadyWonEnterAnyway:: @ 81A6724
SlateportCity_ContestLobby_Text_AlreadyWonEnterAnyway:: @ 81A6724
LilycoveCity_ContestLobby_Text_AlreadyWonEnterAnyway:: @ 81A6724
ContestLobby_Text_AlreadyWonEnterAnyway:: @ 81A6724
	.string "Oh, aber das BAND...\p"
	.string "Dein POKéMON hat diesen WETTBEWERB\n"
	.string "schon einmal gewonnen, oder?\p"
	.string "Möchtest du es trotzdem für diesen\n"
	.string "WETTBEWERB anmelden?$"

VerdanturfTown_ContestLobby_Text_ConfirmContestMon:: @ 81A67A3
FallarborTown_ContestLobby_Text_ConfirmContestMon:: @ 81A67A3
SlateportCity_ContestLobby_Text_ConfirmContestMon:: @ 81A67A3
LilycoveCity_ContestLobby_Text_ConfirmContestMon:: @ 81A67A3
ContestLobby_Text_ConfirmContestMon:: @ 81A67A3
	.string "Ist das dein WETTBEWERBS-POKéMON?$"

VerdanturfTown_ContestLobby_Text_YourMonIsEntryNum4:: @ 81A67C1
FallarborTown_ContestLobby_Text_YourMonIsEntryNum4:: @ 81A67C1
SlateportCity_ContestLobby_Text_YourMonIsEntryNum4:: @ 81A67C1
LilycoveCity_ContestLobby_Text_YourMonIsEntryNum4:: @ 81A67C1
ContestLobby_Text_YourMonIsEntryNum4:: @ 81A67C1
	.string "Okay, dein POKéMON wird an diesem\n"
	.string "WETTBEWERB teilnehmen.\p"
	.string "Dein POKéMON ist die Nummer 4.\n"
	.string "Der WETTBEWERB wird in Kürze starten.$"

VerdanturfTown_ContestLobby_Text_ComeThroughHere:: @ 81A6832
FallarborTown_ContestLobby_Text_ComeThroughHere:: @ 81A6832
SlateportCity_ContestLobby_Text_ComeThroughHere:: @ 81A6832
LilycoveCity_ContestLobby_Text_ComeThroughHere:: @ 81A6832
	.string "Bitte folge mir, und viel Glück!$"

VerdanturfTown_ContestLobby_Text_PokemonWonWeHavePrize:: @ 81A685A
FallarborTown_ContestLobby_Text_PokemonWonWeHavePrize:: @ 81A685A
SlateportCity_ContestLobby_Text_PokemonWonWeHavePrize:: @ 81A685A
LilycoveCity_ContestLobby_Text_PokemonWonWeHavePrize:: @ 81A685A
ContestLobby_Text_PokemonWonWeHavePrize:: @ 81A685A
	.string "Herzlichen Glückwunsch! Dein POKéMON\n"
	.string "hat den WETTBEWERB gewonnen!\p"
	.string "Und hier haben wir deinen Preis.\n"
	.string "Bitte, komm hier herüber!$"

VerdanturfTown_ContestLobby_Text_ComeBackForPrizeLater:: @ 81A68C6
FallarborTown_ContestLobby_Text_ComeBackForPrizeLater:: @ 81A68C6
SlateportCity_ContestLobby_Text_ComeBackForPrizeLater:: @ 81A68C6
LilycoveCity_ContestLobby_Text_ComeBackForPrizeLater:: @ 81A68C6
ContestLobby_Text_ComeBackForPrizeLater:: @ 81A68C6
	.string "Bitte hole deinen Preis später ab.$"

ContestHall_Text_GettingStartedParticipantsAsFollows:: @ 81A68F0
	.string "MC: Hallo! Wir fangen nun mit einem \n"
	.string "{STR_VAR_3}-KLASSE POKéMON {STR_VAR_2}-\l"
	.string "WETTBEWERB an!\p"
	.string "Die folgenden TRAINER und ihre POKéMON\n"
	.string "nehmen teil:$"

ContestHall_Text_GettingStartedParticipantsAsFollowsLink:: @ 81A6976
	.string "MC: Hallo! Wir fangen nun mit einem \n"
	.string "4-Spieler POKéMON {STR_VAR_2}-\l"
	.string "WETTBEWERB via Link an!\p"
	.string "Die folgenden TRAINER und ihre POKéMON\n"
	.string "nehmen teil:$"

ContestHall_Text_EntryXTrainersMon:: @ 81A6A04
	.string "MC: Teilnehmer Nr. {STR_VAR_2}!\n"
	.string "{STR_VAR_3} von {STR_VAR_1}!$"

ContestHall_Text_SeenContestantsAudienceWillVote:: @ 81A6A1F
	.string "MC: Nun haben wir alle vier teilnehmenden\n"
	.string "POKéMON gesehen.\p"
	.string "Zeit für die erste Bewertung!\p"
	.string "Das Publikum entscheidet, welches\n"
	.string "POKéMON am besten gefällt.\p"
	.string "Und ohne weitere Verzögerung kommen\n"
	.string "wir zu der Bewertung!$"

ContestHall_Text_VotingUnderWay:: @ 81A6AE1
	.string "Bewertung läuft...$"

ContestHall_Text_VotingCompleteLetsAppeal:: @ 81A6AF5
	.string "Die Bewertung ist nun abgeschlossen!\p"
	.string "Während diese ausgewertet wird, kommen\n"
	.string "wir zum zweiten Durchlauf!\p"
	.string "Im zweiten Durchlauf zeigen uns die\n"
	.string "Kontrahenten die Ausdruckskraft\l"
	.string "ihrer Attacken!\p"
	.string "Hoffen wir, dass sie uns mit ihren Vor-\n"
	.string "führungen den Atem rauben!\p"
	.string "Hoffen wir auf Enthusiasmus!\n"
	.string "Lasst die Vorführung beginnen!$"

ContestHall_Text_ThatsItForJudging:: @ 81A6C06
	.string "MC: Die Bewertung ist auch hier beendet!$"

ContestHall_Text_ThankYouForAppeals:: @ 81A6C21
	.string "Herzlichen Dank an die Teilnehmer für\n"
	.string "ihre wunderbare Vorführung!\p"
	.string "Damit ist die Bewertung abgeschlossen!\n"
	.string "Vielen Dank für alles!$"

ContestHall_Text_JudgeLooksReady:: @ 81A6C9D
	.string "Kommen wir nun zu dem, was unseren Puls\n"
	.string "höher schlagen lässt: Die Bekanntgabe\l"
	.string "der Gewinner.\p"
	.string "Der JUROR scheint für die Bekanntgabe\n"
	.string "bereit zu sein!$"

ContestHall_Text_WeWillNowDeclareWinner:: @ 81A6D16
	.string "JUROR: Ich werde nun den Sieger\n"
	.string "bekannt geben!$"

ContestHall_Text_CongratsTrainerXandMon:: @ 81A6D3C
	.string "MC: Teilnehmer Nr. {STR_VAR_2}!\p"
	.string "{STR_VAR_3} und {STR_VAR_1}!\n"
	.string "Herzlichen Glückwunsch!$"

ContestHall_Text_ConferRibbonAsPrize:: @ 81A6D6A
	.string "Wir überreichen dir hiermit dieses BAND\n"
	.string "als Zeichen deines Sieges!$"

ContestHall_Text_ReceivedRibbon:: @ 81A6D96
	.string "{PLAYER} erhält ein BAND.$"

ContestHall_Text_PutRibbonOnMon:: @ 81A6DAC
	.string "{PLAYER} steckt {STR_VAR_1} das\n"
	.string "BAND an.$"

ContestHall_Text_AcceptYourPrize:: @ 81A6DC5
	.string "MC: Bitte schön!\n"
	.string "Bitte, dies ist dein Preis!$"

ContestHall_Text_CongratsPleaseCompeteAgain:: @ 81A6DF1
	.string "MC: Herzlichen Glückwunsch!\n"
	.string "Komm bald wieder!$"

ContestHall_Text_PickUpPrizeAtCounterLater:: @ 81A6E1F
	.string "Bitte hole deinen Preis später an der\n"
	.string "Rezeption ab.\l"
	.string "Und nimm bald wieder teil!$"
