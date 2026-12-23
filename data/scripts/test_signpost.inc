	msgbox Text_TestWelcomeToPokemonWorld, MSGBOX_NPC
	end

EventScript_TestSignpostMsg::
	msgbox Text_ThisIsATestSignpostMsg, MSGBOX_SIGN
	end

	end

	msgbox Text_TestCoordinateCheckEvent, MSGBOX_SIGN
	end

	lockall
	call PlayersHouse_2F_EventScript_SetWallClock
	releaseall
	end

	lockall
	braillemsgbox Underwater_SealedChamber_Braille_GoUpHere
	releaseall
	end

Text_TestWelcomeToPokemonWorld:
	@ This is a test message!
	@ Welcome to the world of Pokémon!
	.string "テストよう　メッセージです！\n"
	.string "ポケモンの　せかいへ　ようこそ！$"

Text_ThisIsATestSignpostMsg::
	@ This is a test message!
	@ This is a sign.
	.string "テストよう　メッセージです！\n"
	.string "かんばん　です$"

Text_TestCoordinateCheckEvent:
	@ This is a test message!
	@ This is a coordinate-check event.
	.string "テストよう　メッセージです！\n"
	.string "ざひょう　チェックの　イベントです$"
