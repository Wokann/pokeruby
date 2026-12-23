MagmaHideout_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MagmaHideout_B1F_OnResume
	.byte 0

MagmaHideout_B1F_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, MagmaHideout_B1F_EventScript_RemoveElectrode
	end

MagmaHideout_B1F_EventScript_RemoveElectrode::
	removeobject VAR_LAST_TALKED
	return
