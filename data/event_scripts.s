#include "constants/global.h"
#include "constants/battle.h"
#include "constants/battle_tower.h"
#include "constants/cable_club.h"
#include "constants/coins.h"
#include "constants/comparison_operators.h"
#include "constants/contest.h"
#include "constants/daycare.h"
#include "constants/decorations.h"
#include "constants/easy_chat.h"
#include "constants/field_effects.h"
#include "constants/field_poison.h"
#include "constants/field_specials.h"
#include "constants/field_tasks.h"
#include "constants/flags.h"
#include "constants/game_stat.h"
#include "constants/item.h"
#include "constants/items.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/trainers.h"
#include "constants/songs.h"
#include "constants/sound.h"
#include "constants/species.h"
#include "constants/weather.h"
#include "constants/heal_locations.h"
#include "constants/layouts.h"
#include "constants/vars.h"
#include "constants/metatile_labels.h"
#include "constants/battle_setup.h"
#include "constants/map_scripts.h"
#include "constants/party_menu.h"
#include "constants/pokemon.h"
#include "constants/pokemon_size_record.h"
#include "constants/berry.h"
#include "constants/roulette.h"
#include "constants/script_menu.h"
#include "constants/secret_bases.h"
#include "constants/field_weather.h"
#include "constants/trade.h"
#include "constants/tv.h"
	.include "asm/macros.inc"
	.include "asm/macros/event.inc"
	.include "constants/constants.inc"

	.section script_data, "aw", %progbits

@ 814AE30
	.set ALLOCATE_SCRIPT_CMD_TABLE, 1
	.include "data/script_cmd_table.inc"

	.align 2
gSpecialVars::
	.4byte gSpecialVar_0x8000
	.4byte gSpecialVar_0x8001
	.4byte gSpecialVar_0x8002
	.4byte gSpecialVar_0x8003
	.4byte gSpecialVar_0x8004
	.4byte gSpecialVar_0x8005
	.4byte gSpecialVar_0x8006
	.4byte gSpecialVar_0x8007
	.4byte gSpecialVar_0x8008
	.4byte gSpecialVar_0x8009
	.4byte gSpecialVar_0x800A
	.4byte gSpecialVar_0x800B
	.4byte gSpecialVar_Facing
	.4byte gSpecialVar_Result
	.4byte gSpecialVar_ItemId
	.4byte gSpecialVar_LastTalked
	.4byte gSpecialVar_ContestRank
	.4byte gSpecialVar_ContestCategory

	.purgem def_special
	.set ALLOCATE_SPECIAL_TABLE, 1
	.include "data/specials.inc"

	.align 2
gStdScripts::
	.4byte Std_ObtainItem              @ STD_OBTAIN_ITEM
	.4byte Std_FindItem                @ STD_FIND_ITEM
	.4byte Std_MsgboxNPC               @ MSGBOX_NPC
	.4byte Std_MsgboxSign              @ MSGBOX_SIGN
	.4byte Std_MsgboxDefault           @ MSGBOX_DEFAULT
	.4byte Std_MsgboxYesNo             @ MSGBOX_YESNO
	.4byte Std_MsgboxAutoclose         @ MSGBOX_AUTOCLOSE
	.4byte Std_ObtainDecoration        @ STD_OBTAIN_DECORATION
gStdScripts_End::

	.include "data/maps/PetalburgCity/scripts.inc"
	.include "data/maps/SlateportCity/scripts.inc"
	.include "data/maps/MauvilleCity/scripts.inc"
	.include "data/maps/RustboroCity/scripts.inc"
	.include "data/maps/FortreeCity/scripts.inc"
	.include "data/maps/LilycoveCity/scripts.inc"
	.include "data/maps/MossdeepCity/scripts.inc"
	.include "data/maps/SootopolisCity/scripts.inc"
	.include "data/maps/EverGrandeCity/scripts.inc"
	.include "data/maps/LittlerootTown/scripts.inc"
	.include "data/maps/OldaleTown/scripts.inc"
	.include "data/maps/DewfordTown/scripts.inc"
	.include "data/maps/LavaridgeTown/scripts.inc"
	.include "data/maps/FallarborTown/scripts.inc"
	.include "data/maps/VerdanturfTown/scripts.inc"
	.include "data/maps/PacifidlogTown/scripts.inc"
	.include "data/maps/Route101/scripts.inc"
	.include "data/maps/Route102/scripts.inc"
	.include "data/maps/Route103/scripts.inc"
	.include "data/maps/Route104/scripts.inc"
	.include "data/maps/Route105/scripts.inc"
	.include "data/maps/Route106/scripts.inc"
	.include "data/maps/Route107/scripts.inc"
	.include "data/maps/Route108/scripts.inc"
	.include "data/maps/Route109/scripts.inc"
	.include "data/maps/Route110/scripts.inc"
	.include "data/maps/Route111/scripts.inc"
	.include "data/maps/Route112/scripts.inc"
	.include "data/maps/Route113/scripts.inc"
	.include "data/maps/Route114/scripts.inc"
	.include "data/maps/Route115/scripts.inc"
	.include "data/maps/Route116/scripts.inc"
	.include "data/maps/Route117/scripts.inc"
	.include "data/maps/Route118/scripts.inc"
	.include "data/maps/Route119/scripts.inc"
	.include "data/maps/Route120/scripts.inc"
	.include "data/maps/Route121/scripts.inc"
	.include "data/maps/Route122/scripts.inc"
	.include "data/maps/Route123/scripts.inc"
	.include "data/maps/Route124/scripts.inc"
	.include "data/maps/Route125/scripts.inc"
	.include "data/maps/Route126/scripts.inc"
	.include "data/maps/Route127/scripts.inc"
	.include "data/maps/Route128/scripts.inc"
	.include "data/maps/Route129/scripts.inc"
	.include "data/maps/Route130/scripts.inc"
	.include "data/maps/Route131/scripts.inc"
	.include "data/maps/Route132/scripts.inc"
	.include "data/maps/Route133/scripts.inc"
	.include "data/maps/Route134/scripts.inc"
	.include "data/maps/Underwater_Route124/scripts.inc"
	.include "data/maps/Underwater_Route126/scripts.inc"
	.include "data/maps/Underwater_Route127/scripts.inc"
	.include "data/maps/Underwater_Route128/scripts.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_2F/scripts.inc"
	.include "data/maps/LittlerootTown_MaysHouse_1F/scripts.inc"
	.include "data/maps/LittlerootTown_MaysHouse_2F/scripts.inc"
	.include "data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc"
	.include "data/maps/OldaleTown_House1/scripts.inc"
	.include "data/maps/OldaleTown_House2/scripts.inc"
	.include "data/maps/OldaleTown_PokemonCenter_1F/scripts.inc"
	.include "data/maps/OldaleTown_PokemonCenter_2F/scripts.inc"
	.include "data/maps/OldaleTown_Mart/scripts.inc"
	.include "data/maps/DewfordTown_House1/scripts.inc"
	.include "data/maps/DewfordTown_PokemonCenter_1F/scripts.inc"
	.include "data/maps/DewfordTown_PokemonCenter_2F/scripts.inc"
	.include "data/maps/DewfordTown_Gym/scripts.inc"
	.include "data/maps/DewfordTown_Hall/scripts.inc"
	.include "data/maps/DewfordTown_House2/scripts.inc"
	.include "data/maps/LavaridgeTown_HerbShop/scripts.inc"
	.include "data/maps/LavaridgeTown_Gym_1F/scripts.inc"
	.include "data/maps/LavaridgeTown_Gym_B1F/scripts.inc"
	.include "data/maps/LavaridgeTown_House/scripts.inc"
	.include "data/maps/LavaridgeTown_Mart/scripts.inc"
	.include "data/maps/LavaridgeTown_PokemonCenter_1F/scripts.inc"
	.include "data/maps/LavaridgeTown_PokemonCenter_2F/scripts.inc"
	.include "data/maps/FallarborTown_Mart/scripts.inc"
	.include "data/maps/FallarborTown_ContestLobby/scripts.inc"
	.include "data/maps/FallarborTown_ContestHall/scripts.inc"
	.include "data/maps/FallarborTown_PokemonCenter_1F/scripts.inc"
	.include "data/maps/FallarborTown_PokemonCenter_2F/scripts.inc"
	.include "data/maps/FallarborTown_CozmosHouse/scripts.inc"
	.include "data/maps/FallarborTown_MoveRelearnersHouse/scripts.inc"
	.include "data/maps/VerdanturfTown_ContestLobby/scripts.inc"
	.include "data/maps/VerdanturfTown_ContestHall/scripts.inc"
	.include "data/maps/VerdanturfTown_Mart/scripts.inc"
	.include "data/maps/VerdanturfTown_PokemonCenter_1F/scripts.inc"
	.include "data/maps/VerdanturfTown_PokemonCenter_2F/scripts.inc"
	.include "data/maps/VerdanturfTown_WandasHouse/scripts.inc"
	.include "data/maps/VerdanturfTown_FriendshipRatersHouse/scripts.inc"
	.include "data/maps/VerdanturfTown_House/scripts.inc"
	.include "data/maps/PacifidlogTown_PokemonCenter_1F/scripts.inc"
	.include "data/maps/PacifidlogTown_PokemonCenter_2F/scripts.inc"
	.include "data/maps/PacifidlogTown_House1/scripts.inc"
	.include "data/maps/PacifidlogTown_House2/scripts.inc"
	.include "data/maps/PacifidlogTown_House3/scripts.inc"
	.include "data/maps/PacifidlogTown_House4/scripts.inc"
	.include "data/maps/PacifidlogTown_House5/scripts.inc"
	.include "data/maps/PetalburgCity_WallysHouse/scripts.inc"
	.include "data/maps/PetalburgCity_Gym/scripts.inc"
	.include "data/maps/PetalburgCity_House1/scripts.inc"
	.include "data/maps/PetalburgCity_House2/scripts.inc"
	.include "data/maps/PetalburgCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/PetalburgCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/PetalburgCity_Mart/scripts.inc"
	.include "data/maps/SlateportCity_SternsShipyard_1F/scripts.inc"
	.include "data/maps/SlateportCity_SternsShipyard_2F/scripts.inc"
	.include "data/maps/SlateportCity_ContestLobby/scripts.inc"
	.include "data/maps/SlateportCity_ContestHall/scripts.inc"
	.include "data/maps/SlateportCity_NameRatersHouse/scripts.inc"
	.include "data/maps/SlateportCity_PokemonFanClub/scripts.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_1F/scripts.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_2F/scripts.inc"
	.include "data/maps/SlateportCity_Harbor/scripts.inc"
	.include "data/maps/SlateportCity_House/scripts.inc"
	.include "data/maps/SlateportCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/SlateportCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/SlateportCity_Mart/scripts.inc"
	.include "data/maps/MauvilleCity_Gym/scripts.inc"
	.include "data/maps/MauvilleCity_BikeShop/scripts.inc"
	.include "data/maps/MauvilleCity_House1/scripts.inc"
	.include "data/maps/MauvilleCity_GameCorner/scripts.inc"
	.include "data/maps/MauvilleCity_House2/scripts.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/MauvilleCity_Mart/scripts.inc"
	.include "data/maps/RustboroCity_DevonCorp_1F/scripts.inc"
	.include "data/maps/RustboroCity_DevonCorp_2F/scripts.inc"
	.include "data/maps/RustboroCity_DevonCorp_3F/scripts.inc"
	.include "data/maps/RustboroCity_Gym/scripts.inc"
	.include "data/maps/RustboroCity_PokemonSchool/scripts.inc"
	.include "data/maps/RustboroCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/RustboroCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/RustboroCity_Mart/scripts.inc"
	.include "data/maps/RustboroCity_Flat1_1F/scripts.inc"
	.include "data/maps/RustboroCity_Flat1_2F/scripts.inc"
	.include "data/maps/RustboroCity_House1/scripts.inc"
	.include "data/maps/RustboroCity_CuttersHouse/scripts.inc"
	.include "data/maps/RustboroCity_House2/scripts.inc"
	.include "data/maps/RustboroCity_Flat2_1F/scripts.inc"
	.include "data/maps/RustboroCity_Flat2_2F/scripts.inc"
	.include "data/maps/RustboroCity_Flat2_3F/scripts.inc"
	.include "data/maps/RustboroCity_House3/scripts.inc"
	.include "data/maps/FortreeCity_House1/scripts.inc"
	.include "data/maps/FortreeCity_Gym/scripts.inc"
	.include "data/maps/FortreeCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/FortreeCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/FortreeCity_Mart/scripts.inc"
	.include "data/maps/FortreeCity_House2/scripts.inc"
	.include "data/maps/FortreeCity_House3/scripts.inc"
	.include "data/maps/FortreeCity_House4/scripts.inc"
	.include "data/maps/FortreeCity_House5/scripts.inc"
	.include "data/maps/FortreeCity_DecorationShop/scripts.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_1F/scripts.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_2F/scripts.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_1F/scripts.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_2F/scripts.inc"
	.include "data/maps/LilycoveCity_ContestLobby/scripts.inc"
	.include "data/maps/LilycoveCity_ContestHall/scripts.inc"
	.include "data/maps/LilycoveCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/LilycoveCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/LilycoveCity_UnusedMart/scripts.inc"
	.include "data/maps/LilycoveCity_PokemonTrainerFanClub/scripts.inc"
	.include "data/maps/LilycoveCity_Harbor/scripts.inc"
	.include "data/maps/LilycoveCity_EmptyMap/scripts.inc"
	.include "data/maps/LilycoveCity_MoveDeletersHouse/scripts.inc"
	.include "data/maps/LilycoveCity_House1/scripts.inc"
	.include "data/maps/LilycoveCity_House2/scripts.inc"
	.include "data/maps/LilycoveCity_House3/scripts.inc"
	.include "data/maps/LilycoveCity_House4/scripts.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_1F/scripts.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_2F/scripts.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_3F/scripts.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_4F/scripts.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_5F/scripts.inc"
	.include "data/maps/LilycoveCity_DepartmentStoreRooftop/scripts.inc"
	.include "data/maps/LilycoveCity_DepartmentStoreElevator/scripts.inc"
	.include "data/maps/MossdeepCity_Gym/scripts.inc"
	.include "data/maps/MossdeepCity_House1/scripts.inc"
	.include "data/maps/MossdeepCity_House2/scripts.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/MossdeepCity_Mart/scripts.inc"
	.include "data/maps/MossdeepCity_House3/scripts.inc"
	.include "data/maps/MossdeepCity_StevensHouse/scripts.inc"
	.include "data/maps/MossdeepCity_House4/scripts.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_1F/scripts.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_2F/scripts.inc"
	.include "data/maps/MossdeepCity_MysteryEventsHouse_1F/scripts.inc"
	.include "data/maps/MossdeepCity_MysteryEventsHouse_B1F/scripts.inc"
	.include "data/maps/SootopolisCity_Gym_1F/scripts.inc"
	.include "data/maps/SootopolisCity_Gym_B1F/scripts.inc"
	.include "data/maps/SootopolisCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/SootopolisCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/SootopolisCity_Mart/scripts.inc"
	.include "data/maps/SootopolisCity_House1/scripts.inc"
	.include "data/maps/SootopolisCity_House2/scripts.inc"
	.include "data/maps/SootopolisCity_House3/scripts.inc"
	.include "data/maps/SootopolisCity_House4/scripts.inc"
	.include "data/maps/SootopolisCity_House5/scripts.inc"
	.include "data/maps/SootopolisCity_House6/scripts.inc"
	.include "data/maps/SootopolisCity_House7/scripts.inc"
	.include "data/maps/SootopolisCity_BarboachAndShroomishHouse/scripts.inc"
	.include "data/maps/EverGrandeCity_SidneysRoom/scripts.inc"
	.include "data/maps/EverGrandeCity_PhoebesRoom/scripts.inc"
	.include "data/maps/EverGrandeCity_GlaciasRoom/scripts.inc"
	.include "data/maps/EverGrandeCity_DrakesRoom/scripts.inc"
	.include "data/maps/EverGrandeCity_ChampionsRoom/scripts.inc"
	.include "data/maps/EverGrandeCity_Hall1/scripts.inc"
	.include "data/maps/EverGrandeCity_Hall2/scripts.inc"
	.include "data/maps/EverGrandeCity_Hall3/scripts.inc"
	.include "data/maps/EverGrandeCity_Hall4/scripts.inc"
	.include "data/maps/EverGrandeCity_Hall5/scripts.inc"
	.include "data/maps/EverGrandeCity_PokemonLeague_1F/scripts.inc"
	.include "data/maps/EverGrandeCity_HallOfFame/scripts.inc"
	.include "data/maps/EverGrandeCity_PokemonCenter_1F/scripts.inc"
	.include "data/maps/EverGrandeCity_PokemonCenter_2F/scripts.inc"
	.include "data/maps/Route104_MrBrineysHouse/scripts.inc"
	.include "data/maps/Route104_PrettyPetalFlowerShop/scripts.inc"
	.include "data/maps/Route111_WinstrateFamilysHouse/scripts.inc"
	.include "data/maps/Route111_OldLadysRestStop/scripts.inc"
	.include "data/maps/Route112_CableCarStation/scripts.inc"
	.include "data/maps/MtChimney_CableCarStation/scripts.inc"
	.include "data/maps/Route114_FossilManiacsHouse/scripts.inc"
	.include "data/maps/Route114_FossilManiacsTunnel/scripts.inc"
	.include "data/maps/Route114_LanettesHouse/scripts.inc"
	.include "data/maps/Route116_TunnelersRestHouse/scripts.inc"
	.include "data/maps/Route117_PokemonDayCare/scripts.inc"
	.include "data/maps/Route121_SafariZoneEntrance/scripts.inc"
	.include "data/maps/MeteorFalls_1F_1R/scripts.inc"
	.include "data/maps/MeteorFalls_1F_2R/scripts.inc"
	.include "data/maps/MeteorFalls_B1F_1R/scripts.inc"
	.include "data/maps/MeteorFalls_B1F_2R/scripts.inc"
	.include "data/maps/RusturfTunnel/scripts.inc"
	.include "data/maps/Underwater_SootopolisCity/scripts.inc"
	.include "data/maps/DesertRuins/scripts.inc"
	.include "data/maps/GraniteCave_1F/scripts.inc"
	.include "data/maps/GraniteCave_B1F/scripts.inc"
	.include "data/maps/GraniteCave_B2F/scripts.inc"
	.include "data/maps/GraniteCave_StevensRoom/scripts.inc"
	.include "data/maps/PetalburgWoods/scripts.inc"
	.include "data/maps/MtChimney/scripts.inc"
	.include "data/maps/JaggedPass/scripts.inc"
	.include "data/maps/FieryPath/scripts.inc"
	.include "data/maps/MtPyre_1F/scripts.inc"
	.include "data/maps/MtPyre_2F/scripts.inc"
	.include "data/maps/MtPyre_3F/scripts.inc"
	.include "data/maps/MtPyre_4F/scripts.inc"
	.include "data/maps/MtPyre_5F/scripts.inc"
	.include "data/maps/MtPyre_6F/scripts.inc"
	.include "data/maps/MtPyre_Exterior/scripts.inc"
	.include "data/maps/MtPyre_Summit/scripts.inc"
	.include "data/maps/AquaHideout_1F/scripts.inc"
	.include "data/maps/AquaHideout_B1F/scripts.inc"
	.include "data/maps/AquaHideout_B2F/scripts.inc"
	.include "data/maps/Underwater_SeafloorCavern/scripts.inc"
	.include "data/maps/SeafloorCavern_Entrance/scripts.inc"
	.include "data/maps/SeafloorCavern_Room1/scripts.inc"
	.include "data/maps/SeafloorCavern_Room2/scripts.inc"
	.include "data/maps/SeafloorCavern_Room3/scripts.inc"
	.include "data/maps/SeafloorCavern_Room4/scripts.inc"
	.include "data/maps/SeafloorCavern_Room5/scripts.inc"
	.include "data/maps/SeafloorCavern_Room6/scripts.inc"
	.include "data/maps/SeafloorCavern_Room7/scripts.inc"
	.include "data/maps/SeafloorCavern_Room8/scripts.inc"
	.include "data/maps/SeafloorCavern_Room9/scripts.inc"
	.include "data/maps/CaveOfOrigin_Entrance/scripts.inc"
	.include "data/maps/CaveOfOrigin_1F/scripts.inc"
	.include "data/maps/CaveOfOrigin_B1F/scripts.inc"
	.include "data/maps/CaveOfOrigin_B2F/scripts.inc"
	.include "data/maps/CaveOfOrigin_B3F/scripts.inc"
	.include "data/maps/CaveOfOrigin_B4F/scripts.inc"
	.include "data/maps/VictoryRoad_1F/scripts.inc"
	.include "data/maps/VictoryRoad_B1F/scripts.inc"
	.include "data/maps/VictoryRoad_B2F/scripts.inc"
	.include "data/maps/ShoalCave_LowTideEntranceRoom/scripts.inc"
	.include "data/maps/ShoalCave_LowTideInnerRoom/scripts.inc"
	.include "data/maps/ShoalCave_LowTideStairsRoom/scripts.inc"
	.include "data/maps/ShoalCave_LowTideLowerRoom/scripts.inc"
	.include "data/maps/ShoalCave_HighTideEntranceRoom/scripts.inc"
	.include "data/maps/ShoalCave_HighTideInnerRoom/scripts.inc"
	.include "data/maps/NewMauville_Entrance/scripts.inc"
	.include "data/maps/NewMauville_Inside/scripts.inc"
	.include "data/maps/AbandonedShip_Deck/scripts.inc"
	.include "data/maps/AbandonedShip_Corridors_1F/scripts.inc"
	.include "data/maps/AbandonedShip_Rooms_1F/scripts.inc"
	.include "data/maps/AbandonedShip_Corridors_B1F/scripts.inc"
	.include "data/maps/AbandonedShip_Rooms_B1F/scripts.inc"
	.include "data/maps/AbandonedShip_Rooms2_B1F/scripts.inc"
	.include "data/maps/AbandonedShip_Underwater1/scripts.inc"
	.include "data/maps/AbandonedShip_Room_B1F/scripts.inc"
	.include "data/maps/AbandonedShip_Rooms2_1F/scripts.inc"
	.include "data/maps/AbandonedShip_CaptainsOffice/scripts.inc"
	.include "data/maps/AbandonedShip_Underwater2/scripts.inc"
	.include "data/maps/AbandonedShip_HiddenFloorCorridors/scripts.inc"
	.include "data/maps/AbandonedShip_HiddenFloorRooms/scripts.inc"
	.include "data/maps/IslandCave/scripts.inc"
	.include "data/maps/AncientTomb/scripts.inc"
	.include "data/maps/Underwater_Route134/scripts.inc"
	.include "data/maps/Underwater_SealedChamber/scripts.inc"
	.include "data/maps/SealedChamber_OuterRoom/scripts.inc"
	.include "data/maps/SealedChamber_InnerRoom/scripts.inc"
	.include "data/maps/ScorchedSlab/scripts.inc"
	.include "data/maps/MagmaHideout_1F/scripts.inc"
	.include "data/maps/MagmaHideout_B1F/scripts.inc"
	.include "data/maps/MagmaHideout_B2F/scripts.inc"
	.include "data/maps/SkyPillar_Entrance/scripts.inc"
	.include "data/maps/SkyPillar_Outside/scripts.inc"
	.include "data/maps/SkyPillar_1F/scripts.inc"
	.include "data/maps/SkyPillar_2F/scripts.inc"
	.include "data/maps/SkyPillar_3F/scripts.inc"
	.include "data/maps/SkyPillar_4F/scripts.inc"
	.include "data/maps/ShoalCave_LowTideIceRoom/scripts.inc"
	.include "data/maps/SkyPillar_5F/scripts.inc"
	.include "data/maps/SkyPillar_Top/scripts.inc"
	.include "data/scripts/shared_secret_base.inc"
	.include "data/maps/BattleColosseum_2P/scripts.inc"
	.include "data/maps/TradeCenter/scripts.inc"
	.include "data/maps/RecordCorner/scripts.inc"
	.include "data/maps/BattleColosseum_4P/scripts.inc"
	.include "data/maps/ContestHall/scripts.inc"
	.include "data/maps/InsideOfTruck/scripts.inc"
	.include "data/maps/SSTidalCorridor/scripts.inc"
	.include "data/maps/SSTidalLowerDeck/scripts.inc"
	.include "data/maps/SSTidalRooms/scripts.inc"
	.include "data/maps/SafariZone_Northwest/scripts.inc"
	.include "data/maps/SafariZone_North/scripts.inc"
	.include "data/maps/SafariZone_Southwest/scripts.inc"
	.include "data/maps/SafariZone_South/scripts.inc"
	.include "data/maps/BattleTower_Outside/scripts.inc"
	.include "data/maps/BattleTower_Lobby/scripts.inc"
	.include "data/maps/BattleTower_Elevator/scripts.inc"
	.include "data/maps/BattleTower_Corridor/scripts.inc"
	.include "data/maps/BattleTower_BattleRoom/scripts.inc"
	.include "data/maps/SouthernIsland_Exterior/scripts.inc"
	.include "data/maps/SouthernIsland_Interior/scripts.inc"
	.include "data/maps/SafariZone_RestHouse/scripts.inc"
	.include "data/maps/Route104_Prototype/scripts.inc"
	.include "data/maps/Route104_PrototypePrettyPetalFlowerShop/scripts.inc"
	.include "data/maps/Route109_SeashoreHouse/scripts.inc"
	.include "data/maps/Route110_TrickHouseEntrance/scripts.inc"
	.include "data/maps/Route110_TrickHouseEnd/scripts.inc"
	.include "data/maps/Route110_TrickHouseCorridor/scripts.inc"
	.include "data/maps/Route110_TrickHousePuzzle1/scripts.inc"
	.include "data/maps/Route110_TrickHousePuzzle2/scripts.inc"
	.include "data/maps/Route110_TrickHousePuzzle3/scripts.inc"
	.include "data/maps/Route110_TrickHousePuzzle4/scripts.inc"
	.include "data/maps/Route110_TrickHousePuzzle5/scripts.inc"
	.include "data/maps/Route110_TrickHousePuzzle6/scripts.inc"
	.include "data/maps/Route110_TrickHousePuzzle7/scripts.inc"
	.include "data/maps/Route110_TrickHousePuzzle8/scripts.inc"
	.include "data/maps/Route110_SeasideCyclingRoadSouthEntrance/scripts.inc"
	.include "data/maps/Route110_SeasideCyclingRoadNorthEntrance/scripts.inc"
	.include "data/maps/Route113_GlassWorkshop/scripts.inc"
	.include "data/maps/Route123_BerryMastersHouse/scripts.inc"
	.include "data/maps/Route119_WeatherInstitute_1F/scripts.inc"
	.include "data/maps/Route119_WeatherInstitute_2F/scripts.inc"
	.include "data/maps/Route119_House/scripts.inc"
	.include "data/maps/Route124_DivingTreasureHuntersHouse/scripts.inc"

