@ the second big chunk of data

#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/pokemon.h"
#include "constants/trainers.h"
#define __ASSEMBLER__ 1
#include "data.h"
#undef __ASSEMBLER__

#define BATTLER_OFFSET(i) (gSharedMem + 0x8000 + MON_PIC_SIZE * (i))
	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.section .rodata

	.align 2
gBattlerPicTable_PlayerLeft:: @ 81E7A10
	obj_frame_tiles BATTLER_OFFSET(0), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(1), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(2), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(3), MON_PIC_SIZE

	.align 2
gBattlerPicTable_OpponentLeft:: @ 81E7A30
	obj_frame_tiles BATTLER_OFFSET(4), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(5), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(6), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(7), MON_PIC_SIZE

	.align 2
gBattlerPicTable_PlayerRight:: @ 81E7A50
	obj_frame_tiles BATTLER_OFFSET(8), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(9), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(10), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(11), MON_PIC_SIZE

	.align 2
gBattlerPicTable_OpponentRight:: @ 81E7A70
	obj_frame_tiles BATTLER_OFFSET(12), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(13), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(14), MON_PIC_SIZE
	obj_frame_tiles BATTLER_OFFSET(15), MON_PIC_SIZE

	.align 2
sAnim_GeneralFrame0:: @ 81E7A90
	obj_image_anim_frame 0, 0
	obj_image_anim_end

	.align 2
sAnim_GeneralFrame3:: @ 81E7A98
	obj_image_anim_frame 3, 0
	obj_image_anim_end

	.align 2
sAffineAnim_Battler_Normal:: @ 81E7AA0
	obj_rot_scal_anim_frame 0x100, 0x100, 0, 0
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_Flipped:: @ 81E7AB0
	obj_rot_scal_anim_frame -0x100, 0x100, 0, 0
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_Emerge:: @ 81E7AC0
	obj_rot_scal_anim_frame 0x28, 0x28, 0, 0
	obj_rot_scal_anim_frame 0x12, 0x12, 0, 12
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_Return:: @ 81E7AD8
	obj_rot_scal_anim_frame -0x2, -0x2, 0, 18
	obj_rot_scal_anim_frame -0x10, -0x10, 0, 15
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_HorizontalSquishLoop:: @ 81E7AF0
	obj_rot_scal_anim_frame 0xA0, 0x100, 0, 0
	obj_rot_scal_anim_frame 0x4, 0x0, 0, 8
	obj_rot_scal_anim_frame -0x4, 0x0, 0, 8
	obj_rot_scal_anim_jump 1

	.align 2
sAffineAnim_Battler_Grow:: @ 81E7B10
	obj_rot_scal_anim_frame 0x2, 0x2, 0, 20
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_Shrink:: @ 81E7B20
	obj_rot_scal_anim_frame -0x2, -0x2, 0, 20
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_BigToSmall:: @ 81E7B30
	obj_rot_scal_anim_frame 0x100, 0x100, 0, 0
	obj_rot_scal_anim_frame -0x10, -0x10, 0, 9
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_GrowLarge:: @ 81E7B48
	obj_rot_scal_anim_frame 0x4, 0x4, 0, 63
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_TipRight:: @ 81E7B58
	obj_rot_scal_anim_frame 0x0, 0x0, -3, 5
	obj_rot_scal_anim_frame 0x0, 0x0, 3, 5
	obj_rot_scal_anim_end

	.align 2
gAffineAnims_BattleSpritePlayerSide:: @ 81E7B70
	.4byte sAffineAnim_Battler_Normal
	.4byte sAffineAnim_Battler_Emerge
	.4byte sAffineAnim_Battler_Return
	.4byte sAffineAnim_Battler_HorizontalSquishLoop
	.4byte sAffineAnim_Battler_Grow
	.4byte sAffineAnim_Battler_Shrink
	.4byte sAffineAnim_Battler_GrowLarge
	.4byte sAffineAnim_Battler_TipRight
	.4byte sAffineAnim_Battler_BigToSmall

	.align 2
sAffineAnim_Battler_SpinShrink:: @ 81E7B94
	obj_rot_scal_anim_frame -0x4, -0x4, 4, 63
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_TipLeft:: @ 81E7BA4
	obj_rot_scal_anim_frame 0x0, 0x0, 3, 5
	obj_rot_scal_anim_frame 0x0, 0x0, -3, 5
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_RotateUpAndBack:: @ 81E7BBC
	obj_rot_scal_anim_frame 0x0, 0x0, -5, 20
	obj_rot_scal_anim_frame 0x0, 0x0, 0, 20
	obj_rot_scal_anim_frame 0x0, 0x0, 5, 20
	obj_rot_scal_anim_end

	.align 2
