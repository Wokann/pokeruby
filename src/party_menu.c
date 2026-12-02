#include "global.h"
#include "constants/rgb.h"
#include "battle_gfx_sfx_util.h"
#include "constants/items.h"
#include "constants/item_effects.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/trade.h"
#include "party_menu.h"
#include "player_pc.h"
#include "battle.h"
#include "battle_interface.h"
#include "choose_party.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "evolution_scene.h"
#include "item.h"
#include "item_use.h"
#include "item_menu.h"
#include "link.h"
#include "mail.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_menu.h"
#include "pokemon_summary_screen.h"
#include "battle_anim.h"
#include "sound.h"
#include "sprite.h"
#include "start_menu.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "scanline_effect.h"
#include "util.h"
#include "script_pokemon_80F9.h"
#include "ewram.h"

#define TAG_HELD_ITEM 55120
#define MENU_DIR_DOWN     1
#define MENU_DIR_UP      -1
#define MENU_DIR_RIGHT    2
#define MENU_DIR_LEFT    -2

struct Coords8
{
    u8 x;
    u8 y;
};

struct PartyMenuWindowCoords
{
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
};

struct PartyMonTextSettingsStruct
{
    u8 xOffset;
    u8 yOffset;
    const u16 *oamSettings;
};

struct PartyMenuHandlersStruct
{
    /*0x0*/TaskFunc menuHandler;
    /*0x4*/bool8 (*menuSetup)(void);
    /*0x8*/u8 initialPromptTextId; // element in PartyMenuPromptTexts
};

static void nullsub_12(u8 monIndex, struct Pokemon *pokemon);
static void TryPrintPartyMenuMonNickname(u8 monIndex, struct Pokemon *pokemon);
static void PartyMenuTryPrintHP(u8 monIndex, struct Pokemon *pokemon);
static void Task_SlideSelectedSlotsOnscreenMainAndWide(u8 taskId);
static void Task_SlideSelectedSlotsOnscreenWide(u8 taskId);
static void Task_SwitchPartyMon(u8 taskId);
static void Task_PrintAndWaitForText(u8 taskId);
static void sub_8070D90(u8 taskId);
static void sub_806D5B8(u8 taskId);
static void Task_SlideSelectedSlotsOffscreenMainAndWide(u8 taskId);
static void Task_SlideSelectedSlotsOffscreenWide(u8 taskId);
static void CB2_InitPartyMenu(void);
static void ReDrawPartyMonBackgrounds(void);
static void sub_806BA94(s16 a, u16 b, u8 c, u8 d);
static void sub_806B9A4(s16 a, u16 b, u8 c);
static void sub_806CA18(u8 taskId, u8 b);
static void ChangeDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
static void ChangeDefaultPartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
void ChangeLinkDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
static void SpriteCB_BouncePartyMonIcon(struct Sprite *sprite);
static void SpriteCB_UpdatePartyMonIcon(struct Sprite *sprite);
static void AnimateSelectedPartyIcon(u8 taskId, u8 monIndex, u8 animNum);
static u8 sub_806CA00(u8 taskId);
static void SpriteCB_sub_806D37C(struct Sprite *sprite);
static u8 GetMonIconSpriteId(u8 taskId, u8 monIndex);
void SpriteCB_UpdateHeldItemIconPosition(struct Sprite *sprite);
static void SetSelectedMoveForPPItem(u8 taskId);
static void ReturnToUseOnWhichMon(u8 taskId);
static bool8 SetupDefaultPartyMenu(void);
/*static*/ void sub_806B4A8(void);
static void VBlankCB_PartyMenu(void);
/*static*/ bool8 LoadPartyMenuGraphics(u8 a);
static void sub_806BF24(const u8 *a, u8 monIndex, u8 c, u8 d);
static void sub_806BB9C(u8 a);
static void sub_806BBEC(u8 a);

COMMON_DATA void (*gPokemonItemUseCallback)(u8 taskId, u16 itemId, TaskFunc taskFunc) = NULL;

EWRAM_DATA u8 gUnknown_0202E8F4 = 0;
EWRAM_DATA u8 gSelectedMonPartyId = 0;
EWRAM_DATA u8 gPartyMenuMessage_IsPrinting = FALSE;
EWRAM_DATA u16 gPartyMenuItemId = 0;
EWRAM_DATA u8 gPartyMenuType = PARTY_LAYOUT_SINGLE;

#include "data/party_menu.h"

static void GetMedicineItemEffectMessage(u16);

extern u8 gLastFieldPokeMenuOpened;

extern u16 gUnknown_08E9A300[];
extern struct Coords8 const gUnknown_08376738[12][PARTY_SIZE];
extern struct Window gWindowTemplate_Contest_MoveDescription;

extern const u8 gPartyMenuMisc_Gfx[];
extern const u8 gPartyMenuMisc_Tilemap[];
extern const u8 gPartyMenuMisc_Pal[];
extern const u8 gFontDefaultPalette[];
extern const u8 gPartyMenuHpBar_Gfx[];
extern const u8 gPartyMenuOrderText_Gfx[];
extern const u32 gStatusGfx_Icons[];
extern const u32 gStatusPal_Icons[];

#if ENGLISH
#define WINDOW_LEFT (3)
#define WINDOW_RIGHT (26)
#elif GERMAN
#define WINDOW_LEFT (0)
#define WINDOW_RIGHT (29)
#endif

void CB2_UpdatePartyMenu(void)
{
    const struct PartyMonTextSettingsStruct *textSettings;
    s32 i;

    AnimateSprites();
    BuildOamBuffer();

    textSettings = PartyMonTextSettings[gPartyMenuType];
    for (i = 0; i < PARTY_SIZE; i++)
    {
        // Draw mon name, level, and hp sprites
        DrawPartyMenuMonText(
            textSettings->xOffset * TILE_WIDTH,
            textSettings->yOffset * TILE_HEIGHT,
            textSettings->oamSettings,
            0,
            (i << 5) | 0x200);
        textSettings++;
    }

    RunTasks();
    UpdatePaletteFade();

#if DEBUG
    if (gLinkOpen == TRUE)
        PrintDebugHex(gLink.recvQueue.count, 1, 1, 2, 2);
#endif
}

static void VBlankCB_PartyMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ReDrawPartyMonBackgrounds();
}

void SetPartyMenuSettings(u8 menuType, u8 battleTypeFlags, TaskFunc menuHandlerFunc, u8 textId)
{
    if (battleTypeFlags != 0xFF)
    {
        gBattleTypeFlags = battleTypeFlags;
    }

    ePartyMenu2.menuType = menuType;
    ePartyMenu2.menuHandler = menuHandlerFunc;
    ePartyMenu2.promptTextId = textId;
}

void DoOpenPartyMenu(u8 menuType, u8 battleFlags, TaskFunc menuHandlerFunc, u8 textId)
{
    SetPartyMenuSettings(menuType, battleFlags, menuHandlerFunc, textId);
    SetMainCallback2(CB2_InitPartyMenu);
}

void OpenPartyMenu(u8 menuType, u8 battleFlags)
{
    DoOpenPartyMenu(menuType, battleFlags, PartyMenuHandlers[menuType].menuHandler, PartyMenuHandlers[menuType].initialPromptTextId);
}

// This is a Task which is repeatedly called until it eventually returns TRUE when finished.
bool8 SetupDefaultPartyMenu(void)
{
    switch (ePartyMenu2.pmSetupState)
    {
    case 0:
        if (ePartyMenu2.pmMonIndex < gPlayerPartyCount)
        {
            TryCreatePartyMenuMonIcon(ePartyMenu2.menuHandlerTaskId,
                ePartyMenu2.pmMonIndex, &gPlayerParty[ePartyMenu2.pmMonIndex]);
            ePartyMenu2.pmMonIndex++;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 1:
        LoadHeldItemIcons();
        ePartyMenu2.pmSetupState++;
        break;
    case 2:
        CreateHeldItemIcons_806DC34(ePartyMenu2.menuHandlerTaskId);
        ePartyMenu2.pmSetupState++;
        break;
    case 3:
        if (sub_806BD58(ePartyMenu2.menuHandlerTaskId, ePartyMenu2.pmMonIndex) != 1)
        {
            ePartyMenu2.pmMonIndex++;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 4:
        PartyMenuPrintMonsLevelOrStatus();
        ePartyMenu2.pmSetupState++;
        break;
    case 5:
        PrintPartyMenuMonNicknames();
        ePartyMenu2.pmSetupState++;
        break;
    case 6:
        PartyMenuTryPrintMonsHP();
        ePartyMenu2.pmSetupState++;
        break;
    case 7:
        nullsub_13();
        ePartyMenu2.pmSetupState++;
        break;
    case 8:
        PartyMenuDrawHPBars();
        ePartyMenu2.pmSetupState++;
        break;
    case 9:
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) == 1)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState = 0;
            return TRUE;
        }
        else
        {
            ePartyMenu2.pmMonIndex++;
            break;
        }
    }

    return FALSE;
}

bool8 InitPartyMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        DmaFill16Large(3, 0, (void *)(VRAM + 0x0), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        sub_806B4A8();
        ePartyMenu2.pmSetupState = 0;
        ePartyMenu2.pmMonIndex = 0;
        ePartyMenu2.pmUnk268 = 0;
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        gMain.state++;
        break;
    case 4:
        if (ePartyMenu2.menuType != PARTY_MENU_TYPE_IN_BATTLE &&
            ePartyMenu2.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE)
            ResetTasks();
        gMain.state++;
        break;
    case 5:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 6:
        ePartyMenu2.menuHandlerTaskId = CreateTask(ePartyMenu2.menuHandler, 0);
        gMain.state++;
        break;
    case 7:
        Text_LoadWindowTemplate(&gPartyMenuWindowTemplate);
        gMain.state++;
        break;
    case 8:
        Text_InitWindowWithTemplate(&gWindowTemplate_Contest_MoveDescription, &gPartyMenuWindowTemplate);
        MultistepInitWindowTileData(&gWindowTemplate_Contest_MoveDescription, 1);
        gMain.state++;
        break;
    case 9:
        if (MultistepLoadFont())
        {
            ePartyMenu2.pmSetupState = 1;
            gMain.state++;
        }
        break;
    case 10:
        if (LoadPartyMenuGraphics(ePartyMenu2.pmSetupState) == TRUE)
        {
            ePartyMenu2.pmSetupState = 0;
            gMain.state++;
        }
        else
        {
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 11:
        LoadMonIconPalettes();
        gMain.state++;
        break;
    case 12:
        if (PartyMenuHandlers[ePartyMenu2.menuType].menuSetup() == TRUE)
            gMain.state++;
        break;
    case 13:
        MultistepInitMenuWindowBegin(&gPartyMenuActionWindowTemplate);
        gMain.state++;
        break;
    case 14:
        if (MultistepInitMenuWindowContinue())
            gMain.state++;
        break;
    case 15:
        PrintPartyMenuPromptText(ePartyMenu2.promptTextId, 0);
        gMain.state++;
        break;
    case 16:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 17:
        SetVBlankCallback(VBlankCB_PartyMenu);
#if DEBUG
        if (gLinkOpen == TRUE)
            InitDebugHexPrinter((void *)(VRAM + 0xE5E0), 0x8000, (void *)(VRAM + 0x7800), 2);
#endif
        return TRUE;
    }

    return FALSE;
}

static void CB2_InitPartyMenu(void)
{
    while (InitPartyMenu() != TRUE)
    {
        if (MenuHelpers_IsLinkActive() == TRUE)
            return;
    }

    if (ePartyMenu2.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE)
        ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);

    SetMainCallback2(CB2_UpdatePartyMenu);
}

void sub_806B4A8(void)
{
    SetHBlankCallback(NULL);
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
    REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(30);
    REG_BG1CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7);
    REG_BG2CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(15);
    REG_BG3CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(6);
    REG_BLDCNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG3VOFS = -1;
}

bool8 IsLinkDoubleBattle()
{
    if ((gBattleTypeFlags & BATTLE_TYPE_LINK_DOUBLE) == BATTLE_TYPE_LINK_DOUBLE)
        return TRUE;
    else
        return FALSE;
}

// Draws the blue rectangular regions surrounding each of the party mons.
void ReDrawPartyMonBackgrounds(void)
{
    if (ePartyMenu2.unk261)
    {
        DmaCopy16Defvars(3, gBGTilemapBuffers[2], (void *)(BG_VRAM + 6 * BG_SCREEN_SIZE), BG_SCREEN_SIZE);

        if (ePartyMenu2.unk261 == 2)
            ePartyMenu2.unk261 = 0;
    }
}

bool8 DrawPartyMonBackground(u8 monIndex)
{
    const u8 *arr;

    if (!IsDoubleBattle())
        gPartyMenuType = PARTY_LAYOUT_SINGLE;
    else if (IsLinkDoubleBattle() == TRUE)
        gPartyMenuType = PARTY_LAYOUT_MULTI;
    else
        gPartyMenuType = PARTY_LAYOUT_DOUBLE;

    arr = &gUnknown_083769A8[gPartyMenuType * 12];

    switch (monIndex)
    {
    case 0:
        memset(&gBGTilemapBuffers[2], 0, BG_SCREEN_SIZE);
        break;
    case 1:
        sub_806B9A4(arr[0], arr[1], 3);
        sub_806BF24(&arr[0], 0, 3, 0);
        break;
    case 2:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 1)
            {
                sub_806BA94(arr[2], arr[3], 0, 3);
                sub_806BF24(&arr[2], 1, 3, 0);
            }
            else
            {
                sub_806BA94(arr[2], arr[3], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            sub_806B9A4(arr[2], arr[3], 4);
            sub_806BF24(&arr[2], 1, 4, 0);
        }
        else
        {
            sub_806B9A4(arr[2], arr[3], 3);
            sub_806BF24(&arr[2], 1, 3, 0);
        }
        break;
    case 3:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 2)
            {
                sub_806BA94(arr[4], arr[5], 0, 3);
                sub_806BF24(&arr[4], 2, 3, 0);
            }
            else
            {
                sub_806BA94(arr[4], arr[5], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[2], MON_DATA_SPECIES))
            {
                sub_806BA94(arr[4], arr[5], 0, 3);
                sub_806BF24(&arr[4], 2, 3, 0);
            }
            else
            {
                sub_806BA94(arr[4], arr[5], 1, 3);
            }
        }
        else if (gPlayerPartyCount > 2)
        {
            sub_806BA94(arr[4], arr[5], 0, 3);
            sub_806BF24(&arr[4], 2, 3, 0);
        }
        else
        {
            sub_806BA94(arr[4], arr[5], 1, 3);
        }
        break;
    case 4:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 3)
            {
                sub_806BA94(arr[6], arr[7], 0, 3);
                sub_806BF24(&arr[6], 3, 3, 0);
            }
            else
            {
                sub_806BA94(arr[6], arr[7], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[3], MON_DATA_SPECIES))
            {
                sub_806BA94(arr[6], arr[7], 0, 3);
                sub_806BF24(&arr[6], 3, 3, 0);
            }
            else
            {
                sub_806BA94(arr[6], arr[7], 1, 3);
            }
        }
        else if (gPlayerPartyCount > 3)
        {
            sub_806BA94(arr[6], arr[7], 0, 3);
            sub_806BF24(&arr[6], 3, 3, 0);
        }
        else
        {
            sub_806BA94(arr[6], arr[7], 1, 3);
        }
        break;
    case 5:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 4)
            {
                sub_806BA94(arr[8], arr[9], 0, 3);
                sub_806BF24(&arr[8], 4, 3, 0);
            }
            else
            {
                sub_806BA94(arr[8], arr[9], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[4], MON_DATA_SPECIES))
            {
                sub_806BA94(arr[8], arr[9], 0, 4);
                sub_806BF24(&arr[8], 4, 4, 0);
            }
            else
            {
                sub_806BA94(arr[8], arr[9], 1, 4);
            }
        }
        else if (gPlayerPartyCount > 4)
        {
            sub_806BA94(arr[8], arr[9], 0, 3);
            sub_806BF24(&arr[8], 4, 3, 0);
        }
        else
        {
            sub_806BA94(arr[8], arr[9], 1, 3);
        }
        break;
    case 6:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 5)
            {
                sub_806BA94(arr[10], arr[11], 0, 3);
                sub_806BF24(&arr[10], 5, 3, 0);
            }
            else
            {
                sub_806BA94(arr[10], arr[11], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[5], MON_DATA_SPECIES))
            {
                sub_806BA94(arr[10], arr[11], 0, 4);
                sub_806BF24(&arr[10], 5, 4, 0);
            }
            else
            {
                sub_806BA94(arr[10], arr[11], 1, 4);
            }
        }
        else if (gPlayerPartyCount > 5)
        {
            sub_806BA94(arr[10], arr[11], 0, 3);
            sub_806BF24(&arr[10], 5, 3, 0);
        }
        else
        {
            sub_806BA94(arr[10], arr[11], 1, 3);
        }
        break;
    case 7:
        if (ePartyMenu2.menuType == PARTY_MENU_TYPE_BATTLE_TOWER)
            sub_806BB9C(1);
        sub_806BBEC(1);
        break;
    case 8:
        ePartyMenu2.unk261 = 2;
        return TRUE;
    }

    return FALSE;
}

