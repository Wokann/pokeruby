#if DEBUG
#include "global.h"
#include "constants/rgb.h"
#include "constants/items.h"
#include "constants/berry.h"
#include "constants/decorations.h"
#include "constants/species.h"
#include "constants/songs.h"
#include "sound.h"
#include "data.h"
#include "strings.h"
#include "random.h"
#include "palette.h"
#include "main.h"
#include "string_util.h"
#include "overworld.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "metatile_behavior.h"
#include "start_menu.h"
#include "party_menu.h"
#include "choose_party.h"
#include "secret_base.h"
#include "roamer.h"
#include "decoration_inventory.h"
#include "wild_encounter.h"
#include "menu.h"
#include "menu_helpers.h"
#include "pokeblock.h"

#define NUM_FEEBAS_SPOTS 6
static bool8 TopMenu_HandleJoypad(void);
static bool8 SwitchToPkmnListMenu(void);
static bool8 MakeBasesToMax(void);
static bool8 BaseLocation(void);
static bool8 MoveYourBase_JoypadAction(void);
static bool8 SwitchToMoveYourBaseSubmenu(void);
static bool8 MovingPKMN(void);
static bool8 Give999OfAllBerries(void);
static bool8 GiveAllDecorations(void);
static bool8 FishingPoints(void);
static void NakaGenderTest_PrintSpeciesName(u8);
static void NakaGenderTest_PrintSpeciesGender(u8);
static void NakaGenderTest_PrintSpeciesLevel(u8);
static void NakaGenderTest_MoveCursor(u8);
static bool8 NakaGenderTest_HandleJoypad(void);
static u8 NakaGenderTest_ForceRerollPokemon(u8);
static bool8 SetPokeblock(void);

// =======================================================
// TOP MENU
// =======================================================

static const u8 sText_Berries[] = _("Berries");
static const u8 sText_Goods[] = _("Goods");
static const u8 sText_PokemonList[] = _("{PKMN} list");
static const u8 sText_Trap[] = DTR("トラップ", "Trap");
static const u8 sText_MoveYourBase[] = _("Move your base");
static const u8 sText_MovingPokemon[] = _("Moving {PKMN}");
static const u8 sText_FishingPoints[] = _("Fishing points");
static const u8 sText_SetPokeblock[] = _("Set {POKEBLOCK}");
static const u8 sText_MakeBasesToMax[] = _("Make bases(to max)");
static const u8 sText_BaseLocation[] = _("Base location");

static const struct MenuAction sNakamuraTopMenuActions[] = {
	{ sText_Berries, Give999OfAllBerries },
	{ sText_PokemonList, SwitchToPkmnListMenu },
	{ sText_Goods, GiveAllDecorations },
	{ sText_MoveYourBase, SwitchToMoveYourBaseSubmenu },
	{ sText_MakeBasesToMax, MakeBasesToMax },
	{ sText_BaseLocation, BaseLocation },
	{ sText_MovingPokemon, MovingPKMN },
	{ sText_FishingPoints, FishingPoints },
	{ sText_SetPokeblock, SetPokeblock },
};

static void DrawNakamuraDebugMenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(14, 0, 29, 19);
    PrintMenuActionTextsAtPos(16, 1, ARRAY_COUNT(sNakamuraTopMenuActions), sNakamuraTopMenuActions);
    InitMenu(0, 15, 1, ARRAY_COUNT(sNakamuraTopMenuActions), 0, 14);
}

bool8 InitNakamuraDebugMenu(void)
{
    DrawNakamuraDebugMenu();
    gMenuCallback = TopMenu_HandleJoypad;
    return FALSE;
}

static bool8 TopMenu_HandleJoypad(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }

    if (JOY_NEW(DPAD_DOWN))
    {
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }

    if (JOY_NEW(A_BUTTON))
    {
        MenuFunc func = sNakamuraTopMenuActions[Menu_GetCursorPos()].func;
#if !(ENGLISH && REVISION == 0)
        Menu_DestroyCursor();
#endif
        return func();
    }

    if (JOY_NEW(B_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

// =======================================================
// PKMN LIST
// =======================================================

static void Task_SwitchToPkmnListMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        Debug_CopyLastThreePartyMonsToMultiPartnerParty();
        OpenPartyMenu(PARTY_MENU_TYPE_MULTI_SHOWCASE, 0);
        DestroyTask(taskId);
    }
}

