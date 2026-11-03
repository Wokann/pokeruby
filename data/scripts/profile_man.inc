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
	.string "Hello there, TRAINER!\n"
	.string "You've got a wonderful smile, there.\p"
	.string "I have a hobby - collecting the profiles\n"
	.string "of POKéMON TRAINERS.$"

ProfileMan_Text_MayISeeYourProfile:: @ 81B1D10
	.string "So, how about it?\n"
	.string "May I see your profile?$"

ProfileMan_Text_EasyChatExplanation:: @ 81B1D3A
	.string "You make your own profile by putting\n"
	.string "together four words or phrases.\p"
	.string "Here, I'll show you an example of a\n"
	.string "profile using four pieces of text.\p"
	.string "You can switch those four pieces with\n"
	.string "other text pieces any which way you\l"
	.string "like to make your own profile.\p"
	.string "There are a lot of text pieces that you\n"
	.string "can use.\p"
	.string "They are arranged in groups like\n"
	.string "POKéMON, lifestyles, and hobbies so\l"
	.string "it is easier to look them up.\p"
	.string "So, first, choose the group of text\n"
	.string "pieces to display a list of choices.\p"
	.string "Then, pick the choice you want.\p"
	.string "Repeat for the remaining text choices,\n"
	.string "and you'll have your very own profile.$"

UnknownString_81B1F7A: @ 81B1F7A
	.string "$"

ProfileMan_Text_LetsSeeItThen:: @ 81B1F7B
	.string "Yes! Thank you!\n"
	.string "May I see your profile?$"

ProfileMan_Text_ImagineYouWouldHaveWonderfulProfile:: @ 81B1FA3
	.string "Oh, no, really?\p"
	.string "I imagine someone like you would have\n"
	.string "a wonderful profile...$"

ProfileMan_Text_NotIntoItRightNow:: @ 81B1FF0
	.string "Oh? You're not into it right now?\p"
	.string "Well, anytime is good by me!$"

ProfileMan_Text_YouHaveWonderfulSmile:: @ 81B202F
	.string "Hello there, TRAINER!\n"
	.string "You've got a wonderful smile.$"

ProfileMan_Text_MayISeeYourNewProfile:: @ 81B2063
	.string "May I see your new profile?$"

ProfileMan_Text_EvenBetterThanLastProfile:: @ 81B207F
	.string "Yes! Thank you!\p"
	.string "I hope it's even better than the profile\n"
	.string "you showed me before.$"

ProfileMan_Text_LikeProfileWayItIs:: @ 81B20CE
	.string "Oh, you like your profile the way it is.\p"
	.string "I don't blame you - it's a wonderful\n"
	.string "profile the way it is now.$"

ProfileMan_Text_FantasticProfile:: @ 81B2137
	.string "F-fantastic!\p"
	.string "Your profile, it's wonderful!\n"
	.string "It really says what you're about.\p"
	.string "Why, anyone hearing this profile would\n"
	.string "be captivated by you!\p"
	.string "Thank you!$"

ProfileMan_Text_YouKnowSecretSaying:: @ 81B21CC
	.string "Oh?\n"
	.string "You know the secret saying!\p"
	.string "That means you're now a fellow member\n"
	.string "of the MYSTERY EVENT CLUB!$"