void sub_806B908(void)
{
    const u8 * r4;
    struct Pokemon * pokemon;
    memset(&gBGTilemapBuffers[2], 0, BG_SCREEN_SIZE);
    gPartyMenuType = PARTY_LAYOUT_MULTI_SHOWCASE;

    r4 = ({const u8 * r0 = gUnknown_083769A8; r0 + 36;});
    pokemon = &gPlayerParty[1];
    sub_806B9A4(r4[0], r4[1], 3);

    if (GetMonData(pokemon, MON_DATA_SPECIES))
        sub_806BA94(r4[4], r4[5], 0, 3);
    else
        sub_806BA94(r4[4], r4[5], 1, 3);

    if (GetMonData(pokemon + 1, MON_DATA_SPECIES))
        sub_806BA94(r4[6], r4[7], 0, 3);
    else
        sub_806BA94(r4[6], r4[7], 1, 3);

    ePartyMenu2.unk261 = 2;
}

void sub_806B9A4(s16 a, u16 b, u8 c)
{
    u8 i;
    u16 var1 = b * 32;

    for (i = 0; i <= 6; i++)
    {
        u8 j = 0;

        if (a <= 0x1F)
        {
            for (; j <= 10 && a + j <= 0x1F; j++)
            {
                if (a + j >= 0)
                    gBGTilemapBuffers[2][var1 + (i * 32) + (a + j)] = (c << 12) | gUnknown_083769D8[i * 11 + j];
            }
        }
    }
}

void sub_806BA34(s16 a, u16 b)
{
    u8 i;
    u16 var1 = b * 32;

    for (i = 0; i <= 6; i++)
    {
        u8 j = 0;

        if (a <= 0x1F)
        {
            for (; j <= 10 && a + j <= 0x1F; j++)
            {
                if (a + j >= 0)
                    gBGTilemapBuffers[2][var1 + (i * 32) + (a + j)] = 0;
            }
        }
    }
}

void sub_806BA94(s16 a, u16 b, u8 c, u8 d)
{
    u8 i;
    const u8 *arr;
    u16 var1;

    if (c == 0)
        arr = gUnknown_08376A25;
    else
        arr = gUnknown_08376A5E;

    var1 = b * 32;

    for (i = 0; i < 3; i++)
    {
        u8 j = 0;

        if (a <= 0x1F)
        {
            while (j <= 0x12 && a + j <= 0x1F)
            {
                if (a + j >= 0)
                {
                    gBGTilemapBuffers[2][var1 + (i * 32) + (a + j)] = (d << 12) | arr[i * 19 + j];
                }

                j++;
            }
        }
    }
}

void sub_806BB3C(s16 a, u16 b)
{
    u8 i;
    u16 var1 = (b * 32);

    for (i = 0; i < 3; i++)
    {
        u8 j = 0;

        if (a <= 0x1F)
        {
            for (; j <= 0x12 && a + j <= 0x1F; j++)
            {
                if (a + j >= 0)
                {
                    gBGTilemapBuffers[2][var1 + (i * 32) + (a + j)] = 0;
                }
            }
        }
    }
}

void sub_806BB9C(u8 a)
{
    u8 i;
    u16 arr[12] =
    {
        0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
        0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    };
    u16 *vramPtr = (u16 *)(BG_VRAM + 0x3C30);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        vramPtr[i] = arr[i] + (a << 12);
        vramPtr[i + 0x20] = arr[i + PARTY_SIZE] + (a << 12);
    }
}

void sub_806BBEC(u8 a)
{
    u8 i;
    u16 arr[12] =
    {
        0x2A, 0x0B, 0x0C, 0x0D, 0x0E, 0x2F,
        0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    };
    u16 *vramPtr = (u16 *)(BG_VRAM + 0x3CB0);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        vramPtr[i] = arr[i] + (a << 12);
        vramPtr[i + 0x20] = arr[i + PARTY_SIZE] + (a << 12);
    }
}

// Draws the descriptor text in the mon's party bubble.
// Descriptor texts are things like "ABLE", "NOT ABLE", "LEARNED", etc.
void DrawMonDescriptorStatus(u8 monIndex, u8 descriptorOffset)
{
    u8 i;
    u32 offset;
    u16 *vramPtr = gUnknown_08376918[IsDoubleBattle()][monIndex];
    int paletteNum = 0;

    for (i = 0; i < 7; i++)
    {
        offset = i + (descriptorOffset / 7) * 32;
        vramPtr[i] = paletteNum | (gUnknown_08E9A300[offset] + 0x10C);
        vramPtr[i + 0x20] = paletteNum | (gUnknown_08E9A300[offset + 0x20] + 0x10C);
    }
}

void unref_sub_806BCB8(u8 descriptorOffset)
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
        DrawMonDescriptorStatus(i, descriptorOffset);
}

// This is ultimately unreferenced, since it's caller is unreferenced.
void sub_806BCE8()
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            switch (GetMonGender(&gPlayerParty[i]))
            {
            case MON_MALE:
                DrawMonDescriptorStatus(i, 0x54);
                break;
            case MON_FEMALE:
                DrawMonDescriptorStatus(i, 0x62);
                break;
            default:
                DrawMonDescriptorStatus(i, 0x46);
                break;
            }
        }
        else
        {
            DrawMonDescriptorStatus(i, 0x46);
        }
    }
}

u8 sub_806BD58(u8 taskId, u8 b)
{
    u8 spriteId = CreateInvisibleSpriteWithCallback(SpriteCallbackDummy);
    sub_806CA18(taskId, spriteId);
    return 1;
}

u16 HandleDefaultPartyMenuInput(u8 taskId)
{
    s8 menuDirectionPressed = 0x0;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        menuDirectionPressed = MENU_DIR_UP;
        break;
    case DPAD_DOWN:
        menuDirectionPressed = MENU_DIR_DOWN;
        break;
    case DPAD_LEFT:
        menuDirectionPressed = MENU_DIR_LEFT;
        break;
    case DPAD_RIGHT:
        menuDirectionPressed = MENU_DIR_RIGHT;
        break;
    }

    if (menuDirectionPressed == 0)
    {
        // Check L/R input
        u8 var1 = GetLRKeysPressedAndHeld();
        switch (var1)
        {
        case MENU_L_PRESSED:
            menuDirectionPressed = MENU_DIR_UP;
            break;
        case MENU_R_PRESSED:
            menuDirectionPressed = MENU_DIR_DOWN;
            break;
        }
    }

    if (menuDirectionPressed != 0)
    {
        ChangePartyMenuSelection(taskId, menuDirectionPressed);
        return gMain.newAndRepeatedKeys;
    }
    else if (JOY_NEW(A_BUTTON) && gSprites[sub_806CA00(taskId)].data[0] == (PARTY_SIZE + 1))
    {
        // Selected "CANCEL"
        return B_BUTTON;
    }
    else
    {
        return JOY_NEW(A_BUTTON | B_BUTTON);
    }
}

u16 HandleBattleTowerPartyMenuInput(u8 taskId)
{
    u8 menuDirectionPressed = 0x0;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        menuDirectionPressed = (u8)MENU_DIR_UP;
        break;
    case DPAD_DOWN:
        menuDirectionPressed = MENU_DIR_DOWN;
        break;
    case DPAD_LEFT:
        menuDirectionPressed = (u8)MENU_DIR_LEFT;
        break;
    case DPAD_RIGHT:
        menuDirectionPressed = MENU_DIR_RIGHT;
        break;
    }

    if (menuDirectionPressed == 0)
    {
        switch (GetLRKeysPressedAndHeld())
        {
        case MENU_L_PRESSED:
            menuDirectionPressed = (u8)MENU_DIR_UP;
            break;
        case MENU_R_PRESSED:
            menuDirectionPressed = MENU_DIR_DOWN;
            break;
        }
    }

    if (JOY_NEW(START_BUTTON))
    {
        SelectBattleTowerOKButton(taskId);
        return START_BUTTON;
    }
    else
    {
        s8 signedMenuDirection = menuDirectionPressed;
        if (signedMenuDirection)
        {
            ChangeBattleTowerPartyMenuSelection(taskId, signedMenuDirection);
            return gMain.newAndRepeatedKeys;
        }
        else
        {
            if (JOY_NEW(A_BUTTON))
            {
                if (gSprites[sub_806CA00(taskId)].data[0] == (PARTY_SIZE + 1))
                    return B_BUTTON;
            }
        }
    }

    return JOY_NEW(A_BUTTON | B_BUTTON);
}

void task_pc_turn_off(const u8 *a, u8 b)
{
    if (a[0])
        sub_806BA94(a[0], a[1], 0, b);
    else
        sub_806B9A4(a[0], a[1], b);
}

void sub_806BF24(const u8 *a, u8 monIndex, u8 c, u8 d)
{
    if (GetMonData(&gPlayerParty[monIndex], MON_DATA_SPECIES) && GetMonData(&gPlayerParty[monIndex], MON_DATA_HP) == 0)
        c = PARTY_SIZE - 1;

    if (d == 1)
        c += 4;

    task_pc_turn_off(a, c);
}

void ChangePartyMenuSelection(u8 taskId, s8 directionPressed)
{
    bool8 isLinkDoubleBattle;
    u8 spriteId = sub_806CA00(taskId);
    u8 menuIndex = gSprites[spriteId].data[0];

    AnimateSelectedPartyIcon(taskId, menuIndex, 0);

    isLinkDoubleBattle = IsLinkDoubleBattle();
    if (isLinkDoubleBattle == 1)
    {
        if (menuIndex == 0 || menuIndex == 2 || menuIndex == 3)
            sub_806BF24(&gUnknown_083769C0[menuIndex * 2], menuIndex, 3, 0);
        if (menuIndex == 1 || menuIndex == 4 || menuIndex == 5)
            sub_806BF24(&gUnknown_083769C0[menuIndex * 2], menuIndex, 4, 0);
        if (menuIndex == (PARTY_SIZE + 1))
            sub_806BBEC(1);

        ChangeLinkDoubleBattlePartyMenuSelection(spriteId, menuIndex, directionPressed);

        if (gSprites[spriteId].data[0] == 0 || gSprites[spriteId].data[0] == 2 || gSprites[spriteId].data[0] == 3)
            sub_806BF24(&gUnknown_083769C0[gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 3, 1);
        if (gSprites[spriteId].data[0] == 1 || gSprites[spriteId].data[0] == 4 || gSprites[spriteId].data[0] == 5)
                sub_806BF24(&gUnknown_083769C0[gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 4, 1);
        if (gSprites[spriteId].data[0] == (PARTY_SIZE + 1))
            sub_806BBEC(2);

        ePartyMenu2.unk261 = 2;

        gSprites[spriteId].x = gUnknown_083768B8[PARTY_LAYOUT_MULTI][gSprites[spriteId].data[0]].x;
        gSprites[spriteId].y = gUnknown_083768B8[PARTY_LAYOUT_MULTI][gSprites[spriteId].data[0]].y;
    }
    else
    {
        u8 isDoubleBattle = IsDoubleBattle();

        if (menuIndex < PARTY_SIZE)
            sub_806BF24(&gUnknown_083769A8[isDoubleBattle * 12 + menuIndex * 2], menuIndex, 3, 0);
        else
            sub_806BBEC(1);

        if (!isDoubleBattle)
            ChangeDefaultPartyMenuSelection(spriteId, menuIndex, directionPressed);
        else
            ChangeDoubleBattlePartyMenuSelection(spriteId, menuIndex, directionPressed);

        if (gSprites[spriteId].data[0] < PARTY_SIZE)
            sub_806BF24(&gUnknown_083769A8[isDoubleBattle * 12 + gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 3, 1);
        else
            sub_806BBEC(2);

        ePartyMenu2.unk261 = 2;

        gSprites[spriteId].x = gUnknown_083768B8[isDoubleBattle][gSprites[spriteId].data[0]].x;
        gSprites[spriteId].y = gUnknown_083768B8[isDoubleBattle][gSprites[spriteId].data[0]].y;
    }

    AnimateSelectedPartyIcon(taskId, gSprites[spriteId].data[0], 1);

    if (menuIndex != gSprites[spriteId].data[0])
        PlaySE(SE_SELECT);
}

void ChangeDefaultPartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    u8 nextIndex;
    s8 menuMovement = directionPressed + 2;

    switch (menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_UP + 2): // moving up
        if (menuIndex == 0)
        {
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        }
        else if (menuIndex == (PARTY_SIZE + 1))
        {
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_DOWN + 2): // moving down
        if (menuIndex == gPlayerPartyCount - 1)
        {
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        }
        else if (menuIndex == (PARTY_SIZE + 1))
        {
            gSprites[spriteId].data[0] = 0;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_RIGHT + 2): // moving right
        if (gPlayerPartyCount > 1 && menuIndex == 0)
        {
            if (gSprites[spriteId].data[1] == 0)
                gSprites[spriteId].data[1] = 1;
            gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
        }
        break;
    case (MENU_DIR_LEFT + 2): // moving left
        // Only move the selection to the left side if one of the mons in the right-hand column are currently selected
        nextIndex = menuIndex - 1;
        if (nextIndex <= 4)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        break;
    }
}

void ChangeDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    u8 var1;
    s8 menuMovement = directionPressed + 2;

    switch(menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_DOWN + 2): // moving down
        if (menuIndex == (PARTY_SIZE + 1))
        {
            gSprites[spriteId].data[0] = 0;
        }
        else if (menuIndex == gPlayerPartyCount - 1)
        {
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_UP + 2): // moving up
        if (menuIndex == 0)
        {
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        }
        else if (menuIndex == (PARTY_SIZE + 1))
        {
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_RIGHT + 2): // moving right
        if (menuIndex == 0)
        {
            if (gPlayerPartyCount > 2)
            {
                u16 var1 = gSprites[spriteId].data[1] - 2;
                if (var1 > 1)
                    gSprites[spriteId].data[0] = 2;
                else
                    gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            }
        }
        else if (menuIndex == 1)
        {
            if (gPlayerPartyCount > 4)
            {
                u16 var1 = gSprites[spriteId].data[1] - 4;
                if (var1 <= 1)
                    gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
                else
                    gSprites[spriteId].data[0] = 4;
            }
        }
        break;
    case (MENU_DIR_LEFT + 2): // moving left
        var1 = menuIndex - 2;
        if (var1 <= 1)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        else
        {
            u8 var2 = menuIndex - 4;
            if (var2 <= 1)
            {
                gSprites[spriteId].data[0] = 1;
                gSprites[spriteId].data[1] = menuIndex;
            }
        }
        break;
    }
}

void ChangeLinkDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    switch (directionPressed)
    {
    case 0: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case MENU_DIR_DOWN: // moving down
        if (menuIndex == (PARTY_SIZE + 1)) {
            gSprites[spriteId].data[0] = 0;
        }
        else
        {
            while (TRUE)
            {
                if (menuIndex == PARTY_SIZE - 1)
                {
                    gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
                    break;
                }
                menuIndex++;
                if (GetMonData(&gPlayerParty[menuIndex], MON_DATA_SPECIES) != SPECIES_NONE)
                {
                    gSprites[spriteId].data[0] = menuIndex;
                    break;
                }
            }
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case MENU_DIR_UP: // moving up
        while (TRUE)
        {
            if (menuIndex == 0)
            {
                gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
                break;
            }
            menuIndex--;
            if (menuIndex != PARTY_SIZE && GetMonData(&gPlayerParty[menuIndex], MON_DATA_SPECIES) != SPECIES_NONE)
            {
                gSprites[spriteId].data[0] = menuIndex;
                break;
            }
        }

        gSprites[spriteId].data[1] = 0;
        break;
    case MENU_DIR_RIGHT: // moving right
        if (menuIndex == 0) {
            if (gSprites[spriteId].data[1] < 2 || gSprites[spriteId].data[1] > 3) {
                if (GetMonData(&gPlayerParty[2], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 2;
                } else if (GetMonData(&gPlayerParty[3], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 3;
                }
            } else {
                gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            }
        } else if (menuIndex == 1) {
            if (gSprites[spriteId].data[1] >= 4 && gSprites[spriteId].data[1] <= 5) {
                gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            } else {
                if (GetMonData(&gPlayerParty[4], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 4;
                } else if (GetMonData(&gPlayerParty[5], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 5;
                }
            }
        }
        break;
    case MENU_DIR_LEFT: // moving left
        if (menuIndex > 1 && menuIndex < 4) {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        } else {
            if (menuIndex > 3 && menuIndex < PARTY_SIZE) {
                gSprites[spriteId].data[0] = 1;
                gSprites[spriteId].data[1] = menuIndex;
            }
        }
        break;
    }
}

void ChangeBattleTowerPartyMenuSelection(u8 taskId, s8 directionPressed)
{
    u16 newMenuIndex;
    u8 newMenuIndex2;
    u8 newMenuIndex3;
    s8 menuMovement;
    u8 spriteId = sub_806CA00(taskId);
    u8 menuIndex = gSprites[spriteId].data[0];

    AnimateSelectedPartyIcon(taskId, menuIndex, 0);

    if (menuIndex < PARTY_SIZE)
        sub_806BF24(&gUnknown_083769A8[menuIndex * 2], menuIndex, 3, 0);
    else if (menuIndex == PARTY_SIZE)
        sub_806BB9C(1);
    else
        sub_806BBEC(1);

    menuMovement = directionPressed + 2;
    switch (menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_UP + 2): // moving up
        if (menuIndex == 0)
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        else if (menuIndex == PARTY_SIZE)
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        else
            gSprites[spriteId].data[0] += directionPressed;
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_DOWN + 2): // moving down
        if (menuIndex == gPlayerPartyCount - 1)
            gSprites[spriteId].data[0] = PARTY_SIZE;
        else if (menuIndex == (PARTY_SIZE + 1))
            gSprites[spriteId].data[0] = 0;
        else
            gSprites[spriteId].data[0] += directionPressed;
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_RIGHT + 2): // moving right
        if (gPlayerPartyCount > 1 && menuIndex == 0)
        {
            if (gSprites[spriteId].data[1] == 0)
                gSprites[spriteId].data[1] = 1;
            gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
        }
        break;
    case (MENU_DIR_LEFT + 2): // moving left
        newMenuIndex3 = menuIndex - 1;
        if (newMenuIndex3 <= 4)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        break;
    }

    gSprites[spriteId].x = gUnknown_083768B8[PARTY_LAYOUT_SINGLE][gSprites[spriteId].data[0]].x;
    gSprites[spriteId].y = gUnknown_083768B8[PARTY_LAYOUT_SINGLE][gSprites[spriteId].data[0]].y;


    newMenuIndex = gSprites[spriteId].data[0];
    if (gSprites[spriteId].data[0] < PARTY_SIZE)
        sub_806BF24(&gUnknown_083769A8[gSprites[spriteId].data[0] * 2], newMenuIndex, 3, 1);
    else if (gSprites[spriteId].data[0] == PARTY_SIZE)
        sub_806BB9C(2);
    else
        sub_806BBEC(2);

    ePartyMenu2.unk261 = 2;

    newMenuIndex2 = gSprites[spriteId].data[0];
    AnimateSelectedPartyIcon(taskId, newMenuIndex2, 1);

    if (menuIndex != gSprites[spriteId].data[0])
        PlaySE(SE_SELECT);
}

// Selects the "OK" button in the Battle Tower party menu.
void SelectBattleTowerOKButton(u8 taskId)
{
    u8 spriteId = sub_806CA00(taskId);

    u8 menuIndex = gSprites[spriteId].data[0];
    if (menuIndex != PARTY_SIZE)
    {
        AnimateSelectedPartyIcon(taskId, menuIndex, 0);

        if (menuIndex < PARTY_SIZE)
            sub_806BF24(&gUnknown_083769A8[menuIndex * 2], menuIndex, 3, 0);
        else
            sub_806BBEC(1);

        gSprites[spriteId].data[1] = 0;
        gSprites[spriteId].data[0] = PARTY_SIZE;
        gSprites[spriteId].x = gUnknown_083768B8[PARTY_LAYOUT_SINGLE][PARTY_SIZE].x;
        gSprites[spriteId].y = gUnknown_083768B8[PARTY_LAYOUT_SINGLE][PARTY_SIZE].y;

        sub_806BB9C(2);

        ePartyMenu2.unk261 = 2;
        PlaySE(SE_SELECT);
    }
}

void sub_806C92C(u8 spriteId)
{
    u8 menuIndex1 = gSprites[spriteId].data[0];
    u8 menuIndex2 = gSprites[spriteId].data[1];

    if (!IsDoubleBattle())
    {
        if (menuIndex1 < 1)
        {
            if (menuIndex2 < 1)
                menuIndex2 = 1;
        }
        else
        {
            if (menuIndex2 >= 1)
                menuIndex2 = 0;
        }
    }
    else
    {
        if (menuIndex1 < 2)
        {
            if (menuIndex2 < 2)
                menuIndex2 = 2;
        }
        else
        {
            if (menuIndex2 >= 2)
                menuIndex2 = 0;
        }
    }

    gSprites[spriteId].data[1] = menuIndex2;
}

void sub_806C994(u8 taskId, u8 b)
{
    u8 spriteId = sub_806CA00(taskId);

    gSprites[spriteId].data[0] = b;
    sub_806C92C(spriteId);
}

void sub_806C9C4(u8 taskId, u8 spriteId)
{
    u8 spriteId2 = sub_806CA00(taskId);

    gSprites[spriteId].x = gSprites[spriteId2].x;
    gSprites[spriteId].y = gSprites[spriteId2].y;
    gSprites[spriteId].data[0] = gSprites[spriteId2].data[0];
}

u8 sub_806CA00(u8 taskId)
{
    return gTasks[taskId].data[3] >> 8;
}

void sub_806CA18(u8 taskId, u8 b)
{
    u8 var1 = gTasks[taskId].data[3];
    gTasks[taskId].data[3] = var1 | (b << 8);
}

u8 GetCursorSelectionMonId(u8 taskId)
{
    u8 spriteId = sub_806CA00(taskId);
    return gSprites[spriteId].data[0];
}

void SetupDefaultPartyMenuSwitchPokemon(u8 taskId)
{
    gTasks[taskId].func = TaskDummy;
    ePartyMenu.unk0 = taskId;

    CreateTask(HandlePartyMenuSwitchPokemonInput, 0);
    ePartyMenu.slotId = CreateInvisibleSpriteWithCallback(SpriteCallbackDummy);

    sub_806C9C4(taskId, ePartyMenu.slotId);
    ePartyMenu.slotId2 = sub_806CA00(taskId);

    PrintPartyMenuPromptText(ePartyMenu2.pmUnk272, 0);

    sub_806BF24(&gUnknown_083769A8[gSprites[ePartyMenu.slotId].data[0] * 2], gSprites[ePartyMenu.slotId].data[0], 6, 0);
    ePartyMenu2.unk261 = 2;
}

// Handles changing the the current mon selection when choosing mons to swap places.
void ChangePartyMenuSwitchPokemonSelection(u8 taskId, s16 menuDirectionPressed)
{
    struct Sprite *sprite1 = &gSprites[ePartyMenu.slotId];
    struct Sprite *sprite2 = &gSprites[ePartyMenu.slotId2];

    ChangePartyMenuSelection(taskId, menuDirectionPressed);

    if (sprite1->data[0] != sprite2->data[0])
        sub_806BF24(&gUnknown_083769A8[sprite1->data[0] * 2], sprite1->data[0], 6, 1);
    else
        sub_806BF24(&gUnknown_083769A8[sprite1->data[0] * 2], sprite1->data[0], 6, 0);
}

void HandlePartyMenuSwitchPokemonInput(u8 taskId)
{
    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.unk0, MENU_DIR_UP);
        break;
    case DPAD_DOWN:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.unk0, MENU_DIR_DOWN);
        break;
    case DPAD_LEFT:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.unk0, MENU_DIR_LEFT);
        break;
    case DPAD_RIGHT:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.unk0, MENU_DIR_RIGHT);
        break;
    }

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gTasks[taskId].func = ePartyMenu.unkC;
        gTasks[taskId].func(taskId);
    }
    else if (gMain.newKeys == B_BUTTON)
    {
        PlaySE(SE_SELECT);
        CancelTwoMonAction(taskId);
    }
}

void FinishTwoMonAction(u8 taskId)
{
    DestroySprite(&gSprites[ePartyMenu.slotId]);
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);

    ePartyMenu2.unk261 = 2;
    SwitchTaskToFollowupFunc(ePartyMenu.unk0);
    DestroyTask(taskId);
}

void FinishSwitchingPartyMons(u8 taskId)
{
    sub_806BF24(&gUnknown_083769A8[gSprites[ePartyMenu.slotId2].data[0] * 2], gSprites[ePartyMenu.slotId2].data[0], 3, 1);
    sub_806BF24(&gUnknown_083769A8[gSprites[ePartyMenu.slotId].data[0] * 2], gSprites[ePartyMenu.slotId].data[0], 3, 0);
    FinishTwoMonAction(taskId);
}

void RestoreTwoMonActionPalettes()
{
    u8 monIndex1 = gSprites[ePartyMenu.slotId].data[0];
    u8 monIndex2 = gSprites[ePartyMenu.slotId2].data[0];

    if (monIndex1 <= (PARTY_SIZE - 1))
        sub_806BF24(&gUnknown_083769A8[monIndex1 * 2], monIndex1, 3, 0);
    if (monIndex2 <= (PARTY_SIZE - 1))
        sub_806BF24(&gUnknown_083769A8[monIndex2 * 2], monIndex2, 3, 1);
}

void CancelTwoMonAction(u8 taskId)
{
    RestoreTwoMonActionPalettes();
    FinishTwoMonAction(taskId);
}

void SwitchSelectedMons(u8 taskId)
{
    u8 monIndex1 = gSprites[ePartyMenu.slotId].data[0];
    u8 monIndex2 = gSprites[ePartyMenu.slotId2].data[0];

    if (monIndex1 == monIndex2 || monIndex1 == (PARTY_SIZE + 1) || monIndex2 == (PARTY_SIZE + 1))
    {
        CancelTwoMonAction(taskId);
    }
    else
    {
        u8 var1;

        sub_806D5B8(monIndex1);
        sub_806D5B8(monIndex2);

        if (monIndex1 > monIndex2)
        {
            ePartyMenu.unk5 = monIndex2;
            ePartyMenu.unk6 = monIndex1;
        }
        else
        {
            ePartyMenu.unk5 = monIndex1;
            ePartyMenu.unk6 = monIndex2;
        }

        ePartyMenu.unk3 = GetMonIconSpriteId(ePartyMenu.unk0, ePartyMenu.unk5);
        ePartyMenu.unk4 = GetMonIconSpriteId(ePartyMenu.unk0, ePartyMenu.unk6);

        var1 = ePartyMenu.unk5;
        if (!var1)
        {
            gSprites[ePartyMenu.unk3].data[0] = -8;
            gSprites[ePartyMenu.unk3].data[2] = -0xA8;
            ePartyMenu.unk8 = var1;
            ePartyMenu.unkA = 11;

            gTasks[taskId].func = Task_SlideSelectedSlotsOffscreenMainAndWide;
            ePartyMenu2.unk261 = 1;
        }
        else
        {
            gSprites[ePartyMenu.unk3].data[0] = 8;
            gSprites[ePartyMenu.unk3].data[2] = 0xA8;
            ePartyMenu.unk8 = 11;
            ePartyMenu.unkA = 11;

            gTasks[taskId].func = Task_SlideSelectedSlotsOffscreenWide;
            ePartyMenu2.unk261 = 1;
        }

        gSprites[ePartyMenu.unk3].callback = SpriteCB_sub_806D37C;

        gSprites[ePartyMenu.unk4].data[0] = 8;
        gSprites[ePartyMenu.unk4].data[2] = 0xA8;
        gSprites[ePartyMenu.unk4].callback = SpriteCB_sub_806D37C;

        gSprites[ePartyMenu.unk3].callback(&gSprites[ePartyMenu.unk3]);
        gSprites[ePartyMenu.unk4].callback(&gSprites[ePartyMenu.unk4]);
    }
}

void SwapValues_s16(s16 *a, s16 *b)
{
    s16 temp = *a;
    *a = *b;
    *b = temp;
}

void sub_806CF04(void)
{
    SwapValues_s16(&gSprites[ePartyMenu.unk3].x, &gSprites[ePartyMenu.unk4].x);
    SwapValues_s16(&gSprites[ePartyMenu.unk3].y, &gSprites[ePartyMenu.unk4].y);
    SwapValues_s16(&gSprites[ePartyMenu.unk3].x2, &gSprites[ePartyMenu.unk4].x2);
    SwapValues_s16(&gSprites[ePartyMenu.unk3].data[0], &gSprites[ePartyMenu.unk4].data[0]);

    gSprites[ePartyMenu.unk3].callback = SpriteCB_sub_806D37C;
    gSprites[ePartyMenu.unk4].callback = SpriteCB_sub_806D37C;
}

void sub_806CFA0(u8 taskId, u8 b)
{
    u8 var1 = ((ePartyMenu.unk6 - 1) * 3) + 1;

    sub_806BA34(ePartyMenu.unk8, 3);
    sub_806BB3C(ePartyMenu.unkA, var1);

    if (!b)
    {
        ePartyMenu.unk8--;
        ePartyMenu.unkA++;
    }
    else
    {
        ePartyMenu.unk8++;
        ePartyMenu.unkA--;
    }

    sub_806B9A4(ePartyMenu.unk8, 3, 10);
    sub_806BA94(ePartyMenu.unkA, var1, 0, 10);
}

void Task_SlideSelectedSlotsOffscreenMainAndWide(u8 taskId)
{
    sub_806CFA0(taskId, 0);

    if (ePartyMenu.unk8 < -13 && ePartyMenu.unkA > 32)
    {
        sub_806CF04();
        gTasks[taskId].func = Task_SlideSelectedSlotsOnscreenMainAndWide;
    }
}

