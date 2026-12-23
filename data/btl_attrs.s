#define __ASSEMBLER__ 1
#include "battle_main.h"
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

.if DEBUG

.ifdef ENGLISH
gText_DebugBattleNoHeldItem::
	.string "ーーーーーーーー$"
.else @ Non-English
gText_DebugBattleNoHeldItem::
	.string "ーーーーーーーーーーーー$"
.endif @ ENGLISH

.if DEBUG_FIX
@ TODO: GERMAN translations
gDebugBattlePlayerNames::
	.string "JUNICHI$"
	.string "STEVEN LOW$"
	.string "VALENCIA$"
	.string "HARUKOMACHI$"

gText_DebugBattleOtName::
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

	.string "TEST$"

	.string "Received$"

	.string "Connection error$"
.else @ !DEBUG_FIX
gDebugBattlePlayerNames::
	.string "ジュンイチ$"
	.string "ダイゴロウ$"
	.string "バレンシア$"
	.string "ハルコマチ$"

gText_DebugBattleOtName::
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

	.string "テストです$"

	.string "うけとったって$"

	.string "せつぞくエラー$"

.endif @ !DEBUG_FIX

	.byte 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x00

@ Party editor cursor offsets in bytes, seven rows of five per side.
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

@ Move editor cursor offsets in bytes, four moves per side.
gDebugBattleMoveCursorTilemapOffsets::
	.4byte 0x3C0, 0x3D6, 0x440, 0x456
	.4byte 0xBC0, 0xBD6, 0xC40, 0xC56

.if DEBUG_FIX
@ TODO: GERMAN translations
gText_DebugFlyingMonHeight::
	.string "HEIGHT$"

gText_DebugFlyingMonEditorMenu::
	.string "{PALETTE 1}{COLOR_HIGHLIGHT_SHADOW BLUE YELLOW MAGENTA}YOUR HEIGHT\n"
	.string "POKéMON FILE$"

gText_DebugFlyingMonLoadSaveMenu::
	.string "{PALETTE 1}{COLOR_HIGHLIGHT_SHADOW BLUE YELLOW MAGENTA}LOAD\n"
	.string "SAVE$"

gText_DebugFlyingMonLoadConfirm::
	.string "Would you like to load?$"

gText_DebugFlyingMonSaveConfirm::
	.string "Would you like to save?$"

.else @ !DEBUG_FIX

gText_DebugFlyingMonHeight::
	.string "たかさ　$"

gText_DebugFlyingMonEditorMenu::
	.string "{PALETTE 1}{COLOR_HIGHLIGHT_SHADOW BLUE YELLOW MAGENTA}たかさ　　　ひこう\n"
	.string "ポケモン　　ファイル$"

gText_DebugFlyingMonLoadSaveMenu::
	.string "{PALETTE 1}{COLOR_HIGHLIGHT_SHADOW BLUE YELLOW MAGENTA}ロード\n"
	.string "セーブ$"

gText_DebugFlyingMonLoadConfirm::
	.string "ロードしますか？$"

gText_DebugFlyingMonSaveConfirm::
	.string "セーブしますか？$"
.endif @ !DEBUG_FIX

.endif @ DEBUG
