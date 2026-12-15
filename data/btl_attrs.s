@ the second big chunk of data

#define __ASSEMBLER__ 1
#include "battle_main.h"
#include "pokeblock.h"
#include "scanline_effect.h"
#undef __ASSEMBLER__

#include "constants/battle.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/pokemon.h"
#include "constants/trainers.h"
	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.section .rodata

	.align 2
sIntroScanlineParams16Bit:: @ 81F9674
	.4byte REG_BG3HOFS
	.4byte SCANLINE_EFFECT_DMACNT_16BIT
	.4byte 1

	.align 2
gLinkResultWindows:: @ 81F9680
	.4byte gBattleWindowBg1
	.2byte 0x20
	.byte 0x13
	.byte 0x10
	.4byte BG_VRAM + 0xE104

	.4byte gBattleWindowBg2
	.2byte 0x40
	.byte 0x13
	.byte 0x10
	.4byte BG_VRAM + 0xF104

	.4byte gBattleWindowBg1
	.2byte 0x60
	.byte 0x13
	.byte 0x30
	.4byte BG_VRAM + 0xE204

	.4byte gBattleWindowBg2
	.2byte 0x80
	.byte 0x13
	.byte 0x30
	.4byte BG_VRAM + 0xF204

	.4byte gBattleWindowBg1
	.2byte 0x20
	.byte 0x13
	.byte 0x18
	.4byte BG_VRAM + 0xE1C4

	.4byte gBattleWindowBg2
	.2byte 0x40
	.byte 0x13
	.byte 0x18
	.4byte BG_VRAM + 0xF1C4

sText_ShedinjaJpnName:: @ 81F96C8
	.string "ヌケニン$" @ "Nukenin" (Shedinja)

	.align 2
gDebugBattleTransitionSprite:: @ 81F96D0
	spr_template 0, 0, gDummyOamData, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCB_DebugBattleTransition

.if DEBUG

UnkDebug0:: @ 0x821F3B8
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
@ Title battle menu window positions
gDebugBattlePartyFieldData::
	@ Field offset, left, top, maximum, initial value
	.2byte 2, 1, 2, NUM_SPECIES - 1, SPECIES_BULBASAUR
	.2byte 18, 10, 2, MAX_LEVEL, MIN_LEVEL
	.2byte 24, 14, 2, ITEMS_COUNT - 1, ITEM_NONE
	.2byte 46, 26, 2, 5, 0
	.2byte 48, 28, 2, 2, 0
	.2byte 52, 1, 4, NUM_SPECIES - 1, SPECIES_NONE
	.2byte 68, 10, 4, MAX_LEVEL, MIN_LEVEL
	.2byte 74, 14, 4, ITEMS_COUNT - 1, ITEM_NONE
	.2byte 96, 26, 4, 5, 0
	.2byte 98, 28, 4, 2, 0
	.2byte 102, 1, 6, NUM_SPECIES - 1, SPECIES_NONE
	.2byte 118, 10, 6, MAX_LEVEL, MIN_LEVEL
	.2byte 124, 14, 6, ITEMS_COUNT - 1, ITEM_NONE
	.2byte 146, 26, 6, 5, 0
	.2byte 148, 28, 6, 2, 0
	.2byte 152, 1, 8, NUM_SPECIES - 1, SPECIES_NONE
	.2byte 168, 10, 8, MAX_LEVEL, MIN_LEVEL
	.2byte 174, 14, 8, ITEMS_COUNT - 1, ITEM_NONE
	.2byte 196, 26, 8, 5, 0
	.2byte 198, 28, 8, 2, 0
	.2byte 202, 1, 10, NUM_SPECIES - 1, SPECIES_NONE
	.2byte 218, 10, 10, MAX_LEVEL, MIN_LEVEL
	.2byte 224, 14, 10, ITEMS_COUNT - 1, ITEM_NONE
	.2byte 246, 26, 10, 5, 0
	.2byte 248, 28, 10, 2, 0
	.2byte 252, 1, 12, NUM_SPECIES - 1, SPECIES_NONE
	.2byte 268, 10, 12, MAX_LEVEL, MIN_LEVEL
	.2byte 274, 14, 12, ITEMS_COUNT - 1, ITEM_NONE
	.2byte 296, 26, 12, 5, 0
	.2byte 298, 28, 12, 2, 0
	.2byte 302, 6, 18, 9, 1
	.2byte 308, 26, 18, 9, 1

gDebugBattleMoveFieldData::
	.2byte 310
gDebugBattleFirstMoveFieldLeft::
	.2byte 1
gDebugBattleFirstMoveFieldTop::
	.2byte 14, MOVES_COUNT - 1