.ifdef ITALIAN
	.include "data/maps/PetalburgCity/text_it.inc"
	.include "data/maps/SlateportCity/text_it.inc"
	.include "data/maps/MauvilleCity/text_it.inc"
	.include "data/maps/RustboroCity/text_it.inc"
	.include "data/maps/FortreeCity/text_it.inc"
	.include "data/maps/LilycoveCity/text_it.inc"
	.include "data/maps/MossdeepCity/text_it.inc"
	.include "data/maps/SootopolisCity/text_it.inc"
	.include "data/maps/EverGrandeCity/text_it.inc"
	.include "data/maps/LittlerootTown/text_it.inc"
	.include "data/maps/OldaleTown/text_it.inc"
	.include "data/maps/DewfordTown/text_it.inc"
	.include "data/maps/LavaridgeTown/text_it.inc"
	.include "data/maps/FallarborTown/text_it.inc"
	.include "data/maps/VerdanturfTown/text_it.inc"
	.include "data/maps/PacifidlogTown/text_it.inc"
	.include "data/maps/Route101/text_it.inc"
	.include "data/maps/Route102/text_it.inc"
	.include "data/maps/Route103/text_it.inc"
	.include "data/maps/Route104/text_it.inc"
	.include "data/maps/Route106/text_it.inc"
	.include "data/maps/Route109/text_it.inc"
	.include "data/maps/Route110/text_it.inc"
	.include "data/maps/Route111/text_it.inc"
	.include "data/maps/Route112/text_it.inc"
	.include "data/maps/Route113/text_it.inc"
	.include "data/maps/Route114/text_it.inc"
	.include "data/maps/Route115/text_it.inc"
	.include "data/maps/Route116/text_it.inc"
	.include "data/maps/Route117/text_it.inc"
	.include "data/maps/Route118/text_it.inc"
	.include "data/maps/Route119/text_it.inc"
	.include "data/maps/Route120/text_it.inc"
	.include "data/maps/Route121/text_it.inc"
	.include "data/maps/Route123/text_it.inc"
	.include "data/maps/Route124/text_it.inc"
	.include "data/maps/Route128/text_it.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_1F/text_it.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_2F/text_it.inc"
	.include "data/maps/LittlerootTown_MaysHouse_1F/text_it.inc"
	.include "data/maps/LittlerootTown_MaysHouse_2F/text_it.inc"
	.include "data/maps/LittlerootTown_ProfessorBirchsLab/text_it.inc"
	.include "data/maps/OldaleTown_House1/text_it.inc"
	.include "data/maps/OldaleTown_House2/text_it.inc"
	.include "data/maps/OldaleTown_PokemonCenter_1F/text_it.inc"
	.include "data/maps/OldaleTown_Mart/text_it.inc"
	.include "data/maps/DewfordTown_House1/text_it.inc"
	.include "data/maps/DewfordTown_PokemonCenter_1F/text_it.inc"
	.include "data/maps/DewfordTown_Gym/text_it.inc"
	.include "data/maps/DewfordTown_Hall/text_it.inc"
	.include "data/maps/DewfordTown_House2/text_it.inc"
	.include "data/maps/LavaridgeTown_HerbShop/text_it.inc"
	.include "data/maps/LavaridgeTown_Gym_1F/text_it.inc"
	.include "data/maps/LavaridgeTown_House/text_it.inc"
	.include "data/maps/LavaridgeTown_Mart/text_it.inc"
	.include "data/maps/LavaridgeTown_PokemonCenter_1F/text_it.inc"
	.include "data/maps/FallarborTown_Mart/text_it.inc"
	.include "data/maps/FallarborTown_ContestLobby/text_it.inc"
	.include "data/maps/FallarborTown_ContestHall/text_it.inc"
	.include "data/maps/FallarborTown_PokemonCenter_1F/text_it.inc"
	.include "data/maps/FallarborTown_CozmosHouse/text_it.inc"
	.include "data/maps/FallarborTown_MoveRelearnersHouse/text_it.inc"
	.include "data/maps/VerdanturfTown_ContestLobby/text_it.inc"
	.include "data/maps/VerdanturfTown_ContestHall/text_it.inc"
	.include "data/maps/VerdanturfTown_Mart/text_it.inc"
	.include "data/maps/VerdanturfTown_PokemonCenter_1F/text_it.inc"
	.include "data/maps/VerdanturfTown_WandasHouse/text_it.inc"
	.include "data/maps/VerdanturfTown_FriendshipRatersHouse/text_it.inc"
	.include "data/maps/VerdanturfTown_House/text_it.inc"
	.include "data/maps/PacifidlogTown_PokemonCenter_1F/text_it.inc"
	.include "data/maps/PacifidlogTown_House1/text_it.inc"
	.include "data/maps/PacifidlogTown_House2/text_it.inc"
	.include "data/maps/PacifidlogTown_House3/text_it.inc"
	.include "data/maps/PacifidlogTown_House4/text_it.inc"
	.include "data/maps/PacifidlogTown_House5/text_it.inc"
	.include "data/maps/PetalburgCity_WallysHouse/text_it.inc"
	.include "data/maps/PetalburgCity_Gym/text_it.inc"
	.include "data/maps/PetalburgCity_House1/text_it.inc"
	.include "data/maps/PetalburgCity_House2/text_it.inc"
	.include "data/maps/PetalburgCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/PetalburgCity_Mart/text_it.inc"
	.include "data/maps/SlateportCity_SternsShipyard_1F/text_it.inc"
	.include "data/maps/SlateportCity_SternsShipyard_2F/text_it.inc"
	.include "data/maps/SlateportCity_ContestLobby/text_it.inc"
	.include "data/maps/SlateportCity_ContestHall/text_it.inc"
	.include "data/maps/SlateportCity_NameRatersHouse/text_it.inc"
	.include "data/maps/SlateportCity_PokemonFanClub/text_it.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_1F/text_it.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_2F/text_it.inc"
	.include "data/maps/SlateportCity_Harbor/text_it.inc"
	.include "data/maps/SlateportCity_House/text_it.inc"
	.include "data/maps/SlateportCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/SlateportCity_Mart/text_it.inc"
	.include "data/maps/MauvilleCity_Gym/text_it.inc"
	.include "data/maps/MauvilleCity_BikeShop/text_it.inc"
	.include "data/maps/MauvilleCity_House1/text_it.inc"
	.include "data/maps/MauvilleCity_GameCorner/text_it.inc"
	.include "data/maps/MauvilleCity_House2/text_it.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_2F/text_it.inc"
	.include "data/maps/MauvilleCity_Mart/text_it.inc"
	.include "data/maps/RustboroCity_DevonCorp_1F/text_it.inc"
	.include "data/maps/RustboroCity_DevonCorp_2F/text_it.inc"
	.include "data/maps/RustboroCity_DevonCorp_3F/text_it.inc"
	.include "data/maps/RustboroCity_Gym/text_it.inc"
	.include "data/maps/RustboroCity_PokemonSchool/text_it.inc"
	.include "data/maps/RustboroCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/RustboroCity_Mart/text_it.inc"
	.include "data/maps/RustboroCity_Flat1_1F/text_it.inc"
	.include "data/maps/RustboroCity_Flat1_2F/text_it.inc"
	.include "data/maps/RustboroCity_House1/text_it.inc"
	.include "data/maps/RustboroCity_CuttersHouse/text_it.inc"
	.include "data/maps/RustboroCity_House2/text_it.inc"
	.include "data/maps/RustboroCity_Flat2_1F/text_it.inc"
	.include "data/maps/RustboroCity_Flat2_2F/text_it.inc"
	.include "data/maps/RustboroCity_Flat2_3F/text_it.inc"
	.include "data/maps/RustboroCity_House3/text_it.inc"
	.include "data/maps/FortreeCity_House1/text_it.inc"
	.include "data/maps/FortreeCity_Gym/text_it.inc"
	.include "data/maps/FortreeCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/FortreeCity_Mart/text_it.inc"
	.include "data/maps/FortreeCity_House2/text_it.inc"
	.include "data/maps/FortreeCity_House3/text_it.inc"
	.include "data/maps/FortreeCity_House4/text_it.inc"
	.include "data/maps/FortreeCity_House5/text_it.inc"
	.include "data/maps/FortreeCity_DecorationShop/text_it.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_1F/text_it.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_2F/text_it.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_1F/text_it.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_2F/text_it.inc"
	.include "data/maps/LilycoveCity_ContestLobby/text_it.inc"
	.include "data/maps/LilycoveCity_ContestHall/text_it.inc"
	.include "data/maps/LilycoveCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/LilycoveCity_PokemonTrainerFanClub/text_it.inc"
	.include "data/maps/LilycoveCity_Harbor/text_it.inc"
	.include "data/maps/LilycoveCity_MoveDeletersHouse/text_it.inc"
	.include "data/maps/LilycoveCity_House1/text_it.inc"
	.include "data/maps/LilycoveCity_House2/text_it.inc"
	.include "data/maps/LilycoveCity_House3/text_it.inc"
	.include "data/maps/LilycoveCity_House4/text_it.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_1F/text_it.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_2F/text_it.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_3F/text_it.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_4F/text_it.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_5F/text_it.inc"
	.include "data/maps/LilycoveCity_DepartmentStoreRooftop/text_it.inc"
	.include "data/maps/MossdeepCity_Gym/text_it.inc"
	.include "data/maps/MossdeepCity_House1/text_it.inc"
	.include "data/maps/MossdeepCity_House2/text_it.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_2F/text_it.inc"
	.include "data/maps/MossdeepCity_Mart/text_it.inc"
	.include "data/maps/MossdeepCity_House3/text_it.inc"
	.include "data/maps/MossdeepCity_StevensHouse/text_it.inc"
	.include "data/maps/MossdeepCity_House4/text_it.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_1F/text_it.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_2F/text_it.inc"
	.include "data/maps/MossdeepCity_MysteryEventsHouse_1F/text_it.inc"
	.include "data/maps/SootopolisCity_Gym_1F/text_it.inc"
	.include "data/maps/SootopolisCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/SootopolisCity_Mart/text_it.inc"
	.include "data/maps/SootopolisCity_House1/text_it.inc"
	.include "data/maps/SootopolisCity_House2/text_it.inc"
	.include "data/maps/SootopolisCity_House3/text_it.inc"
	.include "data/maps/SootopolisCity_House4/text_it.inc"
	.include "data/maps/SootopolisCity_House5/text_it.inc"
	.include "data/maps/SootopolisCity_House6/text_it.inc"
	.include "data/maps/SootopolisCity_House7/text_it.inc"
	.include "data/maps/SootopolisCity_BarboachAndShroomishHouse/text_it.inc"
	.include "data/maps/EverGrandeCity_SidneysRoom/text_it.inc"
	.include "data/maps/EverGrandeCity_PhoebesRoom/text_it.inc"
	.include "data/maps/EverGrandeCity_GlaciasRoom/text_it.inc"
	.include "data/maps/EverGrandeCity_DrakesRoom/text_it.inc"
	.include "data/maps/EverGrandeCity_ChampionsRoom/text_it.inc"
	.include "data/maps/EverGrandeCity_PokemonLeague_1F/text_it.inc"
	.include "data/maps/EverGrandeCity_HallOfFame/text_it.inc"
	.include "data/maps/EverGrandeCity_PokemonCenter_1F/text_it.inc"
	.include "data/maps/Route104_MrBrineysHouse/text_it.inc"
	.include "data/maps/Route111_WinstrateFamilysHouse/text_it.inc"
	.include "data/maps/Route111_OldLadysRestStop/text_it.inc"
	.include "data/maps/Route112_CableCarStation/text_it.inc"
	.include "data/maps/MtChimney_CableCarStation/text_it.inc"
	.include "data/maps/Route114_FossilManiacsHouse/text_it.inc"
	.include "data/maps/Route114_FossilManiacsTunnel/text_it.inc"
	.include "data/maps/Route114_LanettesHouse/text_it.inc"
	.include "data/maps/Route116_TunnelersRestHouse/text_it.inc"
	.include "data/maps/MeteorFalls_1F_1R/text_it.inc"
	.include "data/maps/MeteorFalls_1F_2R/text_it.inc"
	.include "data/maps/RusturfTunnel/text_it.inc"
	.include "data/maps/GraniteCave_1F/text_it.inc"
	.include "data/maps/GraniteCave_StevensRoom/text_it.inc"
	.include "data/maps/PetalburgWoods/text_it.inc"
	.include "data/maps/MtChimney/text_it.inc"
	.include "data/maps/JaggedPass/text_it.inc"
	.include "data/maps/MtPyre_1F/text_it.inc"
	.include "data/maps/MtPyre_2F/text_it.inc"
	.include "data/maps/MtPyre_3F/text_it.inc"
	.include "data/maps/MtPyre_4F/text_it.inc"
	.include "data/maps/MtPyre_5F/text_it.inc"
	.include "data/maps/MtPyre_6F/text_it.inc"
	.include "data/maps/AquaHideout_1F/text_it.inc"
	.include "data/maps/AquaHideout_B1F/text_it.inc"
	.include "data/maps/AquaHideout_B2F/text_it.inc"
	.include "data/maps/Underwater_SeafloorCavern/text_it.inc"
	.include "data/maps/SeafloorCavern_Room1/text_it.inc"
	.include "data/maps/SeafloorCavern_Room3/text_it.inc"
	.include "data/maps/SeafloorCavern_Room4/text_it.inc"
	.include "data/maps/VictoryRoad_1F/text_it.inc"
	.include "data/maps/VictoryRoad_B1F/text_it.inc"
	.include "data/maps/VictoryRoad_B2F/text_it.inc"
	.include "data/maps/ShoalCave_LowTideLowerRoom/text_it.inc"
	.include "data/maps/NewMauville_Entrance/text_it.inc"
	.include "data/maps/NewMauville_Inside/text_it.inc"
	.include "data/maps/AbandonedShip_Corridors_1F/text_it.inc"
	.include "data/maps/AbandonedShip_Rooms_1F/text_it.inc"
	.include "data/maps/AbandonedShip_Corridors_B1F/text_it.inc"
	.include "data/maps/AbandonedShip_Rooms_B1F/text_it.inc"
	.include "data/maps/AbandonedShip_Rooms2_B1F/text_it.inc"
	.include "data/maps/AbandonedShip_Rooms2_1F/text_it.inc"
	.include "data/maps/AbandonedShip_CaptainsOffice/text_it.inc"
	.include "data/maps/AbandonedShip_HiddenFloorCorridors/text_it.inc"
	.include "data/maps/AbandonedShip_HiddenFloorRooms/text_it.inc"
	.include "data/text/italian/shared_secret_base.inc"
	.include "data/maps/InsideOfTruck/text_it.inc"
	.include "data/maps/SSTidalCorridor/text_it.inc"
	.include "data/maps/SSTidalLowerDeck/text_it.inc"
	.include "data/maps/SSTidalRooms/text_it.inc"
	.include "data/maps/BattleTower_Outside/text_it.inc"
	.include "data/maps/BattleTower_Lobby/text_it.inc"
	.include "data/maps/BattleTower_BattleRoom/text_it.inc"
	.include "data/maps/Route104_Prototype/text_it.inc"
	.include "data/maps/Route104_PrototypePrettyPetalFlowerShop/text_it.inc"
	.include "data/maps/Route109_SeashoreHouse/text_it.inc"
	.include "data/maps/Route110_TrickHouseEntrance/text_it.inc"