void Task_SlideSelectedSlotsOnscreenMainAndWide(u8 taskId)
{
    sub_806CFA0(taskId, 1);

    if (ePartyMenu.unk8 == 0 && ePartyMenu.unkA == 11)
        gTasks[taskId].func = Task_SwitchPartyMon;
}

void sub_806D098(u8 a, u8 b)
{
    u8 var1 = ((ePartyMenu.unk5 - 1) * 3) + 1;
    u8 var2 = ((ePartyMenu.unk6 - 1) * 3) + 1;

    sub_806BB3C(ePartyMenu.unk8, var1);
    sub_806BB3C(ePartyMenu.unkA, var2);

    if (!b)
    {
        ePartyMenu.unk8++;
        ePartyMenu.unkA++;
    }
    else
    {
        ePartyMenu.unk8--;
        ePartyMenu.unkA--;
    }

    sub_806BA94(ePartyMenu.unk8, var1, 0, 10);
    sub_806BA94(ePartyMenu.unkA, var2, 0, 10);
}

void Task_SlideSelectedSlotsOffscreenWide(u8 taskId)
{
    sub_806D098(taskId, 0);

    if (ePartyMenu.unk8 > 32 && ePartyMenu.unkA > 32)
    {
        sub_806CF04();
        gTasks[taskId].func = Task_SlideSelectedSlotsOnscreenWide;
    }
}

void Task_SlideSelectedSlotsOnscreenWide(u8 taskId)
{
    sub_806D098(taskId, 1);

    if (ePartyMenu.unk8 == 11 && ePartyMenu.unkA == 11)
        gTasks[taskId].func = Task_SwitchPartyMon;
}

void Task_SwitchPartyMon(u8 taskId)
{
    u8 spriteId;

    SetMonIconSpriteId(ePartyMenu.unk0, ePartyMenu.unk5, ePartyMenu.unk4);
    SetMonIconSpriteId(ePartyMenu.unk0, ePartyMenu.unk6, ePartyMenu.unk3);

    gSprites[ePartyMenu.unk3].x = gUnknown_08376678[IsDoubleBattle()][ePartyMenu.unk6].x;
    gSprites[ePartyMenu.unk3].y = gUnknown_08376678[IsDoubleBattle()][ePartyMenu.unk6].y;
    gSprites[ePartyMenu.unk3].x2 = 0;
    gSprites[ePartyMenu.unk3].y2 = 0;
    gSprites[ePartyMenu.unk3].callback = SpriteCB_UpdatePartyMonIcon;

    gSprites[ePartyMenu.unk4].x = gUnknown_08376678[IsDoubleBattle()][ePartyMenu.unk5].x;
    gSprites[ePartyMenu.unk4].y = gUnknown_08376678[IsDoubleBattle()][ePartyMenu.unk5].y;
    gSprites[ePartyMenu.unk4].x2 = 0;
    gSprites[ePartyMenu.unk4].y2 = 0;
    gSprites[ePartyMenu.unk4].callback = SpriteCB_UpdatePartyMonIcon;

    spriteId = GetMonIconSpriteId(ePartyMenu.unk0, gSprites[ePartyMenu.slotId2].data[0]);
    gSprites[spriteId].callback = SpriteCB_BouncePartyMonIcon;

    SwapPartyPokemon(&gPlayerParty[ePartyMenu.unk5], &gPlayerParty[ePartyMenu.unk6]);

    PartyMenuPrintMonLevelOrStatus(ePartyMenu.unk5, &gPlayerParty[ePartyMenu.unk5]);
    TryPrintPartyMenuMonNickname(ePartyMenu.unk5, &gPlayerParty[ePartyMenu.unk5]);
    PartyMenuTryPrintHP(ePartyMenu.unk5, &gPlayerParty[ePartyMenu.unk5]);
    nullsub_12(ePartyMenu.unk5, &gPlayerParty[ePartyMenu.unk5]);

    PartyMenuPrintMonLevelOrStatus(ePartyMenu.unk6, &gPlayerParty[ePartyMenu.unk6]);
    TryPrintPartyMenuMonNickname(ePartyMenu.unk6, &gPlayerParty[ePartyMenu.unk6]);
    PartyMenuTryPrintHP(ePartyMenu.unk6, &gPlayerParty[ePartyMenu.unk6]);
    nullsub_12(ePartyMenu.unk6, &gPlayerParty[ePartyMenu.unk6]);

    PartyMenuDrawHPBars();
    FinishSwitchingPartyMons(taskId);
}

void SpriteCB_sub_806D37C(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);

    if (sprite->x2 == sprite->data[2])
    {
        sprite->data[0] *= -1;
        sprite->data[2] = 0;
        sprite->callback = SpriteCB_UpdatePartyMonIcon;
    }
    else
    {
        sprite->x2 += sprite->data[0];
    }
}

void sub_806D3B4(u8 taskId, u16 species1, u16 species2)
{
    const u8 *var1 = gUnknown_083769C0;

    sub_806BA34(var1[2] + gTasks[taskId].data[0], var1[3]);
    sub_806BB3C(var1[8] + gTasks[taskId].data[0], var1[9]);
    sub_806BB3C(var1[10] + gTasks[taskId].data[0], var1[11]);

    gTasks[taskId].data[0]--;

    sub_806B9A4(var1[2] + gTasks[taskId].data[0], var1[3], 4);

    if (species1)
        sub_806BA94(var1[8] + gTasks[taskId].data[0], var1[9], 0, 4);
    else
        sub_806BA94(var1[8] + gTasks[taskId].data[0], var1[9], 1, 4);

    if (species2)
        sub_806BA94(var1[10] + gTasks[taskId].data[0], var1[11], 0, 4);
    else
        sub_806BA94(var1[10] + gTasks[taskId].data[0], var1[11], 1, 4);
}

void sub_806D4AC(u8 taskId, u16 species, u8 c)
{
    if (species)
    {
        u8 monIndex = c + 3;
        u8 spriteId = GetMonIconSpriteId(taskId, monIndex);

        gSprites[spriteId].data[0] = -8;
        gSprites[spriteId].data[2] = gTasks[taskId].data[0] * -8;
        gSprites[spriteId].callback = SpriteCB_sub_806D37C;
    }
}

void sub_806D50C(u8 taskId, u8 monIndex)
{
    gSprites[GetMonIconSpriteId(taskId, monIndex)].x += 0xF0;
}

void PrintPartyMenuPromptText(u8 textId, u8 b)
{
    if (textId != PARTY_MSG_NONE)
    {
        switch (b)
        {
        case 0:
            Menu_DrawStdWindowFrame(0, 16, 23, DISPLAY_TILE_HEIGHT - 1);
            break;
        case 1:
            Menu_DrawStdWindowFrame(0, 16, 19, DISPLAY_TILE_HEIGHT - 1);
            break;
        case 2:
            Menu_DrawStdWindowFrame(0, 16, 22, DISPLAY_TILE_HEIGHT - 1);
            break;
        case 3:
            Menu_DrawStdWindowFrame(0, 16, 18, DISPLAY_TILE_HEIGHT - 1);
            break;
        }

        Menu_PrintText(PartyMenuPromptTexts[textId], 1, 17);
    }
}

void PartyMenuEraseMsgBoxAndFrame(void)
{
    Menu_EraseWindowRect(0, 16, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
}

void sub_806D5B8(u8 monIndex)
{
    u8 left = gUnknown_08376948[IsDoubleBattle()][monIndex].left;
    u8 top = gUnknown_08376948[IsDoubleBattle()][monIndex].top;
    u8 right = gUnknown_08376948[IsDoubleBattle()][monIndex].right;
    u8 bottom = gUnknown_08376948[IsDoubleBattle()][monIndex].bottom;

    Text_EraseWindowRect(&gWindowTemplate_Contest_MoveDescription, left, top, right, bottom);

    CpuFastFill(0, OBJ_VRAM1 + monIndex * (32 * TILE_SIZE_4BPP), (32 * TILE_SIZE_4BPP));
}

void sub_806D668(u8 monIndex)
{
    u8 left = gUnknown_08376978[IsDoubleBattle()][monIndex].left;
    u8 top = gUnknown_08376978[IsDoubleBattle()][monIndex].top;
    u8 right = gUnknown_08376978[IsDoubleBattle()][monIndex].right;
    u8 bottom = gUnknown_08376978[IsDoubleBattle()][monIndex].bottom;

    Text_EraseWindowRect(&gWindowTemplate_Contest_MoveDescription, left, top, right, bottom);

    CpuFastFill(0, OBJ_VRAM1 + (24 * TILE_SIZE_4BPP) + monIndex * (32 * TILE_SIZE_4BPP), (8 * TILE_SIZE_4BPP));
}

bool8 LoadPartyMenuGraphics(u8 a)
{
    u16 palette = RGB_WHITE;
    bool8 retVal = FALSE;

    if (a < 2)
        LZDecompressVram((const u32 *)gPartyMenuMisc_Gfx, (void *)BG_VRAM);

    if (a == 2 || a == 0)
        LZDecompressVram((const u32 *)gPartyMenuMisc_Tilemap, (void *)(BG_VRAM + 7 * BG_SCREEN_SIZE));

    if (a == 3 || a == 0)
        LoadCompressedPalette(gPartyMenuMisc_Pal, BG_PLTT_ID(0), 11 * PLTT_SIZE_4BPP);

    if (a == 4 || a == 0)
    {
        LoadPalette(&palette, BG_PLTT_ID(0), sizeof(palette));
        LoadPalette(gFontDefaultPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    }

    if (a == 5 || a == 0)
        LZDecompressVram((const u32 *)gPartyMenuHpBar_Gfx, (void *)(BG_VRAM + 0x6000));

    if (a == 6 || a == 0)
        LZDecompressVram((const u32 *)gPartyMenuOrderText_Gfx, (void *)(BG_VRAM + 0x6180));

    if (a == 7 || a == 0)
        LZDecompressVram(gStatusGfx_Icons, (void *)(BG_VRAM + 0x7180));

    if (a == 8 || a == 0)
    {
        LoadCompressedPalette(gStatusPal_Icons, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        retVal = TRUE;
    }

    return retVal;
}

static void UpdateHPBar(u8 spriteId, u16 currentHP, u16 maxHP)
{
    u8 hpBarLevel = GetHPBarLevel(currentHP, maxHP);
    u8 animNum = 0;

    if (currentHP != maxHP)
    {
        if (hpBarLevel == HP_BAR_GREEN)
            animNum = 1;
        else if (hpBarLevel == HP_BAR_YELLOW)
            animNum = 2;
        else if (hpBarLevel == HP_BAR_RED)
            animNum = 3;
        else
            animNum = 4;
    }

    SetPartyHPBarSprite(&gSprites[spriteId], animNum);
}

static void UpdatePartyMonHPBar(u8 spriteId, struct Pokemon *mon)
{
    u16 currentHP = GetMonData(mon, MON_DATA_HP);
    u16 maxHP = GetMonData(mon, MON_DATA_MAX_HP);

    UpdateHPBar(spriteId, currentHP, maxHP);
}

void CreatePartyMenuMonIcon(u8 taskId, u8 monIndex, u8 menuType, struct Pokemon *pokemon)
{
    u8 x = gUnknown_08376678[menuType][monIndex].x;
    u8 y = gUnknown_08376678[menuType][monIndex].y;

    u16 species2 = GetMonData(pokemon, MON_DATA_SPECIES_OR_EGG);
    u32 personality = GetMonData(pokemon, MON_DATA_PERSONALITY);

    u8 spriteId = CreateMonIcon(species2, SpriteCB_MonIcon, x, y, 5, personality);
    SetMonIconSpriteId(taskId, monIndex, spriteId);
    UpdatePartyMonHPBar(spriteId, pokemon);
}

void TryCreatePartyMenuMonIcon(u8 taskId, u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES))
    {
        if (IsLinkDoubleBattle() == TRUE)
            CreatePartyMenuMonIcon(taskId, monIndex, PARTY_LAYOUT_MULTI, pokemon);
        else
            CreatePartyMenuMonIcon(taskId, monIndex, IsDoubleBattle(), pokemon);
    }
}

void unref_sub_806D964(u8 taskId)
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
        TryCreatePartyMenuMonIcon(taskId, i, &gPlayerParty[i]);
}

void CreateMonIcon_LinkMultiBattle(u8 taskId, u8 monIndex, u8 menuType, struct MultiPartnerMenuPokemon *pokemon)
{
    u8 x = gUnknown_08376678[menuType][monIndex].x;
    u8 y = gUnknown_08376678[menuType][monIndex].y;

    u8 spriteId = CreateMonIcon(pokemon->species, SpriteCB_MonIcon, x, y, 5, pokemon->personality);
    SetMonIconSpriteId(taskId, monIndex, spriteId);
    UpdateHPBar(spriteId, pokemon->hp, pokemon->maxhp);
}

static void SpriteCB_BouncePartyMonIcon(struct Sprite *sprite)
{
    u8 animCmd = UpdateMonIconFrame(sprite);

    if (animCmd != 0)
    {
        if (animCmd & 1)
            sprite->y2 = -3;
        else
            sprite->y2 = 1;
    }
}

static void SpriteCB_UpdatePartyMonIcon(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
}

void AnimateSelectedPartyIcon(u8 taskId, u8 monIndex, u8 animNum)
{
    u8 spriteId;

    if (monIndex < PARTY_SIZE)
    {
        spriteId = GetMonIconSpriteId(taskId, monIndex);
        gSprites[spriteId].y2 = 0;
        gSprites[spriteId].data[0] = 0;

        if (!animNum)
            gSprites[spriteId].callback = SpriteCB_UpdatePartyMonIcon;
        else
            gSprites[spriteId].callback = SpriteCB_BouncePartyMonIcon;
    }
}

void LoadHeldItemIcons(void)
{
    LoadSpriteSheet(&sSpriteSheet_HeldItem);
    LoadSpritePalette(&sSpritePalette_HeldItem);
}

static void SpriteCB_HeldItem(struct Sprite *sprite)
{
    u8 otherSpriteId = sprite->data[7];

    if (gSprites[otherSpriteId].invisible)
    {
        sprite->invisible = TRUE;
    }
    else
    {
        sprite->invisible = FALSE;
        sprite->x = gSprites[otherSpriteId].x + gSprites[otherSpriteId].x2;
        sprite->y = gSprites[otherSpriteId].y + gSprites[otherSpriteId].y2;
    }
}

static void CreateHeldItemSpriteForTrade(u8 spriteId, bool8 isMail)
{
    u8 subpriority = gSprites[spriteId].subpriority;
    u8 newSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, 0xFA, 0xAA, subpriority - 1);

    gSprites[newSpriteId].x2 = 4;
    gSprites[newSpriteId].y2 = 10;
    gSprites[newSpriteId].callback = SpriteCB_HeldItem;
    gSprites[newSpriteId].data[7] = spriteId;

    StartSpriteAnim(&gSprites[newSpriteId], isMail);
    gSprites[newSpriteId].callback(&gSprites[newSpriteId]);
}

void DrawHeldItemIconsForTrade(u8 *partyCounts, u8 *partySpriteIds, u8 whichParty)
{
    u16 i;
    u16 heldItem;

    switch (whichParty)
    {
    case TRADE_PLAYER:
        for (i = 0; i < partyCounts[TRADE_PLAYER]; i++)
        {
            heldItem = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
            if (heldItem)
                CreateHeldItemSpriteForTrade(partySpriteIds[i], ItemIsMail(heldItem));
        }
        break;
    case TRADE_PARTNER:
        for (i = 0; i < partyCounts[TRADE_PARTNER]; i++)
        {
            heldItem = GetMonData(&gEnemyParty[i], MON_DATA_HELD_ITEM);
            if (heldItem)
                CreateHeldItemSpriteForTrade(partySpriteIds[i + PARTY_SIZE], ItemIsMail(heldItem));
        }
        break;
    }
}

