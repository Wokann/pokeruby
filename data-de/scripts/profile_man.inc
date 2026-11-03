ProfileMan_EventScript_Man:: @ 81B1B14
	lock
	faceplayer
	goto_if_set FLAG_SYS_CHAT_USED, ProfileMan_EventScript_GivenProfileBefore
	msgbox ProfileMan_Text_CollectTrainerProfiles, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeProfile
	end

ProfileMan_EventScript_AskToSeeProfile:: @ 81B1B2D
	msgbox ProfileMan_Text_MayISeeYourProfile, MSGBOX_DEFAULT
	multichoice 17, 6, MULTI_YESNOINFO_2, FALSE
	switch VAR_RESULT
	case 0, ProfileMan_EventScript_CreateProfile
	case 1, ProfileMan_EventScript_DeclineShowProfile
	case 2, ProfileMan_EventScript_Info
	case MULTI_B_PRESSED, ProfileMan_EventScript_DeclineShowProfile
	end

ProfileMan_EventScript_Info:: @ 81B1B6C
	msgbox ProfileMan_Text_EasyChatExplanation, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeProfile
	end

ProfileMan_EventScript_CreateProfile:: @ 81B1B7A
	msgbox ProfileMan_Text_LetsSeeItThen, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	call_if_eq VAR_0x8004, TRUE, PetalburgCity_PokemonCenter_1F_EventScript_1B1C77
	goto_if_eq VAR_RESULT, FALSE, ProfileMan_EventScript_CancelShowProfile
	goto_if_eq VAR_RESULT, TRUE, ProfileMan_EventScript_ShowProfile
	end

ProfileMan_EventScript_CancelShowProfile:: @ 81B1BB1
	msgbox ProfileMan_Text_NotIntoItRightNow, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_ShowProfile:: @ 81B1BBB
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	special ShowEasyChatProfile
	waitmessage
	delay 80
	msgbox ProfileMan_Text_FantasticProfile, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_DeclineShowProfile:: @ 81B1BD1
	msgbox ProfileMan_Text_ImagineYouWouldHaveWonderfulProfile, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_GivenProfileBefore:: @ 81B1BDB
	msgbox ProfileMan_Text_YouHaveWonderfulSmile, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeNewProfile
	end

ProfileMan_EventScript_AskToSeeNewProfile:: @ 81B1BE9
	msgbox ProfileMan_Text_MayISeeYourNewProfile, MSGBOX_DEFAULT
	multichoice 17, 6, MULTI_YESNOINFO_2, FALSE
	switch VAR_RESULT
	case 0, ProfileMan_EventScript_CreateNewProfile
	case 1, ProfileMan_EventScript_DeclineNewProfile
	case 2, ProfileMan_EventScript_InfoNewProfile
	case MULTI_B_PRESSED, ProfileMan_EventScript_DeclineNewProfile
	end

ProfileMan_EventScript_InfoNewProfile:: @ 81B1C28
	msgbox ProfileMan_Text_EasyChatExplanation, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeNewProfile
	end

ProfileMan_EventScript_CreateNewProfile:: @ 81B1C36
	msgbox ProfileMan_Text_EvenBetterThanLastProfile, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	call_if_eq VAR_0x8004, TRUE, PetalburgCity_PokemonCenter_1F_EventScript_1B1C77
	goto_if_eq VAR_RESULT, FALSE, ProfileMan_EventScript_CancelShowProfile
	goto_if_eq VAR_RESULT, TRUE, ProfileMan_EventScript_ShowProfile
	end

ProfileMan_EventScript_DeclineNewProfile:: @ 81B1C6D
	msgbox ProfileMan_Text_LikeProfileWayItIs, MSGBOX_DEFAULT
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_1B1C77:: @ 81B1C77
	goto_if_unset FLAG_BADGE05_GET, PetalburgCity_PokemonCenter_1F_EventScript_1B1C96
	goto_if_set FLAG_SYS_MYSTERY_EVENT_ENABLE, PetalburgCity_PokemonCenter_1F_EventScript_1B1C96
	setflag FLAG_SYS_MYSTERY_EVENT_ENABLE
	msgbox ProfileMan_Text_YouKnowSecretSaying, MSGBOX_SIGN
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_1B1C96:: @ 81B1C96
	return