.else
.ifdef FRENCH
	.include "data/maps/PetalburgCity/text_fr.inc"
	.include "data/maps/SlateportCity/text_fr.inc"
	.include "data/maps/MauvilleCity/text_fr.inc"
	.include "data/maps/RustboroCity/text_fr.inc"
	.include "data/maps/FortreeCity/text_fr.inc"
	.include "data/maps/LilycoveCity/text_fr.inc"
	.include "data/maps/MossdeepCity/text_fr.inc"
	.include "data/maps/SootopolisCity/text_fr.inc"
	.include "data/maps/EverGrandeCity/text_fr.inc"
	.include "data/maps/LittlerootTown/text_fr.inc"
	.include "data/maps/OldaleTown/text_fr.inc"
	.include "data/maps/DewfordTown/text_fr.inc"
	.include "data/maps/LavaridgeTown/text_fr.inc"
	.include "data/maps/FallarborTown/text_fr.inc"
	.include "data/maps/VerdanturfTown/text_fr.inc"
	.include "data/maps/PacifidlogTown/text_fr.inc"
	.include "data/maps/Route101/text_fr.inc"
	.include "data/maps/Route102/text_fr.inc"
	.include "data/maps/Route103/text_fr.inc"
	.include "data/maps/Route104/text_fr.inc"
	.include "data/maps/Route106/text_fr.inc"
	.include "data/maps/Route109/text_fr.inc"
	.include "data/maps/Route110/text_fr.inc"
	.include "data/maps/Route111/text_fr.inc"
	.include "data/maps/Route112/text_fr.inc"
	.include "data/maps/Route113/text_fr.inc"
	.include "data/maps/Route114/text_fr.inc"
	.include "data/maps/Route115/text_fr.inc"
	.include "data/maps/Route116/text_fr.inc"
	.include "data/maps/Route117/text_fr.inc"
	.include "data/maps/Route118/text_fr.inc"
	.include "data/maps/Route119/text_fr.inc"
	.include "data/maps/Route120/text_fr.inc"
	.include "data/maps/Route121/text_fr.inc"
	.include "data/maps/Route123/text_fr.inc"
	.include "data/maps/Route124/text_fr.inc"
	.include "data/maps/Route128/text_fr.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_1F/text_fr.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_2F/text_fr.inc"
	.include "data/maps/LittlerootTown_MaysHouse_1F/text_fr.inc"
	.include "data/maps/LittlerootTown_MaysHouse_2F/text_fr.inc"
	.include "data/maps/LittlerootTown_ProfessorBirchsLab/text_fr.inc"
	.include "data/maps/OldaleTown_House1/text_fr.inc"
	.include "data/maps/OldaleTown_House2/text_fr.inc"
	.include "data/maps/OldaleTown_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/OldaleTown_Mart/text_fr.inc"
	.include "data/maps/DewfordTown_House1/text_fr.inc"
	.include "data/maps/DewfordTown_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/DewfordTown_Gym/text_fr.inc"
	.include "data/maps/DewfordTown_Hall/text_fr.inc"
	.include "data/maps/DewfordTown_House2/text_fr.inc"
	.include "data/maps/LavaridgeTown_HerbShop/text_fr.inc"
	.include "data/maps/LavaridgeTown_Gym_1F/text_fr.inc"
	.include "data/maps/LavaridgeTown_House/text_fr.inc"
	.include "data/maps/LavaridgeTown_Mart/text_fr.inc"
	.include "data/maps/LavaridgeTown_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/FallarborTown_Mart/text_fr.inc"
	.include "data/maps/FallarborTown_ContestLobby/text_fr.inc"
	.include "data/maps/FallarborTown_ContestHall/text_fr.inc"
	.include "data/maps/FallarborTown_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/FallarborTown_CozmosHouse/text_fr.inc"
	.include "data/maps/FallarborTown_MoveRelearnersHouse/text_fr.inc"
	.include "data/maps/VerdanturfTown_ContestLobby/text_fr.inc"
	.include "data/maps/VerdanturfTown_ContestHall/text_fr.inc"
	.include "data/maps/VerdanturfTown_Mart/text_fr.inc"
	.include "data/maps/VerdanturfTown_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/VerdanturfTown_WandasHouse/text_fr.inc"
	.include "data/maps/VerdanturfTown_FriendshipRatersHouse/text_fr.inc"
	.include "data/maps/VerdanturfTown_House/text_fr.inc"
	.include "data/maps/PacifidlogTown_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/PacifidlogTown_House1/text_fr.inc"
	.include "data/maps/PacifidlogTown_House2/text_fr.inc"
	.include "data/maps/PacifidlogTown_House3/text_fr.inc"
	.include "data/maps/PacifidlogTown_House4/text_fr.inc"
	.include "data/maps/PacifidlogTown_House5/text_fr.inc"
	.include "data/maps/PetalburgCity_WallysHouse/text_fr.inc"
	.include "data/maps/PetalburgCity_Gym/text_fr.inc"
	.include "data/maps/PetalburgCity_House1/text_fr.inc"
	.include "data/maps/PetalburgCity_House2/text_fr.inc"
	.include "data/maps/PetalburgCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/PetalburgCity_Mart/text_fr.inc"
	.include "data/maps/SlateportCity_SternsShipyard_1F/text_fr.inc"
	.include "data/maps/SlateportCity_SternsShipyard_2F/text_fr.inc"
	.include "data/maps/SlateportCity_ContestLobby/text_fr.inc"
	.include "data/maps/SlateportCity_ContestHall/text_fr.inc"
	.include "data/maps/SlateportCity_NameRatersHouse/text_fr.inc"
	.include "data/maps/SlateportCity_PokemonFanClub/text_fr.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_1F/text_fr.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_2F/text_fr.inc"
	.include "data/maps/SlateportCity_Harbor/text_fr.inc"
	.include "data/maps/SlateportCity_House/text_fr.inc"
	.include "data/maps/SlateportCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/SlateportCity_Mart/text_fr.inc"
	.include "data/maps/MauvilleCity_Gym/text_fr.inc"
	.include "data/maps/MauvilleCity_BikeShop/text_fr.inc"
	.include "data/maps/MauvilleCity_House1/text_fr.inc"
	.include "data/maps/MauvilleCity_GameCorner/text_fr.inc"
	.include "data/maps/MauvilleCity_House2/text_fr.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_2F/text_fr.inc"
	.include "data/maps/MauvilleCity_Mart/text_fr.inc"
	.include "data/maps/RustboroCity_DevonCorp_1F/text_fr.inc"
	.include "data/maps/RustboroCity_DevonCorp_2F/text_fr.inc"
	.include "data/maps/RustboroCity_DevonCorp_3F/text_fr.inc"
	.include "data/maps/RustboroCity_Gym/text_fr.inc"
	.include "data/maps/RustboroCity_PokemonSchool/text_fr.inc"
	.include "data/maps/RustboroCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/RustboroCity_Mart/text_fr.inc"
	.include "data/maps/RustboroCity_Flat1_1F/text_fr.inc"
	.include "data/maps/RustboroCity_Flat1_2F/text_fr.inc"
	.include "data/maps/RustboroCity_House1/text_fr.inc"
	.include "data/maps/RustboroCity_CuttersHouse/text_fr.inc"
	.include "data/maps/RustboroCity_House2/text_fr.inc"
	.include "data/maps/RustboroCity_Flat2_1F/text_fr.inc"
	.include "data/maps/RustboroCity_Flat2_2F/text_fr.inc"
	.include "data/maps/RustboroCity_Flat2_3F/text_fr.inc"
	.include "data/maps/RustboroCity_House3/text_fr.inc"
	.include "data/maps/FortreeCity_House1/text_fr.inc"
	.include "data/maps/FortreeCity_Gym/text_fr.inc"
	.include "data/maps/FortreeCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/FortreeCity_Mart/text_fr.inc"
	.include "data/maps/FortreeCity_House2/text_fr.inc"
	.include "data/maps/FortreeCity_House3/text_fr.inc"
	.include "data/maps/FortreeCity_House4/text_fr.inc"
	.include "data/maps/FortreeCity_House5/text_fr.inc"
	.include "data/maps/FortreeCity_DecorationShop/text_fr.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_1F/text_fr.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_2F/text_fr.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_1F/text_fr.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_2F/text_fr.inc"
	.include "data/maps/LilycoveCity_ContestLobby/text_fr.inc"
	.include "data/maps/LilycoveCity_ContestHall/text_fr.inc"
	.include "data/maps/LilycoveCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/LilycoveCity_PokemonTrainerFanClub/text_fr.inc"
	.include "data/maps/LilycoveCity_Harbor/text_fr.inc"
	.include "data/maps/LilycoveCity_MoveDeletersHouse/text_fr.inc"
	.include "data/maps/LilycoveCity_House1/text_fr.inc"
	.include "data/maps/LilycoveCity_House2/text_fr.inc"
	.include "data/maps/LilycoveCity_House3/text_fr.inc"
	.include "data/maps/LilycoveCity_House4/text_fr.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_1F/text_fr.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_2F/text_fr.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_3F/text_fr.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_4F/text_fr.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_5F/text_fr.inc"
	.include "data/maps/LilycoveCity_DepartmentStoreRooftop/text_fr.inc"
	.include "data/maps/MossdeepCity_Gym/text_fr.inc"
	.include "data/maps/MossdeepCity_House1/text_fr.inc"
	.include "data/maps/MossdeepCity_House2/text_fr.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_2F/text_fr.inc"
	.include "data/maps/MossdeepCity_Mart/text_fr.inc"
	.include "data/maps/MossdeepCity_House3/text_fr.inc"
	.include "data/maps/MossdeepCity_StevensHouse/text_fr.inc"
	.include "data/maps/MossdeepCity_House4/text_fr.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_1F/text_fr.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_2F/text_fr.inc"
	.include "data/maps/MossdeepCity_MysteryEventsHouse_1F/text_fr.inc"
	.include "data/maps/SootopolisCity_Gym_1F/text_fr.inc"
	.include "data/maps/SootopolisCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/SootopolisCity_Mart/text_fr.inc"
	.include "data/maps/SootopolisCity_House1/text_fr.inc"
	.include "data/maps/SootopolisCity_House2/text_fr.inc"
	.include "data/maps/SootopolisCity_House3/text_fr.inc"
	.include "data/maps/SootopolisCity_House4/text_fr.inc"
	.include "data/maps/SootopolisCity_House5/text_fr.inc"
	.include "data/maps/SootopolisCity_House6/text_fr.inc"
	.include "data/maps/SootopolisCity_House7/text_fr.inc"
	.include "data/maps/SootopolisCity_BarboachAndShroomishHouse/text_fr.inc"
	.include "data/maps/EverGrandeCity_SidneysRoom/text_fr.inc"
	.include "data/maps/EverGrandeCity_PhoebesRoom/text_fr.inc"
	.include "data/maps/EverGrandeCity_GlaciasRoom/text_fr.inc"
	.include "data/maps/EverGrandeCity_DrakesRoom/text_fr.inc"
	.include "data/maps/EverGrandeCity_ChampionsRoom/text_fr.inc"
	.include "data/maps/EverGrandeCity_PokemonLeague_1F/text_fr.inc"
	.include "data/maps/EverGrandeCity_HallOfFame/text_fr.inc"
	.include "data/maps/EverGrandeCity_PokemonCenter_1F/text_fr.inc"
	.include "data/maps/Route104_MrBrineysHouse/text_fr.inc"
	.include "data/maps/Route111_WinstrateFamilysHouse/text_fr.inc"
	.include "data/maps/Route111_OldLadysRestStop/text_fr.inc"
	.include "data/maps/Route112_CableCarStation/text_fr.inc"
	.include "data/maps/MtChimney_CableCarStation/text_fr.inc"
	.include "data/maps/Route114_FossilManiacsHouse/text_fr.inc"
	.include "data/maps/Route114_FossilManiacsTunnel/text_fr.inc"
	.include "data/maps/Route114_LanettesHouse/text_fr.inc"
	.include "data/maps/Route116_TunnelersRestHouse/text_fr.inc"
	.include "data/maps/MeteorFalls_1F_1R/text_fr.inc"
	.include "data/maps/MeteorFalls_1F_2R/text_fr.inc"
	.include "data/maps/RusturfTunnel/text_fr.inc"
	.include "data/maps/GraniteCave_1F/text_fr.inc"
	.include "data/maps/GraniteCave_StevensRoom/text_fr.inc"
	.include "data/maps/PetalburgWoods/text_fr.inc"
	.include "data/maps/MtChimney/text_fr.inc"
	.include "data/maps/JaggedPass/text_fr.inc"
	.include "data/maps/MtPyre_1F/text_fr.inc"
	.include "data/maps/MtPyre_2F/text_fr.inc"
	.include "data/maps/MtPyre_3F/text_fr.inc"
	.include "data/maps/MtPyre_4F/text_fr.inc"
	.include "data/maps/MtPyre_5F/text_fr.inc"
	.include "data/maps/MtPyre_6F/text_fr.inc"
	.include "data/maps/AquaHideout_1F/text_fr.inc"
	.include "data/maps/AquaHideout_B1F/text_fr.inc"
	.include "data/maps/AquaHideout_B2F/text_fr.inc"
	.include "data/maps/Underwater_SeafloorCavern/text_fr.inc"
	.include "data/maps/SeafloorCavern_Room1/text_fr.inc"
	.include "data/maps/SeafloorCavern_Room3/text_fr.inc"
	.include "data/maps/SeafloorCavern_Room4/text_fr.inc"
	.include "data/maps/VictoryRoad_1F/text_fr.inc"
	.include "data/maps/VictoryRoad_B1F/text_fr.inc"
	.include "data/maps/VictoryRoad_B2F/text_fr.inc"
	.include "data/maps/ShoalCave_LowTideLowerRoom/text_fr.inc"
	.include "data/maps/NewMauville_Entrance/text_fr.inc"
	.include "data/maps/NewMauville_Inside/text_fr.inc"
	.include "data/maps/AbandonedShip_Corridors_1F/text_fr.inc"
	.include "data/maps/AbandonedShip_Rooms_1F/text_fr.inc"
	.include "data/maps/AbandonedShip_Corridors_B1F/text_fr.inc"
	.include "data/maps/AbandonedShip_Rooms_B1F/text_fr.inc"
	.include "data/maps/AbandonedShip_Rooms2_B1F/text_fr.inc"
	.include "data/maps/AbandonedShip_Rooms2_1F/text_fr.inc"
	.include "data/maps/AbandonedShip_CaptainsOffice/text_fr.inc"
	.include "data/maps/AbandonedShip_HiddenFloorCorridors/text_fr.inc"
	.include "data/maps/AbandonedShip_HiddenFloorRooms/text_fr.inc"
	.include "data/text/french/shared_secret_base.inc"
	.include "data/maps/InsideOfTruck/text_fr.inc"
	.include "data/maps/SSTidalCorridor/text_fr.inc"
	.include "data/maps/SSTidalLowerDeck/text_fr.inc"
	.include "data/maps/SSTidalRooms/text_fr.inc"
	.include "data/maps/BattleTower_Outside/text_fr.inc"
	.include "data/maps/BattleTower_Lobby/text_fr.inc"
	.include "data/maps/BattleTower_BattleRoom/text_fr.inc"
	.include "data/maps/Route104_Prototype/text_fr.inc"
	.include "data/maps/Route104_PrototypePrettyPetalFlowerShop/text_fr.inc"
	.include "data/maps/Route109_SeashoreHouse/text_fr.inc"
	.include "data/maps/Route110_TrickHouseEntrance/text_fr.inc"