void CreateHeldItemIcons_806DC34(u8 taskId)
{
    u8 i;
    u8 monIconSpriteId;
    u8 heldItemSpriteId;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            monIconSpriteId = GetMonIconSpriteId(taskId, i);
            heldItemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, 0xFA, 0xAA, 4);

            gSprites[heldItemSpriteId].x2 = 4;
            gSprites[heldItemSpriteId].y2 = 10;
            gSprites[heldItemSpriteId].data[7] = monIconSpriteId;
            gSprites[monIconSpriteId].data[7] = heldItemSpriteId;

            SetHeldItemIconVisibility(taskId, i);
            gSprites[heldItemSpriteId].callback(&gSprites[heldItemSpriteId]);
        }
    }
}

void CreateHeldItemIcon_806DCD4(u8 taskId, u8 monIndex, u16 item)
{
    u8 monIconSpriteId;
    u8 heldItemSpriteId;
    struct Sprite * r1;
    struct Sprite * heldItemSprite;

    monIconSpriteId = GetMonIconSpriteId(taskId, monIndex);
    heldItemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, 0xFA, 0xAA, 4);

    r1 = gSprites;
    heldItemSprite = r1 + heldItemSpriteId;
    heldItemSprite->x2 = 4;
    heldItemSprite->y2 = 10;
    heldItemSprite->data[7] = monIconSpriteId;
    gSprites[monIconSpriteId].data[7] = heldItemSpriteId;

    if (item == ITEM_NONE)
    {
        heldItemSprite->invisible = TRUE;
    }
    else if (ItemIsMail(item))
    {
        StartSpriteAnim(heldItemSprite, 1);
        heldItemSprite->invisible = FALSE;
    }
    else
    {
        StartSpriteAnim(heldItemSprite, 0);
        heldItemSprite->invisible = FALSE;
    }

    gSprites[heldItemSpriteId].callback(&gSprites[heldItemSpriteId]);
}

void SpriteCB_UpdateHeldItemIconPosition(struct Sprite *sprite)
{
    u8 spriteId = sprite->data[7];

    sprite->x = gSprites[spriteId].x + gSprites[spriteId].x2;
    sprite->y = gSprites[spriteId].y;
}

// Soft casting of gTasks[taskId].data to u8* but big-endian.
u8 GetMonIconSpriteId(u8 taskId, u8 monIndex)
{
    switch (monIndex)
    {
    case 1:
        return gTasks[taskId].data[0];
        break;
    case 2:
        return gTasks[taskId].data[1] >> 8;
        break;
    case 3:
        return gTasks[taskId].data[1];
        break;
    case 4:
        return gTasks[taskId].data[2] >> 8;
        break;
    case 5:
        return gTasks[taskId].data[2];
        break;
    case 0:
    default:
        return gTasks[taskId].data[0] >> 8;
        break;
    }
}

void SetMonIconSpriteId(u8 taskId, u8 monIndex, u8 spriteId)
{
    switch (monIndex)
    {
    case 0:
        gTasks[taskId].data[0] = (u8)gTasks[taskId].data[0] | (spriteId << 8);
        break;
    case 1:
        gTasks[taskId].data[0] = (gTasks[taskId].data[0] & ~0xFF) | spriteId;
        break;
    case 2:
        gTasks[taskId].data[1] = (u8)gTasks[taskId].data[1] | (spriteId << 8);
        break;
    case 3:
        gTasks[taskId].data[1] = (gTasks[taskId].data[1] & ~0xFF) | spriteId;
        break;
    case 4:
        gTasks[taskId].data[2] = (u8)gTasks[taskId].data[2] | (spriteId << 8);
        break;
    case 5:
        gTasks[taskId].data[2] = (gTasks[taskId].data[2] & ~0xFF) | spriteId;
        break;
    }
}

u16 GetMonHeldItemIconSpriteId(u8 taskId, u8 monIndex)
{
    u8 spriteId = GetMonIconSpriteId(taskId, monIndex);
    u8 retVal = gSprites[spriteId].data[7];
    return retVal;
}

// #ifdef NONMATCHING (for grep)
void SetHeldItemIconVisibility(u8 taskId, u8 monIndex)
{
    u8 spriteId;
    u16 heldItem;

    spriteId = GetMonHeldItemIconSpriteId(taskId, monIndex);
    if (!GetMonData(&gPlayerParty[monIndex], MON_DATA_HELD_ITEM))
    {
        gSprites[spriteId].invisible = TRUE;
    }
    else
    {
        register struct Sprite *sprite asm("r4");
// sprite2 is required to mimic a failed optimization where r0 would have been loaded at the end of the if statement
        register struct Sprite *sprite2 asm("r0");
        u8 animNum;
        heldItem = GetMonData(&gPlayerParty[monIndex], MON_DATA_HELD_ITEM);
        if (ItemIsMail(heldItem))
        {
            sprite = &gSprites[spriteId];
            sprite2 = sprite; // hack
            animNum = 1;
        }
        else
        {
            sprite = &gSprites[spriteId];
            sprite2 = sprite; // hack
            animNum = 0;
        }
        StartSpriteAnim(sprite2, animNum);
        sprite->invisible = FALSE;
    }
}

void PartyMenuDoPrintMonNickname(u8 monIndex, int b, const u8 *nameBuffer)
{
    CpuFastFill(0, gTileBufferPtr, (32 * TILE_SIZE_4BPP));
    Text_RenderToTileBuffer((struct WindowTemplate *)&gPartyMenuMonDataWindowTemplate, gTileBufferPtr, nameBuffer);
    CpuFastCopy(gTileBufferPtr, OBJ_VRAM1 + (monIndex * (32 * TILE_SIZE_4BPP)), (16 * TILE_SIZE_4BPP));
}

void PrintPartyMenuMonNickname(u8 monIndex, u8 b, struct Pokemon *pokemon)
{
    u8 nameBuffer[12];
    GetMonNickname(pokemon, nameBuffer);
    PartyMenuDoPrintMonNickname(monIndex, b, nameBuffer);
}

void TryPrintPartyMenuMonNickname(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PrintPartyMenuMonNickname(monIndex, PARTY_LAYOUT_MULTI, pokemon);
        else
            PrintPartyMenuMonNickname(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PrintPartyMenuMonNicknames(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        TryPrintPartyMenuMonNickname(i, &gPlayerParty[i]);
}

u8 *GetMonNickname(struct Pokemon *mon, u8 *dest)
{
    GetMonData(mon, MON_DATA_NICKNAME, dest);
    return StringGet_Nickname(dest);
}

void PartyMenuPutStatusTilemap(u8 monIndex, u8 menuLayout, u8 status)
{
    u8 i;
    u8 x = gUnknown_08376738[menuLayout][monIndex].x - 1;
    u8 y = gUnknown_08376738[menuLayout][monIndex].y + 1;
    u16 *vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    u8 var1 = status * 4;

    for (i = 0; i < 4; i++)
        vramPtr[i] = (0x18C + var1 + i) | -0x5000;
}

static void PartyMenuClearLevelStatusTilemap(u8 monIndex)
{
    u8 menuLayout;
    u8 x;
    u8 y;
    u16 *vramPtr;
    u8 i;

    if (IsLinkDoubleBattle() == TRUE)
        menuLayout = PARTY_LAYOUT_MULTI;
    else
        menuLayout = IsDoubleBattle();

    x = gUnknown_08376738[menuLayout][monIndex].x - 1;
    y = gUnknown_08376738[menuLayout][monIndex].y + 1;

    vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    for (i = 0; i < 4; i++)
        vramPtr[i] = 0;
}

static void PartyMenuWriteTilemap(u8 a, u8 x, u8 y)
{
    u16 *vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    *vramPtr = a + 0x10C;
}

void PartyMenuDoPrintLevel(u8 monIndex, u8 menuLayout, u8 level)
{
    u8 *stringVar;
    u8 x = gUnknown_08376738[menuLayout][monIndex].x;
    u8 y = gUnknown_08376738[menuLayout][monIndex].y;

    PartyMenuWriteTilemap(0x40, x - 1, y + 1);

    stringVar = gStringVar1;
    stringVar[0] = EXT_CTRL_CODE_BEGIN;
    stringVar[1] = EXT_CTRL_CODE_SKIP_TO;
    stringVar[2] = 0x8;

    ConvertIntToDecimalStringSimple(&stringVar[3], level);

    CpuFastFill(0, gTileBufferPtr + (8 * TILE_SIZE_4BPP), (4 * TILE_SIZE_4BPP));
    Text_RenderToTileBuffer((struct WindowTemplate *)&gPartyMenuMonDataWindowTemplate, gTileBufferPtr, gStringVar1);
    CpuFastCopy(gTileBufferPtr + (8 * TILE_SIZE_4BPP), OBJ_VRAM1 + (16 * TILE_SIZE_4BPP) + (monIndex * (32 * TILE_SIZE_4BPP)), (4 * TILE_SIZE_4BPP));
}

void PartyMenuPrintLevel(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 level = GetMonData(pokemon, MON_DATA_LEVEL);
    PartyMenuDoPrintLevel(monIndex, menuLayout, level);
}

void PartyMenuPrintMonLevelOrStatus(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        u8 statusAndPkrs = GetMonAilment(pokemon);
        u8 menuLayout;

        if (IsLinkDoubleBattle() == TRUE)
            menuLayout = PARTY_LAYOUT_MULTI;
        else
            menuLayout = IsDoubleBattle();

        if (statusAndPkrs && statusAndPkrs != AILMENT_PKRS)
            PartyMenuPutStatusTilemap(monIndex, menuLayout, statusAndPkrs - 1);
        else
            PartyMenuPrintLevel(monIndex, menuLayout, pokemon);

        PartyMenuPrintGenderIcon(monIndex, menuLayout, pokemon);
    }
}

void PartyMenuPrintMonsLevelOrStatus(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuPrintMonLevelOrStatus(i, &gPlayerParty[i]);
}

void PartyMenuDoPrintGenderIcon(u16 species, u8 gender, u8 menuLayout, u8 monIndex, u8 *nickname)
{
    if (!ShouldHideGenderIcon(species, nickname))
    {
        u8 x = gUnknown_08376738[menuLayout][monIndex].x + 3;
        u8 y = gUnknown_08376738[menuLayout][monIndex].y + 1;

        switch (gender)
        {
        case MON_MALE:
            PartyMenuWriteTilemap(0x42, x, y);
            break;
        case MON_FEMALE:
            PartyMenuWriteTilemap(0x44, x, y);
            break;
        }
    }
}

void PartyMenuPrintGenderIcon(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 species2;
    u8 gender;

    GetMonNickname(pokemon, gStringVar1);
    species2 = GetMonData(pokemon, MON_DATA_SPECIES_OR_EGG);
    gender = GetMonGender(pokemon);
    PartyMenuDoPrintGenderIcon(species2, gender, menuLayout, monIndex, gStringVar1);
}

void PartyMenuDoPrintHP(u8 monIndex, u8 b, u16 currentHP, u16 maxHP)
{
    register u8 *stringVar1 asm("r2") = gStringVar1;
    register u8 *textPtr asm("r2") = AlignInt1InMenuWindow(stringVar1, currentHP, 15, 1);
    textPtr[0] = CHAR_SLASH;

    AlignInt1InMenuWindow(++textPtr, maxHP, 35, 1);
    CpuFastFill(0, gTileBufferPtr + (8 * TILE_SIZE_4BPP), (8 * TILE_SIZE_4BPP));
    Text_RenderToTileBuffer((struct WindowTemplate *)&gPartyMenuMonDataWindowTemplate, gTileBufferPtr, gStringVar1);
    CpuFastCopy(gTileBufferPtr + (8 * TILE_SIZE_4BPP), OBJ_VRAM1 + (24 * TILE_SIZE_4BPP) + (monIndex * (32 * TILE_SIZE_4BPP)), (8 * TILE_SIZE_4BPP));
}

void PartyMenuPrintHP(u8 monIndex, u8 b, struct Pokemon *pokemon)
{
    u16 currentHP = GetMonData(pokemon, MON_DATA_HP);
    u16 maxHP = GetMonData(pokemon, MON_DATA_MAX_HP);

    PartyMenuDoPrintHP(monIndex, b, currentHP, maxHP);
}

void PartyMenuTryPrintHP(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PartyMenuPrintHP(monIndex, PARTY_LAYOUT_MULTI, pokemon);
        else
            PartyMenuPrintHP(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PartyMenuTryPrintMonsHP(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuTryPrintHP(i, &gPlayerParty[i]);
}

void unref_sub_806E564(void) { }
void unref_sub_806E568(void) { }
void nullsub_12(u8 monIndex, struct Pokemon *pokemon) { }
void nullsub_13(void) { }

void PartyMenuDoDrawHPBar(u8 monIndex, u8 menuLayout, u16 currentHP, u16 maxHP)
{
    u8 hpBarLevel;
    u16 *vramPtr;
    int var = -32768;
    struct PartyMenuHpBarInfo battleInterface;
    battleInterface.maxValue = maxHP;
    battleInterface.oldValue = currentHP;
    battleInterface.receivedValue = 0;

    hpBarLevel = GetHPBarLevel(currentHP, maxHP);
    if (hpBarLevel > HP_BAR_YELLOW)
        battleInterface.paletteNum = 4;
    if (hpBarLevel == HP_BAR_YELLOW)
        battleInterface.paletteNum = 5;
    if (hpBarLevel < HP_BAR_YELLOW)
        battleInterface.paletteNum = 6;

    battleInterface.baseTileNum = 0x100;

    vramPtr = gUnknown_08376858[menuLayout][monIndex];
    UpdatePartyMenuHpBar(&battleInterface, &var, vramPtr, 0);

    vramPtr -= 2;

    vramPtr[0] = 0x3109;
    vramPtr[1] = 0x310A;
    vramPtr[8] = 0x310B;
}

void PartyMenuDrawHPBar(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 currentHP = GetMonData(pokemon, MON_DATA_HP);
    u16 maxHP = GetMonData(pokemon, MON_DATA_MAX_HP);

    PartyMenuDoDrawHPBar(monIndex, menuLayout, currentHP, maxHP);
}

void PartyMenuTryDrawHPBar(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PartyMenuDrawHPBar(monIndex, PARTY_LAYOUT_MULTI, pokemon);
        else
            PartyMenuDrawHPBar(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PartyMenuDrawHPBars(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuTryDrawHPBar(i, &gPlayerParty[i]);
}

void SwapPartyPokemon(struct Pokemon *a, struct Pokemon *b)
{
    struct Pokemon temp = *a;
    *a = *b;
    *b = temp;
}

void SetPartyPopupMenuOffsets(u8 menuIndex, u8 *left, u8 *top, const struct PartyPopupMenu *menu)
{
    u8 bottomOffset = (2 * menu[menuIndex].numChoices) + 2;
    u8 rightOffset = menu[menuIndex].width + 1;

    *left = DISPLAY_TILE_WIDTH - rightOffset;
    *top = DISPLAY_TILE_HEIGHT - bottomOffset;
}

void ShowPartyPopupMenu(u8 menuIndex, const struct PartyPopupMenu *menu, const struct MenuAction2 *menuActions, u8 cursorPos)
{
    u8 left;
    u8 top;

    SetPartyPopupMenuOffsets(menuIndex, &left, &top, menu);
    sub_8089C50(left, top, menu[menuIndex].width, menu[menuIndex].numChoices, menuActions, menu[menuIndex].items);

    InitMenu(0, left + 1, top + 1, menu[menuIndex].numChoices, cursorPos, menu[menuIndex].width - 1);
}

void ClosePartyPopupMenu(u8 index, const struct PartyPopupMenu *menu)
{
    u8 left;
    u8 top;

    SetPartyPopupMenuOffsets(index, &left, &top, menu);

    Menu_EraseWindowRect(left, top, left + menu[index].width, menu[index].numChoices * 2 + top + 1);
    Menu_DestroyCursor();
}

TaskFunc PartyMenuGetPopupMenuFunc(u8 menuIndex, const struct PartyPopupMenu *menus, const struct MenuAction2 *menuActions, u8 itemIndex)
{
    u8 action = menus[menuIndex].items[itemIndex];
    return menuActions[action].func;
}

#define tKeepOpen data[0]

u8 DisplayPartyMenuMessage(const u8 *message, bool8 keepOpen)
{
    u8 taskId;

    gPartyMenuMessage_IsPrinting = TRUE;

    Menu_DrawStdWindowFrame(WINDOW_LEFT, 14, WINDOW_RIGHT, DISPLAY_TILE_HEIGHT - 1);
    MenuPrintMessage(message, WINDOW_LEFT + 1, 15);

    taskId = CreateTask(Task_PrintAndWaitForText, 1);
    gTasks[taskId].tKeepOpen = keepOpen;

    return taskId;
}

static void Task_PrintAndWaitForText(u8 taskId)
{
    if (Menu_UpdateWindowText())
    {
        gPartyMenuMessage_IsPrinting = FALSE;
        if (gTasks[taskId].tKeepOpen == FALSE)
            Menu_EraseWindowRect(WINDOW_LEFT, 14, WINDOW_RIGHT, DISPLAY_TILE_HEIGHT - 1);
        DestroyTask(taskId);
    }
}

#undef tKeepOpen

void sub_806E8D0(u8 taskId, u16 b, TaskFunc c)
{
    gPartyMenu.unk10 = c;
    gPartyMenu.unk4 = taskId;
    gPartyMenu.primarySelectedMonIndex = GetCursorSelectionMonId(taskId);
    gPartyMenu.secondarySelectedIndex = b;
    gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
}

bool8 PartyMenuUpdateMonHeldItem(struct Pokemon *mon, u16 item)
{
    u8 itemBytes[2];

    if (ItemIsMail(item) == TRUE)
    {
        if (GiveMailToMonByItemId(mon, item) == MAIL_NONE)
            return TRUE;
        gUnknown_0202E8F4 = 2;
    }
    else
    {
        gUnknown_0202E8F4 = 1;
    }

    itemBytes[0] = item;
    itemBytes[1] = item >> 8;
    SetMonData(mon, MON_DATA_HELD_ITEM, itemBytes);
    return FALSE;
}

void PartyMenuTryGiveMonHeldItem(u8 taskId, u16 newItem, TaskFunc c)
{
    u16 currentItem;

    gTasks[taskId].func = TaskDummy;
    sub_806E8D0(taskId, newItem, c);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    gUnknown_0202E8F4 = 0;
    gPartyMenuItemId = 0;
    if (currentItem != ITEM_NONE)
    {
        if (ItemIsMail(currentItem) == TRUE)
        {
            DisplayPartyMenuMessage(gText_RemoveMailBeforeItem, TRUE);
            CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
        }
        else
        {
            GetMonNickname(gPartyMenu.pokemon, gStringVar1);
            CopyItemName(currentItem, gStringVar2);
            StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadyHoldingItemSwitch);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            CreateTask(Task_SwitchItemsYesNo, 5);
            if (ItemIsMail(newItem) == TRUE)
                gPartyMenuItemId = currentItem;
        }
    }
    else
    {
        PartyMenuUpdateMonHeldItem(gPartyMenu.pokemon, newItem);
        RemoveBagItem(newItem, 1);
        if (ItemIsMail(newItem))
        {
            gTasks[taskId].func = c;
        }
        else
        {
            DisplayGiveHeldItemMessage(gPartyMenu.primarySelectedMonIndex, newItem, TRUE);
            CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
        }
    }
}

void Task_UpdateHeldItemSpriteAndResumeParent(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        SetHeldItemIconVisibility(gPartyMenu.unk4, gPartyMenu.primarySelectedMonIndex);
        gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
        DestroyTask(taskId);
    }
}

void Task_HandleSwitchItemsYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        u16 currentItem;

        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        if (AddBagItem(currentItem, 1) == TRUE)
        {
            PartyMenuUpdateMonHeldItem(gPartyMenu.pokemon, gPartyMenu.secondarySelectedIndex);
            if (ItemIsMail(gPartyMenu.secondarySelectedIndex))
            {
                DisplayTakeHeldItemMessage(gPartyMenu.primarySelectedMonIndex, currentItem, TRUE);
            }
            else
            {
                CopyItemName(gPartyMenu.secondarySelectedIndex, gStringVar1);
                StringExpandPlaceholders(gStringVar4, gText_SwitchedPkmnItem);
                DisplayPartyMenuMessage(gStringVar4, TRUE);
            }
        }
        else
        {
            DisplayPartyMenuMessage(gText_BagFullCouldNotRemoveItem, FALSE);
            AddBagItem(gPartyMenu.secondarySelectedIndex, 1);
        }
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
    }
    gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
}

void Task_SwitchItemsYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleSwitchItemsYesNoInput;
    }
}