ProfileMan_Text_CollectTrainerProfiles:: @ 81B1C97
	.string "Hallo, du! TRAINER!\n"
	.string "Du hast ein wundervolles Lächeln.\p"
	.string "Ich habe ein Hobby: Ich sammle die\n"
	.string "Profile von POKéMON-TRAINERN.$"

ProfileMan_Text_MayISeeYourProfile:: @ 81B1D10
	.string "Nun, wie sieht es aus?\n"
	.string "Darf ich dein Profil sehen?$"

ProfileMan_Text_EasyChatExplanation:: @ 81B1D3A
	.string "Du erstellst dir dein eigenes Profil,\n"
	.string "indem du 4 Worte oder Phrasen\l"
	.string "zusammenstellst.\p"
	.string "Ich gebe dir ein Beispiel für ein Profil\n"
	.string "mit vier Begriffen.\p"
	.string "Du kannst diese vier Begriffe mit\n"
	.string "anderen Begriffen tauschen, ganz\l"
	.string "so, wie du dein Profil haben möchtest.\p"
	.string "Dir stehen sehr viele Begriffe\n"
	.string "zur Verfügung.\p"
	.string "Sie sind nach Gruppen sortiert, wie\n"
	.string "POKéMON, Lifestyle und Hobbies. So\l"
	.string "hast du einen besseren Überblick.\p"
	.string "Wähle zunächst eine Gruppe aus, um\n"
	.string "eine Liste entsprechender Begriffe\p"
	.string "zu öffnen. Dann triffst du deine Wahl.\p"
	.string "Suche dir beliebige Begriffe aus den\n"
	.string "Gruppen aus, um dein ganz persönliches\l"
	.string "Profil zu erstellen.$"

UnknownString_81B1F7A: @ 81B1F7A
	.string "$"

ProfileMan_Text_LetsSeeItThen:: @ 81B1F7B
	.string "Ja! Danke schön!\n"
	.string "Zeigst du mir jetzt dein Profil?$"

ProfileMan_Text_ImagineYouWouldHaveWonderfulProfile:: @ 81B1FA3
	.string "Oh, nein, ehrlich?\p"
	.string "Ich dachte, jemand wie du hätte ein\n"
	.string "wundervolles Profil...$"

ProfileMan_Text_NotIntoItRightNow:: @ 81B1FF0
	.string "Oh! Du bist noch nicht so weit?\p"
	.string "Nun, dann zeig es mir doch später!$"

ProfileMan_Text_YouHaveWonderfulSmile:: @ 81B202F
	.string "Hallo, da drüben! TRAINER!\p"
	.string "Du hast ein wundervolles Lächeln.$"

ProfileMan_Text_MayISeeYourNewProfile:: @ 81B2063
	.string "Darf ich dein neues Profil sehen?$"

ProfileMan_Text_EvenBetterThanLastProfile:: @ 81B207F
	.string "Ja? Danke schön!\p"
	.string "Ich hoffe, das Profil ist besser als das\n"
	.string "vorhergehende.$"

ProfileMan_Text_LikeProfileWayItIs:: @ 81B20CE
	.string "Oh, du magst dein Profil, wie es ist?\p"
	.string "Ich mache dir keine Vorwürfe - so, wie\n"
	.string "es jetzt ist, ist das Profil wunderbar.$"

ProfileMan_Text_FantasticProfile:: @ 81B2137
	.string "Fa-fantastisch!\p"
	.string "Dein Profil... Einfach wunderbar!\n"
	.string "Es sagt wirklich alles über dich aus.\p"
	.string "Jeder, der dieses Profil sieht, wird\n"
	.string "von dir entzückt sein!\p"
	.string "Danke schön.$"

ProfileMan_Text_YouKnowSecretSaying:: @ 81B21CC
	.string "Oh!\n"
	.string "Du kennst die Losung!!\p"
	.string "Das bedeutet, dass du ein Mitglied des\n"
	.string "CLUB des GEHEIMGESCHEHENS bist!$"