.else
.ifdef SPANISH
	.include "data/maps/PetalburgCity/text_es.inc"
	.include "data/maps/SlateportCity/text_es.inc"
	.include "data/maps/MauvilleCity/text_es.inc"
	.include "data/maps/RustboroCity/text_es.inc"
	.include "data/maps/FortreeCity/text_es.inc"
	.include "data/maps/LilycoveCity/text_es.inc"
	.include "data/maps/MossdeepCity/text_es.inc"
	.include "data/maps/SootopolisCity/text_es.inc"
	.include "data/maps/EverGrandeCity/text_es.inc"
	.include "data/maps/LittlerootTown/text_es.inc"
	.include "data/maps/OldaleTown/text_es.inc"
	.include "data/maps/DewfordTown/text_es.inc"
	.include "data/maps/LavaridgeTown/text_es.inc"
	.include "data/maps/FallarborTown/text_es.inc"
	.include "data/maps/VerdanturfTown/text_es.inc"
	.include "data/maps/PacifidlogTown/text_es.inc"
	.include "data/maps/Route101/text_es.inc"
	.include "data/maps/Route102/text_es.inc"
	.include "data/maps/Route103/text_es.inc"
	.include "data/maps/Route104/text_es.inc"
	.include "data/maps/Route106/text_es.inc"
	.include "data/maps/Route109/text_es.inc"
	.include "data/maps/Route110/text_es.inc"
	.include "data/maps/Route111/text_es.inc"
	.include "data/maps/Route112/text_es.inc"
	.include "data/maps/Route113/text_es.inc"
	.include "data/maps/Route114/text_es.inc"
	.include "data/maps/Route115/text_es.inc"
	.include "data/maps/Route116/text_es.inc"
	.include "data/maps/Route117/text_es.inc"
	.include "data/maps/Route118/text_es.inc"
	.include "data/maps/Route119/text_es.inc"
	.include "data/maps/Route120/text_es.inc"
	.include "data/maps/Route121/text_es.inc"
	.include "data/maps/Route123/text_es.inc"
	.include "data/maps/Route124/text_es.inc"
	.include "data/maps/Route128/text_es.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_1F/text_es.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_2F/text_es.inc"
	.include "data/maps/LittlerootTown_MaysHouse_1F/text_es.inc"
	.include "data/maps/LittlerootTown_MaysHouse_2F/text_es.inc"
	.include "data/maps/LittlerootTown_ProfessorBirchsLab/text_es.inc"
	.include "data/maps/OldaleTown_House1/text_es.inc"
	.include "data/maps/OldaleTown_House2/text_es.inc"
	.include "data/maps/OldaleTown_PokemonCenter_1F/text_es.inc"
	.include "data/maps/OldaleTown_Mart/text_es.inc"
	.include "data/maps/DewfordTown_House1/text_es.inc"
	.include "data/maps/DewfordTown_PokemonCenter_1F/text_es.inc"
	.include "data/maps/DewfordTown_Gym/text_es.inc"
	.include "data/maps/DewfordTown_Hall/text_es.inc"
	.include "data/maps/DewfordTown_House2/text_es.inc"
	.include "data/maps/LavaridgeTown_HerbShop/text_es.inc"
	.include "data/maps/LavaridgeTown_Gym_1F/text_es.inc"
	.include "data/maps/LavaridgeTown_House/text_es.inc"
	.include "data/maps/LavaridgeTown_Mart/text_es.inc"
	.include "data/maps/LavaridgeTown_PokemonCenter_1F/text_es.inc"
	.include "data/maps/FallarborTown_Mart/text_es.inc"
	.include "data/maps/FallarborTown_ContestLobby/text_es.inc"
	.include "data/maps/FallarborTown_ContestHall/text_es.inc"
	.include "data/maps/FallarborTown_PokemonCenter_1F/text_es.inc"
	.include "data/maps/FallarborTown_CozmosHouse/text_es.inc"
	.include "data/maps/FallarborTown_MoveRelearnersHouse/text_es.inc"
	.include "data/maps/VerdanturfTown_ContestLobby/text_es.inc"
	.include "data/maps/VerdanturfTown_ContestHall/text_es.inc"
	.include "data/maps/VerdanturfTown_Mart/text_es.inc"
	.include "data/maps/VerdanturfTown_PokemonCenter_1F/text_es.inc"
	.include "data/maps/VerdanturfTown_WandasHouse/text_es.inc"
	.include "data/maps/VerdanturfTown_FriendshipRatersHouse/text_es.inc"
	.include "data/maps/VerdanturfTown_House/text_es.inc"
	.include "data/maps/PacifidlogTown_PokemonCenter_1F/text_es.inc"
	.include "data/maps/PacifidlogTown_House1/text_es.inc"
	.include "data/maps/PacifidlogTown_House2/text_es.inc"
	.include "data/maps/PacifidlogTown_House3/text_es.inc"
	.include "data/maps/PacifidlogTown_House4/text_es.inc"
	.include "data/maps/PacifidlogTown_House5/text_es.inc"
	.include "data/maps/PetalburgCity_WallysHouse/text_es.inc"
	.include "data/maps/PetalburgCity_Gym/text_es.inc"
	.include "data/maps/PetalburgCity_House1/text_es.inc"
	.include "data/maps/PetalburgCity_House2/text_es.inc"
	.include "data/maps/PetalburgCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/PetalburgCity_Mart/text_es.inc"
	.include "data/maps/SlateportCity_SternsShipyard_1F/text_es.inc"
	.include "data/maps/SlateportCity_SternsShipyard_2F/text_es.inc"
	.include "data/maps/SlateportCity_ContestLobby/text_es.inc"
	.include "data/maps/SlateportCity_ContestHall/text_es.inc"
	.include "data/maps/SlateportCity_NameRatersHouse/text_es.inc"
	.include "data/maps/SlateportCity_PokemonFanClub/text_es.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_1F/text_es.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_2F/text_es.inc"
	.include "data/maps/SlateportCity_Harbor/text_es.inc"
	.include "data/maps/SlateportCity_House/text_es.inc"
	.include "data/maps/SlateportCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/SlateportCity_Mart/text_es.inc"
	.include "data/maps/MauvilleCity_Gym/text_es.inc"
	.include "data/maps/MauvilleCity_BikeShop/text_es.inc"
	.include "data/maps/MauvilleCity_House1/text_es.inc"
	.include "data/maps/MauvilleCity_GameCorner/text_es.inc"
	.include "data/maps/MauvilleCity_House2/text_es.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_2F/text_es.inc"
	.include "data/maps/MauvilleCity_Mart/text_es.inc"
	.include "data/maps/RustboroCity_DevonCorp_1F/text_es.inc"
	.include "data/maps/RustboroCity_DevonCorp_2F/text_es.inc"
	.include "data/maps/RustboroCity_DevonCorp_3F/text_es.inc"
	.include "data/maps/RustboroCity_Gym/text_es.inc"
	.include "data/maps/RustboroCity_PokemonSchool/text_es.inc"
	.include "data/maps/RustboroCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/RustboroCity_Mart/text_es.inc"
	.include "data/maps/RustboroCity_Flat1_1F/text_es.inc"
	.include "data/maps/RustboroCity_Flat1_2F/text_es.inc"
	.include "data/maps/RustboroCity_House1/text_es.inc"
	.include "data/maps/RustboroCity_CuttersHouse/text_es.inc"
	.include "data/maps/RustboroCity_House2/text_es.inc"
	.include "data/maps/RustboroCity_Flat2_1F/text_es.inc"
	.include "data/maps/RustboroCity_Flat2_2F/text_es.inc"
	.include "data/maps/RustboroCity_Flat2_3F/text_es.inc"
	.include "data/maps/RustboroCity_House3/text_es.inc"
	.include "data/maps/FortreeCity_House1/text_es.inc"
	.include "data/maps/FortreeCity_Gym/text_es.inc"
	.include "data/maps/FortreeCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/FortreeCity_Mart/text_es.inc"
	.include "data/maps/FortreeCity_House2/text_es.inc"
	.include "data/maps/FortreeCity_House3/text_es.inc"
	.include "data/maps/FortreeCity_House4/text_es.inc"
	.include "data/maps/FortreeCity_House5/text_es.inc"
	.include "data/maps/FortreeCity_DecorationShop/text_es.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_1F/text_es.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_2F/text_es.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_1F/text_es.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_2F/text_es.inc"
	.include "data/maps/LilycoveCity_ContestLobby/text_es.inc"
	.include "data/maps/LilycoveCity_ContestHall/text_es.inc"
	.include "data/maps/LilycoveCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/LilycoveCity_PokemonTrainerFanClub/text_es.inc"
	.include "data/maps/LilycoveCity_Harbor/text_es.inc"
	.include "data/maps/LilycoveCity_MoveDeletersHouse/text_es.inc"
	.include "data/maps/LilycoveCity_House1/text_es.inc"
	.include "data/maps/LilycoveCity_House2/text_es.inc"
	.include "data/maps/LilycoveCity_House3/text_es.inc"
	.include "data/maps/LilycoveCity_House4/text_es.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_1F/text_es.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_2F/text_es.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_3F/text_es.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_4F/text_es.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_5F/text_es.inc"
	.include "data/maps/LilycoveCity_DepartmentStoreRooftop/text_es.inc"
	.include "data/maps/MossdeepCity_Gym/text_es.inc"
	.include "data/maps/MossdeepCity_House1/text_es.inc"
	.include "data/maps/MossdeepCity_House2/text_es.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_2F/text_es.inc"
	.include "data/maps/MossdeepCity_Mart/text_es.inc"
	.include "data/maps/MossdeepCity_House3/text_es.inc"
	.include "data/maps/MossdeepCity_StevensHouse/text_es.inc"
	.include "data/maps/MossdeepCity_House4/text_es.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_1F/text_es.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_2F/text_es.inc"
	.include "data/maps/MossdeepCity_MysteryEventsHouse_1F/text_es.inc"
	.include "data/maps/SootopolisCity_Gym_1F/text_es.inc"
	.include "data/maps/SootopolisCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/SootopolisCity_Mart/text_es.inc"
	.include "data/maps/SootopolisCity_House1/text_es.inc"
	.include "data/maps/SootopolisCity_House2/text_es.inc"
	.include "data/maps/SootopolisCity_House3/text_es.inc"
	.include "data/maps/SootopolisCity_House4/text_es.inc"
	.include "data/maps/SootopolisCity_House5/text_es.inc"
	.include "data/maps/SootopolisCity_House6/text_es.inc"
	.include "data/maps/SootopolisCity_House7/text_es.inc"
	.include "data/maps/SootopolisCity_BarboachAndShroomishHouse/text_es.inc"
	.include "data/maps/EverGrandeCity_SidneysRoom/text_es.inc"
	.include "data/maps/EverGrandeCity_PhoebesRoom/text_es.inc"
	.include "data/maps/EverGrandeCity_GlaciasRoom/text_es.inc"
	.include "data/maps/EverGrandeCity_DrakesRoom/text_es.inc"
	.include "data/maps/EverGrandeCity_ChampionsRoom/text_es.inc"
	.include "data/maps/EverGrandeCity_PokemonLeague_1F/text_es.inc"
	.include "data/maps/EverGrandeCity_HallOfFame/text_es.inc"
	.include "data/maps/EverGrandeCity_PokemonCenter_1F/text_es.inc"
	.include "data/maps/Route104_MrBrineysHouse/text_es.inc"
	.include "data/maps/Route111_WinstrateFamilysHouse/text_es.inc"
	.include "data/maps/Route111_OldLadysRestStop/text_es.inc"
	.include "data/maps/Route112_CableCarStation/text_es.inc"
	.include "data/maps/MtChimney_CableCarStation/text_es.inc"
	.include "data/maps/Route114_FossilManiacsHouse/text_es.inc"
	.include "data/maps/Route114_FossilManiacsTunnel/text_es.inc"
	.include "data/maps/Route114_LanettesHouse/text_es.inc"
	.include "data/maps/Route116_TunnelersRestHouse/text_es.inc"
	.include "data/maps/MeteorFalls_1F_1R/text_es.inc"
	.include "data/maps/MeteorFalls_1F_2R/text_es.inc"
	.include "data/maps/RusturfTunnel/text_es.inc"
	.include "data/maps/GraniteCave_1F/text_es.inc"
	.include "data/maps/GraniteCave_StevensRoom/text_es.inc"
	.include "data/maps/PetalburgWoods/text_es.inc"
	.include "data/maps/MtChimney/text_es.inc"
	.include "data/maps/JaggedPass/text_es.inc"
	.include "data/maps/MtPyre_1F/text_es.inc"
	.include "data/maps/MtPyre_2F/text_es.inc"
	.include "data/maps/MtPyre_3F/text_es.inc"
	.include "data/maps/MtPyre_4F/text_es.inc"
	.include "data/maps/MtPyre_5F/text_es.inc"
	.include "data/maps/MtPyre_6F/text_es.inc"
	.include "data/maps/AquaHideout_1F/text_es.inc"
	.include "data/maps/AquaHideout_B1F/text_es.inc"
	.include "data/maps/AquaHideout_B2F/text_es.inc"
	.include "data/maps/Underwater_SeafloorCavern/text_es.inc"
	.include "data/maps/SeafloorCavern_Room1/text_es.inc"
	.include "data/maps/SeafloorCavern_Room3/text_es.inc"
	.include "data/maps/SeafloorCavern_Room4/text_es.inc"
	.include "data/maps/VictoryRoad_1F/text_es.inc"
	.include "data/maps/VictoryRoad_B1F/text_es.inc"
	.include "data/maps/VictoryRoad_B2F/text_es.inc"
	.include "data/maps/ShoalCave_LowTideLowerRoom/text_es.inc"
	.include "data/maps/NewMauville_Entrance/text_es.inc"
	.include "data/maps/NewMauville_Inside/text_es.inc"
	.include "data/maps/AbandonedShip_Corridors_1F/text_es.inc"
	.include "data/maps/AbandonedShip_Rooms_1F/text_es.inc"
	.include "data/maps/AbandonedShip_Corridors_B1F/text_es.inc"
	.include "data/maps/AbandonedShip_Rooms_B1F/text_es.inc"
	.include "data/maps/AbandonedShip_Rooms2_B1F/text_es.inc"
	.include "data/maps/AbandonedShip_Rooms2_1F/text_es.inc"
	.include "data/maps/AbandonedShip_CaptainsOffice/text_es.inc"
	.include "data/maps/AbandonedShip_HiddenFloorCorridors/text_es.inc"
	.include "data/maps/AbandonedShip_HiddenFloorRooms/text_es.inc"
	.include "data/text/spanish/shared_secret_base.inc"
	.include "data/maps/InsideOfTruck/text_es.inc"
	.include "data/maps/SSTidalCorridor/text_es.inc"
	.include "data/maps/SSTidalLowerDeck/text_es.inc"
	.include "data/maps/SSTidalRooms/text_es.inc"
	.include "data/maps/BattleTower_Outside/text_es.inc"
	.include "data/maps/BattleTower_Lobby/text_es.inc"
	.include "data/maps/BattleTower_BattleRoom/text_es.inc"
	.include "data/maps/Route104_Prototype/text_es.inc"
	.include "data/maps/Route104_PrototypePrettyPetalFlowerShop/text_es.inc"
	.include "data/maps/Route109_SeashoreHouse/text_es.inc"
	.include "data/maps/Route110_TrickHouseEntrance/text_es.inc"