void DisplayGiveHeldItemMessage(u8 a, u16 item, bool8 keepOpen)
{
    GetMonNickname(&gPlayerParty[a], gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_PkmnWasGivenItem);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
}

void PartyMenuTryGiveMonMail(u8 taskId, TaskFunc func)
{
    u32 var1;
    u16 currentItem;
    struct Mail *mail;

    gTasks[taskId].func = TaskDummy;
    sub_806E8D0(taskId, 0, func);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    gUnknown_0202E8F4 = 0;
    var1 = eMailboxInfo.cursorPos + 6;
    mail = &gSaveBlock1.mail[var1 + eMailboxInfo.itemsAbove];

    if (currentItem != ITEM_NONE)
    {
        DisplayPartyMenuMessage(gText_PkmnHoldingItemCantHoldMail, TRUE);
        CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
    }
    else
    {
        GiveMailToMon(gPartyMenu.pokemon, mail);
        ClearMail(mail);
        DisplayPartyMenuMessage(gText_MailTransferredFromMailbox, TRUE);
        CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
    }
}

void PartyMenuTryTakeMonHeldItem(u8 taskId, TaskFunc func)
{
    u16 currentItem;

    gTasks[taskId].func = TaskDummy;
    sub_806E8D0(taskId, 0, func);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    if (currentItem == ITEM_NONE)
    {
        StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
    }
    else
    {
        u8 itemData[2];

        itemData[0] = 0;
        itemData[1] = 0;
        if (AddBagItem(currentItem, 1) == TRUE)
        {
            if (ItemIsMail(currentItem) == TRUE)
                TakeMailFromMon(gPartyMenu.pokemon);
            DisplayTakeHeldItemMessage(gPartyMenu.primarySelectedMonIndex, currentItem, FALSE);
            SetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM, itemData);
        }
        else
        {
            DisplayPartyMenuMessage(gText_BagFullCouldNotRemoveItem, FALSE);
        }
        CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
    }
}

void DisplayTakeHeldItemMessage(u8 a, u16 item, bool8 keepOpen)
{
    GetMonNickname(&gPlayerParty[a], gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_ReceivedItemFromPkmn);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
}

void DoTakeMail(u8 taskId, TaskFunc func)
{
    gTasks[taskId].func = TaskDummy;
    sub_806E8D0(taskId, 0, func);
    gPartyMenu.secondarySelectedIndex = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    DisplayPartyMenuMessage(gText_SendMailToPC, TRUE);
    CreateTask(Task_SendMailToPCYesNo, 5);
}

void Task_HandleLoseMailMessageYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        if (AddBagItem(gPartyMenu.secondarySelectedIndex, 1) == TRUE)
        {
            TakeMailFromMon(gPartyMenu.pokemon);
            DisplayPartyMenuMessage(gText_MailTakenFromPkmn, FALSE);
        }
        else
        {
            DisplayPartyMenuMessage(gText_BagFullCouldNotRemoveItem, FALSE);
        }
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        Menu_EraseWindowRect(0, 14, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
    }
}

void Task_LoseMailMessageYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleLoseMailMessageYesNoInput;
    }
}

void Task_HandleSendMailToPCYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        if (TakeMailFromMonAndSave(gPartyMenu.pokemon) != MAIL_NONE)
            DisplayPartyMenuMessage(gText_MailSentToPC, FALSE);
        else
            DisplayPartyMenuMessage(gText_PCMailboxFull, FALSE);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        DisplayPartyMenuMessage(gText_MailMessageWillBeLost, TRUE);
        gTasks[taskId].func = Task_LoseMailMessageYesNo;
    }
}

void Task_SendMailToPCYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleSendMailToPCYesNoInput;
    }
}

u16 ItemIdToBattleMoveId(u16 item)
{
    u16 machineNumber = item - ITEM_TM_FOCUS_PUNCH;
    return sTMHMMoves[machineNumber];
}

bool8 MonKnowsMove(struct Pokemon *mon, u16 move)
{
    u8 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

void ItemUseCB_TMHM(u8 taskId, u16 move, TaskFunc func)
{
    PlaySE(SE_SELECT);
    gTasks[taskId].func = TaskDummy;
    sub_806E8D0(taskId, move, func);
    CreateTask(Task_TryLearnTMMove, 5);
}

#if DEBUG
extern u8 gUnknown_020297ED;
#endif

void Task_TryLearnTMMove(u8 taskId)
{
    GetMonNickname(gPartyMenu.pokemon, gStringVar1);
    gPartyMenu.unk8 = ItemIdToBattleMoveId(gPartyMenu.secondarySelectedIndex);
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
    ePartyMenu2.pmUnk282 = 0;
    if (MonKnowsMove(gPartyMenu.pokemon, gPartyMenu.unk8))
    {
        StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadyKnows);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
    }
    else
    {
        if (
#if DEBUG
         !gUnknown_020297ED &&
#endif
         !CanMonLearnTMHM(gPartyMenu.pokemon, gPartyMenu.secondarySelectedIndex - (u8)ITEM_TM_FOCUS_PUNCH))
        {
            StringExpandPlaceholders(gStringVar4, gText_PkmnCantLearnMove);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
        }
        else
        {
            if (GiveMoveToMon(gPartyMenu.pokemon, gPartyMenu.unk8) != MON_HAS_MAX_MOVES)
            {
                Task_LearnedMove(taskId);
            }
            else
            {
                StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
                DisplayPartyMenuMessage(gStringVar4, TRUE);
                gTasks[taskId].func = Task_ReplaceMoveYesNo;
            }
        }
    }
}

void Task_LearnedMove(u8 taskId)
{
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
    StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    AdjustFriendship(gPartyMenu.pokemon, FRIENDSHIP_EVENT_LEARN_TMHM);
    if (ePartyMenu2.pmUnk282 == 0 && gPartyMenu.secondarySelectedIndex < ITEM_HM_CUT)
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
    gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
}

void Task_DoLearnedMoveFanfareAfterText(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        PlayFanfare(MUS_LEVEL_UP);
        gTasks[taskId].func = Task_LearnNextMoveOrResumeParent;
    }
}

void Task_LearnNextMoveOrResumeParent(u8 taskId)
{
    if (IsFanfareTaskInactive())
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            SetHeldItemIconVisibility(gPartyMenu.unk4, gPartyMenu.primarySelectedMonIndex);
            if (ePartyMenu2.pmUnk282 == 1)
            {
                Task_TryLearningNextMove(taskId);
            }
            else
            {
                gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
                DestroyTask(taskId);
            }
        }
    }
}

void Task_TryLearningNextMoveAfterText(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        SetHeldItemIconVisibility(gPartyMenu.unk4, gPartyMenu.primarySelectedMonIndex);
        if (ePartyMenu2.pmUnk282 == 1)
        {
            Task_TryLearningNextMove(taskId);
        }
        else
        {
            gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
            DestroyTask(taskId);
        }
    }
}

void Task_ReplaceMoveYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleReplaceMoveYesNoInput;
    }
}

void Task_HandleReplaceMoveYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        DisplayPartyMenuMessage(gText_WhichMoveToForget, TRUE);
        gTasks[taskId].func = Task_ShowSummaryScreenToForgetMove;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        StopLearningMovePrompt(taskId);
    }
}

void Task_WaitFadeAndShowSummaryScreenToForgetMove(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        ShowSelectMovePokemonSummaryScreen(gPlayerParty, gPartyMenu.primarySelectedMonIndex, gPlayerPartyCount - 1, CB2_ReturnToPartyMenuWhileLearningMove, gPartyMenu.unk8);
        DestroyTask(taskId);
    }
}

void Task_ShowSummaryScreenToForgetMove(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_WaitFadeAndShowSummaryScreenToForgetMove;
    }
}

void Task_DisplayPartyMenuForgotMoveMessage(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 moveIndex;
        u16 move;

        gTasks[taskId].func = TaskDummy;
        sub_806E8D0(taskId, gSpecialVar_ItemId, sub_808B508);
        moveIndex = GetMoveSlotToReplace();
        move = GetMonData(gPartyMenu.pokemon, MON_DATA_MOVE1 + moveIndex);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[move]);
        StringExpandPlaceholders(gStringVar4, gText_12PoofForgotMove);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        CreateTask(Task_PartyMenuReplaceMove, 5);
    }
}

void Task_PartyMenuReplaceMove(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        RemoveMonPPBonus(gPartyMenu.pokemon, GetMoveSlotToReplace());
        SetMonMoveSlot(gPartyMenu.pokemon, gPartyMenu.unk8, GetMoveSlotToReplace());
        Task_LearnedMove(taskId);
    }
}

void Task_ReturnToPartyMenuAndStopLearningMove(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gTasks[taskId].func = TaskDummy;
        sub_806E8D0(taskId, gSpecialVar_ItemId, sub_808B508);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
        StringExpandPlaceholders(gStringVar4, gText_StopLearningMove2);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        CreateTask(Task_StopLearningMoveYesNo, 5);
    }
}

void StopLearningMovePrompt(u8 taskId)
{
    Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
    StringExpandPlaceholders(gStringVar4, gText_StopLearningMove2);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_StopLearningMoveYesNo;
}

void Task_StopLearningMoveYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleStopLearningMoveYesNoInput;
    }
}

void Task_HandleStopLearningMoveYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
        StringExpandPlaceholders(gStringVar4, gText_MoveNotLearned);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_TryLearningNextMoveAfterText;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
        StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
    }
}

bool8 IsMoveHm(u16 move)
{
    u8 i;

    for (i = 0; i < NUM_HIDDEN_MACHINES; i++)
    {
        if (sTMHMMoves[i + NUM_TECHNICAL_MACHINES] == move)
            return TRUE;
    }

    return FALSE;
}

#define tMaxHP   data[10]
#define tStartHP data[11]

s16 sub_806F7E8(u8 taskId, struct PartyMenuHpBarInfo *b, s8 c)
{
    s16 *data;
    u8 hpBarLevel;
    void *vramPtr;

    data = gTasks[taskId].data;

    b->maxValue = tMaxHP;
    b->oldValue = tStartHP;
    b->receivedValue = data[12] * c;
    b->baseTileNum = 0x100;
    hpBarLevel = GetHPBarLevel(ePartyMenu2.pmUnk282, b->maxValue);
    if (hpBarLevel > HP_BAR_YELLOW)
        b->paletteNum = 4;
    if (hpBarLevel == HP_BAR_YELLOW)
        b->paletteNum = 5;
    if (hpBarLevel < HP_BAR_YELLOW)
        b->paletteNum = 6;
    vramPtr = gUnknown_08376858[IsDoubleBattle()][gPartyMenu.primarySelectedMonIndex];
    return UpdatePartyMenuHpBar(b, (int *)&gPartyMenu.unkC, vramPtr, 0);
}