gDebugBattleFirstMoveFieldInitialValue::
	.2byte MOVE_POUND
	.2byte 330, 12, 14, MOVES_COUNT - 1, MOVE_NONE
	.2byte 350, 1, 16, MOVES_COUNT - 1, MOVE_NONE
	.2byte 370, 12, 16, MOVES_COUNT - 1, MOVE_NONE

gDebugBattleAbilityFieldData::
	.2byte 390, 23, 14
	.2byte 404, 23, 16

gDebugBattleTypeFlags::
	.2byte 0
	.2byte BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE
	.2byte BATTLE_TYPE_TRAINER
	.2byte BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE
	.2byte BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK
	.2byte BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_DOUBLE
	.2byte BATTLE_TYPE_LINK_DOUBLE
	.2byte BATTLE_TYPE_WALLY_TUTORIAL
	.2byte BATTLE_TYPE_SAFARI
	.2byte 0

	.align 2, 0
	@ struct Pokeblock
gDebugBattlePokeblocks::
	.byte PBLOCK_CLR_RED, 20, 0, 0, 0, 0, 20
	.align 2, 0
	.byte PBLOCK_CLR_BLUE, 0, 20, 0, 0, 0, 20
	.align 2, 0
	.byte PBLOCK_CLR_PINK, 0, 0, 20, 0, 0, 20
	.align 2, 0
	.byte PBLOCK_CLR_GREEN, 0, 0, 0, 20, 0, 20
	.align 2, 0
	.byte PBLOCK_CLR_YELLOW, 0, 0, 0, 0, 20, 20
	.align 2, 0
	.byte PBLOCK_CLR_PURPLE, 20, 0, 20, 0, 0, 20
	.align 2, 0
	.byte PBLOCK_CLR_INDIGO, 0, 20, 0, 20, 0, 20
	.align 2, 0
	.byte PBLOCK_CLR_BROWN, 0, 0, 20, 0, 20, 20
	.align 2, 0
	.byte PBLOCK_CLR_LITE_BLUE, 20, 0, 0, 20, 0, 20
	.align 2, 0
	.byte PBLOCK_CLR_OLIVE, 0, 20, 0, 0, 20, 20
	.align 2, 0
	.byte PBLOCK_CLR_GRAY, 0, 2, 0, 2, 2, 0
	.align 2, 0
	.byte PBLOCK_CLR_BLACK, 3, 3, 3, 3, 3, 0
	.align 2, 0
	.byte PBLOCK_CLR_WHITE, 1, 1, 1, 1, 1, 1
	.align 2, 0
	.byte PBLOCK_CLR_GOLD, 20, 0, 0, 0, 0, 20
	.align 2, 0
	.byte PBLOCK_CLR_NONE, 0, 0, 0, 0, 0, 0
	.align 2, 0

.ifdef ENGLISH
gText_DebugBattleNoHeldItem:: @ 0x821F624
	.string "ーーーーーーーー$"
.else @ GERMAN
gText_DebugBattleNoHeldItem:: @ 0x821F624
	.string "ーーーーーーーーーーーー$"
.endif @ GERMAN

.if DEBUG_FIX
@ TODO: GERMAN translations
gDebugBattlePlayerNames:: @ 0x821F631
	.string "JUNICHI$"
	.string "STEVEN LOW$"
	.string "VALENCIA$"
	.string "HARUKOMACHI$"

gText_DebugBattleOtName:: @ 0x821F649
	.string "TETSUJI$"

gText_DebugBattleTwoSpaces::
    .string "  "

gText_DebugBattleSceneOn::
	.string "ON$"

gText_DebugBattleSceneOff::
	.string "OFF$"

gText_DebugBattleSoundMono::
	.string "MONO$"

gText_DebugBattleSoundStereo::
	.string "STEREO$"

@ 0x821F65F
	.string "TEST$"

@ 0x821F665
	.string "Received$"

@ 0x821F66D
	.string "Connection error$"
.else @ !DEBUG_FIX
gDebugBattlePlayerNames:: @ 0x821F631
	.string "ジュンイチ$"
	.string "ダイゴロウ$"
	.string "バレンシア$"
	.string "ハルコマチ$"

gText_DebugBattleOtName:: @ 0x821F649
	.string "てつじ$"

gText_DebugBattleTwoSpaces::
    .string "  "

gText_DebugBattleSceneOn::
	.string "オン$"

gText_DebugBattleSceneOff::
	.string "オフ$"

gText_DebugBattleSoundMono::
	.string "モノラル$"

gText_DebugBattleSoundStereo::
	.string "ステレオ$"