.else
.ifdef GERMAN
	.include "data/maps/PetalburgCity/text_de.inc"
	.include "data/maps/SlateportCity/text_de.inc"
	.include "data/maps/MauvilleCity/text_de.inc"
	.include "data/maps/RustboroCity/text_de.inc"
	.include "data/maps/FortreeCity/text_de.inc"
	.include "data/maps/LilycoveCity/text_de.inc"
	.include "data/maps/MossdeepCity/text_de.inc"
	.include "data/maps/SootopolisCity/text_de.inc"
	.include "data/maps/EverGrandeCity/text_de.inc"
	.include "data/maps/LittlerootTown/text_de.inc"
	.include "data/maps/OldaleTown/text_de.inc"
	.include "data/maps/DewfordTown/text_de.inc"
	.include "data/maps/LavaridgeTown/text_de.inc"
	.include "data/maps/FallarborTown/text_de.inc"
	.include "data/maps/VerdanturfTown/text_de.inc"
	.include "data/maps/PacifidlogTown/text_de.inc"
	.include "data/maps/Route101/text_de.inc"
	.include "data/maps/Route102/text_de.inc"
	.include "data/maps/Route103/text_de.inc"
	.include "data/maps/Route104/text_de.inc"
	.include "data/maps/Route106/text_de.inc"
	.include "data/maps/Route109/text_de.inc"
	.include "data/maps/Route110/text_de.inc"
	.include "data/maps/Route111/text_de.inc"
	.include "data/maps/Route112/text_de.inc"
	.include "data/maps/Route113/text_de.inc"
	.include "data/maps/Route114/text_de.inc"
	.include "data/maps/Route115/text_de.inc"
	.include "data/maps/Route116/text_de.inc"
	.include "data/maps/Route117/text_de.inc"
	.include "data/maps/Route118/text_de.inc"
	.include "data/maps/Route119/text_de.inc"
	.include "data/maps/Route120/text_de.inc"
	.include "data/maps/Route121/text_de.inc"
	.include "data/maps/Route123/text_de.inc"
	.include "data/maps/Route124/text_de.inc"
	.include "data/maps/Route128/text_de.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_1F/text_de.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_2F/text_de.inc"
	.include "data/maps/LittlerootTown_MaysHouse_1F/text_de.inc"
	.include "data/maps/LittlerootTown_MaysHouse_2F/text_de.inc"
	.include "data/maps/LittlerootTown_ProfessorBirchsLab/text_de.inc"
	.include "data/maps/OldaleTown_House1/text_de.inc"
	.include "data/maps/OldaleTown_House2/text_de.inc"
	.include "data/maps/OldaleTown_PokemonCenter_1F/text_de.inc"
	.include "data/maps/OldaleTown_Mart/text_de.inc"
	.include "data/maps/DewfordTown_House1/text_de.inc"
	.include "data/maps/DewfordTown_PokemonCenter_1F/text_de.inc"
	.include "data/maps/DewfordTown_Gym/text_de.inc"
	.include "data/maps/DewfordTown_Hall/text_de.inc"
	.include "data/maps/DewfordTown_House2/text_de.inc"
	.include "data/maps/LavaridgeTown_HerbShop/text_de.inc"
	.include "data/maps/LavaridgeTown_Gym_1F/text_de.inc"
	.include "data/maps/LavaridgeTown_House/text_de.inc"
	.include "data/maps/LavaridgeTown_Mart/text_de.inc"
	.include "data/maps/LavaridgeTown_PokemonCenter_1F/text_de.inc"
	.include "data/maps/FallarborTown_Mart/text_de.inc"
	.include "data/maps/FallarborTown_ContestLobby/text_de.inc"
	.include "data/maps/FallarborTown_ContestHall/text_de.inc"
	.include "data/maps/FallarborTown_PokemonCenter_1F/text_de.inc"
	.include "data/maps/FallarborTown_CozmosHouse/text_de.inc"
	.include "data/maps/FallarborTown_MoveRelearnersHouse/text_de.inc"
	.include "data/maps/VerdanturfTown_ContestLobby/text_de.inc"
	.include "data/maps/VerdanturfTown_ContestHall/text_de.inc"
	.include "data/maps/VerdanturfTown_Mart/text_de.inc"
	.include "data/maps/VerdanturfTown_PokemonCenter_1F/text_de.inc"
	.include "data/maps/VerdanturfTown_WandasHouse/text_de.inc"
	.include "data/maps/VerdanturfTown_FriendshipRatersHouse/text_de.inc"
	.include "data/maps/VerdanturfTown_House/text_de.inc"
	.include "data/maps/PacifidlogTown_PokemonCenter_1F/text_de.inc"
	.include "data/maps/PacifidlogTown_House1/text_de.inc"
	.include "data/maps/PacifidlogTown_House2/text_de.inc"
	.include "data/maps/PacifidlogTown_House3/text_de.inc"
	.include "data/maps/PacifidlogTown_House4/text_de.inc"
	.include "data/maps/PacifidlogTown_House5/text_de.inc"
	.include "data/maps/PetalburgCity_WallysHouse/text_de.inc"
	.include "data/maps/PetalburgCity_Gym/text_de.inc"
	.include "data/maps/PetalburgCity_House1/text_de.inc"
	.include "data/maps/PetalburgCity_House2/text_de.inc"
	.include "data/maps/PetalburgCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/PetalburgCity_Mart/text_de.inc"
	.include "data/maps/SlateportCity_SternsShipyard_1F/text_de.inc"
	.include "data/maps/SlateportCity_SternsShipyard_2F/text_de.inc"
	.include "data/maps/SlateportCity_ContestLobby/text_de.inc"
	.include "data/maps/SlateportCity_ContestHall/text_de.inc"
	.include "data/maps/SlateportCity_NameRatersHouse/text_de.inc"
	.include "data/maps/SlateportCity_PokemonFanClub/text_de.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_1F/text_de.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_2F/text_de.inc"
	.include "data/maps/SlateportCity_Harbor/text_de.inc"
	.include "data/maps/SlateportCity_House/text_de.inc"
	.include "data/maps/SlateportCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/SlateportCity_Mart/text_de.inc"
	.include "data/maps/MauvilleCity_Gym/text_de.inc"
	.include "data/maps/MauvilleCity_BikeShop/text_de.inc"
	.include "data/maps/MauvilleCity_House1/text_de.inc"
	.include "data/maps/MauvilleCity_GameCorner/text_de.inc"
	.include "data/maps/MauvilleCity_House2/text_de.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_2F/text_de.inc"
	.include "data/maps/MauvilleCity_Mart/text_de.inc"
	.include "data/maps/RustboroCity_DevonCorp_1F/text_de.inc"
	.include "data/maps/RustboroCity_DevonCorp_2F/text_de.inc"
	.include "data/maps/RustboroCity_DevonCorp_3F/text_de.inc"
	.include "data/maps/RustboroCity_Gym/text_de.inc"
	.include "data/maps/RustboroCity_PokemonSchool/text_de.inc"
	.include "data/maps/RustboroCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/RustboroCity_Mart/text_de.inc"
	.include "data/maps/RustboroCity_Flat1_1F/text_de.inc"
	.include "data/maps/RustboroCity_Flat1_2F/text_de.inc"
	.include "data/maps/RustboroCity_House1/text_de.inc"
	.include "data/maps/RustboroCity_CuttersHouse/text_de.inc"
	.include "data/maps/RustboroCity_House2/text_de.inc"
	.include "data/maps/RustboroCity_Flat2_1F/text_de.inc"
	.include "data/maps/RustboroCity_Flat2_2F/text_de.inc"
	.include "data/maps/RustboroCity_Flat2_3F/text_de.inc"
	.include "data/maps/RustboroCity_House3/text_de.inc"
	.include "data/maps/FortreeCity_House1/text_de.inc"
	.include "data/maps/FortreeCity_Gym/text_de.inc"
	.include "data/maps/FortreeCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/FortreeCity_Mart/text_de.inc"
	.include "data/maps/FortreeCity_House2/text_de.inc"
	.include "data/maps/FortreeCity_House3/text_de.inc"
	.include "data/maps/FortreeCity_House4/text_de.inc"
	.include "data/maps/FortreeCity_House5/text_de.inc"
	.include "data/maps/FortreeCity_DecorationShop/text_de.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_1F/text_de.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_2F/text_de.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_1F/text_de.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_2F/text_de.inc"
	.include "data/maps/LilycoveCity_ContestLobby/text_de.inc"
	.include "data/maps/LilycoveCity_ContestHall/text_de.inc"
	.include "data/maps/LilycoveCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/LilycoveCity_PokemonTrainerFanClub/text_de.inc"
	.include "data/maps/LilycoveCity_Harbor/text_de.inc"
	.include "data/maps/LilycoveCity_MoveDeletersHouse/text_de.inc"
	.include "data/maps/LilycoveCity_House1/text_de.inc"
	.include "data/maps/LilycoveCity_House2/text_de.inc"
	.include "data/maps/LilycoveCity_House3/text_de.inc"
	.include "data/maps/LilycoveCity_House4/text_de.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_1F/text_de.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_2F/text_de.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_3F/text_de.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_4F/text_de.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_5F/text_de.inc"
	.include "data/maps/LilycoveCity_DepartmentStoreRooftop/text_de.inc"
	.include "data/maps/MossdeepCity_Gym/text_de.inc"
	.include "data/maps/MossdeepCity_House1/text_de.inc"
	.include "data/maps/MossdeepCity_House2/text_de.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_2F/text_de.inc"
	.include "data/maps/MossdeepCity_Mart/text_de.inc"
	.include "data/maps/MossdeepCity_House3/text_de.inc"
	.include "data/maps/MossdeepCity_StevensHouse/text_de.inc"
	.include "data/maps/MossdeepCity_House4/text_de.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_1F/text_de.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_2F/text_de.inc"
	.include "data/maps/MossdeepCity_MysteryEventsHouse_1F/text_de.inc"
	.include "data/maps/SootopolisCity_Gym_1F/text_de.inc"
	.include "data/maps/SootopolisCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/SootopolisCity_Mart/text_de.inc"
	.include "data/maps/SootopolisCity_House1/text_de.inc"
	.include "data/maps/SootopolisCity_House2/text_de.inc"
	.include "data/maps/SootopolisCity_House3/text_de.inc"
	.include "data/maps/SootopolisCity_House4/text_de.inc"
	.include "data/maps/SootopolisCity_House5/text_de.inc"
	.include "data/maps/SootopolisCity_House6/text_de.inc"
	.include "data/maps/SootopolisCity_House7/text_de.inc"
	.include "data/maps/SootopolisCity_BarboachAndShroomishHouse/text_de.inc"
	.include "data/maps/EverGrandeCity_SidneysRoom/text_de.inc"
	.include "data/maps/EverGrandeCity_PhoebesRoom/text_de.inc"
	.include "data/maps/EverGrandeCity_GlaciasRoom/text_de.inc"
	.include "data/maps/EverGrandeCity_DrakesRoom/text_de.inc"
	.include "data/maps/EverGrandeCity_ChampionsRoom/text_de.inc"
	.include "data/maps/EverGrandeCity_PokemonLeague_1F/text_de.inc"
	.include "data/maps/EverGrandeCity_HallOfFame/text_de.inc"
	.include "data/maps/EverGrandeCity_PokemonCenter_1F/text_de.inc"
	.include "data/maps/Route104_MrBrineysHouse/text_de.inc"
	.include "data/maps/Route111_WinstrateFamilysHouse/text_de.inc"
	.include "data/maps/Route111_OldLadysRestStop/text_de.inc"
	.include "data/maps/Route112_CableCarStation/text_de.inc"
	.include "data/maps/MtChimney_CableCarStation/text_de.inc"
	.include "data/maps/Route114_FossilManiacsHouse/text_de.inc"
	.include "data/maps/Route114_FossilManiacsTunnel/text_de.inc"
	.include "data/maps/Route114_LanettesHouse/text_de.inc"
	.include "data/maps/Route116_TunnelersRestHouse/text_de.inc"
	.include "data/maps/MeteorFalls_1F_1R/text_de.inc"
	.include "data/maps/MeteorFalls_1F_2R/text_de.inc"
	.include "data/maps/RusturfTunnel/text_de.inc"
	.include "data/maps/GraniteCave_1F/text_de.inc"
	.include "data/maps/GraniteCave_StevensRoom/text_de.inc"
	.include "data/maps/PetalburgWoods/text_de.inc"
	.include "data/maps/MtChimney/text_de.inc"
	.include "data/maps/JaggedPass/text_de.inc"
	.include "data/maps/MtPyre_1F/text_de.inc"
	.include "data/maps/MtPyre_2F/text_de.inc"
	.include "data/maps/MtPyre_3F/text_de.inc"
	.include "data/maps/MtPyre_4F/text_de.inc"
	.include "data/maps/MtPyre_5F/text_de.inc"
	.include "data/maps/MtPyre_6F/text_de.inc"
	.include "data/maps/AquaHideout_1F/text_de.inc"
	.include "data/maps/AquaHideout_B1F/text_de.inc"
	.include "data/maps/AquaHideout_B2F/text_de.inc"
	.include "data/maps/Underwater_SeafloorCavern/text_de.inc"
	.include "data/maps/SeafloorCavern_Room1/text_de.inc"
	.include "data/maps/SeafloorCavern_Room3/text_de.inc"
	.include "data/maps/SeafloorCavern_Room4/text_de.inc"
	.include "data/maps/VictoryRoad_1F/text_de.inc"
	.include "data/maps/VictoryRoad_B1F/text_de.inc"
	.include "data/maps/VictoryRoad_B2F/text_de.inc"
	.include "data/maps/ShoalCave_LowTideLowerRoom/text_de.inc"
	.include "data/maps/NewMauville_Entrance/text_de.inc"
	.include "data/maps/NewMauville_Inside/text_de.inc"
	.include "data/maps/AbandonedShip_Corridors_1F/text_de.inc"
	.include "data/maps/AbandonedShip_Rooms_1F/text_de.inc"
	.include "data/maps/AbandonedShip_Corridors_B1F/text_de.inc"
	.include "data/maps/AbandonedShip_Rooms_B1F/text_de.inc"
	.include "data/maps/AbandonedShip_Rooms2_B1F/text_de.inc"
	.include "data/maps/AbandonedShip_Rooms2_1F/text_de.inc"
	.include "data/maps/AbandonedShip_CaptainsOffice/text_de.inc"
	.include "data/maps/AbandonedShip_HiddenFloorCorridors/text_de.inc"
	.include "data/maps/AbandonedShip_HiddenFloorRooms/text_de.inc"
	.include "data/text/german/shared_secret_base.inc"
	.include "data/maps/InsideOfTruck/text_de.inc"
	.include "data/maps/SSTidalCorridor/text_de.inc"
	.include "data/maps/SSTidalLowerDeck/text_de.inc"
	.include "data/maps/SSTidalRooms/text_de.inc"
	.include "data/maps/BattleTower_Outside/text_de.inc"
	.include "data/maps/BattleTower_Lobby/text_de.inc"
	.include "data/maps/BattleTower_BattleRoom/text_de.inc"
	.include "data/maps/Route104_Prototype/text_de.inc"
	.include "data/maps/Route104_PrototypePrettyPetalFlowerShop/text_de.inc"
	.include "data/maps/Route109_SeashoreHouse/text_de.inc"
	.include "data/maps/Route110_TrickHouseEntrance/text_de.inc"
