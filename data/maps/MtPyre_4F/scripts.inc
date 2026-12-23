MtPyre_4F_MapScripts::
	.byte 0

MtPyre_4F_EventScript_Atsushi::
	trainerbattle_single TRAINER_ATSUSHI, MtPyre_4F_Text_AtsushiIntro, MtPyre_4F_Text_AtsushiDefeat
	msgbox MtPyre_4F_Text_AtsushiPostBattle, MSGBOX_AUTOCLOSE
	end