@ 0x821F65F
	.string "テストです$"

@ 0x821F665
	.string "うけとったって$"

@ 0x821F66D
	.string "せつぞくエラー$"

.endif @ !DEBUG_FIX

@ 0x821f675
	.byte 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x00
@ Debug battle menu curspr positions
gDebugBattlePartyCursorTilemapOffsets::
	.4byte 0x0C0, 0x0D2, 0x0DA, 0x0F2, 0x0F6
	.4byte 0x140, 0x152, 0x15A, 0x172, 0x176
	.4byte 0x1C0, 0x1D2, 0x1DA, 0x1F2, 0x1F6
	.4byte 0x240, 0x252, 0x25A, 0x272, 0x276
	.4byte 0x2C0, 0x2D2, 0x2DA, 0x2F2, 0x2F6
	.4byte 0x340, 0x352, 0x35A, 0x372, 0x376
	.4byte 0x4C0, 0x4D4, 0x4DE, 0x4E8, 0x4F2
	.4byte 0x8C0, 0x8D2, 0x8DA, 0x8F2, 0x8F6
	.4byte 0x940, 0x952, 0x95A, 0x972, 0x976
	.4byte 0x9C0, 0x9D2, 0x9DA, 0x9F2, 0x9F6
	.4byte 0xA40, 0xA52, 0xA5A, 0xA72, 0xA76
	.4byte 0xAC0, 0xAD2, 0xADA, 0xAF2, 0xAF6
	.4byte 0xB40, 0xB52, 0xB5A, 0xB72, 0xB76
	.4byte 0xCC0, 0xCD4, 0xCDE, 0xCE8, 0xCF2

gDebugBattleMoveCursorTilemapOffsets::
	.4byte 0x3C0, 0x3D6, 0x440, 0x456
	.4byte 0xBC0, 0xBD6, 0xC40, 0xC56

.if DEBUG_FIX
@ TODO: GERMAN translations
gText_DebugFlyingMonHeight:: @ 0x821F7B8
	.string "HEIGHT$"

gText_DebugFlyingMonEditorMenu:: @ 0x821F7BD
	.string "{PALETTE 1}{COLOR_HIGHLIGHT_SHADOW BLUE YELLOW MAGENTA}YOUR HEIGHT\n"
	.string "POKéMON FILE$"

gText_DebugFlyingMonLoadSaveMenu:: @ 0x821F7DA
	.string "{PALETTE 1}{COLOR_HIGHLIGHT_SHADOW BLUE YELLOW MAGENTA}LOAD\n"
	.string "SAVE$"

gText_DebugFlyingMonLoadConfirm:: @ 0x821F7EA
	.string "Would you like to load?$"

@ 0x821F7F3
gText_DebugFlyingMonSaveConfirm::
	.string "Would you like to save?$"

.else @ !DEBUG_FIX

gText_DebugFlyingMonHeight:: @ 0x821F7B8
	.string "たかさ　$"

gText_DebugFlyingMonEditorMenu:: @ 0x821F7BD
	.string "{PALETTE 1}{COLOR_HIGHLIGHT_SHADOW BLUE YELLOW MAGENTA}たかさ　　　ひこう\n"
	.string "ポケモン　　ファイル$"

gText_DebugFlyingMonLoadSaveMenu:: @ 0x821F7DA
	.string "{PALETTE 1}{COLOR_HIGHLIGHT_SHADOW BLUE YELLOW MAGENTA}ロード\n"
	.string "セーブ$"

gText_DebugFlyingMonLoadConfirm:: @ 0x821F7EA
	.string "ロードしますか？$"

@ 0x821F7F3
gText_DebugFlyingMonSaveConfirm::
	.string "セーブしますか？$"
.endif @ !DEBUG_FIX

.endif @ DEBUG

	.align 2
gOamData_BattleSpriteOpponentSide:: @ 81F96E8
	.2byte OAM_AFFINE_NORMAL_SIZE | OAM_OBJ_NORMAL | OAM_4BPP | OAM_SQUARE
	.2byte (OAM_SIZE_64x64 >> 16)
	.2byte 0x0800

	.align 2
gOamData_BattleSpritePlayerSide:: @ 81F96F0
	.2byte OAM_AFFINE_NORMAL_SIZE | OAM_OBJ_NORMAL | OAM_4BPP | OAM_SQUARE
	.2byte (OAM_SIZE_64x64 >> 16)
	.2byte 0x2800

	.align 2
sAnim_Unused:: @ 81F96F8
	obj_image_anim_frame 0, 5
	obj_image_anim_jump 0

	.align 2
sAnims_Unused:: @ 81F9700
	.4byte sAnim_Unused

	.align 2