.else
	.include "data/maps/PetalburgCity/text.inc"
	.include "data/maps/SlateportCity/text.inc"
	.include "data/maps/MauvilleCity/text.inc"
	.include "data/maps/RustboroCity/text.inc"
	.include "data/maps/FortreeCity/text.inc"
	.include "data/maps/LilycoveCity/text.inc"
	.include "data/maps/MossdeepCity/text.inc"
	.include "data/maps/SootopolisCity/text.inc"
	.include "data/maps/EverGrandeCity/text.inc"
	.include "data/maps/LittlerootTown/text.inc"
	.include "data/maps/OldaleTown/text.inc"
	.include "data/maps/DewfordTown/text.inc"
	.include "data/maps/LavaridgeTown/text.inc"
	.include "data/maps/FallarborTown/text.inc"
	.include "data/maps/VerdanturfTown/text.inc"
	.include "data/maps/PacifidlogTown/text.inc"
	.include "data/maps/Route101/text.inc"
	.include "data/maps/Route102/text.inc"
	.include "data/maps/Route103/text.inc"
	.include "data/maps/Route104/text.inc"
	.include "data/maps/Route106/text.inc"
	.include "data/maps/Route109/text.inc"
	.include "data/maps/Route110/text.inc"
	.include "data/maps/Route111/text.inc"
	.include "data/maps/Route112/text.inc"
	.include "data/maps/Route113/text.inc"
	.include "data/maps/Route114/text.inc"
	.include "data/maps/Route115/text.inc"
	.include "data/maps/Route116/text.inc"
	.include "data/maps/Route117/text.inc"
	.include "data/maps/Route118/text.inc"
	.include "data/maps/Route119/text.inc"
	.include "data/maps/Route120/text.inc"
	.include "data/maps/Route121/text.inc"
	.include "data/maps/Route123/text.inc"
	.include "data/maps/Route124/text.inc"
	.include "data/maps/Route128/text.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_1F/text.inc"
	.include "data/maps/LittlerootTown_BrendansHouse_2F/text.inc"
	.include "data/maps/LittlerootTown_MaysHouse_1F/text.inc"
	.include "data/maps/LittlerootTown_MaysHouse_2F/text.inc"
	.include "data/maps/LittlerootTown_ProfessorBirchsLab/text.inc"
	.include "data/maps/OldaleTown_House1/text.inc"
	.include "data/maps/OldaleTown_House2/text.inc"
	.include "data/maps/OldaleTown_PokemonCenter_1F/text.inc"
	.include "data/maps/OldaleTown_Mart/text.inc"
	.include "data/maps/DewfordTown_House1/text.inc"
	.include "data/maps/DewfordTown_PokemonCenter_1F/text.inc"
	.include "data/maps/DewfordTown_Gym/text.inc"
	.include "data/maps/DewfordTown_Hall/text.inc"
	.include "data/maps/DewfordTown_House2/text.inc"
	.include "data/maps/LavaridgeTown_HerbShop/text.inc"
	.include "data/maps/LavaridgeTown_Gym_1F/text.inc"
	.include "data/maps/LavaridgeTown_House/text.inc"
	.include "data/maps/LavaridgeTown_Mart/text.inc"
	.include "data/maps/LavaridgeTown_PokemonCenter_1F/text.inc"
	.include "data/maps/FallarborTown_Mart/text.inc"
	.include "data/maps/FallarborTown_ContestLobby/text.inc"
	.include "data/maps/FallarborTown_ContestHall/text.inc"
	.include "data/maps/FallarborTown_PokemonCenter_1F/text.inc"
	.include "data/maps/FallarborTown_CozmosHouse/text.inc"
	.include "data/maps/FallarborTown_MoveRelearnersHouse/text.inc"
	.include "data/maps/VerdanturfTown_ContestLobby/text.inc"
	.include "data/maps/VerdanturfTown_ContestHall/text.inc"
	.include "data/maps/VerdanturfTown_Mart/text.inc"
	.include "data/maps/VerdanturfTown_PokemonCenter_1F/text.inc"
	.include "data/maps/VerdanturfTown_WandasHouse/text.inc"
	.include "data/maps/VerdanturfTown_FriendshipRatersHouse/text.inc"
	.include "data/maps/VerdanturfTown_House/text.inc"
	.include "data/maps/PacifidlogTown_PokemonCenter_1F/text.inc"
	.include "data/maps/PacifidlogTown_House1/text.inc"
	.include "data/maps/PacifidlogTown_House2/text.inc"
	.include "data/maps/PacifidlogTown_House3/text.inc"
	.include "data/maps/PacifidlogTown_House4/text.inc"
	.include "data/maps/PacifidlogTown_House5/text.inc"
	.include "data/maps/PetalburgCity_WallysHouse/text.inc"
	.include "data/maps/PetalburgCity_Gym/text.inc"
	.include "data/maps/PetalburgCity_House1/text.inc"
	.include "data/maps/PetalburgCity_House2/text.inc"
	.include "data/maps/PetalburgCity_PokemonCenter_1F/text.inc"
	.include "data/maps/PetalburgCity_Mart/text.inc"
	.include "data/maps/SlateportCity_SternsShipyard_1F/text.inc"
	.include "data/maps/SlateportCity_SternsShipyard_2F/text.inc"
	.include "data/maps/SlateportCity_ContestLobby/text.inc"
	.include "data/maps/SlateportCity_ContestHall/text.inc"
	.include "data/maps/SlateportCity_NameRatersHouse/text.inc"
	.include "data/maps/SlateportCity_PokemonFanClub/text.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_1F/text.inc"
	.include "data/maps/SlateportCity_OceanicMuseum_2F/text.inc"
	.include "data/maps/SlateportCity_Harbor/text.inc"
	.include "data/maps/SlateportCity_House/text.inc"
	.include "data/maps/SlateportCity_PokemonCenter_1F/text.inc"
	.include "data/maps/SlateportCity_Mart/text.inc"
	.include "data/maps/MauvilleCity_Gym/text.inc"
	.include "data/maps/MauvilleCity_BikeShop/text.inc"
	.include "data/maps/MauvilleCity_House1/text.inc"
	.include "data/maps/MauvilleCity_GameCorner/text.inc"
	.include "data/maps/MauvilleCity_House2/text.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_1F/text.inc"
	.include "data/maps/MauvilleCity_PokemonCenter_2F/text.inc"
	.include "data/maps/MauvilleCity_Mart/text.inc"
	.include "data/maps/RustboroCity_DevonCorp_1F/text.inc"
	.include "data/maps/RustboroCity_DevonCorp_2F/text.inc"
	.include "data/maps/RustboroCity_DevonCorp_3F/text.inc"
	.include "data/maps/RustboroCity_Gym/text.inc"
	.include "data/maps/RustboroCity_PokemonSchool/text.inc"
	.include "data/maps/RustboroCity_PokemonCenter_1F/text.inc"
	.include "data/maps/RustboroCity_Mart/text.inc"
	.include "data/maps/RustboroCity_Flat1_1F/text.inc"
	.include "data/maps/RustboroCity_Flat1_2F/text.inc"
	.include "data/maps/RustboroCity_House1/text.inc"
	.include "data/maps/RustboroCity_CuttersHouse/text.inc"
	.include "data/maps/RustboroCity_House2/text.inc"
	.include "data/maps/RustboroCity_Flat2_1F/text.inc"
	.include "data/maps/RustboroCity_Flat2_2F/text.inc"
	.include "data/maps/RustboroCity_Flat2_3F/text.inc"
	.include "data/maps/RustboroCity_House3/text.inc"
	.include "data/maps/FortreeCity_House1/text.inc"
	.include "data/maps/FortreeCity_Gym/text.inc"
	.include "data/maps/FortreeCity_PokemonCenter_1F/text.inc"
	.include "data/maps/FortreeCity_Mart/text.inc"
	.include "data/maps/FortreeCity_House2/text.inc"
	.include "data/maps/FortreeCity_House3/text.inc"
	.include "data/maps/FortreeCity_House4/text.inc"
	.include "data/maps/FortreeCity_House5/text.inc"
	.include "data/maps/FortreeCity_DecorationShop/text.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_1F/text.inc"
	.include "data/maps/LilycoveCity_CoveLilyMotel_2F/text.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_1F/text.inc"
	.include "data/maps/LilycoveCity_LilycoveMuseum_2F/text.inc"
	.include "data/maps/LilycoveCity_ContestLobby/text.inc"
	.include "data/maps/LilycoveCity_ContestHall/text.inc"
	.include "data/maps/LilycoveCity_PokemonCenter_1F/text.inc"
	.include "data/maps/LilycoveCity_PokemonTrainerFanClub/text.inc"
	.include "data/maps/LilycoveCity_Harbor/text.inc"
	.include "data/maps/LilycoveCity_MoveDeletersHouse/text.inc"
	.include "data/maps/LilycoveCity_House1/text.inc"
	.include "data/maps/LilycoveCity_House2/text.inc"
	.include "data/maps/LilycoveCity_House3/text.inc"
	.include "data/maps/LilycoveCity_House4/text.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_1F/text.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_2F/text.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_3F/text.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_4F/text.inc"
	.include "data/maps/LilycoveCity_DepartmentStore_5F/text.inc"
	.include "data/maps/LilycoveCity_DepartmentStoreRooftop/text.inc"
	.include "data/maps/MossdeepCity_Gym/text.inc"
	.include "data/maps/MossdeepCity_House1/text.inc"
	.include "data/maps/MossdeepCity_House2/text.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_1F/text.inc"
	.include "data/maps/MossdeepCity_PokemonCenter_2F/text.inc"
	.include "data/maps/MossdeepCity_Mart/text.inc"
	.include "data/maps/MossdeepCity_House3/text.inc"
	.include "data/maps/MossdeepCity_StevensHouse/text.inc"
	.include "data/maps/MossdeepCity_House4/text.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_1F/text.inc"
	.include "data/maps/MossdeepCity_SpaceCenter_2F/text.inc"
	.include "data/maps/MossdeepCity_MysteryEventsHouse_1F/text.inc"
	.include "data/maps/SootopolisCity_Gym_1F/text.inc"
	.include "data/maps/SootopolisCity_PokemonCenter_1F/text.inc"
	.include "data/maps/SootopolisCity_Mart/text.inc"
	.include "data/maps/SootopolisCity_House1/text.inc"
	.include "data/maps/SootopolisCity_House2/text.inc"
	.include "data/maps/SootopolisCity_House3/text.inc"
	.include "data/maps/SootopolisCity_House4/text.inc"
	.include "data/maps/SootopolisCity_House5/text.inc"
	.include "data/maps/SootopolisCity_House6/text.inc"
	.include "data/maps/SootopolisCity_House7/text.inc"
	.include "data/maps/SootopolisCity_BarboachAndShroomishHouse/text.inc"
	.include "data/maps/EverGrandeCity_SidneysRoom/text.inc"
	.include "data/maps/EverGrandeCity_PhoebesRoom/text.inc"
	.include "data/maps/EverGrandeCity_GlaciasRoom/text.inc"
	.include "data/maps/EverGrandeCity_DrakesRoom/text.inc"
	.include "data/maps/EverGrandeCity_ChampionsRoom/text.inc"
	.include "data/maps/EverGrandeCity_PokemonLeague_1F/text.inc"
	.include "data/maps/EverGrandeCity_HallOfFame/text.inc"
	.include "data/maps/EverGrandeCity_PokemonCenter_1F/text.inc"
	.include "data/maps/Route104_MrBrineysHouse/text.inc"
	.include "data/maps/Route111_WinstrateFamilysHouse/text.inc"
	.include "data/maps/Route111_OldLadysRestStop/text.inc"
	.include "data/maps/Route112_CableCarStation/text.inc"
	.include "data/maps/MtChimney_CableCarStation/text.inc"
	.include "data/maps/Route114_FossilManiacsHouse/text.inc"
	.include "data/maps/Route114_FossilManiacsTunnel/text.inc"
	.include "data/maps/Route114_LanettesHouse/text.inc"
	.include "data/maps/Route116_TunnelersRestHouse/text.inc"
	.include "data/maps/MeteorFalls_1F_1R/text.inc"
	.include "data/maps/MeteorFalls_1F_2R/text.inc"
	.include "data/maps/RusturfTunnel/text.inc"
	.include "data/maps/GraniteCave_1F/text.inc"
	.include "data/maps/GraniteCave_StevensRoom/text.inc"
	.include "data/maps/PetalburgWoods/text.inc"
	.include "data/maps/MtChimney/text.inc"
	.include "data/maps/JaggedPass/text.inc"
	.include "data/maps/MtPyre_1F/text.inc"
	.include "data/maps/MtPyre_2F/text.inc"
	.include "data/maps/MtPyre_3F/text.inc"
	.include "data/maps/MtPyre_4F/text.inc"
	.include "data/maps/MtPyre_5F/text.inc"
	.include "data/maps/MtPyre_6F/text.inc"
	.include "data/maps/AquaHideout_1F/text.inc"
	.include "data/maps/AquaHideout_B1F/text.inc"
	.include "data/maps/AquaHideout_B2F/text.inc"
	.include "data/maps/Underwater_SeafloorCavern/text.inc"
	.include "data/maps/SeafloorCavern_Room1/text.inc"
	.include "data/maps/SeafloorCavern_Room3/text.inc"
	.include "data/maps/SeafloorCavern_Room4/text.inc"
	.include "data/maps/VictoryRoad_1F/text.inc"
	.include "data/maps/VictoryRoad_B1F/text.inc"
	.include "data/maps/VictoryRoad_B2F/text.inc"
	.include "data/maps/ShoalCave_LowTideLowerRoom/text.inc"
	.include "data/maps/NewMauville_Entrance/text.inc"
	.include "data/maps/NewMauville_Inside/text.inc"
	.include "data/maps/AbandonedShip_Corridors_1F/text.inc"
	.include "data/maps/AbandonedShip_Rooms_1F/text.inc"
	.include "data/maps/AbandonedShip_Corridors_B1F/text.inc"
	.include "data/maps/AbandonedShip_Rooms_B1F/text.inc"
	.include "data/maps/AbandonedShip_Rooms2_B1F/text.inc"
	.include "data/maps/AbandonedShip_Rooms2_1F/text.inc"
	.include "data/maps/AbandonedShip_CaptainsOffice/text.inc"
	.include "data/maps/AbandonedShip_HiddenFloorCorridors/text.inc"
	.include "data/maps/AbandonedShip_HiddenFloorRooms/text.inc"
	.include "data/text/shared_secret_base.inc"
	.include "data/maps/InsideOfTruck/text.inc"
	.include "data/maps/SSTidalCorridor/text.inc"
	.include "data/maps/SSTidalLowerDeck/text.inc"
	.include "data/maps/SSTidalRooms/text.inc"
	.include "data/maps/BattleTower_Outside/text.inc"
	.include "data/maps/BattleTower_Lobby/text.inc"
	.include "data/maps/BattleTower_BattleRoom/text.inc"
	.include "data/maps/Route104_Prototype/text.inc"
	.include "data/maps/Route104_PrototypePrettyPetalFlowerShop/text.inc"
	.include "data/maps/Route109_SeashoreHouse/text.inc"
	.include "data/maps/Route110_TrickHouseEntrance/text.inc"