sAffineAnim_Battler_Spin:: @ 81E7BDC
	obj_rot_scal_anim_frame 0x0, 0x0, 9, 110
	obj_rot_scal_anim_end

	.align 2
gAffineAnims_BattleSpriteOpponentSide:: @ 81E7BEC
	.4byte sAffineAnim_Battler_Normal
	.4byte sAffineAnim_Battler_Emerge
	.4byte sAffineAnim_Battler_Return
	.4byte sAffineAnim_Battler_HorizontalSquishLoop
	.4byte sAffineAnim_Battler_Grow
	.4byte sAffineAnim_Battler_Shrink
	.4byte sAffineAnim_Battler_SpinShrink
	.4byte sAffineAnim_Battler_TipLeft
	.4byte sAffineAnim_Battler_RotateUpAndBack
	.4byte sAffineAnim_Battler_BigToSmall
	.4byte sAffineAnim_Battler_Spin

	.align 2
gAffineAnims_BattleSpriteContest:: @ 81E7C18
	.4byte sAffineAnim_Battler_Flipped
	.4byte sAffineAnim_Battler_Emerge
	.4byte sAffineAnim_Battler_Return
	.4byte sAffineAnim_Battler_HorizontalSquishLoop
	.4byte sAffineAnim_Battler_Grow
	.4byte sAffineAnim_Battler_Shrink
	.4byte sAffineAnim_Battler_SpinShrink
	.4byte sAffineAnim_Battler_TipLeft
	.4byte sAffineAnim_Battler_RotateUpAndBack
	.4byte sAffineAnim_Battler_BigToSmall
	.4byte sAffineAnim_Battler_Spin

	.align 2
sAnim_MonPic_0:: @ 81E7C44
	obj_image_anim_frame 0, 0
	obj_image_anim_end

	.align 2
sAnim_MonPic_1:: @ 81E7C4C
	obj_image_anim_frame 1, 0
	obj_image_anim_end

	.align 2
sAnim_MonPic_2:: @ 81E7C54
	obj_image_anim_frame 2, 0
	obj_image_anim_end

	.align 2
sAnim_MonPic_3:: @ 81E7C5C
	obj_image_anim_frame 3, 0
	obj_image_anim_end

	.align 2
gAnims_MonPic:: @ 81E7C64
	.4byte sAnim_MonPic_0
	.4byte sAnim_MonPic_1
	.4byte sAnim_MonPic_2
	.4byte sAnim_MonPic_3

@ 81E7C74
	.include "src/data/pokemon_graphics/front_pic_coordinates.inc"

@ 81E8354
	.include "src/data/pokemon_graphics/front_pic_table.inc"

@ 81E9114
	.include "src/data/pokemon_graphics/back_pic_coordinates.inc"

@ 81E97F4
	.include "src/data/pokemon_graphics/back_pic_table.inc"

@ 81EA5B4
	.include "src/data/pokemon_graphics/palette_table.inc"

@ 81EB374
	.include "src/data/pokemon_graphics/shiny_palette_table.inc"

	.align 2
gSpriteAnim_81EC134:: @ 81EC134
	obj_image_anim_frame 0, 7
	obj_image_anim_end

	.align 2
gSpriteAnim_81EC13C:: @ 81EC13C
	obj_image_anim_frame 0, 2
	obj_image_anim_end

	.align 2
gSpriteAnim_81EC144:: @ 81EC144
	obj_image_anim_frame 0, 2
	obj_image_anim_end

	.align 2
gSpriteAnimTable_81EC14C:: @ 81EC14C
	.4byte sAnim_GeneralFrame0

	.align 2
gSpriteAnimTable_81EC150:: @ 81EC150
	.4byte sAnim_GeneralFrame0

	.align 2
gSpriteAnimTable_81EC154:: @ 81EC154
	.4byte sAnim_GeneralFrame0
	.4byte gSpriteAnim_81EC134

	.align 2
sAnims_Youngster:: @ 81EC15C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Hiker:: @ 81EC160
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Beauty:: @ 81EC164
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Fisherman:: @ 81EC168
	.4byte sAnim_GeneralFrame0

	.align 2
gSpriteAnimTable_81EC16C:: @ 81EC16C
	.4byte sAnim_GeneralFrame0
	.4byte gSpriteAnim_81EC13C

	.align 2
gSpriteAnimTable_81EC174:: @ 81EC174
	.4byte sAnim_GeneralFrame0
	.4byte gSpriteAnim_81EC144

	.align 2