static bool8 SwitchToPkmnListMenu(void)
{
    CloseMenu();
    Menu_EraseScreen();
    gMain.savedCallback = CB2_ReturnToFieldWithOpenMenu;
    CreateTask(Task_SwitchToPkmnListMenu, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    return TRUE;
}

// =======================================================
// MAKE BASES TO MAX and BASE LOCATION
// =======================================================

EWRAM_DATA u8 sSecretBaseIdx = 0;

static const u8 sSecretBaseTemplates[] = {
    // ID, Route,     X,     Y
    0x01,   118,    47,    14 ,
    0x02,   125,    53,    10 ,
    0x03,   113,    49,     8 ,
    0x0B,   118,    67,     6 ,
    0x0C,   121,    40,    11 ,
    0x0D,   111,    35,     1 ,
    0x15,   115,    20,    53 ,
    0x16,   121,    18,    13 ,
    0x17,   119,    26,    81 ,
    0x1F,   127,    59,    67 ,
    0x20,   125,    55,    11 ,
    0x21,   111,    27,    27 ,
    0x29,   114,     9,    47 ,
    0x2A,   115,    32,    39 ,
    0x2B,   115,    23,     8 ,
    0x33,   114,    30,    51 ,
    0x34,   115,    26,    15 ,
    0x35,   115,    32,    46 ,
    0x3D,   114,    11,    62 ,
    0x3E,   115,    21,    18 ,
    0x3F,   115,    25,    24 ,
    0x47,   114,    19,    70 ,
    0x48,   115,    32,     6 ,
    0x49,   114,    32,    57 ,
    0x51,   116,    71,     4 ,
    0x52,   123,    47,     3 ,
    0x53,   123,    57,     5 ,
    0x5B,   116,    79,    11 ,
    0x5C,   123,    49,     3 ,
    0x5D,   120,    18,    12 ,
    0x65,   120,    28,    62 ,
    0x66,   116,    56,     6 ,
    0x67,   119,    16,    81 ,
    0x6F,   120,    30,    62 ,
    0x70,   116,    55,    15 ,
    0x71,   119,    16,    28 ,
    0x79,   111,    33,    34 ,
    0x7A,   118,    29,     5 ,
    0x7B,   127,    45,    24 ,
    0x83,   111,    24,    36 ,
    0x84,   125,     7,    25 ,
    0x85,   115,     8,    30 ,
    0x8D,   111,    34,    50 ,
    0x8E,   127,    59,    72 ,
    0x8F,   127,    61,    21 ,
    0x97,   127,    67,    63 ,
    0x98,   125,    24,    32 ,
    0x99,   111,    35,    31 ,
    0xA1,   111,    13,    19 ,
    0xA2,   121,    43,     7 ,
    0xA3,   118,    47,     5 ,
    0xA4,   111,    14,    19 ,
    0xAB,   118,    46,     5 ,
    0xAC,   121,    42,     7 ,
    0xAD,   119,    19,    76 ,
    0xAE,   115,     7,    20 ,
    0xB5,   110,    16,    25 ,
    0xB6,   114,    11,    27 ,
    0xB7,   115,     8,    20 ,
    0xBF,   110,    17,    25 ,
    0xC0,   114,    12,    27 ,
    0xC1,   119,    18,    76 ,
    0xC9,   119,     5,     2 ,
    0xCA,   119,     4,    89 ,
    0xCB,   120,    38,    54 ,
    0xCC,   120,     5,    76 ,
    0xD3,   119,     5,    15 ,
    0xD4,   119,     7,   101 ,
    0xD5,   120,    31,    23 ,
    0xDD,   119,    34,    24 ,
    0xDE,   120,    26,    10 ,
    0xDF,   119,     4,    15 ,
    0xE7,   119,    31,    73 ,
    0xE8,   120,    29,    85 ,
    0xE9,   119,     6,     2 ,
};

static const u8 sText_RouteLabel[] = _("R");
static const u8 sText_XCoordinateLabel[] = _("X");
static const u8 sText_YCoordinateLabel[] = _("Y");
static const u8 sText_GenderNumberLabels[] = _(
                                    "♂1\n"
                                    "♂2\n"
                                    "♂3\n"
                                    "♂4\n"
                                    "♂5\n"
                                    "♀1\n"
                                    "♀2\n"
                                    "♀3\n"
                                    "♀4\n"
                                    "♀5");

static bool8 MakeBasesToMax(void)
{
    u8 i;
    CloseMenu();

    for (i = 1; i < SECRET_BASES_COUNT; i++)
    {
        if (gSaveBlock1.secretBases[i].secretBaseId == 0)
        {
            u8 j;

            for (j = 0; j < PLAYER_NAME_LENGTH; j++)
            {
                gSaveBlock1.secretBases[i].trainerName[j] = gSaveBlock2.playerName[j];
                if (gSaveBlock1.secretBases[i].trainerName[j] == EOS)
                    break;
            }

            if (j == PLAYER_NAME_LENGTH)
                gSaveBlock1.secretBases[i].trainerName[j - 1] = CHAR_A + i - 1;
            else
                gSaveBlock1.secretBases[i].trainerName[j] = CHAR_A + i - 1;

            do
            {
                gSaveBlock1.secretBases[i].secretBaseId = sSecretBaseTemplates[(Random() % (ARRAY_COUNT(sSecretBaseTemplates) / 4)) * 4];

                for (j = 0; j < i; j++)
                {
                    if (gSaveBlock1.secretBases[i].secretBaseId == gSaveBlock1.secretBases[j].secretBaseId)
                        break;
                }
            } while (j != i);

            gSaveBlock1.secretBases[i].gender = Random() % GENDER_COUNT;

            for (j = 0; j < TRAINER_ID_LENGTH; j++)
            {
                gSaveBlock1.secretBases[i].trainerId[j] = Random();
            }

            for (j = 0; j < DECOR_MAX_SECRET_BASE; j++)
            {
                gSaveBlock1.secretBases[i].decorations[j] = DECOR_NONE;
                gSaveBlock1.secretBases[i].decorationPositions[j] = 0;
            }

            Debug_SetSecretBaseTestMon(i);
        }
    }

    return TRUE;
}

static void BaseLocation_GetCurSecretBaseData(u8 * route, u8 * x, u8 * y)
{
    u8 i;
    u8 sbId = gSaveBlock1.secretBases[sSecretBaseIdx].secretBaseId;

    for (i = 0; i < ARRAY_COUNT(sSecretBaseTemplates) / 4; i++)
    {
        if (sSecretBaseTemplates[i * 4] == sbId)
        {
            *route = sSecretBaseTemplates[i * 4 + 1];
            *x = sSecretBaseTemplates[i * 4 + 2];
            *y = sSecretBaseTemplates[i * 4 + 3];
            break;
        }
    }
}

static void BaseLocation_Redraw(void)
{
    Menu_BlankWindowRect(1, 1, 10, 10);
    ConvertIntToDecimalStringN(gStringVar1, sSecretBaseIdx, STR_CONV_MODE_LEFT_ALIGN, 2);
    Menu_PrintText(gStringVar1, 1, 1);

    if (gSaveBlock1.secretBases[sSecretBaseIdx].secretBaseId != 0)
    {
        u8 R;
        u8 X;
        u8 Y;
        BaseLocation_GetCurSecretBaseData(&R, &X, &Y);

        GetSecretBaseName(gStringVar1, sSecretBaseIdx);
        Menu_PrintText(gStringVar1, 1, 3);

        Menu_PrintText(sText_RouteLabel, 1, 5);
        ConvertIntToDecimalStringN(gStringVar1, R, STR_CONV_MODE_LEFT_ALIGN, 3);
        Menu_PrintText(gStringVar1, 2, 5);

        Menu_PrintText(sText_XCoordinateLabel, 1, 7);
        ConvertIntToDecimalStringN(gStringVar1, X, STR_CONV_MODE_LEFT_ALIGN, 3);
        Menu_PrintText(gStringVar1, 3, 7);

        Menu_PrintText(sText_YCoordinateLabel, 1, 9);
        ConvertIntToDecimalStringN(gStringVar1, Y, STR_CONV_MODE_LEFT_ALIGN, 3);
        Menu_PrintText(gStringVar1, 3, 9);
    }
}

static bool8 BaseLocation_HandleJoypad(void)
{
    if (JOY_NEW(DPAD_LEFT))
    {
        if (sSecretBaseIdx == 0)
            sSecretBaseIdx = SECRET_BASES_COUNT - 1;
        else
            sSecretBaseIdx--;
        BaseLocation_Redraw();
        return FALSE;
    }

    if (JOY_NEW(DPAD_RIGHT))
    {
        if (sSecretBaseIdx == SECRET_BASES_COUNT - 1)
            sSecretBaseIdx = 0;
        else
            sSecretBaseIdx++;
        BaseLocation_Redraw();
        return FALSE;
    }

    if (JOY_NEW(B_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

static bool8 BaseLocation(void)
{
    sSecretBaseIdx = 0;
    gMenuCallback = BaseLocation_HandleJoypad;
    Menu_EraseWindowRect(0, 0, 29, 19);
    Menu_DrawStdWindowFrame(0, 0, 11, 11);
    BaseLocation_Redraw();
    return FALSE;
}

// =======================================================
// MOVE YOUR BASE
// =======================================================

enum
{
    BASE_NAME_HIRAGANA,
    BASE_NAME_KATAKANA,
    BASE_NAME_LETTERS_UPPER,
    BASE_NAME_LETTERS_LOWER,
    BASE_NAME_DIGITS,
    BASE_NAME_GROUP_COUNT,
};

#define BASE_NAME_TRUNCATE 100

EWRAM_DATA u8 sMoveYourBase_CursorPos = 0;
EWRAM_DATA u8 sMoveYourBase_XCursorPos = 0;
EWRAM_DATA u8 sSecretBaseNameCharGroup = BASE_NAME_HIRAGANA;

static const u8 sText_NameCursor[] = _("ー");
static const u8 sText_SecretBaseNameCharGroups[][2] = {
    [BASE_NAME_HIRAGANA] = _("あ"),
    [BASE_NAME_KATAKANA] = _("ア"),
    [BASE_NAME_LETTERS_UPPER] = _("A"),
    [BASE_NAME_LETTERS_LOWER] = _("a"),
    [BASE_NAME_DIGITS] = _("0")
};

static void MoveYourBase_PrintSBOwnerID(void)
{
    u8 * otIdPtr = gSaveBlock1.secretBases[sSecretBaseIdx].trainerId;
    u32 otId = (otIdPtr[3] << 24) | (otIdPtr[2] << 16) | (otIdPtr[1] << 8) | (otIdPtr[0] << 0);
    ConvertIntToDecimalStringN(gStringVar1, otId / 100000, STR_CONV_MODE_LEADING_ZEROS, 5);
    Menu_PrintText(gStringVar1, 2, 7);
    ConvertIntToDecimalStringN(gStringVar1, otId % 100000, STR_CONV_MODE_LEADING_ZEROS, 5);
    Menu_PrintText(gStringVar1, 7, 7);
}

static void MoveYourBase_PrintSBOwnerName(void)
{
    Menu_BlankWindowRect(2, 3, 11, 4);
    *StringCopyN(gStringVar1, gSaveBlock1.secretBases[sSecretBaseIdx].trainerName, PLAYER_NAME_LENGTH) = EOS;
    Menu_PrintText(gStringVar1, 2, 3);
}

static void MoveYourBase_Redraw(void)
{
    Menu_BlankWindowRect(2, 1, 11, 10);

    ConvertIntToDecimalStringN(gStringVar1, sSecretBaseIdx, STR_CONV_MODE_LEFT_ALIGN, 2);
    Menu_PrintText(gStringVar1, 2, 1);

    if (gSaveBlock1.secretBases[sSecretBaseIdx].secretBaseId != 0)
    {
        MoveYourBase_PrintSBOwnerName();
        MoveYourBase_PrintSBOwnerID();
    }
}

static void MoveYourBase_UpdateXCursorPosition(void)
{
    Menu_BlankWindowRect(2, 5, 11, 6);
    Menu_PrintText(sText_NameCursor, sMoveYourBase_XCursorPos + 2, 5);
}

static void MoveYourBase_PrintCharacterSetName(void)
{
    if (sMoveYourBase_CursorPos)
        Menu_BlankWindowRect(11, 1, 11, 2);
    else
        Menu_PrintText(sText_SecretBaseNameCharGroups[sSecretBaseNameCharGroup], 11, 1);
}

static void MoveYourBase_EditOwnerID(s8 direction)
{
    u8 * otIdPtr = gSaveBlock1.secretBases[sSecretBaseIdx].trainerId;
    u32 otId = (otIdPtr[3] << 24) | (otIdPtr[2] << 16) | (otIdPtr[1] << 8) | (otIdPtr[0] << 0);
    s8 digit;
    int idDelta = direction;

    for (digit = 9; digit > sMoveYourBase_XCursorPos; digit--)
        idDelta *= 10;

    otId += idDelta;
    otIdPtr[3] = (otId & 0xFF000000) >> 24;
    otIdPtr[2] = (otId & 0x00FF0000) >> 16;
    otIdPtr[1] = (otId & 0x0000FF00) >> 8;
    otIdPtr[0] = (otId & 0x000000FF) >> 0;
    MoveYourBase_PrintSBOwnerID();
}

static void MoveYourBase_EditOwnerNameChar(s8 charDelta)
{
    u8 * namePtr = gSaveBlock1.secretBases[sSecretBaseIdx].trainerName;
    u8 lastChar = 0;
    u8 firstChar = 0;
    u8 i;

    if (charDelta == BASE_NAME_TRUNCATE)
    {
        for (i = sMoveYourBase_XCursorPos; i < PLAYER_NAME_LENGTH; i++)
        {
            namePtr[i] = EOS;
        }
    }
    else
    {
        switch (sSecretBaseNameCharGroup)
        {
            case BASE_NAME_HIRAGANA:
                firstChar = 1;
                lastChar = 80;
                break;
            case BASE_NAME_KATAKANA:
                firstChar = 81;
                lastChar = 160;
                break;
            case BASE_NAME_LETTERS_UPPER:
                firstChar = CHAR_A;
                lastChar = CHAR_Z;
                break;
            case BASE_NAME_LETTERS_LOWER:
                firstChar = CHAR_a;
                lastChar = CHAR_z;
                break;
            case BASE_NAME_DIGITS:
                firstChar = CHAR_0;
                lastChar = CHAR_9;
                break;
        }

        namePtr[sMoveYourBase_XCursorPos] += charDelta;
        if (namePtr[sMoveYourBase_XCursorPos] < firstChar)
            namePtr[sMoveYourBase_XCursorPos] = lastChar;
        if (namePtr[sMoveYourBase_XCursorPos] > lastChar)
            namePtr[sMoveYourBase_XCursorPos] = firstChar;
    }
    MoveYourBase_PrintSBOwnerName();
}

static bool8 MoveYourBase_EditJoypadAction(void)
{
    u32 fieldLength = sMoveYourBase_CursorPos == 0 ? PLAYER_NAME_LENGTH : 10;

    if (JOY_REPEAT(DPAD_UP))
    {
        if (sMoveYourBase_CursorPos)
            MoveYourBase_EditOwnerID(1);
        else
            MoveYourBase_EditOwnerNameChar(1);
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_DOWN))
    {
        if (sMoveYourBase_CursorPos)
            MoveYourBase_EditOwnerID(-1);
        else
            MoveYourBase_EditOwnerNameChar(-1);
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_LEFT))
    {
        if (sMoveYourBase_XCursorPos == 0)
            sMoveYourBase_XCursorPos = fieldLength - 1;
        else
            sMoveYourBase_XCursorPos--;
        MoveYourBase_UpdateXCursorPosition();
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (sMoveYourBase_XCursorPos == fieldLength - 1)
            sMoveYourBase_XCursorPos = 0;
        else
            sMoveYourBase_XCursorPos++;
        MoveYourBase_UpdateXCursorPosition();
        return FALSE;
    }

    if (JOY_NEW(SELECT_BUTTON))
    {
        if (sMoveYourBase_CursorPos == 0)
            sSecretBaseNameCharGroup = (sSecretBaseNameCharGroup + 1) % BASE_NAME_GROUP_COUNT;
        MoveYourBase_PrintCharacterSetName();
        return FALSE;
    }

    if (JOY_NEW(A_BUTTON))
    {
        Menu_BlankWindowRect(2, 5, 11, 6);
        Menu_BlankWindowRect(11, 1, 11, 2);
        gMenuCallback = MoveYourBase_JoypadAction;
        return FALSE;
    }

    if (JOY_NEW(B_BUTTON))
    {
        if (sMoveYourBase_CursorPos == 0)
            MoveYourBase_EditOwnerNameChar(BASE_NAME_TRUNCATE);
        return FALSE;
    }

    return FALSE;
}

static bool8 MoveYourBase_JoypadAction(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        Menu_MoveCursor(-2);
        return FALSE;
    }

    if (JOY_NEW(DPAD_DOWN))
    {
        Menu_MoveCursor(+2);
        return FALSE;
    }

    if (JOY_NEW(DPAD_LEFT))
    {
        if (sSecretBaseIdx == 0)
            sSecretBaseIdx = SECRET_BASES_COUNT - 1;
        else
            sSecretBaseIdx--;
        MoveYourBase_Redraw();
        return FALSE;
    }

    if (JOY_NEW(DPAD_RIGHT))
    {
        if (sSecretBaseIdx == SECRET_BASES_COUNT - 1)
            sSecretBaseIdx = 0;
        else
            sSecretBaseIdx++;
        MoveYourBase_Redraw();
        return FALSE;
    }

    if (JOY_NEW(A_BUTTON))
    {
        if (sSecretBaseIdx != 0 && gSaveBlock1.secretBases[sSecretBaseIdx].secretBaseId != 0)
        {
            sMoveYourBase_CursorPos = Menu_GetCursorPos();
            sMoveYourBase_XCursorPos = 0;
            MoveYourBase_UpdateXCursorPosition();
            MoveYourBase_PrintCharacterSetName();
            gMenuCallback = MoveYourBase_EditJoypadAction;
        }
        return FALSE;
    }

    if (JOY_NEW(B_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

static bool8 SwitchToMoveYourBaseSubmenu(void)
{
    sSecretBaseIdx = 0;
    sSecretBaseNameCharGroup = BASE_NAME_HIRAGANA;
    gMenuCallback = MoveYourBase_JoypadAction;
    Menu_EraseWindowRect(0, 0, 29, 19);
    Menu_DrawStdWindowFrame(0, 0, 12, 11);
    MoveYourBase_Redraw();
    InitMenu(0, 1, 3, 3, 0, 11);
    return FALSE;
}

// =======================================================
// MOVING PKMN (aka Roamers)
// =======================================================

static const u8 sText_RoamerActions[] = _(
                                    "ADD\n"
                                    "DEL\n"
                                    "EXIT");

static bool8 MovingPKMN_HandleJoypad(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
        return FALSE;
    }

    if (JOY_NEW(DPAD_DOWN))
    {
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        return FALSE;
    }

    if (JOY_NEW(A_BUTTON))
    {
        CloseMenu();
        switch (Menu_GetCursorPos())
        {
            case 0:
                Debug_CreateRoamer();
                break;
            case 1:
                ClearRoamerData();
                ClearRoamerLocationData();
                break;
        }
        return TRUE;
    }

    if (JOY_NEW(B_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

static bool8 MovingPKMN(void)
{
    gMenuCallback = MovingPKMN_HandleJoypad;
    Menu_EraseWindowRect(0, 0, 29, 19);
    Debug_GetRoamerLocation(gStringVar1);
    Menu_DrawStdWindowFrame(0, 0, 11, 9);
    Menu_PrintText(gStringVar1, 1, 1);
    Menu_PrintText(sText_RoamerActions, 2, 3);
    InitMenu(0, 1, 3, 3, 0, 10);
    return FALSE;
}

// =======================================================
// GIVE ALL BERRIES
// =======================================================

static bool8 Give999OfAllBerries(void)
{
    u16 i;

    for (i = 0; i < LAST_BERRY_INDEX - FIRST_BERRY_INDEX + 1; i++)
    {
        gSaveBlock1.bagPocket_Berries[i].itemId = ITEM_CHERI_BERRY + i;
        gSaveBlock1.bagPocket_Berries[i].quantity = MAX_BERRY_CAPACITY;
    }

    CloseMenu();
    return TRUE;
}

// =======================================================
// GIVE ALL DECORATIONS
// =======================================================

static bool8 GiveAllDecorations(void)
{
    ClearDecorationInventories();
    Debug_GiveAllDecorations();
    Menu_EraseWindowRect(0, 0, 29, 19);
    CloseMenu();
    return TRUE;
}

// =======================================================
// FISHING POINTS (Feebas)
// =======================================================

#if (ENGLISH && REVISION == 0)
static const u8 sText_FishingLocations[] = _(
                                    "つりばしょ     R119\n"
                                    " Y1\n"
                                    " Y2\n"
                                    " Y3\n"
                                    "エンカウントばしょ\n"
                                    "\n"
                                    "\n"
                                    "じぶんのまえ");
#else
static const u8 sText_FishingLocations[] = _(
                                    "Fishing location R119\n"
                                    " Y1\n"
                                    " Y2\n"
                                    " Y3\n"
                                    "Encounter location\n"
                                    "\n"
                                    "\n"
                                    "front of you");
#endif

static u16 FishingPoints_CountFishingTilesInMapThird(u8 section)
{
    u16 retval = 0;
    u16 height = gMapHeader.mapLayout->height / 3;
    u16 y;
    u16 x;
    u16 start = height * section;

    for (y = start; y < start + height; y++)
    {
        for (x = 0; x < gMapHeader.mapLayout->width; x++)
        {
            if (MetatileBehavior_IsSurfableAndNotWaterfall(MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET)) == TRUE)
            {
                retval++;
            }
        }
    }

    return retval;
}

static u16 FishingPoints_GetIndexOfCurrentFishingSpot(void)
{
    u16 spotId = 0;
    s16 targetX;
    s16 targetY;
    u16 x;
    u16 y;

    GetXYCoordsOneStepInFrontOfPlayer(&targetX, &targetY);
    targetX -= MAP_OFFSET;
    targetY -= MAP_OFFSET;

    for (y = 0; y < gMapHeader.mapLayout->height; y++)
    {
        for (x = 0; x < gMapHeader.mapLayout->width; x++)
        {
            if (MetatileBehavior_IsSurfableAndNotWaterfall(MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET)) == TRUE)
            {
                spotId++;
                if (targetX == x && targetY == y)
                    return spotId;
            }
        }
    }
    return spotId + 1;
}

static bool8 FishingPoints_HandleJoypad(void)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        Menu_EraseWindowRect(0, 0, 29, 19);
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

static bool8 FishingPoints(void)
{
    u16 nWaterTiles;
    u16 nFeebas;

    Menu_EraseWindowRect(0, 0, 29, 19);
    Menu_DrawStdWindowFrame(0, 0, 16, 19);
    Menu_PrintText(sText_FishingLocations, 1, 1);

    ConvertIntToDecimalStringN(gStringVar1, FishingPoints_CountFishingTilesInMapThird(0), STR_CONV_MODE_RIGHT_ALIGN, 5);
    Menu_PrintText(gStringVar1, 5, 3);

    ConvertIntToDecimalStringN(gStringVar1, FishingPoints_CountFishingTilesInMapThird(1), STR_CONV_MODE_RIGHT_ALIGN, 5);
    Menu_PrintText(gStringVar1, 5, 5);

    ConvertIntToDecimalStringN(gStringVar1, FishingPoints_CountFishingTilesInMapThird(2), STR_CONV_MODE_RIGHT_ALIGN, 5);
    Menu_PrintText(gStringVar1, 5, 7);

    ConvertIntToDecimalStringN(gStringVar1, FeebasDebug_GetTrueNumberOfWaterTilesInMapThird(0), STR_CONV_MODE_RIGHT_ALIGN, 5);
    Menu_PrintText(gStringVar1, 11, 3);

    ConvertIntToDecimalStringN(gStringVar1, FeebasDebug_GetTrueNumberOfWaterTilesInMapThird(1), STR_CONV_MODE_RIGHT_ALIGN, 5);
    Menu_PrintText(gStringVar1, 11, 5);

    ConvertIntToDecimalStringN(gStringVar1, FeebasDebug_GetTrueNumberOfWaterTilesInMapThird(2), STR_CONV_MODE_RIGHT_ALIGN, 5);
    Menu_PrintText(gStringVar1, 11, 7);

    FeebasSeedRng(gSaveBlock1.dewfordTrends[0].rand);
    nWaterTiles = FishingPoints_CountFishingTilesInMapThird(0) + FishingPoints_CountFishingTilesInMapThird(1) + FishingPoints_CountFishingTilesInMapThird(2);
    nFeebas = 0;

    while (nFeebas != NUM_FEEBAS_SPOTS)
    {
        u16 randTile = FeebasRandom() % nWaterTiles;
        if (randTile == 0)
            randTile = nWaterTiles;
        if (randTile == 0 || randTile > 3)
        {
            ConvertIntToDecimalStringN(gStringVar1, randTile, STR_CONV_MODE_RIGHT_ALIGN, 4);
            Menu_PrintText(gStringVar1, (nFeebas % 3) * 5 + 2, (nFeebas / 3) * 2 + 11);
            nFeebas++;
        }
    }

    ConvertIntToDecimalStringN(gStringVar1, FishingPoints_GetIndexOfCurrentFishingSpot(), STR_CONV_MODE_RIGHT_ALIGN, 4);
    Menu_PrintText(gStringVar1, 2, 17);

    gMenuCallback = FishingPoints_HandleJoypad;

    return FALSE;
}

// =======================================================
// GENDER TEST?
// =======================================================

static struct {
    s16 species;
    s8 level;
    u8 hasSelectedSpecies;
} sNakaGenderTestData[PARTY_SIZE];

EWRAM_DATA u8 sNakaGenderTest_CursorPosition = 0;
static const u8 sGenderTestCursorXPositions[] = {0x0F, 0x16, 0x19};
static const u8 sText_GenderTestInstructions[] = DTR(
                                    "Aボタン　{TALL_PLUS}　　Bボタン　ー\n"
                                    "START　けってい",
                                    "A BUTTON {TALL_PLUS}    B BUTTON {JPN}ー{ENG}\n"
                                    "START  CHOOSE");

void NakaGenderTest(void)
{
    u8 i;

    Menu_DrawStdWindowFrame(14, 0, 29, 13);
    Menu_DrawStdWindowFrame(0, 14, 29, 19);
    Menu_PrintText(sText_GenderTestInstructions, 1, 15);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        sNakaGenderTestData[i].species = GetMonData(gPlayerParty + i, MON_DATA_SPECIES);
        if (sNakaGenderTestData[i].species != SPECIES_NONE)
        {
            sNakaGenderTestData[i].level = GetMonData(gPlayerParty + i, MON_DATA_LEVEL);
            NakaGenderTest_PrintSpeciesName(i);
            NakaGenderTest_PrintSpeciesGender(i);
            NakaGenderTest_PrintSpeciesLevel(i);
        }
        else
            sNakaGenderTestData[i].level = MIN_LEVEL;
        sNakaGenderTestData[i].hasSelectedSpecies = 0;
    }

    sNakaGenderTest_CursorPosition = 0;
    PrintTriangleCursorWithPalette(15, 1, MENU_PAL_NO_CHANGE);
    gMenuCallback = NakaGenderTest_HandleJoypad;
}

static void NakaGenderTest_PrintSpeciesName(u8 i)
{
    Menu_PrintText(gSpeciesNames[sNakaGenderTestData[i].species], 16, 2 * i + 1);
}

static void NakaGenderTest_PrintSpeciesGender(u8 i)
{
    u8 genderlessText[] = _("？");
    u8 gender;

    gender = GetMonGender(gPlayerParty + i);
    if (gender == MON_MALE)
        Menu_PrintText(gText_MaleSymbol, 23, 2 * i + 1);
    else if (gender == MON_FEMALE)
        Menu_PrintText(gText_FemaleSymbol, 23, 2 * i + 1);
    else
        Menu_PrintText(genderlessText, 23, 2 * i + 1);
}

static void NakaGenderTest_PrintSpeciesLevel(u8 i)
{
    ConvertIntToDecimalStringN(gStringVar1, sNakaGenderTestData[i].level, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(gStringVar1, 26, 2 * i + 1);
}

static void NakaGenderTest_RedrawCurrent(u8 i)
{
    Menu_BlankWindowRect(16, 2 * i + 1, 28, 2 * i + 2);
    if (sNakaGenderTestData[i].species != SPECIES_NONE)
    {
        NakaGenderTest_PrintSpeciesName(i);
        NakaGenderTest_PrintSpeciesGender(i);
        NakaGenderTest_PrintSpeciesLevel(i);
    }
    NakaGenderTest_MoveCursor(5);
}

static void NakaGenderTest_AdjustSpecies(u8 partySlot, s8 speciesDelta)
{
    if (sNakaGenderTestData[partySlot].species == SPECIES_NONE && sNakaGenderTestData[partySlot].hasSelectedSpecies == 0 && speciesDelta == 1)
        sNakaGenderTestData[partySlot].species = SPECIES_TREECKO - 1;
    sNakaGenderTestData[partySlot].species += speciesDelta;
    if (sNakaGenderTestData[partySlot].species >= SPECIES_CHIMECHO)
        sNakaGenderTestData[partySlot].species -= SPECIES_CHIMECHO;
    if (sNakaGenderTestData[partySlot].species < 0)
        sNakaGenderTestData[partySlot].species += SPECIES_CHIMECHO;
    CreateMon(gPlayerParty + partySlot, sNakaGenderTestData[partySlot].species, sNakaGenderTestData[partySlot].level, USE_RANDOM_IVS, FALSE, 0, OT_ID_PLAYER_ID, 0);
    sNakaGenderTestData[partySlot].hasSelectedSpecies = 1;
}

static void NakaGenderTest_RerollPokemon(u8 partySlot)
{
    if (sNakaGenderTestData[partySlot].species != SPECIES_NONE)
        NakaGenderTest_ForceRerollPokemon(partySlot);
}

static void NakaGenderTest_AdjustLevel(u8 partySlot, s8 levelDelta)
{
    if (sNakaGenderTestData[partySlot].species != SPECIES_NONE)
    {
        sNakaGenderTestData[partySlot].level += levelDelta;
        if (sNakaGenderTestData[partySlot].level > MAX_LEVEL)
            sNakaGenderTestData[partySlot].level = MIN_LEVEL;
        if (sNakaGenderTestData[partySlot].level < MIN_LEVEL)
            sNakaGenderTestData[partySlot].level = MAX_LEVEL;
        SetMonData(gPlayerParty + partySlot, MON_DATA_EXP, gExperienceTables[gSpeciesInfo[sNakaGenderTestData[partySlot].species].growthRate] + sNakaGenderTestData[partySlot].level);
// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
        CalculateMonStats(gPlayerParty + partySlot);
#else
        // This helper still sets Shedinja's max HP to 1, but only clamps current HP to the new maximum.
        Nakamura_NakaGenderTest_RecalcStats(gPlayerParty + partySlot);
#endif
    }
}

static void NakaGenderTest_PartyCompactionEnsureAtLeastOne(void)
{
    u8 i;
    u8 j;

    Menu_EraseWindowRect(0, 0, 29, 19);
    for (i = 0; i < PARTY_SIZE - 1; i++)
    {
        for (j = i + 1; j < PARTY_SIZE; j++)
        {
            if (GetMonData(gPlayerParty + i, MON_DATA_SPECIES, NULL) == SPECIES_NONE)
            {
                struct Pokemon tmp = gPlayerParty[i];
                gPlayerParty[i] = gPlayerParty[j];
                gPlayerParty[j] = tmp;
            }
        }
    }
    CalculatePlayerPartyCount();
    if (gPlayerPartyCount == 0)
    {
        CreateMon(gPlayerParty + 0, SPECIES_BULBASAUR, 10, USE_RANDOM_IVS, FALSE, 0, OT_ID_PLAYER_ID, 0);
        gPlayerPartyCount = 1;
    }
}

static void NakaGenderTest_MoveCursor(u8 direction)
{
    u8 column;
    u8 row;
    PlaySE(SE_SELECT);
    column = sNakaGenderTest_CursorPosition / PARTY_SIZE;
    row = sNakaGenderTest_CursorPosition % PARTY_SIZE;
    Menu_BlankWindowRect(sGenderTestCursorXPositions[column], row * 2 + 1, sGenderTestCursorXPositions[column], row * 2 + 2);

    if (direction == 0)
    {
        if (row != 0)
            sNakaGenderTest_CursorPosition--;
        else
            sNakaGenderTest_CursorPosition = column * PARTY_SIZE + (PARTY_SIZE - 1);
    }

    if (direction == 1)
    {
        if (row != PARTY_SIZE - 1)
            sNakaGenderTest_CursorPosition++;
        else
            sNakaGenderTest_CursorPosition = column * PARTY_SIZE;
    }

    if (direction == 2)
    {
        if (column != 0)
            sNakaGenderTest_CursorPosition -= PARTY_SIZE;
        else
            sNakaGenderTest_CursorPosition = PARTY_SIZE * 2 + row;
    }

    if (direction == 3)
    {
        if (column != 2)
            sNakaGenderTest_CursorPosition += PARTY_SIZE;
        else
            sNakaGenderTest_CursorPosition = row;
    }

    column = sNakaGenderTest_CursorPosition / PARTY_SIZE;
    row = sNakaGenderTest_CursorPosition % PARTY_SIZE;
    PrintTriangleCursorWithPalette(sGenderTestCursorXPositions[column], row * 2 + 1, MENU_PAL_NO_CHANGE);
}

static bool8 NakaGenderTest_HandleJoypad(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        NakaGenderTest_MoveCursor(0);
        return FALSE;
    }

    if (JOY_NEW(DPAD_DOWN))
    {
        NakaGenderTest_MoveCursor(1);
        return FALSE;
    }

    if (JOY_NEW(DPAD_LEFT))
    {
        NakaGenderTest_MoveCursor(2);
        return FALSE;
    }

    if (JOY_NEW(DPAD_RIGHT))
    {
        NakaGenderTest_MoveCursor(3);
        return FALSE;
    }

    if (JOY_REPEAT(A_BUTTON))
    {
        if (sNakaGenderTest_CursorPosition < PARTY_SIZE)
            NakaGenderTest_AdjustSpecies(sNakaGenderTest_CursorPosition, +1);
        if (sNakaGenderTest_CursorPosition >= PARTY_SIZE && sNakaGenderTest_CursorPosition < PARTY_SIZE * 2)
            NakaGenderTest_RerollPokemon(sNakaGenderTest_CursorPosition % PARTY_SIZE);
        if (sNakaGenderTest_CursorPosition >= PARTY_SIZE * 2 && sNakaGenderTest_CursorPosition < PARTY_SIZE * 3)
            NakaGenderTest_AdjustLevel(sNakaGenderTest_CursorPosition % PARTY_SIZE, +1);
        NakaGenderTest_RedrawCurrent(sNakaGenderTest_CursorPosition % PARTY_SIZE);
        return FALSE;
    }

    if (JOY_REPEAT(B_BUTTON))
    {
        if (sNakaGenderTest_CursorPosition < PARTY_SIZE)
            NakaGenderTest_AdjustSpecies(sNakaGenderTest_CursorPosition, -1);
        if (sNakaGenderTest_CursorPosition >= PARTY_SIZE && sNakaGenderTest_CursorPosition < PARTY_SIZE * 2)
            NakaGenderTest_RerollPokemon(sNakaGenderTest_CursorPosition % PARTY_SIZE);
        if (sNakaGenderTest_CursorPosition >= PARTY_SIZE * 2 && sNakaGenderTest_CursorPosition < PARTY_SIZE * 3)
            NakaGenderTest_AdjustLevel(sNakaGenderTest_CursorPosition % PARTY_SIZE, -1);
        NakaGenderTest_RedrawCurrent(sNakaGenderTest_CursorPosition % PARTY_SIZE);
        return FALSE;
    }

    if (JOY_REPEAT(R_BUTTON))
    {
        if (sNakaGenderTest_CursorPosition < PARTY_SIZE)
            NakaGenderTest_AdjustSpecies(sNakaGenderTest_CursorPosition, +10);
        if (sNakaGenderTest_CursorPosition >= PARTY_SIZE && sNakaGenderTest_CursorPosition < PARTY_SIZE * 2)
            NakaGenderTest_RerollPokemon(sNakaGenderTest_CursorPosition % PARTY_SIZE);
        if (sNakaGenderTest_CursorPosition >= PARTY_SIZE * 2 && sNakaGenderTest_CursorPosition < PARTY_SIZE * 3)
            NakaGenderTest_AdjustLevel(sNakaGenderTest_CursorPosition % PARTY_SIZE, +1);
        NakaGenderTest_RedrawCurrent(sNakaGenderTest_CursorPosition % PARTY_SIZE);
        return FALSE;
    }

    if (JOY_REPEAT(L_BUTTON))
    {
        if (sNakaGenderTest_CursorPosition < PARTY_SIZE)
            NakaGenderTest_AdjustSpecies(sNakaGenderTest_CursorPosition, -10);
        if (sNakaGenderTest_CursorPosition >= PARTY_SIZE && sNakaGenderTest_CursorPosition < PARTY_SIZE * 2)
            NakaGenderTest_RerollPokemon(sNakaGenderTest_CursorPosition % PARTY_SIZE);
        if (sNakaGenderTest_CursorPosition >= PARTY_SIZE * 2 && sNakaGenderTest_CursorPosition < PARTY_SIZE * 3)
            NakaGenderTest_AdjustLevel(sNakaGenderTest_CursorPosition % PARTY_SIZE, -1);
        NakaGenderTest_RedrawCurrent(sNakaGenderTest_CursorPosition % PARTY_SIZE);
        return FALSE;
    }

    if (JOY_NEW(START_BUTTON))
    {
        NakaGenderTest_PartyCompactionEnsureAtLeastOne();
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

static u8 NakaGenderTest_ForceRerollPokemon(u8 partySlot)
{
    u16 species = GetMonData(gPlayerParty + partySlot, MON_DATA_SPECIES);
    u8 gender = GetMonGender(gPlayerParty + partySlot);
    u8 ratio = gSpeciesInfo[species].genderRatio;
    u32 personality;

    if (ratio == MON_MALE || ratio == MON_FEMALE || ratio ==  MON_GENDERLESS)
        return GetMonGender(gPlayerParty + partySlot);

    switch (gender)
    {
        default:
            return MON_MALE;
        case MON_MALE:
            ratio = MON_FEMALE;
            break;
        case MON_FEMALE:
            ratio = MON_MALE;
            break;
    }

    do
    {
        personality = Random();
        personality |= (Random() << 16);
    } while (GetGenderFromSpeciesAndPersonality(species, personality) != ratio);

    GetMonData(gPlayerParty + partySlot, MON_DATA_IVS);
    CreateMon(gPlayerParty + partySlot, sNakaGenderTestData[partySlot].species, sNakaGenderTestData[partySlot].level, USE_RANDOM_IVS, TRUE, personality, OT_ID_PLAYER_ID, 0);
    return ratio;
}

// =======================================================
// SET POKEBLOCK
// =======================================================

static struct Pokeblock sPokeblock;

#ifdef NONMATCHING
static u8 SetPokeblock_CalcColor(u8 * dest, struct Pokeblock * pokeblock)
{
    u8 numGoodFlavors = 0;
    u8 numBadFlavors = 0;
    u8 numNeutralFlavors = 0;
    u8 i;
    u8 numLowFlavors;
    s16 flavors[FLAVOR_COUNT + 1];

    for (i = 0; i < FLAVOR_COUNT + 1; i++)
    {
        flavors[i] = GetPokeblockData(pokeblock, i + PBLOCK_SPICY);
        if (i != PBLOCK_FEEL - 1)
        {
            if (flavors[i] > 0)
                numGoodFlavors++;
            if (flavors[i] < 0)
                numBadFlavors++;
            if (flavors[i] == 0)
                numNeutralFlavors++;
        }
    }

    if (flavors[FLAVOR_SPICY] >= 50)
    {
        StringCopy(dest, gText_GoldPokeblock);
        return PBLOCK_CLR_GOLD;
    }

    if (flavors[FLAVOR_DRY] >= 50)
    {
        StringCopy(dest, gText_GoldPokeblock);
        return PBLOCK_CLR_GOLD;
    }

    if (flavors[FLAVOR_SWEET] >= 50)
    {
        StringCopy(dest, gText_GoldPokeblock);
        return PBLOCK_CLR_GOLD;
    }

    if (flavors[FLAVOR_BITTER] >= 50)
    {
        StringCopy(dest, gText_GoldPokeblock);
        return PBLOCK_CLR_GOLD;
    }

    if (flavors[FLAVOR_SOUR] >= 50)
    {
        StringCopy(dest, gText_GoldPokeblock);
        return PBLOCK_CLR_GOLD;
    }

    if (numGoodFlavors == 4)
    {
        StringCopy(dest, gText_WhitePokeblock);
        return PBLOCK_CLR_WHITE;
    }

    numLowFlavors = 0;
    for (i = 0; i < FLAVOR_COUNT; i++)
    {
        if (flavors[i] == 2)
            numLowFlavors++;
    }
    if (numLowFlavors == 3 || numNeutralFlavors == FLAVOR_COUNT || numBadFlavors == 4)
    {
        StringCopy(dest, gText_BlackPokeblock);
        return PBLOCK_CLR_BLACK;
    }

    if (numGoodFlavors == 3)
    {
        StringCopy(dest, gText_GrayPokeblock);
        return PBLOCK_CLR_GRAY;
    }

    if (numGoodFlavors == 2 || numBadFlavors == 2)
    {
        u8 firstNonzeroFlavor = FLAVOR_COUNT + 1;
        u8 lastNonzeroFlavor = 0;
        for (i = 0; i < FLAVOR_COUNT; i++)
        {
            if (flavors[i] != 0)
            {
                if (firstNonzeroFlavor == FLAVOR_COUNT + 1)
                    firstNonzeroFlavor = i;
                else
                    lastNonzeroFlavor = i;
            }
        }
        if (flavors[firstNonzeroFlavor] >= flavors[lastNonzeroFlavor])
            // Suspiciously looks like a temp could've been here.
            lastNonzeroFlavor = firstNonzeroFlavor;

        if (lastNonzeroFlavor == FLAVOR_SPICY)
        {
            StringCopy(dest, gText_PurplePokeblock);
            return PBLOCK_CLR_PURPLE;
        }

        if (lastNonzeroFlavor == FLAVOR_DRY)
        {
            StringCopy(dest, gText_IndigoPokeblock);
            return PBLOCK_CLR_INDIGO;
        }

        if (lastNonzeroFlavor == FLAVOR_SWEET)
        {
            StringCopy(dest, gText_BrownPokeblock);
            return PBLOCK_CLR_BROWN;
        }

        if (lastNonzeroFlavor == FLAVOR_BITTER)
        {
            StringCopy(dest, gText_LiteBluePokeblock);
            return PBLOCK_CLR_LITE_BLUE;
        }

        if (lastNonzeroFlavor == FLAVOR_SOUR)
        {
            StringCopy(dest, gText_OlivePokeblock);
            return PBLOCK_CLR_OLIVE;
        }
    }

    if (numGoodFlavors == 1 || numBadFlavors == 1)
    {
        if (flavors[FLAVOR_SPICY] != 0)
        {
            StringCopy(dest, gText_RedPokeblock);
            return PBLOCK_CLR_RED;
        }

        if (flavors[FLAVOR_DRY] != 0)
        {
            StringCopy(dest, gText_BluePokeblock);
            return PBLOCK_CLR_BLUE;
        }

        if (flavors[FLAVOR_SWEET] != 0)
        {
            StringCopy(dest, gText_PinkPokeblock);
            return PBLOCK_CLR_PINK;
        }

        if (flavors[FLAVOR_BITTER] != 0)
        {
            StringCopy(dest, gText_GreenPokeblock);
            return PBLOCK_CLR_GREEN;
        }

        if (flavors[FLAVOR_SOUR] != 0)
        {
            StringCopy(dest, gText_YellowPokeblock);
            return PBLOCK_CLR_YELLOW;
        }
    }

    StringCopy(dest, gText_FiveMarks);
    return PBLOCK_CLR_NONE;
}
#else
NAKED
static u8 SetPokeblock_CalcColor(u8 * dest, struct Pokeblock * pokeblock)
{
    asm("\tpush\t{r4, r5, r6, r7, lr}\n"
        "\tmov\tr7, r9\n"
        "\tmov\tr6, r8\n"
        "\tpush\t{r6, r7}\n"
        "\tadd\tsp, sp, #0xfffffff0\n"
        "\tadd\tr6, r0, #0\n"
        "\tmov\tr9, r1\n"
        "\tmov\tr7, #0x0\n"
        "\tmov\tr0, #0x0\n"
        "\tmov\tr8, r0\n"
        "\tmov\tr2, #0x0\n"
        "\tmov\tr5, #0x0\n"
        "._329:\n"
        "\tadd\tr4, r5, #1\n"
        "\tlsl\tr1, r4, #0x18\n"
        "\tlsr\tr1, r1, #0x18\n"
        "\tmov\tr0, r9\n"
        "\tstr\tr2, [sp, #0xc]\n"
        "\tbl\tGetPokeblockData\n"
        "\tadd\tr1, r0, #0\n"
        "\tlsl\tr0, r5, #0x1\n"
        "\tadd r0, r0, sp\n"
        "\tstrh\tr1, [r0]\n"
        "\tldr\tr2, [sp, #0xc]\n"
        "\tcmp\tr5, #0x5\n"
        "\tbeq\t._328\t@cond_branch\n"
        "\tlsl\tr0, r1, #0x10\n"
        "\tasr\tr1, r0, #0x10\n"
        "\tcmp\tr1, #0\n"
        "\tble\t._326\t@cond_branch\n"
        "\tadd\tr0, r7, #1\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr7, r0, #0x18\n"
        "._326:\n"
        "\tcmp\tr1, #0\n"
        "\tbge\t._327\t@cond_branch\n"
        "\tmov\tr0, r8\n"
        "\tadd\tr0, r0, #0x1\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr0, r0, #0x18\n"
        "\tmov\tr8, r0\n"
        "._327:\n"
        "\tcmp\tr1, #0\n"
        "\tbne\t._328\t@cond_branch\n"
        "\tadd\tr0, r2, #1\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr2, r0, #0x18\n"
        "._328:\n"
        "\tlsl\tr0, r4, #0x18\n"
        "\tlsr\tr5, r0, #0x18\n"
        "\tcmp\tr5, #0x5\n"
        "\tbls\t._329\t@cond_branch\n"
        "\tmov\tr0, sp\n"
        "\tmov\tr1, #0x0\n"
        "\tldsh\tr0, [r0, r1]\n"
        "\tcmp\tr0, #0x31\n"
        "\tbgt\t._333\t@cond_branch\n"
        "\tmov\tr0, sp\n"
        "\tldrh\tr0, [r0, #0x2]\n"
        "\tlsl\tr0, r0, #0x10\n"
        "\tasr\tr0, r0, #0x10\n"
        "\tcmp\tr0, #0x31\n"
        "\tbgt\t._333\t@cond_branch\n"
        "\tmov\tr0, sp\n"
        "\tmov\tr4, #0x4\n"
        "\tldsh\tr0, [r0, r4]\n"
        "\tcmp\tr0, #0x31\n"
        "\tbgt\t._333\t@cond_branch\n"
        "\tmov\tr0, sp\n"
        "\tmov\tr1, #0x6\n"
        "\tldsh\tr0, [r0, r1]\n"
        "\tcmp\tr0, #0x31\n"
        "\tbgt\t._333\t@cond_branch\n"
        "\tmov\tr0, sp\n"
        "\tmov\tr4, #0x8\n"
        "\tldsh\tr0, [r0, r4]\n"
        "\tcmp\tr0, #0x31\n"
        "\tble\t._334\t@cond_branch\n"
        "._333:\n"
        "\tldr\tr1, ._336       @ gText_GoldPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0xe\n"
        "\tb\t._400\n"
        "._337:\n"
        "\t.align\t2, 0\n"
        "._336:\n"
        "\t.word\tgText_GoldPokeblock\n"
        "._334:\n"
        "\tcmp\tr7, #0x4\n"
        "\tbne\t._338\t@cond_branch\n"
        "\tldr\tr1, ._340       @ gText_WhitePokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0xd\n"
        "\tb\t._400\n"
        "._341:\n"
        "\t.align\t2, 0\n"
        "._340:\n"
        "\t.word\tgText_WhitePokeblock\n"
        "._338:\n"
        "\tmov\tr3, #0x0\n"
        "\tmov\tr5, #0x0\n"
        "._343:\n"
        "\tlsl\tr0, r5, #0x1\n"
        "\tadd r0, r0, sp\n"
        "\tmov\tr1, #0x0\n"
        "\tldsh\tr0, [r0, r1]\n"
        "\tcmp\tr0, #0x2\n"
        "\tbne\t._342\t@cond_branch\n"
        "\tadd\tr0, r3, #1\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr3, r0, #0x18\n"
        "._342:\n"
        "\tadd\tr0, r5, #1\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr5, r0, #0x18\n"
        "\tcmp\tr5, #0x4\n"
        "\tbls\t._343\t@cond_branch\n"
        "\tcmp\tr3, #0x3\n"
        "\tbeq\t._345\t@cond_branch\n"
        "\tcmp\tr2, #0x5\n"
        "\tbeq\t._345\t@cond_branch\n"
        "\tmov\tr4, r8\n"
        "\tcmp\tr4, #0x4\n"
        "\tbne\t._346\t@cond_branch\n"
        "._345:\n"
        "\tldr\tr1, ._348       @ gText_BlackPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0xc\n"
        "\tb\t._400\n"
        "._349:\n"
        "\t.align\t2, 0\n"
        "._348:\n"
        "\t.word\tgText_BlackPokeblock\n"
        "._346:\n"
        "\tcmp\tr7, #0x3\n"
        "\tbne\t._350\t@cond_branch\n"
        "\tldr\tr1, ._352       @ gText_GrayPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0xb\n"
        "\tb\t._400\n"
        "._353:\n"
        "\t.align\t2, 0\n"
        "._352:\n"
        "\t.word\tgText_GrayPokeblock\n"
        "._350:\n"
        "\tcmp\tr7, #0x2\n"
        "\tbeq\t._354\t@cond_branch\n"
        "\tmov\tr0, r8\n"
        "\tcmp\tr0, #0x2\n"
        "\tbne\t._377\t@cond_branch\n"
        "._354:\n"
        "\tmov\tr3, #0x6\n"
        "\tmov\tr2, #0x0\n"
        "\tmov\tr5, #0x0\n"
        "._359:\n"
        "\tlsl\tr0, r5, #0x1\n"
        "\tadd r0, r0, sp\n"
        "\tmov\tr1, #0x0\n"
        "\tldsh\tr0, [r0, r1]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._358\t@cond_branch\n"
        "\tcmp\tr3, #0x6\n"
        "\tbne\t._357\t@cond_branch\n"
        "\tadd\tr3, r5, #0\n"
        "\tb\t._358\n"
        "._357:\n"
        "\tadd\tr2, r5, #0\n"
        "._358:\n"
        "\tadd\tr0, r5, #1\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr5, r0, #0x18\n"
        "\tcmp\tr5, #0x4\n"
        "\tbls\t._359\t@cond_branch\n"
        "\tlsl\tr0, r3, #0x1\n"
        "\tmov\tr4, sp\n"
        "\tadd\tr1, r4, r0\n"
        "\tlsl\tr0, r2, #0x1\n"
        "\tadd r0, r0, sp\n"
        "\tmov\tr4, #0x0\n"
        "\tldsh\tr1, [r1, r4]\n"
        "\tmov\tr4, #0x0\n"
        "\tldsh\tr0, [r0, r4]\n"
        "\tcmp\tr1, r0\n"
        "\tblt\t._360\t@cond_branch\n"
        "\tadd\tr2, r3, #0\n"
        "._360:\n"
        "\tcmp\tr2, #0\n"
        "\tbne\t._361\t@cond_branch\n"
        "\tldr\tr1, ._363       @ gText_PurplePokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x6\n"
        "\tb\t._400\n"
        "._364:\n"
        "\t.align\t2, 0\n"
        "._363:\n"
        "\t.word\tgText_PurplePokeblock\n"
        "._361:\n"
        "\tcmp\tr2, #0x1\n"
        "\tbne\t._365\t@cond_branch\n"
        "\tldr\tr1, ._367       @ gText_IndigoPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x7\n"
        "\tb\t._400\n"
        "._368:\n"
        "\t.align\t2, 0\n"
        "._367:\n"
        "\t.word\tgText_IndigoPokeblock\n"
        "._365:\n"
        "\tcmp\tr2, #0x2\n"
        "\tbne\t._369\t@cond_branch\n"
        "\tldr\tr1, ._371       @ gText_BrownPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x8\n"
        "\tb\t._400\n"
        "._372:\n"
        "\t.align\t2, 0\n"
        "._371:\n"
        "\t.word\tgText_BrownPokeblock\n"
        "._369:\n"
        "\tcmp\tr2, #0x3\n"
        "\tbne\t._373\t@cond_branch\n"
        "\tldr\tr1, ._375       @ gText_LiteBluePokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x9\n"
        "\tb\t._400\n"
        "._376:\n"
        "\t.align\t2, 0\n"
        "._375:\n"
        "\t.word\tgText_LiteBluePokeblock\n"
        "._373:\n"
        "\tcmp\tr2, #0x4\n"
        "\tbne\t._377\t@cond_branch\n"
        "\tldr\tr1, ._379       @ gText_OlivePokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0xa\n"
        "\tb\t._400\n"
        "._380:\n"
        "\t.align\t2, 0\n"
        "._379:\n"
        "\t.word\tgText_OlivePokeblock\n"
        "._377:\n"
        "\tcmp\tr7, #0x1\n"
        "\tbeq\t._381\t@cond_branch\n"
        "\tmov\tr0, r8\n"
        "\tcmp\tr0, #0x1\n"
        "\tbne\t._399\t@cond_branch\n"
        "._381:\n"
        "\tmov\tr0, sp\n"
        "\tmov\tr1, #0x0\n"
        "\tldsh\tr0, [r0, r1]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._383\t@cond_branch\n"
        "\tldr\tr1, ._385       @ gText_RedPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x1\n"
        "\tb\t._400\n"
        "._386:\n"
        "\t.align\t2, 0\n"
        "._385:\n"
        "\t.word\tgText_RedPokeblock\n"
        "._383:\n"
        "\tmov\tr0, sp\n"
        "\tldrh\tr0, [r0, #0x2]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._387\t@cond_branch\n"
        "\tldr\tr1, ._389       @ gText_BluePokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x2\n"
        "\tb\t._400\n"
        "._390:\n"
        "\t.align\t2, 0\n"
        "._389:\n"
        "\t.word\tgText_BluePokeblock\n"
        "._387:\n"
        "\tmov\tr0, sp\n"
        "\tmov\tr4, #0x4\n"
        "\tldsh\tr0, [r0, r4]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._391\t@cond_branch\n"
        "\tldr\tr1, ._393       @ gText_PinkPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x3\n"
        "\tb\t._400\n"
        "._394:\n"
        "\t.align\t2, 0\n"
        "._393:\n"
        "\t.word\tgText_PinkPokeblock\n"
        "._391:\n"
        "\tmov\tr0, sp\n"
        "\tmov\tr1, #0x6\n"
        "\tldsh\tr0, [r0, r1]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._395\t@cond_branch\n"
        "\tldr\tr1, ._397       @ gText_GreenPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x4\n"
        "\tb\t._400\n"
        "._398:\n"
        "\t.align\t2, 0\n"
        "._397:\n"
        "\t.word\tgText_GreenPokeblock\n"
        "._395:\n"
        "\tmov\tr0, sp\n"
        "\tmov\tr4, #0x8\n"
        "\tldsh\tr0, [r0, r4]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._399\t@cond_branch\n"
        "\tldr\tr1, ._401       @ gText_YellowPokeblock\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x5\n"
        "\tb\t._400\n"
        "._402:\n"
        "\t.align\t2, 0\n"
        "._401:\n"
        "\t.word\tgText_YellowPokeblock\n"
        "._399:\n"
        "\tldr\tr1, ._403       @ gText_FiveMarks\n"
        "\tadd\tr0, r6, #0\n"
        "\tbl\tStringCopy\n"
        "\tmov\tr0, #0x0\n"
        "._400:\n"
        "\tadd\tsp, sp, #0x10\n"
        "\tpop\t{r3, r4}\n"
        "\tmov\tr8, r3\n"
        "\tmov\tr9, r4\n"
        "\tpop\t{r4, r5, r6, r7}\n"
        "\tpop\t{r1}\n"
        "\tbx\tr1\n"
        "._404:\n"
        "\t.align\t2, 0\n"
        "._403:\n"
        "\t.word\tgText_FiveMarks");
}
#endif // NONMATCHING

static void NakaDebug_PrintNum3Chars(u8 * str, s16 value)
{
    u8 i;
    s16 divisor;
    s16 quot;
    s16 printZero;

    for (i = 0; i < 4; i++)
        str[i] = CHAR_SPACE;
    str[4] = EOS;

    if (value == 0)
        str[3] = CHAR_0;
    else if (value > 0)
    {
        divisor = 100;
        printZero = FALSE;
        for (i = 0; i < 3; i++)
        {
            quot = value / divisor;
            if (printZero || i == 2 || quot != 0)
            {
                str[i + 1] = CHAR_0 + quot;
                printZero = TRUE;
            }
            value %= divisor;
            divisor /= 10;
        }
    }
    else if (value < 0)
    {
        value = -value;
        divisor = 100;
        printZero = FALSE;
        for (i = 0; i < 3; i++)
        {
            quot = value / divisor;
            if (printZero || i == 2 || quot != 0)
            {
                str[i + 1] = CHAR_0 + quot;
                if (!printZero)
                    str[i] = CHAR_HYPHEN;
                printZero = TRUE;
            }
            value %= divisor;
            divisor /= 10;
        }
    }
}

static void SetPokeblock_PrintFlavorValue(u8 flavorIndex)
{
    struct Pokeblock *pkblk = &sPokeblock;

    if (flavorIndex == FLAVOR_SPICY)
    {
        NakaDebug_PrintNum3Chars(gStringVar1, pkblk->spicy);
        Menu_PrintText(gStringVar1, 8, 3);
    }
    else if (flavorIndex == FLAVOR_DRY)
    {
        NakaDebug_PrintNum3Chars(gStringVar1, pkblk->dry);
        Menu_PrintText(gStringVar1, 8, 5);
    }
    else if (flavorIndex == FLAVOR_SWEET)
    {
        NakaDebug_PrintNum3Chars(gStringVar1, pkblk->sweet);
        Menu_PrintText(gStringVar1, 8, 7);
    }
    else if (flavorIndex == FLAVOR_BITTER)
    {
        NakaDebug_PrintNum3Chars(gStringVar1, pkblk->bitter);
        Menu_PrintText(gStringVar1, 8, 9);
    }
    else if (flavorIndex == FLAVOR_SOUR)
    {
        NakaDebug_PrintNum3Chars(gStringVar1, pkblk->sour);
        Menu_PrintText(gStringVar1, 8, 11);
    }
    else if (flavorIndex == (PBLOCK_FEEL - PBLOCK_SPICY))
    {
        NakaDebug_PrintNum3Chars(gStringVar1, pkblk->feel);
        Menu_PrintText(gStringVar1, 8, 13);
    }
}

static void SetPokeblock_AdjustFlavor(u8 flavorIndex, s8 delta)
{
    struct Pokeblock *pkblk = &sPokeblock;

    if (flavorIndex == FLAVOR_SPICY)
        pkblk->spicy += delta;
    else if (flavorIndex == FLAVOR_DRY)
        pkblk->dry += delta;
    else if (flavorIndex == FLAVOR_SWEET)
        pkblk->sweet += delta;
    else if (flavorIndex == FLAVOR_BITTER)
        pkblk->bitter += delta;
    else if (flavorIndex == FLAVOR_SOUR)
        pkblk->sour += delta;
    else if (flavorIndex == (PBLOCK_FEEL - PBLOCK_SPICY))
        pkblk->feel += delta;
}

static void SetPokeblock_RecomputeAndPrintColor(void)
{
    sPokeblock.color = SetPokeblock_CalcColor(gStringVar1, &sPokeblock);
    Menu_BlankWindowRect(1, 1, 8, 2);
    Menu_PrintText(gStringVar1, 1, 1);
}

static void SetPokeblock_Init(void)
{
    u8 i;

    Menu_DrawStdWindowFrame(0, 0, 12, 15);
    SetPokeblock_RecomputeAndPrintColor();
    Menu_PrintText(gText_Spicy, 2, 3);
    Menu_PrintText(gText_Dry, 2, 5);
    Menu_PrintText(gText_Sweet, 2, 7);
    Menu_PrintText(gText_Bitter, 2, 9);
    Menu_PrintText(gText_Sour, 2, 11);
    Menu_PrintText(gText_Tasty, 2, 13);

    for (i = 0; i < FLAVOR_COUNT + 1; i++)
        SetPokeblock_PrintFlavorValue(i);

    InitMenu(0, 1, 3, FLAVOR_COUNT + 1, 0, 11);
}

static void SetPokeblock_GivePokeblock(void)
{
    struct Pokeblock * pkblk = &sPokeblock;
    u8 rval = 0;
    u8 i;

    if (pkblk->color == PBLOCK_CLR_BLACK)
    {
        if (pkblk->spicy == 2)
            rval++;

        if (pkblk->sweet == 2)
            rval++;

        if (pkblk->bitter == 2)
            rval++;

        if (pkblk->dry == 2)
            rval++;

        if (pkblk->sour == 2)
            rval++;

        if (rval != 3)
        {
            pkblk->spicy = 2;
            pkblk->sweet = 2;
            pkblk->bitter = 2;
        }
    }

    AddPokeblock(pkblk);
    SetPokeblock_RecomputeAndPrintColor();

    for (i = 0; i < FLAVOR_COUNT + 1; i++)
        SetPokeblock_PrintFlavorValue(i);
}

static bool8 SetPokeblock_HandleJoypad(void)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_DOWN))
    {
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_LEFT))
    {
        SetPokeblock_AdjustFlavor(Menu_GetCursorPos(), -1);
        SetPokeblock_PrintFlavorValue(Menu_GetCursorPos());
        SetPokeblock_RecomputeAndPrintColor();
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_RIGHT))
    {
        SetPokeblock_AdjustFlavor(Menu_GetCursorPos(), +1);
        SetPokeblock_PrintFlavorValue(Menu_GetCursorPos());
        SetPokeblock_RecomputeAndPrintColor();
        return FALSE;
    }

    if (JOY_NEW(A_BUTTON))
    {
        SetPokeblock_GivePokeblock();
        PlaySE(SE_SELECT);
        return FALSE;
    }

    if (JOY_NEW(B_BUTTON))
    {
        Menu_EraseWindowRect(0, 0, 29, 19);
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

static bool8 SetPokeblock(void)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
    SetPokeblock_Init();
    gMenuCallback = SetPokeblock_HandleJoypad;
    return FALSE;
}

// =======================================================
// EFFORT VALUES
// =======================================================

EWRAM_DATA u8 sEVTest_CursorPosition = 0;

static const u8 sText_HpEvs[] = DTR("HP　どりょくち", "HP EVs");
static const u8 sText_AttackEvs[] = DTR("こうげき　どりょくち", "ATK EVs");
static const u8 sText_DefenseEvs[] = DTR("ぼうぎょ　どりょくち", "DEF EVs");
static const u8 sText_SpeedEvs[] = DTR("すばやさ　どりょくち", "SPE EVs");
static const u8 sText_SpAttackEvs[] = DTR("とくこう　どりょくち", "SPA EVs");
static const u8 sText_SpDefenseEvs[] = DTR("とくぼう　どりょくち", "SPD EVs");
static const u8 sText_Friendship[] = DTR("なつきど", "FRIENDSHIP");
static const u8 sText_TotalEvs[] = DTR("どりょくち　ごうけい", "EV TOTAL");

static void EVTest_Init(void)
{
    Menu_DrawStdWindowFrame(0, 0, 22, 19);
    Menu_PrintText(gText_Slash, 11, 1);
    Menu_PrintText(sText_HpEvs, 2, 3);
    Menu_PrintText(sText_AttackEvs, 2, 5);
    Menu_PrintText(sText_DefenseEvs, 2, 7);
    Menu_PrintText(sText_SpeedEvs, 2, 9);
    Menu_PrintText(sText_SpAttackEvs, 2, 11);
    Menu_PrintText(sText_SpDefenseEvs, 2, 13);
    Menu_PrintText(sText_TotalEvs, 2, 15);
    Menu_PrintText(sText_Friendship, 2, 17);
}

static void EVTest_PrintMonData(struct Pokemon *pokemon)
{
    u16 evTotal;
    u16 curEv;

    Menu_BlankWindowRect(1, 1, 10, 2);
    GetMonData(pokemon, MON_DATA_NICKNAME, gStringVar1);
    Menu_PrintText(gStringVar1, 1, 1);

    Menu_BlankWindowRect(12, 1, 21, 2);
    Menu_PrintText(gSpeciesNames[GetMonData(pokemon, MON_DATA_SPECIES)], 12, 1);

    curEv = GetMonData(pokemon, MON_DATA_HP_EV);
    evTotal = curEv;
    ConvertIntToDecimalStringN(gStringVar1, curEv, STR_CONV_MODE_LEFT_ALIGN, 5);
    Menu_BlankWindowRect(13, 3, 17, 4);
    Menu_PrintText(gStringVar1, 13, 3);

    curEv = GetMonData(pokemon, MON_DATA_ATK_EV);
    evTotal += curEv;
    ConvertIntToDecimalStringN(gStringVar1, curEv, STR_CONV_MODE_LEFT_ALIGN, 5);
    Menu_BlankWindowRect(13, 5, 17, 6);
    Menu_PrintText(gStringVar1, 13, 5);

    curEv = GetMonData(pokemon, MON_DATA_DEF_EV);
    evTotal += curEv;
    ConvertIntToDecimalStringN(gStringVar1, curEv, STR_CONV_MODE_LEFT_ALIGN, 5);
    Menu_BlankWindowRect(13, 7, 17, 8);
    Menu_PrintText(gStringVar1, 13, 7);

    curEv = GetMonData(pokemon, MON_DATA_SPEED_EV);
    evTotal += curEv;
    ConvertIntToDecimalStringN(gStringVar1, curEv, STR_CONV_MODE_LEFT_ALIGN, 5);
    Menu_BlankWindowRect(13, 9, 17, 10);
    Menu_PrintText(gStringVar1, 13, 9);

    curEv = GetMonData(pokemon, MON_DATA_SPATK_EV);
    evTotal += curEv;
    ConvertIntToDecimalStringN(gStringVar1, curEv, STR_CONV_MODE_LEFT_ALIGN, 5);
    Menu_BlankWindowRect(13, 11, 17, 12);
    Menu_PrintText(gStringVar1, 13, 11);

    curEv = GetMonData(pokemon, MON_DATA_SPDEF_EV);
    evTotal += curEv;
    ConvertIntToDecimalStringN(gStringVar1, curEv, STR_CONV_MODE_LEFT_ALIGN, 5);
    Menu_BlankWindowRect(13, 13, 17, 14);
    Menu_PrintText(gStringVar1, 13, 13);

    ConvertIntToDecimalStringN(gStringVar1, evTotal, STR_CONV_MODE_LEFT_ALIGN, 5);
    Menu_BlankWindowRect(13, 15, 17, 16);
    Menu_PrintText(gStringVar1, 13, 15);

    ConvertIntToDecimalStringN(gStringVar1, GetMonData(pokemon, MON_DATA_FRIENDSHIP), STR_CONV_MODE_LEFT_ALIGN, 5);
    Menu_BlankWindowRect(13, 17, 17, 18);
    Menu_PrintText(gStringVar1, 13, 17);
}

static void EVTest_MovePartyCursor(s8 direction)
{
    s16 i;
    if (direction == -1)
    {
        if (sEVTest_CursorPosition == 0)
        {
            for (i = PARTY_SIZE - 1; i >= 0; i--)
            {
                if (GetMonData(gPlayerParty + i, MON_DATA_SPECIES) != SPECIES_NONE)
                {
                    sEVTest_CursorPosition = i;
                    return;
                }
            }
        }
        sEVTest_CursorPosition += direction;
        return;
    }

    if (direction == 1)
    {
        sEVTest_CursorPosition += direction;
        if (sEVTest_CursorPosition == PARTY_SIZE)
            sEVTest_CursorPosition = 0;
        else if (GetMonData(gPlayerParty + sEVTest_CursorPosition, MON_DATA_SPECIES) == SPECIES_NONE)
            sEVTest_CursorPosition = 0;
    }
}

static bool8 EVTest_HandleJoypad(void)
{
    if (JOY_NEW(DPAD_LEFT))
    {
        EVTest_MovePartyCursor(-1);
        EVTest_PrintMonData(gPlayerParty + sEVTest_CursorPosition);
        return FALSE;
    }

    if (JOY_NEW(DPAD_RIGHT))
    {
        EVTest_MovePartyCursor(+1);
        EVTest_PrintMonData(gPlayerParty + sEVTest_CursorPosition);
        return FALSE;
    }

    if (JOY_NEW(B_BUTTON))
    {
        Menu_EraseWindowRect(0, 0, 29, 19);
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

bool8 DebugMenu_EffortValues(void)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
    sEVTest_CursorPosition = 0;
    EVTest_Init();
    EVTest_PrintMonData(gPlayerParty + 0);
    gMenuCallback = EVTest_HandleJoypad;
    return FALSE;
}

// =======================================================
// RNG Test
// =======================================================

EWRAM_DATA u16 sRngLeft = 0;
EWRAM_DATA u16 sRngRight = 0;
EWRAM_DATA u16 sNumSamples = 0;
EWRAM_DATA u16 sRngMax = 0;

static const u8 sText_From[] = DTR("ここから", "FROM");
static const u8 sText_To[] = DTR("ここまで", "TO");
static const u8 sText_Times[] = DTR("かいすう", "TIMES");
static const u8 sText_Result[] = DTR("けっか", "RESULT");
static const u8 sText_TimesSymbol[] = DTR("かい", "×");
static const u8 sText_Zero[] = _("0");
static const u8 sText_Range[] = DTR("はんい", "RANGE");

static u16 RNGTest_CountSamplesInRange(void)
{
    u16 sampCount = 0;
    u16 left;
    u16 right;
    u32 i;

    if (sRngLeft <= sRngRight)
    {
        left = sRngLeft;
        right = sRngRight;
    }
    else
    {
        left = sRngRight;
        right = sRngLeft;
    }

    for (i = 0; i < sNumSamples; i++)
    {
        u16 sample = Random() % sRngMax;
        if (sample >= left && sample <= right)
            sampCount++;
    }

    return sampCount;
}

static void RNGTest_Init(void)
{
    Menu_DrawStdWindowFrame(0, 0, 15, 11);
    Menu_PrintText(sText_From, 2, 1);
    Menu_PrintText(sText_To, 2, 3);
    Menu_PrintText(sText_Range, 2, 5);
    Menu_PrintText(sText_Times, 2, 7);
    Menu_PrintText(sText_Result, 2, 9);
    Menu_PrintText(sText_TimesSymbol, 13, 9);
    Menu_PrintText(sText_Zero, 12, 1);
    Menu_PrintText(sText_Zero, 12, 3);
    Menu_PrintText(sText_Zero, 12, 5);
    Menu_PrintText(sText_Zero, 12, 7);
    Menu_PrintText(sText_Zero, 12, 9);
    InitMenu(0, 1, 1, 4, 0, 14);
}

static void RNGTest_PrintNum(u16 value)
{
    ConvertIntToDecimalStringN(gStringVar1, value, STR_CONV_MODE_RIGHT_ALIGN, 5);
    Menu_PrintText(gStringVar1, 8, 9);
}

static void RNGTest_AdjustAndPrintNumAtLine(u16 * value, s8 delta, u8 line)
{
    *value += delta;
    ConvertIntToDecimalStringN(gStringVar1, *value, STR_CONV_MODE_RIGHT_ALIGN, 5);
    Menu_PrintText(gStringVar1, 8, line);
}

static bool8 RNGTest_HandleJoypad(void)
{
    s8 increment = JOY_HELD(R_BUTTON) ? 100 : 1;
    s8 cursorPos;

    if (JOY_REPEAT(DPAD_UP))
    {
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_DOWN))
    {
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_LEFT))
    {
        cursorPos = Menu_GetCursorPos();
        if (cursorPos == 0)
            RNGTest_AdjustAndPrintNumAtLine(&sRngLeft, -increment, 1);
        if (cursorPos == 1)
            RNGTest_AdjustAndPrintNumAtLine(&sRngRight, -increment, 3);
        if (cursorPos == 2)
            RNGTest_AdjustAndPrintNumAtLine(&sRngMax, -increment, 5);
        if (cursorPos == 3)
            RNGTest_AdjustAndPrintNumAtLine(&sNumSamples, -increment, 7);
        return FALSE;
    }

    if (JOY_REPEAT(DPAD_RIGHT))
    {
        cursorPos = Menu_GetCursorPos();
        if (cursorPos == 0)
            RNGTest_AdjustAndPrintNumAtLine(&sRngLeft, increment, 1);
        if (cursorPos == 1)
            RNGTest_AdjustAndPrintNumAtLine(&sRngRight, increment, 3);
        if (cursorPos == 2)
            RNGTest_AdjustAndPrintNumAtLine(&sRngMax, increment, 5);
        if (cursorPos == 3)
            RNGTest_AdjustAndPrintNumAtLine(&sNumSamples, increment, 7);
        return FALSE;
    }

    if (JOY_NEW(A_BUTTON))
    {
        if (sRngMax != 0)
        {
            PlaySE(SE_SELECT);
            RNGTest_PrintNum(RNGTest_CountSamplesInRange());
        }
        return FALSE;
    }

    if (JOY_NEW(B_BUTTON))
    {
        Menu_EraseWindowRect(0, 0, 29, 19);
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

bool8 DebugMenu_RandomNumberTest(void)
{
    sRngLeft = 0;
    sRngRight = 0;
    sRngMax = 0;
    sNumSamples = 0;
    Menu_EraseWindowRect(0, 0, 29, 19);
    RNGTest_Init();
    gMenuCallback = RNGTest_HandleJoypad;
    return FALSE;
}

#endif // DEBUG