.endif
.endif
.endif
.endif

.ifdef ITALIAN
	.include "data/maps/Route110_TrickHouseEnd/text_it.inc"
	.include "data/maps/Route110_TrickHousePuzzle1/text_it.inc"
	.include "data/maps/Route110_TrickHousePuzzle2/text_it.inc"
	.include "data/maps/Route110_TrickHousePuzzle3/text_it.inc"
	.include "data/maps/Route110_TrickHousePuzzle4/text_it.inc"
	.include "data/maps/Route110_TrickHousePuzzle5/text_it.inc"
	.include "data/maps/Route110_TrickHousePuzzle6/text_it.inc"
	.include "data/maps/Route110_TrickHousePuzzle7/text_it.inc"
	.include "data/maps/Route110_TrickHousePuzzle8/text_it.inc"
	.include "data/maps/Route110_SeasideCyclingRoadSouthEntrance/text_it.inc"
	.include "data/maps/Route110_SeasideCyclingRoadNorthEntrance/text_it.inc"
	.include "data/maps/Route113_GlassWorkshop/text_it.inc"
	.include "data/maps/Route119_WeatherInstitute_1F/text_it.inc"
	.include "data/maps/Route119_WeatherInstitute_2F/text_it.inc"
	.include "data/maps/Route119_House/text_it.inc"
	.include "data/maps/Route124_DivingTreasureHuntersHouse/text_it.inc"
.else
.ifdef FRENCH
	.include "data/maps/Route110_TrickHouseEnd/text_fr.inc"
	.include "data/maps/Route110_TrickHousePuzzle1/text_fr.inc"
	.include "data/maps/Route110_TrickHousePuzzle2/text_fr.inc"
	.include "data/maps/Route110_TrickHousePuzzle3/text_fr.inc"
	.include "data/maps/Route110_TrickHousePuzzle4/text_fr.inc"
	.include "data/maps/Route110_TrickHousePuzzle5/text_fr.inc"
	.include "data/maps/Route110_TrickHousePuzzle6/text_fr.inc"
	.include "data/maps/Route110_TrickHousePuzzle7/text_fr.inc"
	.include "data/maps/Route110_TrickHousePuzzle8/text_fr.inc"
	.include "data/maps/Route110_SeasideCyclingRoadSouthEntrance/text_fr.inc"
	.include "data/maps/Route110_SeasideCyclingRoadNorthEntrance/text_fr.inc"
	.include "data/maps/Route113_GlassWorkshop/text_fr.inc"
	.include "data/maps/Route119_WeatherInstitute_1F/text_fr.inc"
	.include "data/maps/Route119_WeatherInstitute_2F/text_fr.inc"
	.include "data/maps/Route119_House/text_fr.inc"
	.include "data/maps/Route124_DivingTreasureHuntersHouse/text_fr.inc"
.else
.ifdef SPANISH
	.include "data/maps/Route110_TrickHouseEnd/text_es.inc"
	.include "data/maps/Route110_TrickHousePuzzle1/text_es.inc"
	.include "data/maps/Route110_TrickHousePuzzle2/text_es.inc"
	.include "data/maps/Route110_TrickHousePuzzle3/text_es.inc"
	.include "data/maps/Route110_TrickHousePuzzle4/text_es.inc"
	.include "data/maps/Route110_TrickHousePuzzle5/text_es.inc"
	.include "data/maps/Route110_TrickHousePuzzle6/text_es.inc"
	.include "data/maps/Route110_TrickHousePuzzle7/text_es.inc"
	.include "data/maps/Route110_TrickHousePuzzle8/text_es.inc"
	.include "data/maps/Route110_SeasideCyclingRoadSouthEntrance/text_es.inc"
	.include "data/maps/Route110_SeasideCyclingRoadNorthEntrance/text_es.inc"
	.include "data/maps/Route113_GlassWorkshop/text_es.inc"
	.include "data/maps/Route119_WeatherInstitute_1F/text_es.inc"
	.include "data/maps/Route119_WeatherInstitute_2F/text_es.inc"
	.include "data/maps/Route119_House/text_es.inc"
	.include "data/maps/Route124_DivingTreasureHuntersHouse/text_es.inc"
.else
.ifdef GERMAN
	.include "data/maps/Route110_TrickHouseEnd/text_de.inc"
	.include "data/maps/Route110_TrickHousePuzzle1/text_de.inc"
	.include "data/maps/Route110_TrickHousePuzzle2/text_de.inc"
	.include "data/maps/Route110_TrickHousePuzzle3/text_de.inc"
	.include "data/maps/Route110_TrickHousePuzzle4/text_de.inc"
	.include "data/maps/Route110_TrickHousePuzzle5/text_de.inc"
	.include "data/maps/Route110_TrickHousePuzzle6/text_de.inc"
	.include "data/maps/Route110_TrickHousePuzzle7/text_de.inc"
	.include "data/maps/Route110_TrickHousePuzzle8/text_de.inc"
	.include "data/maps/Route110_SeasideCyclingRoadSouthEntrance/text_de.inc"
	.include "data/maps/Route110_SeasideCyclingRoadNorthEntrance/text_de.inc"
	.include "data/maps/Route113_GlassWorkshop/text_de.inc"
	.include "data/maps/Route119_WeatherInstitute_1F/text_de.inc"
	.include "data/maps/Route119_WeatherInstitute_2F/text_de.inc"
	.include "data/maps/Route119_House/text_de.inc"
	.include "data/maps/Route124_DivingTreasureHuntersHouse/text_de.inc"
.else
	.include "data/maps/Route110_TrickHouseEnd/text.inc"
	.include "data/maps/Route110_TrickHousePuzzle1/text.inc"
	.include "data/maps/Route110_TrickHousePuzzle2/text.inc"
	.include "data/maps/Route110_TrickHousePuzzle3/text.inc"
	.include "data/maps/Route110_TrickHousePuzzle4/text.inc"
	.include "data/maps/Route110_TrickHousePuzzle5/text.inc"
	.include "data/maps/Route110_TrickHousePuzzle6/text.inc"
	.include "data/maps/Route110_TrickHousePuzzle7/text.inc"
	.include "data/maps/Route110_TrickHousePuzzle8/text.inc"
	.include "data/maps/Route110_SeasideCyclingRoadSouthEntrance/text.inc"
	.include "data/maps/Route110_SeasideCyclingRoadNorthEntrance/text.inc"
	.include "data/maps/Route113_GlassWorkshop/text.inc"
	.include "data/maps/Route119_WeatherInstitute_1F/text.inc"
	.include "data/maps/Route119_WeatherInstitute_2F/text.inc"
	.include "data/maps/Route119_House/text.inc"
	.include "data/maps/Route124_DivingTreasureHuntersHouse/text.inc"
.endif
.endif
.endif
.endif

	.include "data/scripts/std_msgbox.inc"
	.include "data/scripts/trainer_battle.inc"
	.include "data/scripts/new_game.inc"
	.include "data/scripts/hall_of_fame.inc"

EventScript_WhiteOut:: @ 819FC74
	call EverGrandeCity_HallOfFame_EventScript_ResetEliteFour
	call EventScript_TryReadyRivalForGoGoggles
	goto EventScript_ResetMrBriney
	end

EventScript_TryReadyRivalForGoGoggles:
	goto_if_set FLAG_RECEIVED_GO_GOGGLES, Common_EventScript_NopReturn
	goto_if_unset FLAG_DEFEATED_LAVARIDGE_GYM, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_LAVARIDGE_TOWN_RIVAL
	setvar VAR_LAVARIDGE_RIVAL_STATE, 2
	return

EventScript_ResetMrBriney:: @ 819FC9F
	goto_if_eq VAR_BRINEY_LOCATION, 1, EventScript_MoveMrBrineyToHouse
	goto_if_eq VAR_BRINEY_LOCATION, 2, EventScript_MoveMrBrineyToDewford
	goto_if_eq VAR_BRINEY_LOCATION, 3, EventScript_MoveMrBrineyToRoute109
	end

EventScript_MoveMrBrineyToHouse::
	setflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	setflag FLAG_HIDE_ROUTE_109_MR_BRINEY
	setflag FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT
	clearflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	end

EventScript_MoveMrBrineyToDewford::
	setflag FLAG_HIDE_ROUTE_109_MR_BRINEY
	setflag FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	clearflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	clearflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	end

EventScript_MoveMrBrineyToRoute109::
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	setflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	clearflag FLAG_HIDE_ROUTE_109_MR_BRINEY
	clearflag FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT
	end

EverGrandeCity_HallOfFame_EventScript_ResetEliteFour:: @ 819FD09
	clearflag FLAG_DEFEATED_ELITE_4_SIDNEY
	clearflag FLAG_DEFEATED_ELITE_4_PHOEBE
	clearflag FLAG_DEFEATED_ELITE_4_GLACIA
	clearflag FLAG_DEFEATED_ELITE_4_DRAKE
	setvar VAR_ELITE_4_STATE, 0
	return

Common_EventScript_UpdateBrineyLocation:: @ 819FD1B
	goto_if_unset FLAG_RECEIVED_POKENAV, Common_EventScript_NopReturn
	goto_if_set FLAG_DEFEATED_PETALBURG_GYM, Common_EventScript_NopReturn
	goto_if_unset FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT, EventScript_SetBrineyLocation_House
	goto_if_unset FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN, EventScript_SetBrineyLocation_Dewford
	goto_if_unset FLAG_HIDE_ROUTE_109_MR_BRINEY, EventScript_SetBrineyLocation_Route109
	return

EventScript_SetBrineyLocation_House:: @ 819FD49
	setvar VAR_BRINEY_LOCATION, 1
	return

EventScript_SetBrineyLocation_Dewford:: @ 819FD4F
	setvar VAR_BRINEY_LOCATION, 2
	return

