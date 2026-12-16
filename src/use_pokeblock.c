//

// Modified by Dizzy Egg on 8/15/17.
//

#include "global.h"
#include "constants/rgb.h"
#include "item_menu.h"
#include "main.h"
#include "overworld.h"
#include "string_util.h"
#include "strings.h"
#include "sprite.h"
#include "pokemon.h"
#include "pokenav.h"
#include "menu_specialized.h"
#include "constants/berry.h"
#include "graphics.h"
#include "scanline_effect.h"
#include "palette.h"
#include "text.h"
#include "menu.h"
#include "sound.h"
#include "constants/songs.h"
#include "pokeblock.h"
#define TAG_UP_DOWN 0

#ifdef ENGLISH
const u16 gUsePokeblockUpDown_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/updown.png", ".gbapal");
const u8 gUsePokeblockUpDown_Gfx[] = INCGFX_U8("graphics/pokeblock/use_screen/updown.png", ".4bpp");
#endif

static const u32 sConditionToMonData[CONDITION_COUNT] =
{
    [CONDITION_COOL]   = MON_DATA_COOL,
    [CONDITION_TOUGH]  = MON_DATA_TOUGH,
    [CONDITION_SMART]  = MON_DATA_SMART,
    [CONDITION_CUTE]   = MON_DATA_CUTE,
    [CONDITION_BEAUTY] = MON_DATA_BEAUTY
};

static const u8 sConditionToFlavor[CONDITION_COUNT] =
{
    [CONDITION_COOL]   = FLAVOR_SPICY,
    [CONDITION_TOUGH]  = FLAVOR_SOUR,
    [CONDITION_SMART]  = FLAVOR_BITTER,
    [CONDITION_CUTE]   = FLAVOR_SWEET,
    [CONDITION_BEAUTY] = FLAVOR_DRY
};

static const u8 *const sConditionNames[CONDITION_COUNT] =
{
    [CONDITION_COOL]   = gText_Coolness,
    [CONDITION_TOUGH]  = gText_Toughness,
    [CONDITION_SMART]  = gText_Smartness,
    [CONDITION_CUTE]   = gText_Cuteness,
    [CONDITION_BEAUTY] = gText_Beauty3
};

static const struct SpriteSheet sSpriteSheet_UpDown = {
    gUsePokeblockUpDown_Gfx,
    sizeof gUsePokeblockUpDown_Gfx,
    TAG_UP_DOWN
};

static const struct SpritePalette sSpritePalette_UpDown = {
    gUsePokeblockUpDown_Pal,
    TAG_UP_DOWN
};

static const s16 sUpDownCoordsOnGraph[CONDITION_COUNT][2] =
{
    [CONDITION_COOL]   = {156, 30},
    [CONDITION_TOUGH]  = {117, 53},
    [CONDITION_SMART]  = {117, 112},
    [CONDITION_CUTE]   = {197, 112},
    [CONDITION_BEAUTY] = {197, 53}
};

static const struct OamData sOam_UpDown = {
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 1
};

