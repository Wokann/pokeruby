MtPyre_5F_MapScripts::
	.byte 0

MtPyre_5F_EventScript_Tasha::
	trainerbattle_single TRAINER_TASHA, MtPyre_5F_Text_TashaIntro, MtPyre_5F_Text_TashaDefeat
	msgbox MtPyre_5F_Text_TashaPostBattle, MSGBOX_AUTOCLOSE
	end