EventScript_SetBrineyLocation_Route109:: @ 819FD55
	setvar VAR_BRINEY_LOCATION, 3
	return

	.include "data/scripts/pkmn_center_nurse.inc"
	.include "data/scripts/obtain_item.inc"
	.include "data/scripts/record_mix.inc"
	.include "data/scripts/pc.inc"

Common_EventScript_ShowPokemartSign:: @ 81A00E1
	msgbox gText_PokemartSign, MSGBOX_SIGN
	end

Common_EventScript_ShowPokemonCenterSign:: @ 81A00EA
	msgbox gText_PokemonCenterSign, MSGBOX_SIGN
	end

Common_ShowEasyChatScreen:: @ 81A00F3
	fadescreen FADE_TO_BLACK
	special ShowEasyChatScreen
	fadescreen FADE_FROM_BLACK
	return

Common_EventScript_ReadyPetalburgGymForBattle:: @ 81A00FB
	clearflag FLAG_HIDE_PETALBURG_GYM_GREETER
	setflag FLAG_PETALBURG_MART_EXPANDED_ITEMS
	return

Common_EventScript_BufferTrendyPhrase:: @ 81A0102
	dotimebasedevents
	setvar VAR_0x8004, 0
	special BufferTrendyPhraseString
	return

EventScript_BackupMrBrineyLocation:: @ 81A010C
	copyvar VAR_0x8008, VAR_BRINEY_LOCATION
	setvar VAR_BRINEY_LOCATION, 0
	return

	.include "data/scripts/surf.inc"
	.include "data/scripts/rival_graphics.inc"
	.include "data/scripts/dynamic_npc_graphics.inc"
	.include "data/scripts/set_gym_trainers.inc"

Common_EventScript_ShowBagIsFull:: @ 81A029B
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

Common_EventScript_BagIsFull:: @ 81A02A5
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	return

Common_EventScript_ShowNoRoomForDecor:: @ 81A02AE
	msgbox gText_NoRoomLeftForAnother, MSGBOX_DEFAULT
	release
	end

Common_EventScript_NoRoomForDecor:: @ 81A02B8
	msgbox gText_NoRoomLeftForAnother, MSGBOX_DEFAULT
	return

Common_EventScript_SetLegendaryWeather:: @ 81A02C1
	.ifdef SAPPHIRE
	setweather WEATHER_DOWNPOUR
	.else
	setweather WEATHER_DROUGHT
	.endif
	return

Common_EventScript_PlayGymBadgeFanfare:: @ 81A02C5
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	return

Common_EventScript_OutOfCenterPartyHeal:: @ 81A02CA
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	return

EventScript_RegionMap:: @ 81A02D6
	lockall
	msgbox Common_Text_LookCloserAtMap, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	special FieldShowRegionMap
	releaseall
	end

Common_EventScript_PlayBrineysBoatMusic:: @ 81A02E7
	setflag FLAG_DONT_TRANSITION_MUSIC
	playbgm MUS_SAILING, FALSE
	return

Common_EventScript_StopBrineysBoatMusic:: @ 81A02EF
	clearflag FLAG_DONT_TRANSITION_MUSIC
	fadedefaultbgm
	return

	.include "data/scripts/prof_birch.inc"

Common_EventScript_FerryDepart:: @ 81A040E
	delay 60
	applywaitmovement VAR_0x8004, Movement_FerryDepart
	return

Movement_FerryDepart: @ 81A041C
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

EventScript_HideMrBriney:: @ 81A0424
	setflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	setflag FLAG_HIDE_ROUTE_109_MR_BRINEY
	setflag FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	setvar VAR_BRINEY_LOCATION, 0
	return

RusturfTunnel_EventScript_SetRusturfTunnelOpen:: @ 81A0442
	removeobject LOCALID_RUSTURF_TUNNEL_WANDAS_BF
	removeobject LOCALID_RUSTURF_TUNNEL_WANDA
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDA
	setvar VAR_RUSTURF_TUNNEL_STATE, 6
	setflag FLAG_RUSTURF_TUNNEL_OPENED
	return

EventScript_UnusedBoardFerry::
	delay 30
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	showplayer
	delay 30
	applywaitmovement LOCALID_PLAYER, Movement_UnusedBoardFerry
	delay 30
	return

Movement_UnusedBoardFerry:
	walk_up
	step_end

Common_EventScript_FerryDepartIsland:: @ 81A047C
	call_if_eq VAR_FACING, DIR_SOUTH, Ferry_EventScript_DepartIslandSouth
	call_if_eq VAR_FACING, DIR_WEST, Ferry_EventScript_DepartIslandWest
	delay 30
	hideplayer
	call Common_EventScript_FerryDepart
	return

	.include "data/scripts/cave_of_origin.inc"
	.include "data/scripts/static_pokemon.inc"
	.include "data/scripts/kecleon.inc"

Common_EventScript_NameReceivedPartyMon:: @ 81A0678
	fadescreen FADE_TO_BLACK
	special ChangePokemonNickname
	return

Common_EventScript_PlayerHandedOverTheItem:: @ 81A067F
	bufferitemname STR_VAR_1, VAR_0x8004
	playfanfare MUS_OBTAIN_TMHM
	message gText_PlayerHandedOverTheItem
	waitmessage
	waitfanfare
	removeitem VAR_0x8004, 1
	return

	.include "data/scripts/elite_four.inc"
	.include "data/scripts/movement.inc"
	.include "data/scripts/check_furniture.inc"
.ifdef ITALIAN
	.include "data/text/italian/sample_message.inc"
	.include "data/text/italian/record_mix.inc"
	.include "data/text/italian/pc.inc"
	.include "data/text/italian/pkmn_center_nurse.inc"
	.include "data/text/italian/mart_clerk.inc"
	.include "data/text/italian/obtain_item.inc"
.else
.ifdef FRENCH
	.include "data/text/french/sample_message.inc"
	.include "data/text/french/record_mix.inc"
	.include "data/text/french/pc.inc"
	.include "data/text/french/pkmn_center_nurse.inc"
	.include "data/text/french/mart_clerk.inc"
	.include "data/text/french/obtain_item.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/sample_message.inc"
	.include "data/text/spanish/record_mix.inc"
	.include "data/text/spanish/pc.inc"
	.include "data/text/spanish/pkmn_center_nurse.inc"
	.include "data/text/spanish/mart_clerk.inc"
	.include "data/text/spanish/obtain_item.inc"
.else
.ifdef GERMAN
	.include "data/text/german/sample_message.inc"
	.include "data/text/german/record_mix.inc"
	.include "data/text/german/pc.inc"
	.include "data/text/german/pkmn_center_nurse.inc"
	.include "data/text/german/mart_clerk.inc"
	.include "data/text/german/obtain_item.inc"
.else
	.include "data/text/sample_message.inc"
	.include "data/text/record_mix.inc"
	.include "data/text/pc.inc"
	.include "data/text/pkmn_center_nurse.inc"
	.include "data/text/mart_clerk.inc"
	.include "data/text/obtain_item.inc"
.endif
.endif
.endif
.endif

.ifdef ITALIAN
	.include "data/text/italian/general.inc"
.else
.ifdef FRENCH
	.include "data/text/french/general.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/general.inc"
.else
.ifdef GERMAN
	.include "data/text/german/general.inc"
.else
	.include "data/text/general.inc"
.endif
.endif
.endif
.endif

EventScript_SelectWithoutRegisteredItem:: @ 81A14AF
	msgbox gText_SelectWithoutRegisteredItem, MSGBOX_SIGN
	end

	.include "data/scripts/field_poison.inc"

Common_EventScript_NopReturn:: @ 81A14DC
	return

	.include "data/scripts/debug.inc"
	.include "data/scripts/berry_tree.inc"
.ifdef ITALIAN
	.include "data/text/italian/berry_tree.inc"
	.include "data/text/italian/secret_power.inc"
	.include "data/text/italian/secret_base_trainers.inc"
.else
.ifdef FRENCH
	.include "data/text/french/berry_tree.inc"
	.include "data/text/french/secret_power.inc"
	.include "data/text/french/secret_base_trainers.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/berry_tree.inc"
	.include "data/text/spanish/secret_power.inc"
	.include "data/text/spanish/secret_base_trainers.inc"
.else
.ifdef GERMAN
	.include "data/text/german/berry_tree.inc"
	.include "data/text/german/secret_power.inc"
	.include "data/text/german/secret_base_trainers.inc"
.else
	.include "data/text/berry_tree.inc"
	.include "data/text/secret_power.inc"
	.include "data/text/secret_base_trainers.inc"
.endif
.endif
.endif
.endif
	.include "data/scripts/secret_base.inc"
.ifdef ITALIAN
	.include "data/text/italian/secret_base.inc"
.else
.ifdef FRENCH
	.include "data/text/french/secret_base.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/secret_base.inc"
.else
.ifdef GERMAN
	.include "data/text/german/secret_base.inc"
.else
	.include "data/text/secret_base.inc"
.endif
.endif
.endif
.endif
	.include "data/scripts/cable_club.inc"
.ifdef ITALIAN
	.include "data/text/italian/cable_club.inc"
.else
.ifdef FRENCH
	.include "data/text/french/cable_club.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/cable_club.inc"
.else
.ifdef GERMAN
	.include "data/text/german/cable_club.inc"
.else
	.include "data/text/cable_club.inc"
.endif
.endif
.endif
.endif
	.include "data/scripts/contest_hall.inc"
.ifdef ITALIAN
	.include "data/text/italian/contest_hall.inc"
.else
.ifdef FRENCH
	.include "data/text/french/contest_hall.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/contest_hall.inc"
.else
.ifdef GERMAN
	.include "data/text/german/contest_hall.inc"
.else
	.include "data/text/contest_hall.inc"
.endif
.endif
.endif
.endif
	.include "data/scripts/tv.inc"
.ifdef ITALIAN
	.include "data/text/italian/tv.inc"
	.include "data/text/italian/pokemon_news.inc"
.else
.ifdef FRENCH
	.include "data/text/french/tv.inc"
	.include "data/text/french/pokemon_news.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/tv.inc"
	.include "data/text/spanish/pokemon_news.inc"
.else
.ifdef GERMAN
	.include "data/text/german/tv.inc"
	.include "data/text/german/pokemon_news.inc"
.else
	.include "data/text/tv.inc"
	.include "data/text/pokemon_news.inc"
.endif
.endif
.endif
.endif

	.include "data/scripts/interview.inc"

	.include "data/scripts/gabby_and_ty.inc"

	.include "data/scripts/mauville_man.inc"

	.include "data/scripts/field_move_scripts.inc"
	.include "data/scripts/item_ball_scripts.inc"

	.include "data/scripts/profile_man.inc"
.ifdef ITALIAN
	.include "data/text/italian/profile_man.inc"
.else
.ifdef FRENCH
	.include "data/text/french/profile_man.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/profile_man.inc"
.else
.ifdef GERMAN
	.include "data/text/german/profile_man.inc"
.else
	.include "data/text/profile_man.inc"
.endif
.endif
.endif
.endif

	.include "data/scripts/day_care.inc"

	MtChimney_LeaderScripts
	MtPyre_Summit_GruntScripts

	MtChimney_TeamText
.ifdef ITALIAN
	.include "data/maps/SeafloorCavern_Room9/text_it.inc"
	.include "data/maps/CaveOfOrigin_B4F/text_it.inc"
	.include "data/maps/MtPyre_Summit/text_it.inc"
.else
.ifdef FRENCH
	.include "data/maps/SeafloorCavern_Room9/text_fr.inc"
	.include "data/maps/CaveOfOrigin_B4F/text_fr.inc"
	.include "data/maps/MtPyre_Summit/text_fr.inc"
.else
.ifdef SPANISH
	.include "data/maps/SeafloorCavern_Room9/text_es.inc"
	.include "data/maps/CaveOfOrigin_B4F/text_es.inc"
	.include "data/maps/MtPyre_Summit/text_es.inc"
.else
.ifdef GERMAN
	.include "data/maps/SeafloorCavern_Room9/text_de.inc"
	.include "data/maps/CaveOfOrigin_B4F/text_de.inc"
	.include "data/maps/MtPyre_Summit/text_de.inc"
.else
	.include "data/maps/SeafloorCavern_Room9/text.inc"
	.include "data/maps/CaveOfOrigin_B4F/text.inc"
	.include "data/maps/MtPyre_Summit/text.inc"
.endif
.endif
.endif
.endif

	.include "data/scripts/flash.inc"

	.include "data/scripts/players_house.inc"

	.include "data/scripts/berry_blender.inc"

.ifdef ITALIAN
	.include "data/text/italian/trainers.inc"
.else
.ifdef FRENCH
	.include "data/text/french/trainers.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/trainers.inc"
.else
.ifdef GERMAN
	.include "data/text/german/trainers.inc"
.else
	.include "data/text/trainers.inc"
.endif
.endif
.endif
.endif

	.include "data/scripts/repel.inc"

	.include "data/scripts/safari_zone.inc"
.ifdef ITALIAN
	.include "data/text/italian/safari_zone.inc"
.else
.ifdef FRENCH
	.include "data/text/french/safari_zone.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/safari_zone.inc"
.else
.ifdef GERMAN
	.include "data/text/german/safari_zone.inc"
.else
	.include "data/text/safari_zone.inc"
.endif
.endif
.endif
.endif

	.include "data/scripts/roulette.inc"
.ifdef ITALIAN
	.include "data/text/italian/roulette.inc"
	.include "data/text/italian/pokemon_size_record.inc"
	.include "data/text/italian/pokedex_rating.inc"
	.include "data/text/italian/lottery_corner.inc"
	.include "data/text/italian/eon_ticket.inc"
	.include "data/text/italian/braille.inc"
	.include "data/text/italian/berries.inc"
	.include "data/text/italian/shoal_cave.inc"
	.include "data/text/italian/check_furniture.inc"
.else
.ifdef FRENCH
	.include "data/text/french/roulette.inc"
	.include "data/text/french/pokemon_size_record.inc"
	.include "data/text/french/pokedex_rating.inc"
	.include "data/text/french/lottery_corner.inc"
	.include "data/text/french/eon_ticket.inc"
	.include "data/text/french/braille.inc"
	.include "data/text/french/berries.inc"
	.include "data/text/french/shoal_cave.inc"
	.include "data/text/french/check_furniture.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/roulette.inc"
	.include "data/text/spanish/pokemon_size_record.inc"
	.include "data/text/spanish/pokedex_rating.inc"
	.include "data/text/spanish/lottery_corner.inc"
	.include "data/text/spanish/eon_ticket.inc"
	.include "data/text/spanish/braille.inc"
	.include "data/text/spanish/berries.inc"
	.include "data/text/spanish/shoal_cave.inc"
	.include "data/text/spanish/check_furniture.inc"
.else
.ifdef GERMAN
	.include "data/text/german/roulette.inc"
	.include "data/text/german/pokemon_size_record.inc"
	.include "data/text/german/pokedex_rating.inc"
	.include "data/text/german/lottery_corner.inc"
	.include "data/text/german/eon_ticket.inc"
	.include "data/text/german/braille.inc"
	.include "data/text/german/berries.inc"
	.include "data/text/german/shoal_cave.inc"
	.include "data/text/german/check_furniture.inc"
.else
	.include "data/text/roulette.inc"
	.include "data/text/pokemon_size_record.inc"
	.include "data/text/pokedex_rating.inc"
	.include "data/text/lottery_corner.inc"
	.include "data/text/eon_ticket.inc"
	.include "data/text/braille.inc"
	.include "data/text/berries.inc"
	.include "data/text/shoal_cave.inc"
	.include "data/text/check_furniture.inc"
.endif
.endif
.endif
.endif
	.include "data/scripts/cave_hole.inc"

	.include "data/scripts/test_signpost.inc"

@ 81C6C84
@ object file boundary?
	.align 2
	.string "$"

.ifdef ITALIAN
	.include "data/text/italian/save.inc"
	.include "data/text/italian/birch_speech.inc"
.else
.ifdef FRENCH
	.include "data/text/french/save.inc"
	.include "data/text/french/birch_speech.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/save.inc"
	.include "data/text/spanish/birch_speech.inc"
.else
.ifdef GERMAN
	.include "data/text/german/save.inc"
	.include "data/text/german/birch_speech.inc"
.else
	.include "data/text/save.inc"
	.include "data/text/birch_speech.inc"
.endif
.endif
.endif
.endif