void sub_806F8AC(u8 taskId)
{
    struct PartyMenuHpBarInfo sp0;
    u16 sp14;

    ePartyMenu2.pmUnk282 = sub_806F7E8(taskId, &sp0, -1);
    if (ePartyMenu2.pmUnk282 == -1)
    {
        gPartyMenu.unkC = 0;
        if (-sp0.receivedValue + sp0.oldValue > sp0.maxValue)
            sp14 = sp0.maxValue - sp0.oldValue;
        else
            sp14 = -sp0.receivedValue;
        gBattleMoveDamage = -sp14;
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        ConvertIntToDecimalStringN(gStringVar2, sp14, STR_CONV_MODE_LEFT_ALIGN, 3);
        if (gTasks[taskId].data[14] == 0)
            StringExpandPlaceholders(gStringVar4, gText_PkmnHPRestoredByVar2);
        else
            StringExpandPlaceholders(gStringVar4, gOtherText_RegainedHealth);
        UpdatePartyMonHPBar(GetMonIconSpriteId(gPartyMenu.unk4, gPartyMenu.primarySelectedMonIndex), gPartyMenu.pokemon);
        task_pc_turn_off(&gUnknown_083769A8[IsDoubleBattle() * 12 + gPartyMenu.primarySelectedMonIndex * 2], 7);
        ePartyMenu2.unk261 = 2;
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        sp14 += sp0.oldValue;
        SetMonData(gPartyMenu.pokemon, MON_DATA_HP, &sp14);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        HandleBattleLowHpMusicChange();
        gTasks[taskId].func = sub_806FB44;
    }
    else
    {
        PartyMenuDoPrintHP(gPartyMenu.primarySelectedMonIndex, IsDoubleBattle(), ePartyMenu2.pmUnk282, sp0.maxValue);
    }
}

void sub_806FA18(u8 taskId)
{
    struct PartyMenuHpBarInfo sp0;

    ePartyMenu2.pmUnk282 = sub_806F7E8(taskId, &sp0, 1);
    if (ePartyMenu2.pmUnk282 == -1)
    {
        PlaySE(SE_USE_ITEM);
        gPartyMenu.unkC = 0;
        gTasks[taskId].tStartHP -= gTasks[taskId].data[12];
        SetMonData(gPartyMenu.pokemon, MON_DATA_HP, &gTasks[taskId].tStartHP);
        UpdatePartyMonHPBar(GetMonIconSpriteId(gPartyMenu.unk4, ePartyMenu.slotId), gPartyMenu.pokemon);
        gPartyMenu.primarySelectedMonIndex = gSprites[ePartyMenu.slotId2].data[0];
        gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
        gTasks[taskId].tMaxHP = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
        gTasks[taskId].tStartHP = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
        gPartyMenu.unkC = -32768;
        gPartyMenu.unk14 = gPartyMenu.unk10;
        gTasks[taskId].func = sub_806F8AC;
        ePartyMenu2.pmUnk282 = gTasks[taskId].tStartHP;
    }
    else
    {
        PartyMenuDoPrintHP(gPartyMenu.primarySelectedMonIndex, IsDoubleBattle(), ePartyMenu2.pmUnk282, sp0.maxValue);
    }
}

void sub_806FB0C(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
        DestroyTask(taskId);
    }
}

void sub_806FB44(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        gTasks[gPartyMenu.unk4].func = gPartyMenu.unk14;
        DestroyTask(taskId);
    }
}

static bool8 IsHPRecoveryItem(u16 item)
{
    const u8 *itemEffect;

    if (item == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[item - ITEM_POTION];

    if (itemEffect[4] & ITEM4_HEAL_HP)
        return TRUE;
    else
        return FALSE;
}

void PartyMenuUpdateLevelOrStatus(struct Pokemon *pkmn, u8 monIndex)
{
    PartyMenuClearLevelStatusTilemap(monIndex);
    PartyMenuPrintMonLevelOrStatus(monIndex, pkmn);
}

static void GetMedicineItemEffectMessage(u16 item)
{
    switch (GetItemEffectType(item))
    {
    case ITEM_EFFECT_CURE_POISON:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCuredOfPoison);
        break;
    case ITEM_EFFECT_CURE_SLEEP:
        StringExpandPlaceholders(gStringVar4, gText_PkmnWokeUp2);
        break;
    case ITEM_EFFECT_CURE_BURN:
        StringExpandPlaceholders(gStringVar4, gText_PkmnBurnHealed);
        break;
    case ITEM_EFFECT_CURE_FREEZE:
        StringExpandPlaceholders(gStringVar4, gText_PkmnThawedOut);
        break;
    case ITEM_EFFECT_CURE_PARALYSIS:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCuredOfParalysis);
        break;
    case ITEM_EFFECT_CURE_CONFUSION:
        StringExpandPlaceholders(gStringVar4, gText_PkmnSnappedOutOfConfusion);
        break;
    case ITEM_EFFECT_CURE_INFATUATION:
        StringExpandPlaceholders(gStringVar4, gText_PkmnGotOverInfatuation);
        break;
    case ITEM_EFFECT_CURE_ALL_STATUS:
        StringExpandPlaceholders(gStringVar4, gText_PkmnBecameHealthy);
        break;
    case ITEM_EFFECT_HP_EV:
        StringCopy(gStringVar2, gText_HP3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_ATK_EV:
        StringCopy(gStringVar2, gText_Attack3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_DEF_EV:
        StringCopy(gStringVar2, gText_Defense3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPEED_EV:
        StringCopy(gStringVar2, gText_Speed2);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPATK_EV:
        StringCopy(gStringVar2, gText_SpAtk3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPDEF_EV:
        StringCopy(gStringVar2, gText_SpDef3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_PP_UP:
    case ITEM_EFFECT_PP_MAX:
        StringExpandPlaceholders(gStringVar4, gText_MovesPPIncreased);
        break;
    case ITEM_EFFECT_HEAL_PP:
        StringExpandPlaceholders(gStringVar4, gText_PPWasRestored);
        break;
    default:
        StringExpandPlaceholders(gStringVar4, gText_WontHaveEffect);
        break;
    }
}

bool8 IsMedicineIneffective(struct Pokemon *pkmn, u16 item)
{
    if (GetItemEffectType(item) == ITEM_EFFECT_HP_EV
     && GetMonData(pkmn, MON_DATA_SPECIES) == SPECIES_SHEDINJA)
        return TRUE;
    else
        return FALSE;
}

bool8 ExecuteTableBasedItemEffect_(u8 partyMonIndex, u16 item, u8 monMoveIndex)
{
    if (gMain.inBattle)
        return ExecuteTableBasedItemEffect(&gPlayerParty[partyMonIndex], item, GetPartyIdFromBattleSlot(partyMonIndex), monMoveIndex);
    else
        return ExecuteTableBasedItemEffect(&gPlayerParty[partyMonIndex], item, partyMonIndex, monMoveIndex);
}

void ItemUseCB_Medicine(u8 taskId, u16 item, TaskFunc task)
{
    u8 r7;
    bool8 canHeal = FALSE;
    bool8 cannotUse;

    gTasks[taskId].func = TaskDummy;
    r7 = CreateTask(TaskDummy, 5);
    sub_806E8D0(taskId, item, task);
    if (!IsMedicineIneffective(gPartyMenu.pokemon, item))
    {
        canHeal = IsHPRecoveryItem(item);
        if (canHeal == TRUE)
        {
            gTasks[r7].tMaxHP = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
            gTasks[r7].tStartHP = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
            if (gTasks[r7].tMaxHP == gTasks[r7].tStartHP)
            {
                canHeal = FALSE;
                gTasks[r7].tMaxHP = 0;
                gTasks[r7].tStartHP = 0;
            }
        }
        cannotUse = ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, item, 0);
    }
    else
    {
        cannotUse = TRUE;
    }

    if (cannotUse)
    {
        gUnknown_0202E8F4 = 0;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        gTasks[r7].func = sub_806FB0C;
    }
    else
    {
        u8 statusAndPkrs;

        gUnknown_0202E8F4 = 1;
        if (!IsBlueYellowRedFlute(item))
            PlaySE(SE_USE_ITEM);
        else
            PlaySE(SE_GLASS_FLUTE);
        statusAndPkrs = GetMonAilment(gPartyMenu.pokemon);
        if (statusAndPkrs == AILMENT_PKRS || statusAndPkrs == AILMENT_NONE)
            PartyMenuUpdateLevelOrStatus(gPartyMenu.pokemon, gPartyMenu.primarySelectedMonIndex);
        if (canHeal == TRUE)
        {
            gTasks[r7].data[12] = GetMonData(gPartyMenu.pokemon, MON_DATA_HP) - gTasks[r7].tStartHP;
            gPartyMenu.unkC = -32768;
            if (gTasks[r7].tStartHP == 0)
                gTasks[r7].data[14] = 1;
            else
                gTasks[r7].data[14] = 0;
            gPartyMenu.unk14 = gPartyMenu.unk10;
            gTasks[r7].func = sub_806F8AC;
            ePartyMenu2.pmUnk282 = gTasks[r7].tStartHP;
        }
        else
        {
            GetMonNickname(gPartyMenu.pokemon, gStringVar1);
            if (!IsBlueYellowRedFlute(item))
                RemoveBagItem(item, 1);
            GetMedicineItemEffectMessage(item);
            TryPrintPartyMenuMonNickname(gPartyMenu.primarySelectedMonIndex, gPartyMenu.pokemon);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            gTasks[r7].func = sub_806FB0C;
        }
    }
}

bool8 IsBlueYellowRedFlute(u16 item)
{
    if (item == ITEM_BLUE_FLUTE
     || item == ITEM_RED_FLUTE
     || item == ITEM_YELLOW_FLUTE)
        return TRUE;
    else
        return FALSE;
}

void ItemUseCB_SacredAsh(u8 taskId, u16 item, TaskFunc func)
{
    gPartyMenu.unk10 = func;
    gPartyMenu.unk4 = taskId;
    gPartyMenu.secondarySelectedIndex = item;
    gPartyMenu.primarySelectedMonIndex = 0;
    gPartyMenu.unk14 = Task_SacredAshLoop;
    ePartyMenu2.pmUnk27E = 0;
    ePartyMenu2.pmUnk280 = 0;
    UseSacredAsh(taskId);
}

void UseSacredAsh(u8 taskId)
{
    u8 taskId2;

    gTasks[taskId].func = TaskDummy;
    if (GetMonData(&gPlayerParty[gPartyMenu.primarySelectedMonIndex], MON_DATA_SPECIES) == SPECIES_NONE)
    {
        gTasks[taskId].func = Task_SacredAshLoop;
    }
    else
    {
        s16 *data;

        taskId2 = CreateTask(TaskDummy, 5);
        data = gTasks[taskId2].data;
        gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
        tMaxHP = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
        tStartHP = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
        if (ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, gPartyMenu.secondarySelectedIndex, 0))
        {
            DestroyTask(taskId2);
            gTasks[taskId].func = Task_SacredAshLoop;
        }
        else
        {
            gUnknown_0202E8F4 = 1;
            Menu_EraseWindowRect(WINDOW_LEFT, 14, WINDOW_RIGHT, DISPLAY_TILE_HEIGHT - 1);
            PlaySE(SE_USE_ITEM);
            PartyMenuUpdateLevelOrStatus(gPartyMenu.pokemon, gPartyMenu.primarySelectedMonIndex);
            task_pc_turn_off(&gUnknown_083769A8[IsDoubleBattle() * 12 + gPartyMenu.primarySelectedMonIndex * 2], 9);
            ePartyMenu2.unk261 = 2;
            data[12] = GetMonData(gPartyMenu.pokemon, MON_DATA_HP) - tStartHP;
            data[14] = 1;
            ePartyMenu2.pmUnk27E = 1;
            ePartyMenu2.pmUnk280 = 1;
            ePartyMenu2.pmUnk282 = tStartHP;
            gPartyMenu.unkC = -32768;
            gTasks[taskId2].func = sub_806F8AC;
        }
    }
}

void Task_SacredAshLoop(u8 taskId)
{
    if (ePartyMenu2.pmUnk27E == 1)
    {
        AddBagItem(gPartyMenu.secondarySelectedIndex, 1);
        if (GetMonData(&gPlayerParty[gPartyMenu.primarySelectedMonIndex], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            task_pc_turn_off(&gUnknown_083769A8[IsDoubleBattle() * 12 + gPartyMenu.primarySelectedMonIndex * 2], 3);
            ePartyMenu2.unk261 = 2;
        }
        ePartyMenu2.pmUnk27E = 0;
    }
    gPartyMenu.primarySelectedMonIndex++;
    if (gPartyMenu.primarySelectedMonIndex == PARTY_SIZE)
    {
        gUnknown_0202E8F4 = 0;
        if (ePartyMenu2.pmUnk280 == 0)
        {
            gTasks[taskId].func = TaskDummy;
            DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
            CreateTask(sub_806FB0C, 8);
        }
        else
        {
            RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
            gTasks[taskId].func = gPartyMenu.unk10;
        }
        gLastFieldPokeMenuOpened = 0;
    }
    else
    {
        UseSacredAsh(taskId);
    }
}

#undef tMaxHP
#undef tStartHP

void ShowMoveSelectWindow(u8 partyMonIndex)
{
    u8 moveCount;
    u8 i;

    moveCount = 0;
    Menu_DrawStdWindowFrame(19, 10, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = GetMonData(&gPlayerParty[partyMonIndex], MON_DATA_MOVE1 + i);

        Menu_PrintText(gMoveNames[move], 20, i * 2 + 11);
        if (move != MOVE_NONE)
            moveCount++;
    }
    InitMenu(0, 20, 11, moveCount, 0, 9);
}

void Task_HandleWhichMoveInput(u8 taskId)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        gUnknown_08376B54[0](taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        gUnknown_08376B54[1](taskId);
    }
}

void ItemUseCB_PPRecovery(u8 taskId, u16 item, TaskFunc c)
{
    const u8 *itemEffect;
    u8 taskId2;

    if (item == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[item - ITEM_POTION];
    gTasks[taskId].func = TaskDummy;
    taskId2 = CreateTask(TaskDummy, 5);
    sub_806E8D0(taskId, item, c);
    if (!(itemEffect[4] & ITEM4_HEAL_PP_ONE))
    {
        gTasks[taskId2].data[11] = 0;
        TryUsePPItem(taskId2);
    }
    else
    {
        PlaySE(SE_SELECT);
        PrintPartyMenuPromptText(PARTY_MSG_RESTORE_WHICH_MOVE, 3);
        ShowMoveSelectWindow(gPartyMenu.primarySelectedMonIndex);
        gTasks[taskId2].func = Task_HandleWhichMoveInput;
        gMain.newKeys = 0;
    }
}

void SetSelectedMoveForPPItem(u8 taskId)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(19, 10, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
    PartyMenuEraseMsgBoxAndFrame();
    gTasks[taskId].data[11] = Menu_GetCursorPos();
    TryUsePPItem(taskId);
}

void ReturnToUseOnWhichMon(u8 taskId)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(19, 10, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
    if (gMain.inBattle)
        gTasks[gPartyMenu.unk4].func = HandleBattlePartyMenu;
    else
        gTasks[gPartyMenu.unk4].func = sub_808B0C0;
    PrintPartyMenuPromptText(PARTY_MSG_USE_ON_WHICH_MON, 0);
    DestroyTask(taskId);
}

void TryUsePPItem(u8 taskId)
{
    u16 move = MOVE_NONE;

    if (ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, gPartyMenu.secondarySelectedIndex, gTasks[taskId].data[11]))
    {
        gUnknown_0202E8F4 = 0;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
    }
    else
    {
        gUnknown_0202E8F4 = 1;
        PlaySE(SE_USE_ITEM);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        move = GetMonData(gPartyMenu.pokemon, MON_DATA_MOVE1 + gTasks[taskId].data[11]);
        StringCopy(gStringVar1, gMoveNames[move]);
        GetMedicineItemEffectMessage(gPartyMenu.secondarySelectedIndex);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
    }
    gTasks[taskId].func = sub_806FB0C;
}

void ItemUseCB_PPUp(u8 taskId, u16 b, TaskFunc c)
{
    gTasks[taskId].func = TaskDummy;
    sub_806E8D0(taskId, b, c);
    PlaySE(SE_SELECT);
    PrintPartyMenuPromptText(PARTY_MSG_BOOST_PP_WHICH_MOVE, 3);
    ShowMoveSelectWindow(gPartyMenu.primarySelectedMonIndex);
    CreateTask(Task_HandleWhichMoveInput, 5);
    gMain.newKeys = 0;
}

static const u8 *const StatNames[] =
{
    gText_HP4,
    gText_Attack3,
    gText_Defense3,
    gText_SpAtk4,
    gText_SpDef4,
    gText_Speed2,
};

static const u8 StatDataTypes[] =
{
    MON_DATA_MAX_HP,
    MON_DATA_ATK,
    MON_DATA_DEF,
    MON_DATA_SPATK,
    MON_DATA_SPDEF,
    MON_DATA_SPEED,
};

#if DEBUG

const u8 gUnknown_Debug_839B6CE[] = {0x40, 0, 0, 0, 0x44, 0, 0xFF, 0, 0, 0};

const u8 gUnknown_Debug_839B6D8[] = _(
    "{STR_VAR_1}かい　じっこう\n"
    "{STR_VAR_2}たんいじかん　しょうひ");

#endif

void ItemUseCB_RareCandy(u8 taskId, u16 item, TaskFunc c)
{
    u8 i;
    bool8 noEffect;

    gTasks[taskId].func = TaskDummy;
    sub_806E8D0(taskId, item, c);

    if (GetMonData(gPartyMenu.pokemon, MON_DATA_LEVEL) != MAX_LEVEL)
    {
        for (i = 0; i < NUM_STATS; i++)
            ePartyMenu2.pmStatGrowths[i] = GetMonData(gPartyMenu.pokemon, StatDataTypes[i]);
        noEffect = ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, item, 0);
    }
    else
        noEffect = TRUE;

    if (noEffect)
    {
        gUnknown_0202E8F4 = 0;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        CreateTask(sub_806FB0C, 5);
    }
    else
    {
        u8 level;

        gUnknown_0202E8F4 = 1;
        PlayFanfareByFanfareNum(FANFARE_LEVEL_UP);
        UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.primarySelectedMonIndex, gPartyMenu.pokemon);
        RemoveBagItem(item, 1);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        level = GetMonData(gPartyMenu.pokemon, MON_DATA_LEVEL);
        ConvertIntToDecimalStringN(gStringVar2, level, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnElevatedToLvVar2);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        CreateTask(Task_DisplayLevelUpStatsPg1, 5);
    }
}