sAnims_AquaGruntM:: @ 81EC17C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Twins:: @ 81EC180
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_SwimmerF:: @ 81EC184
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_BugCatcher:: @ 81EC188
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_SchoolKidM:: @ 81EC18C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_RichBoy:: @ 81EC190
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_SrAndJr:: @ 81EC194
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_BlackBelt:: @ 81EC198
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Wally:: @ 81EC19C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_AquaGruntF:: @ 81EC1A0
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_TuberF:: @ 81EC1A4
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_HexManiac:: @ 81EC1A8
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_PokemonBreederF:: @ 81EC1AC
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_MagmaGruntM:: @ 81EC1B0
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_MagmaGruntF:: @ 81EC1B4
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Interviewer:: @ 81EC1B8
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_TuberM:: @ 81EC1BC
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_YoungCouple:: @ 81EC1C0
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Guitarist:: @ 81EC1C4
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Gentleman:: @ 81EC1C8
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Steven:: @ 81EC1CC
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_MagmaLeaderMaxie:: @ 81EC1D0
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_RunningTriathleteF:: @ 81EC1D4
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_RunningTriathleteM:: @ 81EC1D8
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_BattleGirl:: @ 81EC1DC
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_CyclingTriathleteF:: @ 81EC1E0
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_SwimmerM:: @ 81EC1E4
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_PokefanF:: @ 81EC1E8
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_ExpertM:: @ 81EC1EC
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_ExpertF:: @ 81EC1F0
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_SwimmingTriathleteM:: @ 81EC1F4
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_SwimmingTriathleteF:: @ 81EC1F8
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_DragonTamer:: @ 81EC1FC
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_BirdKeeper:: @ 81EC200
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_NinjaBoy:: @ 81EC204
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_ParasolLady:: @ 81EC208
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_BugManiac:: @ 81EC20C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Sailor:: @ 81EC210
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Collector:: @ 81EC214
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_PokemonBreederM:: @ 81EC218
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_PokemonRangerM:: @ 81EC21C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_PokemonRangerF:: @ 81EC220
	.4byte sAnim_GeneralFrame0

	.align 2
gSpriteAnimTable_81EC224:: @ 81EC224
	.4byte sAnim_GeneralFrame0

	.align 2
gSpriteAnimTable_81EC228:: @ 81EC228
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_AromaLady:: @ 81EC22C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_RuinManiac:: @ 81EC230
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_CoolTrainerM:: @ 81EC234
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_CoolTrainerF:: @ 81EC238
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Pokemaniac:: @ 81EC23C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Kindler:: @ 81EC240
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Camper:: @ 81EC244
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_Picnicker:: @ 81EC248
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_PsychicM:: @ 81EC24C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_PsychicF:: @ 81EC250
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_SchoolKidF:: @ 81EC254
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_PokefanM:: @ 81EC258
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_SisAndBro:: @ 81EC25C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_OldCouple:: @ 81EC260
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_AquaAdminM:: @ 81EC264
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_AquaAdminF:: @ 81EC268
	.4byte sAnim_GeneralFrame0

	.align 2
gSpriteAnimTable_81EC26C:: @ 81EC26C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_AquaLeaderArchie:: @ 81EC270
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_LeaderRoxanne:: @ 81EC274
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_LeaderBrawly:: @ 81EC278
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_LeaderWattson:: @ 81EC27C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_LeaderFlannery:: @ 81EC280
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_LeaderNorman:: @ 81EC284
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_LeaderWinona:: @ 81EC288
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_LeaderTateAndLiza:: @ 81EC28C
	.4byte sAnim_GeneralFrame0

	.align 2
gSpriteAnimTable_81EC290:: @ 81EC290
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_EliteFourSidney:: @ 81EC294
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_EliteFourPhoebe:: @ 81EC298
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_EliteFourGlacia:: @ 81EC29C
	.4byte sAnim_GeneralFrame0

	.align 2
sAnims_EliteFourDrake:: @ 81EC2A0
	.4byte sAnim_GeneralFrame0

	.align 2