sAffineAnim_Unused:: @ 81F9704
	obj_rot_scal_anim_frame -0x10, 0x0, 0, 4
	obj_rot_scal_anim_frame 0x0, 0x0, 0, 60
	obj_rot_scal_anim_jump 1

	.align 2
sAffineAnims_Unused:: @ 81F971C
	.4byte sAffineAnim_Unused

@ 81F9720
	.include "data/type_effectiveness.inc"

@ 81F9870
.ifdef GERMAN
	.include "data/text/german/type_names.inc"
.else
	.include "data/text/type_names.inc"
.endif

@ 81F98F0
	.include "data/trainer_money.inc"

@ 81F99CC
.ifdef GERMAN
	.include "data/text/german/ability_descriptions.inc"
.else
	.include "data/text/ability_descriptions.inc"
.endif

@ 81FA248
.ifdef GERMAN
	.include "data/text/german/ability_names.inc"
.else
	.include "data/text/ability_names.inc"
.endif

	.align 2
sTurnActionsFuncsTable:: @ 81FA640
	.4byte HandleAction_UseMove
	.4byte HandleAction_UseItem
	.4byte HandleAction_Switch
	.4byte HandleAction_Run
	.4byte HandleAction_WatchesCarefully
	.4byte HandleAction_SafariZoneBallThrow
	.4byte HandleAction_ThrowPokeblock
	.4byte HandleAction_GoNear
	.4byte HandleAction_SafariZoneRun
	.4byte HandleAction_WallyBallThrow
	.4byte HandleAction_RunBattleScript
	.4byte HandleAction_TryFinish
	.4byte HandleAction_ActionFinished
	.4byte HandleAction_NothingIsFainted

	.align 2
sEndTurnFuncsTable:: @ 81FA678
	.4byte HandleEndTurn_ContinueBattle
	.4byte HandleEndTurn_BattleWon
	.4byte HandleEndTurn_BattleLost
	.4byte HandleEndTurn_BattleLost
	.4byte HandleEndTurn_RanFromBattle
	.4byte HandleEndTurn_FinishBattle
	.4byte HandleEndTurn_MonFled
	.4byte HandleEndTurn_FinishBattle
	.4byte HandleEndTurn_FinishBattle

gStatusConditionString_PoisonJpn:: @ 81FA69C
	.string "どく$$$$$$"

gStatusConditionString_SleepJpn:: @ 81FA6A4
	.string "ねむり$$$$$"

gStatusConditionString_ParalysisJpn:: @ 81FA6AC
	.string "まひ$$$$$$"

gStatusConditionString_BurnJpn:: @ 81FA6B4
	.string "やけど$$$$$"

gStatusConditionString_IceJpn:: @ 81FA6BC
	.string "こおり$$$$$"

gStatusConditionString_ConfusionJpn:: @ 81FA6C4
	.string "こんらん$$$$"

gStatusConditionString_LoveJpn:: @ 81FA6CC
	.string "メロメロ$$$$"

	.align 2
gStatusConditionStringsTable:: @ 81FA6D4
	.4byte gStatusConditionString_PoisonJpn, gText_Poison
	.4byte gStatusConditionString_SleepJpn, gText_Sleep
	.4byte gStatusConditionString_ParalysisJpn, gText_Paralysis
	.4byte gStatusConditionString_BurnJpn, gText_Burn
	.4byte gStatusConditionString_IceJpn, gText_Ice
	.4byte gStatusConditionString_ConfusionJpn, gText_Confusion
	.4byte gStatusConditionString_LoveJpn, gText_Love

sPkblToEscapeFactor:: @ 81FA70C
	.byte 0, 0, 0
	.byte 3, 5, 0
	.byte 2, 3, 0
	.byte 1, 2, 0
	.byte 1, 1, 0

sGoNearCounterToCatchFactor:: @ 81FA71B
	.byte 4, 3, 2, 1

sGoNearCounterToEscapeFactor:: @ 81FA71F
	.byte 4, 4, 4, 4

	.align 1
#define SOUND_MOVES_END 0xFFFF
sSoundMovesTable:: @ 81FA724
	.2byte   MOVE_GROWL
	.2byte   MOVE_ROAR
	.2byte   MOVE_SING
	.2byte   MOVE_SUPERSONIC
	.2byte   MOVE_SCREECH
	.2byte   MOVE_SNORE
	.2byte   MOVE_UPROAR
	.2byte  MOVE_METAL_SOUND
	.2byte  MOVE_GRASS_WHISTLE
	.2byte  MOVE_HYPER_VOICE
	.2byte SOUND_MOVES_END