void Task_DisplayLevelUpStatsPg1(u8 taskId)
{
    if (WaitFanfare(0) && gPartyMenuMessage_IsPrinting == FALSE)
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            DisplayLevelUpStatsPg1(taskId);
            gTasks[taskId].func = Task_DisplayLevelUpStatsPg2;
        }
    }
}

void Task_DisplayLevelUpStatsPg2(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DisplayLevelUpStatsPg2(taskId);
        gTasks[taskId].func = Task_TryLearnNewMoves;
    }
}

void DisplayLevelUpStatsPg1(u8 taskId)
{
    u8 i;

    Menu_DrawStdWindowFrame(11, 0, DISPLAY_TILE_WIDTH - 1, 7);

    for (i = 0; i < NUM_STATS; i++)
    {
        u8 x;
        u8 y;
        u32 stat;
#if GERMAN
        u8 *ptr;
#endif

        stat = GetMonData(gPartyMenu.pokemon, StatDataTypes[i]);

        ePartyMenu2.pmStatGrowths[i + NUM_STATS] = stat;
        ePartyMenu2.pmStatGrowths[i] = stat - ePartyMenu2.pmStatGrowths[i];

        x = (i / 3) * 9 + 11;
        y = ((i % 3) << 1) + 1;

#if GERMAN
        ptr = StringCopy(gStringVar1, StatNames[i]);
        *ptr++ = EXT_CTRL_CODE_BEGIN;
        *ptr++ = EXT_CTRL_CODE_CLEAR_TO;
        *ptr++ = 0x2E;
        ptr = StringCopy(ptr, gOtherText_TallPlusAndRightArrow);
        *ptr++ = EXT_CTRL_CODE_BEGIN;
        *ptr++ = EXT_CTRL_CODE_CLEAR_TO;
        *ptr++ = 0x34;
        ConvertIntToDecimalStringN(ptr, ePartyMenu2.pmStatGrowths[i], STR_CONV_MODE_RIGHT_ALIGN, 2);
        Menu_PrintText(gStringVar1, x + 1, y);
#else
        Menu_PrintTextPixelCoords(StatNames[i], (x + 1) * TILE_WIDTH, y * TILE_HEIGHT, 1);
        if (i == 2)
            Menu_PrintTextPixelCoords(gOtherText_TallPlusAndRightArrow, (x + 6) * TILE_WIDTH + 6, y * TILE_HEIGHT, 0);
        else
            Menu_PrintTextPixelCoords(gOtherText_TallPlusAndRightArrow, (x + 6) * TILE_WIDTH + 6, y * TILE_HEIGHT, 1);
        gStringVar1[0] = EXT_CTRL_CODE_BEGIN;
        gStringVar1[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        gStringVar1[2] = 0x06;
        ConvertIntToDecimalStringN(gStringVar1 + 3, ePartyMenu2.pmStatGrowths[i], STR_CONV_MODE_RIGHT_ALIGN, 2);
        Menu_PrintTextPixelCoords(gStringVar1, (x + 6) * TILE_WIDTH + 12, y * TILE_HEIGHT, 0);
#endif
    }
}

void DisplayLevelUpStatsPg2(u8 taskId)
{
    u8 i;

    for (i = 0; i < NUM_STATS; i++)
    {
        u8 x;
        u8 y;
        u32 stat;
        u32 newStatIndex;

        stat = GetMonData(gPartyMenu.pokemon, StatDataTypes[i]);
        newStatIndex = i + NUM_STATS;
        ePartyMenu2.pmStatGrowths[newStatIndex] = stat;

        x = ((i / 3) * 9) + 11;
        y = ((i % 3) << 1) + 1;

        gStringVar1[0] = EXT_CTRL_CODE_BEGIN;
        gStringVar1[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        gStringVar1[2] = 0x06;

        ConvertIntToDecimalStringN(gStringVar1 + 3, ePartyMenu2.pmStatGrowths[newStatIndex], STR_CONV_MODE_RIGHT_ALIGN, 3);
        Menu_PrintTextPixelCoords(gStringVar1, (x + 6) * TILE_WIDTH + 6, y * TILE_HEIGHT, 0);
    }
}

void UpdateMonDisplayInfoAfterRareCandy(u8 monIndex, struct Pokemon *pokemon)
{
    u8 statusAndPkrs = GetMonAilment(pokemon);
    u8 icon;

    if (statusAndPkrs == AILMENT_NONE || statusAndPkrs == AILMENT_PKRS)
        PartyMenuUpdateLevelOrStatus(pokemon, monIndex);

    PartyMenuDoPrintHP(monIndex, IsDoubleBattle(), GetMonData(pokemon, MON_DATA_HP), GetMonData(pokemon, MON_DATA_MAX_HP));
    PartyMenuTryDrawHPBar(monIndex, pokemon);

    icon = GetMonIconSpriteId(gPartyMenu.unk4, monIndex);
    UpdatePartyMonHPBar(icon, pokemon);

    task_pc_turn_off(&gUnknown_083769A8[IsDoubleBattle() * 12 + monIndex * 2], 7);
    ePartyMenu2.unk261 = 2;
}

void Task_TryLearnNewMoves(u8 taskId)
{
    if (WaitFanfare(0))
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            u16 learnedMove;
            u16 evolutionSpecies;

            Menu_EraseWindowRect(11, 0, DISPLAY_TILE_WIDTH - 1, 7);

            learnedMove = MonTryLearningNewMove(gPartyMenu.pokemon, TRUE);
            ePartyMenu2.pmUnk282 = 1;

            switch (learnedMove)
            {
            case MOVE_NONE:
                // No move is learned.
                evolutionSpecies = GetEvolutionTargetSpecies(gPartyMenu.pokemon, EVO_MODE_NORMAL, ITEM_NONE);
                if (evolutionSpecies != SPECIES_NONE)
                {
                    gCB2_AfterEvolution = CB2_BagMenuFromStartMenu;
                    BeginEvolutionScene(gPartyMenu.pokemon, evolutionSpecies, TRUE, gPartyMenu.primarySelectedMonIndex);
                    DestroyTask(taskId);
                }
                else
                {
                    sub_8070D90(taskId);
                }
                break;
            case MON_HAS_MAX_MOVES:
                // Mon already knows 4 moves.
                GetMonNickname(gPartyMenu.pokemon, gStringVar1);
                StringCopy(gStringVar2, gMoveNames[gMoveToLearn]);

                StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
                DisplayPartyMenuMessage(gStringVar4, TRUE);

                gPartyMenu.unk8 = gMoveToLearn;
                gTasks[taskId].func = Task_ReplaceMoveYesNo;
                break;
            case MON_ALREADY_KNOWS_MOVE:
                // Move was already known by the mon.
                gTasks[taskId].func = Task_TryLearningNextMove;
                break;
            default:
                // Mon automatically learned a move because it knew less than four moves.
                GetMonNickname(gPartyMenu.pokemon, gStringVar1);
                StringCopy(gStringVar2, gMoveNames[learnedMove]);

                StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
                DisplayPartyMenuMessage(gStringVar4, TRUE);

                gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
                break;
            }
        }
    }
}

void Task_TryLearningNextMove(u8 taskId)
{
    u16 learnedMove;
    u16 evolutionSpecies;

    learnedMove = MonTryLearningNewMove(gPartyMenu.pokemon, FALSE);
    switch (learnedMove)
    {
    case MOVE_NONE:
        // No move is learned.
        evolutionSpecies = GetEvolutionTargetSpecies(gPartyMenu.pokemon, EVO_MODE_NORMAL, ITEM_NONE);
        if (evolutionSpecies != SPECIES_NONE)
        {
            gCB2_AfterEvolution = CB2_BagMenuFromStartMenu;
            BeginEvolutionScene(gPartyMenu.pokemon, evolutionSpecies, TRUE, gPartyMenu.primarySelectedMonIndex);
            DestroyTask(taskId);
        }
        else
        {
            sub_8070D90(taskId);
        }
        break;
    case MON_HAS_MAX_MOVES:
        // Mon already knows 4 moves.
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gMoveToLearn]);

        StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
        DisplayPartyMenuMessage(gStringVar4, TRUE);

        gPartyMenu.unk8 = gMoveToLearn;
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
        break;
    case MON_ALREADY_KNOWS_MOVE:
        // Move was already known by the mon. Go on the the next move to be learned.
        Task_TryLearningNextMove(taskId);
        break;
    default:
        // Mon automatically learned a move because it knew less than four moves.
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[learnedMove]);

        StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
        DisplayPartyMenuMessage(gStringVar4, TRUE);

        gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
        break;
    }
}

static void sub_8070D90(u8 taskId)
{
    gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
    DestroyTask(taskId);
}

void ItemUseCB_EvolutionStone(u8 taskId, u16 evolutionStoneItem, TaskFunc c)
{
    PlaySE(SE_SELECT);

    gTasks[taskId].func = TaskDummy;
    sub_806E8D0(taskId, evolutionStoneItem, c);

    gCB2_AfterEvolution = CB2_BagMenuFromStartMenu;

    if (ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, evolutionStoneItem, 0))
    {
        gUnknown_0202E8F4 = 0;
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);

        CreateTask(sub_806FB0C, 5);
    }
    else
    {
        RemoveBagItem(evolutionStoneItem, 1);
    }
}

u8 GetItemEffectType(u16 item)
{
    const u8 *itemEffect;
    u32 statusCure;

#ifdef UBFIX
    // Enforces that the item ID is within the bounds of gItemEffectTable.
    // In the retail ROM, the otherwise situation will never arise.
    // Nevertheless, GameFreak added this sanity check in FireRed.
    if (!ITEM_HAS_EFFECT(item))
        return ITEM_EFFECT_NONE;
#endif

    // Read the item's effect properties.
    if (item == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[item - ITEM_POTION];

    if ((itemEffect[0] & (ITEM0_DIRE_HIT | ITEM0_X_ATTACK)) || itemEffect[1] || itemEffect[2] || (itemEffect[3] & ITEM3_GUARD_SPEC))
        return ITEM_EFFECT_X_ITEM;
    else if (itemEffect[0] & ITEM0_SACRED_ASH)
        return ITEM_EFFECT_SACRED_ASH;
    else if (itemEffect[3] & ITEM3_LEVEL_UP)
        return ITEM_EFFECT_RAISE_LEVEL;

    statusCure = itemEffect[3] & ITEM3_STATUS_ALL;
    if (statusCure || (itemEffect[0] >> 7))
    {
        if (statusCure == ITEM3_SLEEP)
            return ITEM_EFFECT_CURE_SLEEP;
        else if (statusCure == ITEM3_POISON)
            return ITEM_EFFECT_CURE_POISON;
        else if (statusCure == ITEM3_BURN)
            return ITEM_EFFECT_CURE_BURN;
        else if (statusCure == ITEM3_FREEZE)
            return ITEM_EFFECT_CURE_FREEZE;
        else if (statusCure == ITEM3_PARALYSIS)
            return ITEM_EFFECT_CURE_PARALYSIS;
        else if (statusCure == ITEM3_CONFUSION)
            return ITEM_EFFECT_CURE_CONFUSION;
        else if (itemEffect[0] >> 7 && !statusCure)
            return ITEM_EFFECT_CURE_INFATUATION;
        else
            return ITEM_EFFECT_CURE_ALL_STATUS;
    }

    if (itemEffect[4] & (ITEM4_REVIVE | ITEM4_HEAL_HP))
        return ITEM_EFFECT_HEAL_HP;
    else if (itemEffect[4] & ITEM4_EV_ATK)
        return ITEM_EFFECT_ATK_EV;
    else if (itemEffect[4] & ITEM4_EV_HP)
        return ITEM_EFFECT_HP_EV;
    else if (itemEffect[5] & ITEM5_EV_SPATK)
        return ITEM_EFFECT_SPATK_EV;
    else if (itemEffect[5] & ITEM5_EV_SPDEF)
        return ITEM_EFFECT_SPDEF_EV;
    else if (itemEffect[5] & ITEM5_EV_SPEED)
        return ITEM_EFFECT_SPEED_EV;
    else if (itemEffect[5] & ITEM5_EV_DEF)
        return ITEM_EFFECT_DEF_EV;
    else if (itemEffect[4] & ITEM4_EVO_STONE)
        return ITEM_EFFECT_EVO_STONE;
    else if (itemEffect[4] & ITEM4_PP_UP)
        return ITEM_EFFECT_PP_UP;
    else if (itemEffect[5] & ITEM5_PP_MAX)
        return ITEM_EFFECT_PP_MAX;
    else if (itemEffect[4] & (ITEM4_HEAL_PP | ITEM4_HEAL_PP_ONE))
        return ITEM_EFFECT_HEAL_PP;
    else
        return ITEM_EFFECT_NONE;
}

// Maybe this goes in start_menu.c
#if !DEBUG
void SetDexPokemonPokenavFlags(void)
{
    FlagSet(FLAG_SYS_POKEDEX_GET);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_SYS_POKENAV_GET);
}
#endif