gTrainerFrontAnimsPtrTable:: @ 81EC2A4
	.4byte gSpriteAnimTable_81EC14C
	.4byte gSpriteAnimTable_81EC150
	.4byte gSpriteAnimTable_81EC154
	.4byte sAnims_Youngster
	.4byte sAnims_Hiker
	.4byte sAnims_Beauty
	.4byte sAnims_Fisherman
	.4byte gSpriteAnimTable_81EC16C
	.4byte gSpriteAnimTable_81EC174
	.4byte sAnims_AquaGruntM
	.4byte sAnims_Twins
	.4byte sAnims_SwimmerF
	.4byte sAnims_BugCatcher
	.4byte sAnims_SchoolKidM
	.4byte sAnims_RichBoy
	.4byte sAnims_SrAndJr
	.4byte sAnims_BlackBelt
	.4byte sAnims_Wally
	.4byte sAnims_AquaGruntF
	.4byte sAnims_TuberF
	.4byte sAnims_HexManiac
	.4byte sAnims_PokemonBreederF
	.4byte sAnims_MagmaGruntM
	.4byte sAnims_MagmaGruntF
	.4byte sAnims_Interviewer
	.4byte sAnims_TuberM
	.4byte sAnims_YoungCouple
	.4byte sAnims_Guitarist
	.4byte sAnims_Gentleman
	.4byte sAnims_Steven
	.4byte sAnims_MagmaLeaderMaxie
	.4byte sAnims_RunningTriathleteF
	.4byte sAnims_RunningTriathleteM
	.4byte sAnims_BattleGirl
	.4byte sAnims_CyclingTriathleteF
	.4byte sAnims_SwimmerM
	.4byte sAnims_PokefanF
	.4byte sAnims_ExpertM
	.4byte sAnims_ExpertF
	.4byte sAnims_SwimmingTriathleteM
	.4byte sAnims_SwimmingTriathleteF
	.4byte sAnims_DragonTamer
	.4byte sAnims_BirdKeeper
	.4byte sAnims_NinjaBoy
	.4byte sAnims_ParasolLady
	.4byte sAnims_BugManiac
	.4byte sAnims_Sailor
	.4byte sAnims_Collector
	.4byte sAnims_PokemonBreederM
	.4byte sAnims_PokemonRangerM
	.4byte sAnims_PokemonRangerF
	.4byte gSpriteAnimTable_81EC224
	.4byte gSpriteAnimTable_81EC228
	.4byte sAnims_AromaLady
	.4byte sAnims_RuinManiac
	.4byte sAnims_CoolTrainerM
	.4byte sAnims_CoolTrainerF
	.4byte sAnims_Pokemaniac
	.4byte sAnims_Kindler
	.4byte sAnims_Camper
	.4byte sAnims_Picnicker
	.4byte sAnims_PsychicM
	.4byte sAnims_PsychicF
	.4byte sAnims_SchoolKidF
	.4byte sAnims_PokefanM
	.4byte sAnims_SisAndBro
	.4byte sAnims_OldCouple
	.4byte sAnims_AquaAdminM
	.4byte sAnims_AquaAdminF
	.4byte gSpriteAnimTable_81EC26C
	.4byte sAnims_AquaLeaderArchie
	.4byte sAnims_LeaderRoxanne
	.4byte sAnims_LeaderBrawly
	.4byte sAnims_LeaderWattson
	.4byte sAnims_LeaderFlannery
	.4byte sAnims_LeaderNorman
	.4byte sAnims_LeaderWinona
	.4byte sAnims_LeaderTateAndLiza
	.4byte gSpriteAnimTable_81EC290
	.4byte sAnims_EliteFourSidney
	.4byte sAnims_EliteFourPhoebe
	.4byte sAnims_EliteFourGlacia
	.4byte sAnims_EliteFourDrake

@ 81EC3F0
	.include "src/data/trainer_graphics/front_pic_coords.inc"

@ 81EC53C
	.include "src/data/trainer_graphics/front_pic_table.inc"

@ 81EC7D4
	.include "src/data/trainer_graphics/front_pic_palette_table.inc"

	.align 2
gSpriteAnim_81ECA6C:: @ 81ECA6C
	obj_image_anim_frame 0, 24
	obj_image_anim_frame 1, 9
	obj_image_anim_frame 2, 24
	obj_image_anim_frame 0, 9
	obj_image_anim_frame 3, 50
	obj_image_anim_end

	.align 2
gSpriteAnim_81ECA84:: @ 81ECA84
	obj_image_anim_frame 0, 24
	obj_image_anim_frame 1, 9
	obj_image_anim_frame 2, 24
	obj_image_anim_frame 0, 9
	obj_image_anim_frame 3, 50
	obj_image_anim_end

	.align 2
sAnimCmd_Wally_1:: @ 81ECA9C
	obj_image_anim_frame 0, 24
	obj_image_anim_frame 1, 9
	obj_image_anim_frame 2, 24
	obj_image_anim_frame 0, 9
	obj_image_anim_frame 3, 50
	obj_image_anim_end

	.align 2
gSpriteAnimTable_81ECAB4:: @ 81ECAB4
	.4byte sAnim_GeneralFrame3
	.4byte gSpriteAnim_81ECA6C

	.align 2
gSpriteAnimTable_81ECABC:: @ 81ECABC
	.4byte sAnim_GeneralFrame3
	.4byte gSpriteAnim_81ECA84

	.align 2
sBackAnims_Wally:: @ 81ECAC4
	.4byte sAnim_GeneralFrame3
	.4byte sAnimCmd_Wally_1

	.align 2
gTrainerBackAnimsPtrTable:: @ 81ECACC
	.4byte gSpriteAnimTable_81ECAB4
	.4byte gSpriteAnimTable_81ECABC
	.4byte sBackAnims_Wally
