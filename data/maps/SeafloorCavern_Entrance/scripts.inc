SeafloorCavern_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SeafloorCavern_Entrance_OnResume
	.byte 0

SeafloorCavern_Entrance_OnResume:
	setdivewarp MAP_UNDERWATER_SEAFLOOR_CAVERN, WARP_ID_NONE, 6, 5
	setescapewarp MAP_UNDERWATER_SEAFLOOR_CAVERN, WARP_ID_NONE, 6, 5
	end