static const union AnimCmd sAnim_Up[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Down[] = {
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_UpDown[] = {
    sAnim_Up,
    sAnim_Down
};

static const struct SpriteTemplate sSpriteTemplate_UpDown =
{
    .tileTag = TAG_UP_DOWN,
    .paletteTag = TAG_UP_DOWN,
    .oam = &sOam_UpDown,
    .anims = sAnims_UpDown,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static EWRAM_DATA struct UsePokeblockSession *sInfo = NULL;
static EWRAM_DATA MainCallback sExitCallback = NULL;
static EWRAM_DATA struct Pokeblock *sPokeblock = NULL;
EWRAM_DATA u8 gPokeblockMonId = 0;
EWRAM_DATA s16 gPokeblockGain = 0;


static void SetUsePokeblockCallback(void (*const func)(void));
static void CB2_ReturnToUsePokeblockMenu(void);
static void CB2_ShowUsePokeblockMenuForResults(void);
static void CB2_UsePokeblockMenu(void);
static void VBlankCB_UsePokeblockMenu(void);
static void LoadUsePokeblockMenu(void);
static void LoadUsePokeblockMenuImmediately(void);
static void ShowUsePokeblockMenu(void);
static void UsePokeblockMenu(void);
static void ShowUsePokeblockMenuForResults(void);
static void CloseUsePokeblockMenu(void);
static u8 GetSelectionIdFromPartyId(u8 partyId);
static void AskUsePokeblock(void);
static s8 HandleAskUsePokeblockInput(void);
static bool8 IsSheenMaxed(void);
static void PrintWontEatAnymore(void);
static void FeedPokeblockToMon(void);
static void EraseMenuWindow(void);
static u8 GetPartyIdFromSelectionId(u8 selectionId);
static void ShowPokeblockResults(void);
static void CalculateConditionEnhancements(void);
static void LoadAndCreateUpDownSprites(void);
static void PrintFirstEnhancement(void);
static bool8 TryPrintNextEnhancement(void);
static void BufferEnhancedText(u8 *dest, u8 condition, s16 enhancement);
static void PrintMenuWindowText(const u8 *message);
static void CalculatePokeblockEffectiveness(struct Pokeblock *pokeblock, struct Pokemon *mon);
static void SpriteCB_UpDown(struct Sprite *sprite);

void ChooseMonToGivePokeblock(struct Pokeblock *pokeblock, void (*callback)(void))
{
    sInfo = &gPokenavState->info;
    sInfo->pokeblock = pokeblock;
    sInfo->exitCallback = callback;
    gPokenavState->unkD162 = 2;
    SetUsePokeblockCallback(LoadUsePokeblockMenu);
    SetMainCallback2(CB2_UsePokeblockMenu);
}

static void CB2_ReturnAndChooseMonToGivePokeblock(void)
{
    sInfo->pokeblock = sPokeblock;
    sInfo->exitCallback = sExitCallback;
    gPokeblockMonId = GetSelectionIdFromPartyId(gPokeblockMonId);
    sInfo->monInTopHalf = (gPokeblockMonId <= PARTY_SIZE / 2) ? FALSE : TRUE;
    gPokenavState->unkD162 = 2;
    SetUsePokeblockCallback(LoadUsePokeblockMenu);
    SetMainCallback2(CB2_ReturnToUsePokeblockMenu);
}

static void CB2_ReturnToUsePokeblockMenu(void)
{
    sInfo->callback();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    if (sInfo->callback == ShowUsePokeblockMenu)
    {
        REG_DISPCNT = 0;
        sInfo->mainState = 0;
        SetMainCallback2(CB2_ShowUsePokeblockMenuForResults);
    }
}

static void CB2_ShowUsePokeblockMenuForResults(void)
{
    ShowUsePokeblockMenuForResults();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_UsePokeblockMenu(void)
{
    sInfo->callback();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_UsePokeblockMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ConditionGraph_DrawAtYOffset(6);
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void SetUsePokeblockCallback(void (*const func)(void))
{
    sInfo->callback = func;
    sInfo->mainState = 0;
}

static void LoadUsePokeblockMenu(void)
{
    bool32 isLinkActive;
    switch (sInfo->mainState)
    {
        case 0:
            isLinkActive = IsOverworldLinkActive();
            gPokenavState->isLinkActive = isLinkActive;
            if ((bool8)isLinkActive == FALSE)
            {
                sInfo->isMenuLoaded = 0;
                SetUsePokeblockCallback(LoadUsePokeblockMenuImmediately);
                sInfo->mainState++;
            }
            break;
        case 1:
            ResetSpriteData();
            FreeAllSpritePalettes();
            sInfo->mainState++;
            break;
        case 2:
            SetVBlankCallback(NULL);
            sInfo->mainState++;
            break;
        case 3:
            Text_LoadWindowTemplate(&gPokenavConditionWindowTemplate);
            sInfo->mainState++;
            break;
        case 4:
            MultistepInitMenuWindowBegin(&gPokenavConditionWindowTemplate);
            sInfo->mainState++;
            break;
        case 5:
            if (MultistepInitMenuWindowContinue())
            {
                sInfo->mainState++;
            }
            break;
        case 6:
            gPokenavState->inSearchMode = 0;
            gPokenavState->loadNewSelection = NULL;
            gPokenavState->menuHeaderYOffset = 0x20;
            sInfo->mainState++;
            break;
        case 7:
            InitPokenavMenuHeaderGfx();
            sInfo->mainState++;
            // fallthrough
        case 8:
            if (!LoadPokenavMenuHeaderGfxStep())
            {
                sInfo->mainState++;
            }
            break;
        case 9:
            BeginPokenavLeftHeaderLoad(POKENAV_GFX_CONDITION_MENU);
            sInfo->mainState++;
            // fallthrough
        case 10:
            if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_CONDITION_MENU))
            {
                sInfo->mainState++;
            }
            break;
        case 11:
            gKeyRepeatStartDelay = 20;
            gPokenavState->playerPartyCount = CalculatePlayerPartyCount();
            gPokenavState->graph.needsDraw = 0;
            gPokenavState->portraitSprite = NULL;
            InitPartyConditionListParameters();
            gPokenavState->setupStep = 0;
            sInfo->mainState++;
            break;
        case 12:
            if (!LoadUsePokeblockMenuGfx())
            {
                REG_BG2VOFS = 6;
                REG_BG3VOFS = 6;
                sInfo->mainState++;
            }
            break;
        case 13:
            CreateOrUpdatePokenavPortraitSprite(0);
            gPokenavState->portraitSprite->y2 = 0xffd8;
            sInfo->mainState++;
            break;
        case 14:
            if (!MoveConditionMonOnscreen())
            {
                sInfo->mainState++;
            }
            break;
        case 15:
            CreateConditionPartyPokeballIndicators();
            sInfo->mainState++;
            break;
        case 16:
            DmaClear32(3, BG_SCREEN_ADDR(31), BG_SCREEN_SIZE);
            REG_BG1VOFS = 0;
            REG_BG1HOFS = 0;
            REG_BG1CNT = BGCNT_SCREENBASE(31);
            sInfo->mainState++;
            break;
        case 17:
            CalcPokeblockConditionGraphPositions(gPokenavState->graph.conditions[0], gPokenavState->graph.savedPositions[0]);
            ConditionGraph_InitResetScanline();
            sInfo->mainState++;
            break;
        case 18:
            if (!ConditionGraph_ResetScanline())
            {
                sInfo->mainState++;
            }
            break;
        case 19:
            ConditionGraph_Update(gPokenavState->graph.savedPositions[0]);
            sInfo->mainState++;
            break;
        case 20:
            PrintPokeblockMonNature();
            sInfo->mainState++;
            break;
        case 21:
            REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
            REG_WIN1H = WIN_RANGE(0, 155);
            REG_WIN0V = WIN_RANGE(50, 115);
            REG_WIN1V = WIN_RANGE(50, 115);
            REG_WININ = WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR | WININ_WIN1_BG_ALL | WININ_WIN1_OBJ | WININ_WIN1_CLR;
            REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ;
            REG_BG0VOFS = 0x28;
            REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
            // fallthrough
        case 22:
            sInfo->isMenuLoaded = 1;
            SetUsePokeblockCallback(ShowUsePokeblockMenu);
            break;
    }
}

static void LoadUsePokeblockMenuImmediately(void)
{
    while (!sInfo->isMenuLoaded)
    {
        LoadUsePokeblockMenu();
    }
}

static void ShowUsePokeblockMenu(void)
{
    switch (sInfo->mainState)
    {
        case 0:
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            SetVBlankCallback(VBlankCB_UsePokeblockMenu);
            sInfo->mainState++;
            break;
        case 1:
            if (!gPaletteFade.active)
            {
                LoadConditionSparkles();
                CreateConditionSparkleSprites();
                SetUsePokeblockCallback(UsePokeblockMenu);
            }
            break;
    }
}

enum {
    STATE_HANDLE_INPUT,
    STATE_UPDATE_SELECTION,
    STATE_2,
    STATE_CLOSE,
    STATE_4, // unused state
    STATE_CONFIRM_SELECTION,
    STATE_HANDLE_CONFIRMATION,
    STATE_WAIT_MSG,
};

static void UsePokeblockMenu(void)
{
    switch (sInfo->mainState)
    {
        case STATE_HANDLE_INPUT:
            if (JOY_HELD(DPAD_UP))
            {
                PlaySE(SE_SELECT);
                UpdateSelection(TRUE);
                DestroyConditionSparkleSprites();
                sInfo->mainState = STATE_UPDATE_SELECTION;
            }
            else if (JOY_HELD(DPAD_DOWN))
            {
                PlaySE(SE_SELECT);
                UpdateSelection(FALSE);
                DestroyConditionSparkleSprites();
                sInfo->mainState = STATE_UPDATE_SELECTION;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                sInfo->mainState = STATE_CLOSE;
            }
            else if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                if (gPokenavState->currIndex == gPokenavState->conditionListCount - 1)
                {
                    sInfo->mainState = STATE_CLOSE;
                }
                else
                {
                    sInfo->mainState = STATE_CONFIRM_SELECTION;
                }
            }
            break;
        case STATE_UPDATE_SELECTION:
            if (!UpdateConditionGraphMonScroll())
            {
                sInfo->mainState++;
            }
            break;
        case STATE_2:
            if (!Overworld_IsRecvQueueAtMax())
            {
                PrintPokeblockMonNature();
                CreateConditionSparkleSprites();
                sInfo->mainState = STATE_HANDLE_INPUT;
            }
            break;
        case STATE_CLOSE:
            SetUsePokeblockCallback(CloseUsePokeblockMenu);
            break;
        case STATE_4:
            break;
        case STATE_CONFIRM_SELECTION:
            AskUsePokeblock();
            sInfo->mainState++;
            break;
        case STATE_HANDLE_CONFIRMATION:
            switch (HandleAskUsePokeblockInput())
            {
                case 1:
                case MENU_B_PRESSED:
                    sInfo->mainState = STATE_HANDLE_INPUT;
                    break;
                case 0:
                    if (IsSheenMaxed())
                    {
                        PrintWontEatAnymore();
                        sInfo->mainState = STATE_WAIT_MSG;
                    }
                    else
                    {
                        SetUsePokeblockCallback(FeedPokeblockToMon);
                    }
                    break;
            }
            break;
        case STATE_WAIT_MSG:
            if (JOY_NEW(A_BUTTON | B_BUTTON))
            {
                EraseMenuWindow();
                sInfo->mainState = STATE_HANDLE_INPUT;
            }
            break;
    }
}

static void FeedPokeblockToMon(void)
{
    switch (sInfo->mainState)
    {
        case 0:
            gPokeblockMonId = GetPartyIdFromSelectionId(gPokenavState->currIndex);
            sExitCallback = sInfo->exitCallback;
            sPokeblock = sInfo->pokeblock;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sInfo->mainState++;
            break;
        case 1:
            if (!gPaletteFade.active)
            {
                gMain.savedCallback = CB2_ReturnAndChooseMonToGivePokeblock;
                SetMainCallback2(PreparePokeblockFeedScene);
            }
            break;
    }
}

static void ShowUsePokeblockMenuForResults(void)
{
    switch (sInfo->mainState)
    {
        case 0:
            if (gPokenavState->currIndex != gPokeblockMonId)
            {
                UpdateSelection(sInfo->monInTopHalf);
                sInfo->mainState++;
            }
            else
            {
                sInfo->mainState = 3;
            }
            break;
        case 1:
            if (!UpdateConditionGraphMonScroll())
            {
                sInfo->mainState++;
            }
            break;
        case 2:
            if (!Overworld_IsRecvQueueAtMax())
            {
                PrintPokeblockMonNature();
                sInfo->mainState = 0;
            }
            break;
        case 3:
            BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
            sInfo->mainState++;
            break;
        case 4:
            REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
            sInfo->mainState++;
            break;
        case 5:
            SetVBlankCallback(VBlankCB_UsePokeblockMenu);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            sInfo->mainState++;
            break;
        case 6:
            if (!gPaletteFade.active)
            {
                LoadConditionSparkles();
                CreateConditionSparkleSprites();
                SetUsePokeblockCallback(ShowPokeblockResults);
                SetMainCallback2(CB2_UsePokeblockMenu);
            }
            break;
    }
}

static void ShowPokeblockResults(void)
{
    switch (sInfo->mainState)
    {
        case 0:
            sInfo->mon = gPlayerParty;
            sInfo->mon += gPokenavState->monData[gPokenavState->currIndex].monId;
            DestroyConditionSparkleSprites();
            sInfo->mainState++;
            break;
        case 1:
            if (JOY_NEW(A_BUTTON | B_BUTTON))
                sInfo->mainState++;
            break;
        case 2:
            CalculateConditionEnhancements();
            CalcPokeblockConditionGraphPositions(sInfo->conditionsAfterBlock, gPokenavState->graph.savedPositions[CONDITION_GRAPH_LOAD_MAX - 1]);
            StartPokeblockConditionGraphReset(gPokenavState->graph.savedPositions[gPokenavState->loadId], gPokenavState->graph.savedPositions[CONDITION_GRAPH_LOAD_MAX - 1]);
            LoadAndCreateUpDownSprites();
            sInfo->mainState++;
            break;
        case 3:
            if (!UpdatePokeblockConditionGraphReset())
            {
                CalculateNumAdditionalSparkles(GetPartyIdFromSelectionId(gPokenavState->currIndex));
                CreateConditionSparkleSprites();
                sInfo->timer = 0;
                sInfo->mainState++;
            }
            break;
        case 4:
            if ((++sInfo->timer) > 16)
            {
                PrintFirstEnhancement();
                sInfo->mainState++;
            }
            break;
        case 5:
            if (JOY_NEW(A_BUTTON | B_BUTTON) && !TryPrintNextEnhancement())
            {
                TryClearPokeblock((u8)gSpecialVar_ItemId);
                SetUsePokeblockCallback(CloseUsePokeblockMenu);
            }
            break;
    }
}

static void CloseUsePokeblockMenu(void)
{
    switch (sInfo->mainState)
    {
        case 0:
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sInfo->mainState++;
            break;
        case 1:
            if (!gPaletteFade.active)
            {
                sInfo->mainState = 2;
            }
            break;
        case 2:
            StopConditionGraphScanlineEffect();
            sInfo->mainState++;
            break;
        case 3:
            SetMainCallback2(sInfo->exitCallback);
            break;
    }
}

static void AskUsePokeblock(void)
{
    GetMonData(&gPlayerParty[GetPartyIdFromSelectionId(gPokenavState->currIndex)], MON_DATA_NICKNAME, sInfo->stringBuffer);
    StringGet_Nickname(sInfo->stringBuffer);
    StringAppend(sInfo->stringBuffer, gText_GetsAPokeBlockQuestion);
    BasicInitMenuWindow(&gMenuWindowTemplateBg0);
    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(sInfo->stringBuffer, 1, 17);
    DisplayYesNoMenu(23, 10, 1);
    Menu_MoveCursor(0);
}

static s8 HandleAskUsePokeblockInput(void)
{
    s8 menuItem = Menu_ProcessInputNoWrap();
    if ((u8)(menuItem + 1) < 3)
    {
        Menu_EraseScreen();
        BasicInitMenuWindow(&gPokenavConditionWindowTemplate);
    }
    return menuItem;
}

static void PrintFirstEnhancement(void)
{
    BasicInitMenuWindow(&gMenuWindowTemplateBg0);
    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    for (sInfo->condition = 0; sInfo->condition < CONDITION_COUNT; sInfo->condition++)
    {
        if (sInfo->enhancements[sInfo->condition] != 0)
            break;
    }
    if (sInfo->condition < CONDITION_COUNT)
    {
        BufferEnhancedText(sInfo->stringBuffer, sInfo->condition, sInfo->enhancements[sInfo->condition]);
    }
    else
    {
        BufferEnhancedText(sInfo->stringBuffer, sInfo->condition, 0);
    }
    PrintMenuWindowText(sInfo->stringBuffer);
}

static bool8 TryPrintNextEnhancement(void)
{
    while (1)
    {
        sInfo->condition++;
        if (sInfo->condition < CONDITION_COUNT)
        {
            if (sInfo->enhancements[sInfo->condition] != 0)
                break;
        }
        else
        {
            sInfo->condition = CONDITION_COUNT;
            return FALSE;
        }
    }
    BufferEnhancedText(sInfo->stringBuffer, sInfo->condition, sInfo->enhancements[sInfo->condition]);
    PrintMenuWindowText(sInfo->stringBuffer);
    return TRUE;
}

static void PrintWontEatAnymore(void)
{
    BasicInitMenuWindow(&gMenuWindowTemplateBg0);
    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(gText_WontEatAnymore, 1, 17);
}

static void EraseMenuWindow(void)
{
    Menu_EraseScreen();
    BasicInitMenuWindow(&gPokenavConditionWindowTemplate);
}

static void PrintMenuWindowText(const u8 *message)
{
    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(message, 1, 17);
}

static void BufferEnhancedText(u8 *dest, u8 condition, s16 enhancement)
{
    switch (enhancement)
    {
    case 1 ... 32767: // if > 0
        enhancement = 0;
        // fallthrough
    case -32768 ... -1: // if < 0
        if (enhancement)
            dest[(u16)enhancement] += 0; // something you can't imagine
        StringCopy(dest, sConditionNames[condition]);
        StringAppend(dest, gText_WasEnhanced);
        break;
    case 0:
        StringCopy(dest, gText_NothingChanged);
        break;
    }
}

static void GetMonConditions(struct Pokemon *mon, u8 *data)
{
    u16 i;
    for (i=0; i<CONDITION_COUNT; i++)
    {
        data[i] = GetMonData(mon, sConditionToMonData[i]);
    }
}

static void AddPokeblockToConditions(struct Pokeblock *pokeblock, struct Pokemon *mon)
{
    u16 i;
    s16 stat;
    u8 data;

    if (GetMonData(mon, MON_DATA_SHEEN) != MAX_SHEEN)
    {
        CalculatePokeblockEffectiveness(pokeblock, mon);
        for (i = 0; i < CONDITION_COUNT; i++)
        {
            data = GetMonData(mon, sConditionToMonData[i]);
            stat = data +  sInfo->pokeblockStatBoosts[i];
            if (stat < 0)
                stat = 0;
            if (stat > MAX_CONDITION)
                stat = MAX_CONDITION;
            data = stat;
            SetMonData(mon, sConditionToMonData[i], &data);
        }

        stat = (u8)(GetMonData(mon, MON_DATA_SHEEN)) + pokeblock->feel;
        if (stat > MAX_SHEEN)
            stat = MAX_SHEEN;

        data = stat;
        SetMonData(mon, MON_DATA_SHEEN, &data);
    }
}

static void CalculateConditionEnhancements(void)
{
    u16 i;
    struct Pokemon *mon = gPlayerParty;
    mon += gPokenavState->monData[gPokenavState->currIndex].monId;
    GetMonConditions(mon, sInfo->conditionsBeforeBlock);
    AddPokeblockToConditions(sInfo->pokeblock, mon);
    GetMonConditions(mon, sInfo->conditionsAfterBlock);
    for (i=0; i<CONDITION_COUNT; i++)
    {
        sInfo->enhancements[i] = sInfo->conditionsAfterBlock[i] - sInfo->conditionsBeforeBlock[i];
    }
}

static void CalculatePokeblockEffectiveness(struct Pokeblock *pokeblock, struct Pokemon *mon)
{
    s8 i, direction, flavor;

    sInfo->pokeblockStatBoosts[CONDITION_COOL] = pokeblock->spicy;
    sInfo->pokeblockStatBoosts[CONDITION_TOUGH] = pokeblock->sour;
    sInfo->pokeblockStatBoosts[CONDITION_SMART] = pokeblock->bitter;
    sInfo->pokeblockStatBoosts[CONDITION_CUTE] = pokeblock->sweet;
    sInfo->pokeblockStatBoosts[CONDITION_BEAUTY] = pokeblock->dry;

    if (gPokeblockGain > 0)
        direction = 1;
    else if (gPokeblockGain < 0)
        direction = -1;
    else
        return;

    for (i = 0; i < CONDITION_COUNT; i++)
    {
        s16 amount = sInfo->pokeblockStatBoosts[i];
        s8 boost = amount / 10;

        if (amount % 10 >= 5) // round to the nearest
            boost++;

        flavor = GetMonFlavorRelation(mon, sConditionToFlavor[i]);
        if (flavor == direction)
            sInfo->pokeblockStatBoosts[i] += boost * flavor;
    }
}

static bool8 IsSheenMaxed(void)
{
    struct Pokemon *pokemon = gPlayerParty;
    pokemon += gPokenavState->monData[gPokenavState->currIndex].monId;
    if (GetMonData(pokemon, MON_DATA_SHEEN) == MAX_SHEEN)
        return TRUE;
    return FALSE;
}

static u8 GetPartyIdFromSelectionId(u8 selectionId)
{
    u8 i;
    for (i=0; i<PARTY_SIZE; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            if (selectionId == 0)
                return i;
            selectionId--;
        }
    }
    return 0;
}

static u8 GetSelectionIdFromPartyId(u8 partyId)
{
    u8 i, numEggs;
    for (i = 0, numEggs = 0; i < partyId; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            numEggs++;
    }

    return partyId - numEggs;
}

u8 GetPartyIdFromSelectionId_(u8 selectionId)
{
    return GetPartyIdFromSelectionId(selectionId);
}

static void LoadAndCreateUpDownSprites(void)
{
    u16 i;
    LoadSpriteSheet(&sSpriteSheet_UpDown);
    LoadSpritePalette(&sSpritePalette_UpDown);
    sInfo->numEnhancements = 0;
    for (i=0; i<CONDITION_COUNT; i++)
    {
        if (sInfo->enhancements[i] != 0)
        {
            u8 spriteId = CreateSprite(&sSpriteTemplate_UpDown, sUpDownCoordsOnGraph[i][0], sUpDownCoordsOnGraph[i][1], 0);
            if (spriteId != MAX_SPRITES)
            {
                if (sInfo->enhancements[i] != 0)
                {
                    gSprites[spriteId].callback = SpriteCB_UpDown;
                }
                sInfo->numEnhancements++;
            }
        }
    }
}

#define tTimer data[0]

static void SpriteCB_UpDown(struct Sprite *sprite)
{
    if (sprite->tTimer < 6)
        sprite->y2 -= 2;
    else if (sprite->tTimer < 12)
        sprite->y2 += 2;

    if (++sprite->tTimer > 60)
    {
        DestroySprite(sprite);
        sInfo->numEnhancements--;
    }
}

#undef tTimer
