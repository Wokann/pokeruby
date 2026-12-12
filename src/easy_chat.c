#include "global.h"
#include "constants/rgb.h"
#include "constants/easy_chat.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "dewford_trend.h"
#include "easy_chat.h"
#include "event_data.h"
#include "ewram.h"
#include "graphics.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "scanline_effect.h"
extern const struct WindowTemplate gEasyChatInputSelectWindowTemplate;
extern const struct WindowTemplate gEasyChatMessageWindowTemplate;

const u16 gMysteryEventPhrase[] = {EC_WORD_MYSTERY, EC_WORD_EVENT, EC_WORD_IS, EC_WORD_EXCITING};

static const u16 sBerryMasterWifePhrases[][2] =
{
#if ENGLISH
    {EC_WORD_GREAT, EC_WORD_BATTLE},
    {EC_WORD_CHALLENGE, EC_WORD_CONTEST},
    {EC_WORD_OVERWHELMING, EC_POKEMON(LATIAS)},
    {EC_WORD_COOL, EC_POKEMON(LATIOS)},
    {EC_WORD_SUPER, EC_WORD_HUSTLE},
#else
    {EC_WORD_GREAT, EC_WORD_FIGHT},
    {EC_WORD_CONTEST, EC_WORD_CHALLENGE},
    {EC_POKEMON(LATIAS), EC_WORD_OVERWHELMING},
    {EC_POKEMON(LATIOS), EC_WORD_COOL},
    {EC_WORD_SUPER, EC_EMPTY_WORD},
#endif
};

// const pointer to gEasyChatStruct-> easy_chat might be two separate files.
struct Shared1000 *const gEasyChatStruct = (struct Shared1000 *)(gSharedMem + 0x1000);

const struct ScanlineEffectParams gUnknown_083DB698 =
{
    &REG_BG3VOFS,
    SCANLINE_EFFECT_DMACNT_16BIT,
    1
};

const u8 gUnknown_083DB6A4[] = {4, 0, 0, 0, 1, 5, 0, 2, 2, 3, 2, 2, 2, 3};

// choose by alphabet keyboard
const u8 gUnknown_083DB6B2[][16] =
{
    _("ABCDEF "),
    _("GHIJKL"),
    _("MNOPQRS"),
    _("TUVWXYZ"),
};

struct EasyChatPrompt
{
    const u8 *text1;
    const u8 *text2;
    bool8 unk8;
};

const struct EasyChatPrompt gUnknown_083DB6F4[] =
{
    {OtherText_MakeProfilePage1, OtherText_MakeProfilePage2, TRUE},
    {gText_CombineSixWordsOrPhrases, OtherText_MakeMessagePage2, TRUE},
    {gText_CombineNineWordsOrPhrases, gText_AndMakeAMessage2, TRUE},
    {gText_FindWordsThatDescribeYour, gText_FeelingsRightNow, TRUE},
    {gText_ChangeJustOneWordOrPhrase, gText_AndImproveTheBardsSong, TRUE},
    {gText_CombineTwoWordsOrPhrases, gText_AndMakeATrendySaying, TRUE},
    {gText_YourProfile, gText_IsAsShownOkay, FALSE},
    {gText_YourFeelingAtTheBattlesStart, gText_IsAsShownOkay, TRUE},
    {gText_WhatYouSayIfYouWin, gText_IsAsShownOkay, TRUE},
    {gText_WhatYouSayIfYouLose, gText_IsAsShownOkay, TRUE},
    {gText_TheMailMessage, gText_IsAsShownOkay, TRUE},
    {gText_TheMailSalutation, gText_IsAsShownOkay, TRUE},
    {gText_TheBardsSong2, gText_IsAsShownOkay, FALSE},
    {gText_TheAnswer, gText_IsAsShownOkay, FALSE},
    {gText_TheTrendySaying, gText_IsAsShownOkay, TRUE},
    {gText_CombineTwoWordsOrPhrases2, OtherText_HipsterPage2, TRUE},
    {gText_WithFourPhrases, gText_AndMakeAMessage2, TRUE},
};

const u8 gUnknown_083DB7C0[][2] =
{
    { 0,  6},
    { 1,  7},
    { 1,  8},
    { 1,  9},
    { 2, 10},
    {16, 13},
    { 4, 12},
    { 3, 13},
    { 3, 13},
    { 5, 14},
    { 3, 13},
    { 3, 13},
    { 3, 13},
    {15, 13},
};

void InitEasyChatScreen(void);
void InitEasyChatScreenStruct(void);
void SetUnlockedEasyChatGroups(void);
void sub_80E6630(void);
void sub_80E6690(void);
void StartEasyChatFunction(void (*)(void));
void sub_80E69F8(void);
void VBlankCB_EasyChatScreen(void);
void CB2_EasyChatScreen(void);
void sub_80E6AA8(void);
void sub_80E6AC4(void);
void HandleEasyChatInput_Phrase(void);
void DoDeleteAllButton(void);
void StartConfirmExitPrompt(void);
void TryConfirmWords(void);
void OpenKeyboard(void);
void HandleEasyChatInput_Keyboard(void);
void CloseKeyboard(void);
void SwitchKeyboardMode(void);
void OpenWordSelect(void);
void HandleEasyChatInput_WordSelect(void);
void CloseWordSelect(void);
void ReturnToKeyboard(void);
void sub_80E7458(void);
void ExitEasyChatScreen(void);
void sub_80E7574(void);
bool8 sub_80E75D8(void);
bool8 MoveKeyboardCursor(void);
void ReduceToValidKeyboardColumn(void);
void SelectKeyboardGroup(void);
bool8 MoveWordSelectCursor(void);
void ReduceToValidWordSelectColumn(void);
void ResetCurrentPhrase(void);
static void SaveCurrentPhrase(void);
bool8 SelectNewWord(void);
void ResetCurrentPhraseToSaved(void);
void sub_80E7F00(u16, u16);
u8 DidPhraseChange(void);
static bool8 IsCurrentPhraseEmpty(void);
u8 sub_80E8094(void);
u8 DidPlayerInputABerryMasterWifePhrase(void);
void BufferCurrentPhraseToStringVar2(void);
void ClosePrompt(void);
void LoadEasyChatGfx(void);

void sub_80E8398();
void CreateRectangleCursorSprites(void);
void DestroyRectangleCursorSprites(void);
void sub_80E87CC();

void sub_80E88F0(void);
void sub_80E8958();

void sub_80E8BF4();
void sub_80E8CEC(void);
void UpdateModeWindowAnim(void);
void sub_80E8D8C();
void InitEasyChatBgs(void);
void PrintEasyChatStdMessage();
void PrintTitle();
void PrintCurrentPhrase(void);
void sub_80E9744(void);
void sub_80E98C4(void);
void PrintKeyboardText(void);
void sub_80E9A14(void);
void ResetLowerWindowScroll(void);
void ClearWordSelectWindow(void);
void PrintInitialWordSelectText(void);
void sub_80E9D00(void);
void sub_80E9D7C(void);
void InitLowerWindowScroll();
bool8 UpdateLowerWindowScroll(void);
void sub_80E9E98(void);
u8 sub_80E9EA8(void);
u8 sub_80E9F50(void);
u8 sub_80E9FD4(void);
u8 sub_80EA014(void);
u8 sub_80EA050(void);
u8 sub_80EA0E4(void);
u8 sub_80EA184(void);
void sub_80EAC5C(void);
void sub_80EAD08(void);
void SetUnlockedWordsByAlphabet(void);
void LoadEasyChatStrings(void);
void SetSelectedWordGroup(void);
u8 *CopyEasyChatWordPadded(u8 *, u16, u16);
bool8 CanPhraseFitInXRowsYCols(u16 *, u16, u16, u16);

void ShowEasyChatScreen(void)
{
    u8 displayedPersonType = EASY_CHAT_PERSON_DISPLAY_NONE;
    u16 *words;

    switch (gSpecialVar_0x8004)
    {
    case EASY_CHAT_TYPE_PROFILE:
        words = gSaveBlock1.easyChats.easyChatProfile;
        break;
    case EASY_CHAT_TYPE_BATTLE_START:
        words = gSaveBlock1.easyChats.easyChatBattleStart;
        break;
    case EASY_CHAT_TYPE_BATTLE_WON:
        words = gSaveBlock1.easyChats.easyChatBattleWon;
        break;
    case EASY_CHAT_TYPE_BATTLE_LOST:
        words = gSaveBlock1.easyChats.easyChatBattleLost;
        break;
    case EASY_CHAT_TYPE_MAIL:
        words = gSaveBlock1.mail[gSpecialVar_0x8005].words;
        break;
    case EASY_CHAT_TYPE_BARD_SONG:
        {
            struct MauvilleManBard *bard = &gSaveBlock1.oldMan.bard;
            u16 i;
            for (i = 0; i < NUM_BARD_SONG_WORDS; i++)
                bard->newSongLyrics[i] = bard->songLyrics[i];
            words = bard->newSongLyrics;
        }
        break;
    case EASY_CHAT_TYPE_INTERVIEW:
        // TODO: Is this the right TV show?
        words = gSaveBlock1.tvShows[gSpecialVar_0x8005].fanclubLetter.words;
        displayedPersonType = gSpecialVar_0x8006;
        break;
    case EASY_CHAT_TYPE_FAN_CLUB:
        // TODO: Is this the right TV show?
        words = &gSaveBlock1.tvShows[gSpecialVar_0x8005].fanclubOpinions.words[gSpecialVar_0x8006];
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case 8:
        // TODO: Is this the right TV show?
        words = &gSaveBlock1.tvShows[gSpecialVar_0x8005].fanclubOpinions.species;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_MALE;
        break;
    case EASY_CHAT_TYPE_TRENDY_PHRASE:
        words = NULL;
        break;
    case EASY_CHAT_TYPE_GABBY_AND_TY:
        words = &gSaveBlock1.gabbyAndTyData.quote;
        *words = EC_EMPTY_WORD;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case EASY_CHAT_TYPE_CONTEST_INTERVIEW:
        // TODO: Is this the right TV show?
        words = &gSaveBlock1.tvShows[gSpecialVar_0x8005].bravoTrainer.words[gSpecialVar_0x8006];
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_MALE;
        break;
    case EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW:
        // TODO: Is this the right TV show?
        words = gSaveBlock1.tvShows[gSpecialVar_0x8005].bravoTrainerTower.words;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case EASY_CHAT_TYPE_GOOD_SAYING:
        gEasyChatStruct->unk9C7C = EC_EMPTY_WORD;
        gEasyChatStruct->unk9C7E = -1;
        words = &gEasyChatStruct->unk9C7C;
        break;
    default:
        return;
    }
    DoEasyChatScreen(gSpecialVar_0x8004, words, CB2_ReturnToFieldContinueScript, displayedPersonType);
}

void DoEasyChatScreen(u8 type, u16 *words, void (*exitCallback)(void), u8 displayedPersonType)
{
    gEasyChatStruct->exitCallback = exitCallback;
    gEasyChatStruct->savedPhrase = words;
    gEasyChatStruct->type = type;
    gEasyChatStruct->displayedPersonType = displayedPersonType;
    if (type == EASY_CHAT_TYPE_TRENDY_PHRASE)
    {
        gEasyChatStruct->savedPhrase = &gEasyChatStruct->unk9C7C;
        gEasyChatStruct->unk9C7C = gSaveBlock1.dewfordTrends[0].words[0];
        gEasyChatStruct->unk9C7E = gSaveBlock1.dewfordTrends[0].words[1];
    }
    SetMainCallback2(InitEasyChatScreen);
}

void InitEasyChatScreen(void)
{
    switch (gMain.state)
    {
    case 0:
    default:
        REG_DISPCNT = 0;
        SetVBlankCallback(NULL);
        ResetPaletteFade();
        ResetSpriteData();
        ScanlineEffect_Clear();
        ScanlineEffect_Stop();
        sub_80EAD08();
        ScanlineEffect_SetParams(gUnknown_083DB698);
        FreeSpriteTileRanges();
        FreeAllSpritePalettes();
        break;
    case 1:
        Text_LoadWindowTemplate(&gEasyChatMessageWindowTemplate);
        break;
    case 2:
        InitMenuWindow(&gEasyChatInputSelectWindowTemplate);
        InitMenuWindow(&gEasyChatMessageWindowTemplate);
        Menu_EraseScreen();
        break;
    case 3:
        InitEasyChatScreenStruct();
        break;
    case 4:
        InitEasyChatBgs();
        break;
    case 5:
        LoadEasyChatGfx();
        sub_80E8CEC();
        break;
    case 6:
        sub_80E69F8();
        StartEasyChatFunction(sub_80E6AA8);
        SetVBlankCallback(VBlankCB_EasyChatScreen);
        break;
    case 7:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        break;
    case 8:
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
        SetMainCallback2(CB2_EasyChatScreen);
        FlagSet(FLAG_SYS_CHAT_USED);
        break;
    }
    gMain.state++;
}

void InitEasyChatScreenStruct(void)
{
    gEasyChatStruct->frameId = gUnknown_083DB6A4[gEasyChatStruct->type];
    switch (gEasyChatStruct->frameId)
    {
    case 4:
        gEasyChatStruct->maxWords = 4;
        gEasyChatStruct->numColumns = 2;
        gEasyChatStruct->numRows = 2;
        gEasyChatStruct->unk88 = 5;
        gEasyChatStruct->unk8A = 4;
        break;
    case 5:
        gEasyChatStruct->maxWords = 4;
        gEasyChatStruct->numColumns = 1;
        gEasyChatStruct->numRows = 4;
        gEasyChatStruct->unk88 = 16;
        gEasyChatStruct->unk8A = 2;
        break;
    case 0:
        gEasyChatStruct->maxWords = 6;
        gEasyChatStruct->numColumns = 2;
        gEasyChatStruct->numRows = 3;
        gEasyChatStruct->unk88 = 4;
        gEasyChatStruct->unk8A = 3;
        break;
    case 1:
        gEasyChatStruct->maxWords = 9;
        gEasyChatStruct->numColumns = 2;
        gEasyChatStruct->numRows = 5;
        gEasyChatStruct->unk88 = 4;
        gEasyChatStruct->unk8A = 0;
        break;
    case 2:
        gEasyChatStruct->maxWords = 1;
        gEasyChatStruct->numColumns = 1;
        gEasyChatStruct->numRows = 1;
        gEasyChatStruct->unk88 = 16;
        gEasyChatStruct->unk8A = 4;
        break;
    case 3:
        gEasyChatStruct->maxWords = 2;
        gEasyChatStruct->numColumns = 2;
        gEasyChatStruct->numRows = 1;
        gEasyChatStruct->unk88 = 5;
        gEasyChatStruct->unk8A = 3;
        break;
    }
    gEasyChatStruct->mainCursorRow = 0;
    gEasyChatStruct->mainCursorColumn = 0;
    gEasyChatStruct->unk87 = 0;
    gEasyChatStruct->inAlphabetMode = 0;
    gEasyChatStruct->scrollOffset = 0;
    gEasyChatStruct->unk1BE = 2;
    SetUnlockedEasyChatGroups();
    SetUnlockedWordsByAlphabet();
    LoadEasyChatStrings();
    ResetCurrentPhraseToSaved();
    sub_80E6630();
    sub_80E6690();
}

void SetUnlockedEasyChatGroups(void)
{
    u16 i = 0;
    u16 r7;
    u16 r5;

    for (r7 = 0; ; r7++)
    {
        for (r5 = 0; r5 < 2; r5++)
        {
            gEasyChatStruct->unlockedGroupIds[r7][r5] = i++;
            if (i == EC_GROUP_EVENTS)
                break;
        }
        if (i == EC_GROUP_EVENTS)
            break;
    }
    gEasyChatStruct->numUnlockedGroups = EC_GROUP_ADJECTIVES + 1;
    while (i < EC_NUM_GROUPS)
    {
        if (IsEasyChatGroupUnlocked(i) != 0)
        {
            r5++;
            if (r5 > 1)
            {
                r7++;
                r5 = 0;
            }
            gEasyChatStruct->unlockedGroupIds[r7][r5] = i;
            gEasyChatStruct->unk78[i - EC_GROUP_EVENTS] = 1;  // hmm...
            gEasyChatStruct->numUnlockedGroups++;
        }
        else
        {
            gEasyChatStruct->unk78[i - EC_GROUP_EVENTS] = 0;
        }
        i++;
    }
    gEasyChatStruct->keyboardLastRow = (gEasyChatStruct->numUnlockedGroups + 1) / 2;
}

void sub_80E6630(void)
{
    u8 i;
    u8 r3;

    for (i = 0; i < 4; i++)
    {
        const u8 *row = gUnknown_083DB6B2[i];

        for (r3 = 0; row[r3] != EOS; r3++)
        {
            if (row[r3] != CHAR_SPACE)
                gEasyChatStruct->unk40[i][r3] = row[r3] + 0x46;
            else
                gEasyChatStruct->unk40[i][r3] = CHAR_SPACE;
        }
    }
}

void sub_80E6690(void)
{
    u8 *pointers[] =
    {
        gEasyChatStruct->instructionsText1, gEasyChatStruct->instructionsText2,
        gEasyChatStruct->confirmText1, gEasyChatStruct->confirmText2,
    };
    u8 *r3;
    u16 i;

    for (i = 0; i < 2; i++)
    {
        const struct EasyChatPrompt *prompt = &gUnknown_083DB6F4[gUnknown_083DB7C0[gEasyChatStruct->type][i]];

        r3 = StringCopy(pointers[i * 2 + 0], prompt->text1);
        if (prompt->unk8)
        {
            StringCopy(pointers[i * 2 + 1], prompt->text2);
        }
        else
        {
            *r3++ = CHAR_SPACE;
            StringCopy(r3, prompt->text2);
            *pointers[i * 2 + 1] = EOS;
        }
    }

    for (i = 0; i < 0x24; i++)
        gEasyChatStruct->unk9DA4[i] = 0;
    gEasyChatStruct->unk9DA4[i] = 0xFF;

    r3 = gEasyChatStruct->unk9F6E;
    r3[0] = EXT_CTRL_CODE_BEGIN;
    r3[1] = EXT_CTRL_CODE_CLEAR;
    r3[2] = 0xE0;
    r3[3] = EOS;
}

// Default profile phrase
static const u16 sDefaultProfileWords[] =
{
#if ENGLISH
    EC_WORD_I_AM,
    EC_WORD_A,
    EC_WORD_POKEMON,
    EC_WORD_GREAT,
#else
    EC_WORD_I_AM,
    EC_WORD_BIG,
    EC_WORD_IN,
    EC_WORD_POKEMON,
#endif
};

static const u16 sDefaultBattleStartWords[] =
{
    EC_WORD_ARE,
    EC_WORD_YOU,
    EC_WORD_READY,
    EC_WORD_QUES,
    EC_WORD_HERE_I_COME,
    EC_WORD_EXCL,
};

// ResetDefaultEasyChatPhrases
void InitEasyChatPhrases(void)
{
    u16 i;
    u16 j;

    for (i = 0; i < ARRAY_COUNT(sDefaultProfileWords); i++)
        gSaveBlock1.easyChats.easyChatProfile[i] = sDefaultProfileWords[i];

    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
        gSaveBlock1.easyChats.easyChatBattleStart[i] = sDefaultBattleStartWords[i];

    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
    {
        gSaveBlock1.easyChats.easyChatBattleWon[i] = EC_EMPTY_WORD;
        gSaveBlock1.easyChats.easyChatBattleLost[i] = EC_EMPTY_WORD;
    }

    for (i = 0; i < MAIL_COUNT; i++)
    {
        for (j = 0; j < MAIL_WORDS_COUNT; j++)
            gSaveBlock1.mail[i].words[j] = EC_EMPTY_WORD;
    }

    for (i = 0; i < 64; i++)
        gSaveBlock1.unlockedTrendySayings[i] = 0;
}

void StartEasyChatFunction(void (*func)(void))
{
    gEasyChatStruct->unk20 = func;
    gEasyChatStruct->funcState = 0;
}

void sub_80E683C(void)
{
    u16 i;

    if (gEasyChatStruct->inAlphabetMode == 0)
    {
        for (i = 0; i < gEasyChatStruct->keyboardLastRow; i++)
            gEasyChatStruct->unk1AA[i] = 2;
        gEasyChatStruct->unk1AA[i - 1] = gEasyChatStruct->numUnlockedGroups % 2;
        if (gEasyChatStruct->unk1AA[i - 1] == 0)
            gEasyChatStruct->unk1AA[i - 1] = 2;
    }
    else
    {
        gEasyChatStruct->unk1AA[0] = 7;
        gEasyChatStruct->unk1AA[1] = 6;
        gEasyChatStruct->unk1AA[2] = 7;
        gEasyChatStruct->unk1AA[3] = 7;
    }
    gEasyChatStruct->keyboardRow = 0;
    gEasyChatStruct->keyboardColumn = 0;
    gEasyChatStruct->keyboardScrollOffset = 0;
    gEasyChatStruct->unk1B7 = 0;
    ResetLowerWindowScroll();
}

void sub_80E68E8(void)
{
    SetSelectedWordGroup();
    if (gEasyChatStruct->inAlphabetMode == 0)
    {
        u16 i;
        u8 groupId;

        groupId = gEasyChatStruct->unk1B8;
        gEasyChatStruct->unk9A28 = (gEasyChatStruct->unk4178[groupId] + 1) / 2;
        for (i = 0; i < gEasyChatStruct->unk9A28; i++)
            gEasyChatStruct->unk99A6[i] = 2;
        i--;
        gEasyChatStruct->unk99A6[i] = gEasyChatStruct->unk4178[groupId] % 2;
        if (gEasyChatStruct->unk99A6[i] == 0)
            gEasyChatStruct->unk99A6[i] = 2;
    }
    else
    {
        u16 i;
        u8 groupId;

        groupId = gEasyChatStruct->unk1B8;
        gEasyChatStruct->unk9A28 = (gEasyChatStruct->numUnlockedAlphabetWords[groupId] + 1) / 2;
        for (i = 0; i < gEasyChatStruct->unk9A28; i++)
            gEasyChatStruct->unk99A6[i] = 2;
        i--;
        gEasyChatStruct->unk99A6[i] = gEasyChatStruct->numUnlockedAlphabetWords[groupId] % 2;
        if (gEasyChatStruct->unk99A6[i] == 0)
            gEasyChatStruct->unk99A6[i] = 2;
    }
    gEasyChatStruct->wordSelectRow = 0;
    gEasyChatStruct->wordSelectColumn = 0;
    gEasyChatStruct->wordSelectScrollOffset = 0;
    ResetLowerWindowScroll();
}

void sub_80E69F8(void)
{
    switch (gEasyChatStruct->type)
    {
    case EASY_CHAT_TYPE_PROFILE:
    case EASY_CHAT_TYPE_BATTLE_START:
    case EASY_CHAT_TYPE_BATTLE_WON:
    case EASY_CHAT_TYPE_BATTLE_LOST:
    case EASY_CHAT_TYPE_MAIL:
    case EASY_CHAT_TYPE_BARD_SONG:
    case EASY_CHAT_TYPE_TRENDY_PHRASE:
    case EASY_CHAT_TYPE_GOOD_SAYING:
    default:
        PrintTitle(gEasyChatStruct->type);
        break;
    case EASY_CHAT_TYPE_INTERVIEW:
    case EASY_CHAT_TYPE_FAN_CLUB:
    case 8:
    case EASY_CHAT_TYPE_GABBY_AND_TY:
    case EASY_CHAT_TYPE_CONTEST_INTERVIEW:
    case EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW:
        PrintTitle(gEasyChatStruct->type);
        sub_80E8BF4(gEasyChatStruct->displayedPersonType, gEasyChatStruct->frameId);
        break;
    }
}

void VBlankCB_EasyChatScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    sub_80EAC5C();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

void CB2_EasyChatScreen(void)
{
    gEasyChatStruct->unk20();
    AnimateSprites();
    BuildOamBuffer();
    sub_80EAD08();
}

void sub_80E6AA8(void)
{
    if (!UpdatePaletteFade())
        StartEasyChatFunction(sub_80E6AC4);
}

void sub_80E6AC4(void)
{
    sub_80E88F0();
    sub_80E8398(0);
    PrintEasyChatStdMessage(0);
    StartEasyChatFunction(HandleEasyChatInput_Phrase);
}

void HandleEasyChatInput_Phrase(void)
{
    gEasyChatStruct->unk87 = sub_80E75D8();
    if (gEasyChatStruct->unk87)
        PlaySE(SE_SELECT);
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (gEasyChatStruct->mainCursorRow == gEasyChatStruct->numRows)
        {
            switch (gEasyChatStruct->mainCursorColumn)
            {
            case 0:
                StartEasyChatFunction(DoDeleteAllButton);
                return;
            case 1:
                StartEasyChatFunction(StartConfirmExitPrompt);
                return;
            case 2:
                StartEasyChatFunction(TryConfirmWords);
                return;
            }
        }
        else
        {
            gEasyChatStruct->unk27 = gEasyChatStruct->mainCursorRow * gEasyChatStruct->numColumns + gEasyChatStruct->mainCursorColumn;
            sub_80E7574();
            StartEasyChatFunction(OpenKeyboard);
            return;
        }
    }
    if (JOY_NEW(B_BUTTON))
    {
        StartEasyChatFunction(StartConfirmExitPrompt);
    }
}

void DoDeleteAllButton(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        sub_80E8398(2);
        if (gEasyChatStruct->type == EASY_CHAT_TYPE_BARD_SONG)
        {
            PrintEasyChatStdMessage(6);
            gEasyChatStruct->funcState = 100;
        }
        else
        {
            PrintEasyChatStdMessage(2);
            DisplayYesNoMenu(23, 8, 1);
            Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
            gEasyChatStruct->funcState++;
        }
        break;
    case 1:
        switch (Menu_ProcessInputNoWrap_())
        {
        case 0:
            ResetCurrentPhrase();
            sub_80E98C4();
            PrintCurrentPhrase();
            gEasyChatStruct->funcState++;
            break;
        case MENU_B_PRESSED:
        case 1:
            gEasyChatStruct->funcState++;
            break;
        }
        break;
    case 2:
        ClosePrompt();
        StartEasyChatFunction(sub_80E6AC4);
        break;
    case 100:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
            StartEasyChatFunction(sub_80E6AC4);
        break;
    }
}

void StartConfirmExitPrompt(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        sub_80E8398(2);
        PrintEasyChatStdMessage(3);
        DisplayYesNoMenu(23, 8, 0);
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        if (gEasyChatStruct->type == EASY_CHAT_TYPE_TRENDY_PHRASE
         || gEasyChatStruct->type == EASY_CHAT_TYPE_MAIL
         || gEasyChatStruct->type == EASY_CHAT_TYPE_FAN_CLUB
         || gEasyChatStruct->type == 8
         || gEasyChatStruct->type == EASY_CHAT_TYPE_GABBY_AND_TY
         || gEasyChatStruct->type == EASY_CHAT_TYPE_CONTEST_INTERVIEW
         || gEasyChatStruct->type == EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW
         || gEasyChatStruct->type == EASY_CHAT_TYPE_INTERVIEW
         || gEasyChatStruct->type == EASY_CHAT_TYPE_GOOD_SAYING)
            gEasyChatStruct->funcState = 2;
        else
            gEasyChatStruct->funcState++;
        break;
    case 1:
        switch (Menu_ProcessInputNoWrap_())
        {
        case 0:
            PrintEasyChatStdMessage(4);
            DisplayYesNoMenu(23, 8, 0);
            Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
            gEasyChatStruct->funcState++;
            break;
        case MENU_B_PRESSED:
        case 1:
            gEasyChatStruct->funcState = 0xFF;
            break;
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrap_())
        {
        case 0:
            gSpecialVar_Result = 0;
            StartEasyChatFunction(ExitEasyChatScreen);
            break;
        case MENU_B_PRESSED:
        case 1:
            gEasyChatStruct->funcState = 0xFF;
            break;
        }
        break;
    case 0xFF:
        Menu_DestroyCursor();
        ClosePrompt();
        StartEasyChatFunction(sub_80E6AC4);
        break;
    }
}

void TryConfirmWords(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        sub_80E8398(2);
        if (IsCurrentPhraseEmpty())
        {
            PrintEasyChatStdMessage(5);
            gEasyChatStruct->funcState = 10;
            break;
        }
        if (gEasyChatStruct->type == EASY_CHAT_TYPE_TRENDY_PHRASE)
        {
            if (DidPhraseChange() == 0)
            {
                PrintEasyChatStdMessage(8);
                gEasyChatStruct->funcState = 10;
                break;
            }
            if (gEasyChatStruct->currentPhrase[0] == EC_EMPTY_WORD || gEasyChatStruct->currentPhrase[1] == EC_EMPTY_WORD)
            {
                PrintEasyChatStdMessage(9);
                gEasyChatStruct->funcState = 10;
                break;
            }
        }
        if (gEasyChatStruct->type == EASY_CHAT_TYPE_MAIL && DidPhraseChange() == 0)
        {
            StartEasyChatFunction(StartConfirmExitPrompt);
        }
        else
        {
            PrintEasyChatStdMessage(1);
            sub_80E9744();
            DisplayYesNoMenu(23, 8, 0);
            Menu_MoveCursor(MENU_CURSOR_DELTA_NONE);
            gEasyChatStruct->funcState++;
        }
        break;
    case 1:
        switch (Menu_ProcessInputNoWrap_())
        {
        case 0:
            gSpecialVar_Result = (DidPhraseChange() != 0);
            SaveCurrentPhrase();
            if (gEasyChatStruct->type == EASY_CHAT_TYPE_PROFILE)
                gSpecialVar_0x8004 = sub_80E8094();
            if (gEasyChatStruct->type == EASY_CHAT_TYPE_TRENDY_PHRASE)  // dewford trend?
            {
                BufferCurrentPhraseToStringVar2();
                gSpecialVar_0x8004 = TrySetTrendyPhrase(&gEasyChatStruct->unk9C7C);
            }
            if (gEasyChatStruct->type == EASY_CHAT_TYPE_GOOD_SAYING)
            {
                if (gEasyChatStruct->currentPhrase[0] == EC_EMPTY_WORD || gEasyChatStruct->currentPhrase[1] == EC_EMPTY_WORD)
                    gSpecialVar_Result = 0;
                gSpecialVar_0x8004 = DidPlayerInputABerryMasterWifePhrase();
            }
            StartEasyChatFunction(ExitEasyChatScreen);
            break;
        case MENU_B_PRESSED:
        case 1:
            Menu_DestroyCursor();
            ClosePrompt();
            if (gEasyChatStruct->type == EASY_CHAT_TYPE_BARD_SONG && DidPhraseChange() != 0)
            {
                gEasyChatStruct->funcState = 100;
            }
            else
            {
                PrintCurrentPhrase();
                StartEasyChatFunction(sub_80E6AC4);
            }
            break;
        }
        break;
    case 10:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
            StartEasyChatFunction(sub_80E6AC4);
        break;
    case 100:
        PrintEasyChatStdMessage(7);
        gEasyChatStruct->funcState++;
        // fall through
    case 101:
        if (JOY_NEW(A_BUTTON))
            gEasyChatStruct->funcState++;
        break;
    case 102:
        ResetCurrentPhraseToSaved();
        PrintCurrentPhrase();
        StartEasyChatFunction(sub_80E6AC4);
        break;
    }
}

void OpenKeyboard(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        sub_80E8398(1);
        PrintEasyChatStdMessage(10);
        sub_80E683C();
        PrintKeyboardText();
        sub_80E9E98();
        gEasyChatStruct->funcState++;
        break;
    case 1:
        if (sub_80E9EA8() != 0)
        {
            sub_80E8D8C(1);
            CreateRectangleCursorSprites();
            sub_80E8958(0);
            StartEasyChatFunction(HandleEasyChatInput_Keyboard);
        }
        break;
    }
}

void HandleEasyChatInput_Keyboard(void)
{
    gEasyChatStruct->unk96 = MoveKeyboardCursor();
    if (gEasyChatStruct->unk1C0 != 0)
    {
        PlaySE(SE_SELECT);
        gEasyChatStruct->unk1C4 = HandleEasyChatInput_Keyboard;
        StartEasyChatFunction(sub_80E7458);
    }
    else
    {
        if (gEasyChatStruct->unk96)
            PlaySE(SE_SELECT);
        if (JOY_NEW(A_BUTTON))
        {
            if (gEasyChatStruct->unk1B7 != 0)
            {
                PlaySE(SE_SELECT);
                switch (gEasyChatStruct->keyboardRow)
                {
                case 1:
                    StartEasyChatFunction(SwitchKeyboardMode);
                    break;
                case 2:
                    if (gEasyChatStruct->type != EASY_CHAT_TYPE_BARD_SONG)
                    {
                        sub_80E7F00(gEasyChatStruct->unk27, EC_EMPTY_WORD);
                        sub_80E7574();
                        PrintCurrentPhrase();
                    }
                    break;
                case 3:
                    StartEasyChatFunction(CloseKeyboard);
                    break;
                }
            }
            else
            {
                if (gEasyChatStruct->inAlphabetMode == 0
                 || gEasyChatStruct->numUnlockedAlphabetWords[gEasyChatStruct->unk40[gEasyChatStruct->keyboardRow][gEasyChatStruct->keyboardColumn]] != 0)
                {
                    PlaySE(SE_SELECT);
                    SelectKeyboardGroup();
                    StartEasyChatFunction(OpenWordSelect);
                }
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            StartEasyChatFunction(CloseKeyboard);
        }
        else if (JOY_NEW(SELECT_BUTTON))
        {
            StartEasyChatFunction(SwitchKeyboardMode);
        }
    }
}

void CloseKeyboard(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        DestroyRectangleCursorSprites();
        sub_80E9E98();
        sub_80E88F0();
        sub_80E8D8C(0);
        gEasyChatStruct->funcState++;
        break;
    case 1:
    case 2:
        gEasyChatStruct->funcState++;
        break;
    case 3:
        if (sub_80E9F50() != 0)
            gEasyChatStruct->funcState++;
        break;
    case 4:
        StartEasyChatFunction(sub_80E6AC4);
        break;
    }
}

void SwitchKeyboardMode(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        DestroyRectangleCursorSprites();
        sub_80E9E98();
        sub_80E88F0();
        gEasyChatStruct->funcState++;
        UpdateModeWindowAnim();
        break;
    case 1:
        if (sub_80E9FD4() != 0)
        {
            gEasyChatStruct->inAlphabetMode = !gEasyChatStruct->inAlphabetMode;
            sub_80E683C();
            PrintKeyboardText();
            sub_80E9E98();
            gEasyChatStruct->funcState++;
        }
        break;
    default:
        gEasyChatStruct->funcState++;
        break;
    case 8:
        if (sub_80EA014() != 0)
        {
            CreateRectangleCursorSprites();
            sub_80E8958(0);
            StartEasyChatFunction(HandleEasyChatInput_Keyboard);
        }
        break;
    }
}

void OpenWordSelect(void)
{
    switch (gEasyChatStruct->funcState)
    {
    default:
        gEasyChatStruct->funcState++;
        break;
    case 8:
        sub_80E8D8C(0);
        DestroyRectangleCursorSprites();
        ClearWordSelectWindow();
        sub_80E68E8();
        sub_80E88F0();
        sub_80E9E98();
        gEasyChatStruct->funcState++;
        break;
    case 9:
        if (sub_80EA050() != 0)
        {
            PrintInitialWordSelectText();
            gEasyChatStruct->funcState++;
        }
        break;
    case 10:
        sub_80E87CC(1);
        sub_80E8958(1);
        StartEasyChatFunction(HandleEasyChatInput_WordSelect);
        break;
    case 11:
        break;
    }
}

void HandleEasyChatInput_WordSelect(void)
{
    gEasyChatStruct->unk1B9 = MoveWordSelectCursor();
    if (gEasyChatStruct->unk1C0 != 0)
    {
        PlaySE(SE_SELECT);
        gEasyChatStruct->unk1C4 = HandleEasyChatInput_WordSelect;
        StartEasyChatFunction(sub_80E7458);
    }
    else
    {
        if (gEasyChatStruct->unk1B9)
            PlaySE(SE_SELECT);
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            StartEasyChatFunction(CloseWordSelect);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            StartEasyChatFunction(ReturnToKeyboard);
        }
    }
}

void CloseWordSelect(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        if (!SelectNewWord())
        {
            StartEasyChatFunction(HandleEasyChatInput_WordSelect);
        }
        else
        {
            sub_80E88F0();
            sub_80E87CC(0);
            gEasyChatStruct->funcState++;
        }
        break;
    case 1:
        gEasyChatStruct->funcState++;
        break;
    case 2:
        sub_80E9E98();
        gEasyChatStruct->funcState++;
        break;
    case 3:
        if (sub_80EA184() != 0)
            gEasyChatStruct->funcState++;
        break;
    case 4:
        if (gEasyChatStruct->type == EASY_CHAT_TYPE_BARD_SONG && DidPhraseChange() != 0)
            StartEasyChatFunction(TryConfirmWords);
        else
            StartEasyChatFunction(sub_80E6AC4);
        break;
    }
}

void ReturnToKeyboard(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        sub_80E87CC(0);
        sub_80E88F0();
        gEasyChatStruct->funcState++;
        break;
    case 1:
        ClearWordSelectWindow();
        sub_80E9E98();
        gEasyChatStruct->funcState++;
        break;
    case 2:
        if (sub_80EA0E4() != 0)
        {
            sub_80E8D8C(1);
            sub_80E9A14();
            gEasyChatStruct->funcState++;
        }
        break;
    case 3:
        CreateRectangleCursorSprites();
        sub_80E8958(0);
        gEasyChatStruct->funcState++;
        break;
    case 4:
        PrintKeyboardText();
        StartEasyChatFunction(HandleEasyChatInput_Keyboard);
        break;
    }
}

void sub_80E7458(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        if (gEasyChatStruct->unk1C4 == HandleEasyChatInput_Keyboard)
            sub_80E9D7C();
        else
            sub_80E9D00();
        InitLowerWindowScroll(gEasyChatStruct->unk1BE);
        gEasyChatStruct->funcState++;
        break;
    case 1:
        if (UpdateLowerWindowScroll())
        {
            if (gEasyChatStruct->unk1C4 == HandleEasyChatInput_Keyboard)
            {
                sub_80E9D7C();
                gEasyChatStruct->keyboardScrollOffset += gEasyChatStruct->unk1C0;
                ReduceToValidKeyboardColumn();
                gEasyChatStruct->unk96 = TRUE;
            }
            else
            {
                gEasyChatStruct->wordSelectScrollOffset += gEasyChatStruct->unk1C0;
                ReduceToValidWordSelectColumn();
                gEasyChatStruct->unk1B9 = 1;
            }
            gEasyChatStruct->unk1BE = 2;
            StartEasyChatFunction(gEasyChatStruct->unk1C4);
        }
        break;
    }
}

void ExitEasyChatScreen(void)
{
    switch (gEasyChatStruct->funcState)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gEasyChatStruct->funcState++;
        break;
    case 1:
        if (!UpdatePaletteFade())
            SetMainCallback2(gEasyChatStruct->exitCallback);
        break;
    }
}

void sub_80E7574(void)
{
    if (gEasyChatStruct->type == EASY_CHAT_TYPE_BATTLE_START
     && gEasyChatStruct->unk7E[gEasyChatStruct->mainCursorRow] == 2
     && GetEasyChatWordStringLength(gEasyChatStruct->currentPhrase[gEasyChatStruct->unk27]) != 7)
        gEasyChatStruct->unk7D = 1;
    else
        gEasyChatStruct->unk7D = 0;
    gEasyChatStruct->unk7D = 0;  // What the hell?
}

bool8 sub_80E75D8(void)
{
    bool8 pressedUpDown = FALSE;
    u8 r0;

    if (JOY_NEW(START_BUTTON))
    {
        gEasyChatStruct->mainCursorRow = gEasyChatStruct->numRows;
        gEasyChatStruct->mainCursorColumn = 2;
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_UP))
    {
        gEasyChatStruct->mainCursorRow--;
        if (gEasyChatStruct->mainCursorRow < 0)
            gEasyChatStruct->mainCursorRow = gEasyChatStruct->numRows;
        pressedUpDown = TRUE;
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        gEasyChatStruct->mainCursorRow++;
        if (gEasyChatStruct->mainCursorRow > gEasyChatStruct->numRows)
            gEasyChatStruct->mainCursorRow = 0;
        pressedUpDown = TRUE;
    }

    if (pressedUpDown)
    {
        if (gEasyChatStruct->frameId == 2)
        {
            if (gEasyChatStruct->mainCursorRow == gEasyChatStruct->numRows)
                gEasyChatStruct->mainCursorColumn = 2;
            else
                gEasyChatStruct->mainCursorColumn = 0;
            return TRUE;
        }
        else
        {
            if (gEasyChatStruct->mainCursorColumn >= gEasyChatStruct->numColumns)
                gEasyChatStruct->mainCursorColumn = gEasyChatStruct->numColumns - 1;
            if (gEasyChatStruct->mainCursorRow != gEasyChatStruct->numRows)
            {
                r0 = gEasyChatStruct->mainCursorRow * gEasyChatStruct->numColumns + gEasyChatStruct->mainCursorColumn;
                if (r0 >= gEasyChatStruct->maxWords)
                    gEasyChatStruct->mainCursorColumn = r0 - gEasyChatStruct->maxWords;
            }
            return TRUE;
        }
    }
    else
    {
        if (JOY_REPEAT(DPAD_LEFT))
        {
            if (--gEasyChatStruct->mainCursorColumn < 0)
            {
                if (gEasyChatStruct->mainCursorRow == gEasyChatStruct->numRows)
                {
                    gEasyChatStruct->mainCursorColumn = 2;
                }
                else
                {
                    gEasyChatStruct->mainCursorColumn = gEasyChatStruct->numColumns - 1;
                    r0 = gEasyChatStruct->mainCursorRow * gEasyChatStruct->numColumns + gEasyChatStruct->mainCursorColumn;
                    if (r0 >= gEasyChatStruct->maxWords)
                        gEasyChatStruct->mainCursorColumn = r0 - gEasyChatStruct->maxWords;
                }
            }
            return TRUE;
        }
        if (JOY_REPEAT(DPAD_RIGHT))
        {
            if (gEasyChatStruct->mainCursorRow == gEasyChatStruct->numRows)
            {
                if (++gEasyChatStruct->mainCursorColumn > 2)
                    gEasyChatStruct->mainCursorColumn = 0;
            }
            else
            {
                if (++gEasyChatStruct->mainCursorColumn >= gEasyChatStruct->numColumns)
                    gEasyChatStruct->mainCursorColumn = 0;
                r0 = gEasyChatStruct->mainCursorRow * gEasyChatStruct->numColumns + gEasyChatStruct->mainCursorColumn;
                if (r0 >= gEasyChatStruct->maxWords)
                    gEasyChatStruct->mainCursorColumn = r0 - gEasyChatStruct->maxWords;
            }
            return TRUE;
        }
    }
    return FALSE;
}

bool8 MoveKeyboardCursor(void)
{
    bool8 pressedLeftRight = FALSE;
    bool8 pressedUpDown;

    if (gEasyChatStruct->unk1B7 != 0)
    {
        if (JOY_REPEAT(DPAD_UP))
        {
            gEasyChatStruct->keyboardRow--;
            if (gEasyChatStruct->keyboardRow < 1)
                gEasyChatStruct->keyboardRow = 3;
            return TRUE;
        }
        else if (JOY_REPEAT(DPAD_DOWN))
        {
            gEasyChatStruct->keyboardRow++;
            if (gEasyChatStruct->keyboardRow > 3)
                gEasyChatStruct->keyboardRow = 1;
            return TRUE;
        }
    }
    else
    {
        if (gEasyChatStruct->inAlphabetMode == 1)
        {
            pressedUpDown = FALSE;

            if (JOY_REPEAT(DPAD_UP))
            {
                gEasyChatStruct->keyboardRow--;
                if (gEasyChatStruct->keyboardRow < 0)
                    gEasyChatStruct->keyboardRow = 3;
                pressedUpDown = TRUE;
            }
            else if (JOY_REPEAT(DPAD_DOWN))
            {
                gEasyChatStruct->keyboardRow++;
                if (gEasyChatStruct->keyboardRow > 3)
                    gEasyChatStruct->keyboardRow = 0;
                pressedUpDown = TRUE;
            }

            if (pressedUpDown)
            {
                ReduceToValidKeyboardColumn();
                return TRUE;
            }
        }
        else
        {
            pressedUpDown = FALSE;
            gEasyChatStruct->unk1C0 = 0;

            if (JOY_REPEAT(DPAD_UP))
            {
                if (gEasyChatStruct->keyboardRow == 0)
                    return FALSE;
                gEasyChatStruct->keyboardRow--;
                if (gEasyChatStruct->keyboardRow < gEasyChatStruct->keyboardScrollOffset)
                    gEasyChatStruct->unk1C0 = -1;
                pressedUpDown = TRUE;
            }
            else if (JOY_REPEAT(DPAD_DOWN))
            {
                if (gEasyChatStruct->keyboardRow >= gEasyChatStruct->keyboardLastRow - 1)
                    return FALSE;
                gEasyChatStruct->keyboardRow++;
                if (gEasyChatStruct->keyboardRow > gEasyChatStruct->keyboardScrollOffset + 3)
                    gEasyChatStruct->unk1C0 = 1;
                pressedUpDown = TRUE;
            }

            if (pressedUpDown)
            {
                if (gEasyChatStruct->unk1C0 == 0)
                {
                    ReduceToValidKeyboardColumn();
                    return TRUE;
                }
                return FALSE;
            }
        }
    }

    if (JOY_REPEAT(DPAD_LEFT))
    {
        if (gEasyChatStruct->keyboardColumn != 0)
            gEasyChatStruct->keyboardColumn--;
        else
            gEasyChatStruct->keyboardColumn = gEasyChatStruct->unk1AA[gEasyChatStruct->keyboardRow];
        pressedLeftRight = TRUE;
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (gEasyChatStruct->unk1B7 != 0
         || gEasyChatStruct->keyboardColumn == gEasyChatStruct->unk1AA[gEasyChatStruct->keyboardRow])
            gEasyChatStruct->keyboardColumn = 0;
        else
            gEasyChatStruct->keyboardColumn++;
        pressedLeftRight = TRUE;
    }

    if (pressedLeftRight)
    {
        s8 r9 = gEasyChatStruct->unk1B7;

        gEasyChatStruct->unk1B7 = (gEasyChatStruct->keyboardColumn == gEasyChatStruct->unk1AA[gEasyChatStruct->keyboardRow]);
        if (gEasyChatStruct->unk1B7 != 0)
        {
            gEasyChatStruct->keyboardRow -= gEasyChatStruct->keyboardScrollOffset;
            if (gEasyChatStruct->keyboardRow == 0)
            {
                gEasyChatStruct->keyboardRow = 1;
                gEasyChatStruct->keyboardColumn = gEasyChatStruct->unk1AA[gEasyChatStruct->keyboardRow];
            }
        }
        else if (r9 != 0)
        {
            gEasyChatStruct->keyboardRow += gEasyChatStruct->keyboardScrollOffset;
            if (gEasyChatStruct->keyboardColumn != 0)
                gEasyChatStruct->keyboardColumn = gEasyChatStruct->unk1AA[gEasyChatStruct->keyboardRow] - 1;
        }
        return TRUE;
    }

    return FALSE;
}

void ReduceToValidKeyboardColumn(void)
{
    if (gEasyChatStruct->keyboardColumn >= gEasyChatStruct->unk1AA[gEasyChatStruct->keyboardRow])
        gEasyChatStruct->keyboardColumn = gEasyChatStruct->unk1AA[gEasyChatStruct->keyboardRow] - 1;
}

void SelectKeyboardGroup(void)
{
    if (gEasyChatStruct->inAlphabetMode == 0)
        gEasyChatStruct->unk1B8 = gEasyChatStruct->unlockedGroupIds[gEasyChatStruct->keyboardRow][gEasyChatStruct->keyboardColumn];
    else
        gEasyChatStruct->unk1B8 = gEasyChatStruct->unk40[gEasyChatStruct->keyboardRow][gEasyChatStruct->keyboardColumn];
}

bool8 MoveWordSelectCursor(void)
{
    bool8 pressedUpDown = FALSE;

    gEasyChatStruct->unk1C0 = 0;
    if (JOY_REPEAT(DPAD_UP))
    {
        if (gEasyChatStruct->wordSelectRow == 0)
            return FALSE;
        gEasyChatStruct->wordSelectRow--;
        if (gEasyChatStruct->wordSelectRow < gEasyChatStruct->wordSelectScrollOffset)
        {
            gEasyChatStruct->unk1C0 = -1;
            return FALSE;
        }
        pressedUpDown = TRUE;
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (gEasyChatStruct->wordSelectRow >= gEasyChatStruct->unk9A28 - 1)
            return FALSE;
        gEasyChatStruct->wordSelectRow++;
        if (gEasyChatStruct->wordSelectRow >= gEasyChatStruct->wordSelectScrollOffset + 4)
        {
            gEasyChatStruct->unk1C0 = 1;
            return FALSE;
        }
        pressedUpDown = TRUE;
    }

    if (pressedUpDown)
    {
        ReduceToValidWordSelectColumn();
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_LEFT))
    {
        gEasyChatStruct->wordSelectColumn--;
        if (gEasyChatStruct->wordSelectColumn < 0)
            gEasyChatStruct->wordSelectColumn = gEasyChatStruct->unk99A6[gEasyChatStruct->wordSelectRow] - 1;
        return TRUE;
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        gEasyChatStruct->wordSelectColumn++;
        if (gEasyChatStruct->wordSelectColumn >= gEasyChatStruct->unk99A6[gEasyChatStruct->wordSelectRow])
            gEasyChatStruct->wordSelectColumn = 0;
        return TRUE;
    }

    if (JOY_NEW(START_BUTTON))
    {
        if (gEasyChatStruct->wordSelectScrollOffset != 0)
        {
            gEasyChatStruct->unk1C0 = -gEasyChatStruct->wordSelectScrollOffset;
            if (gEasyChatStruct->unk1C0 < -4)
                gEasyChatStruct->unk1C0 = -4;
        }
        gEasyChatStruct->wordSelectRow += gEasyChatStruct->unk1C0;
        gEasyChatStruct->unk1BE = 4;
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        if (gEasyChatStruct->wordSelectScrollOffset < gEasyChatStruct->unk9A28 - 4)
        {
            gEasyChatStruct->unk1C0 = gEasyChatStruct->unk9A28 - 4 - gEasyChatStruct->wordSelectScrollOffset;
            if (gEasyChatStruct->unk1C0 > 4)
                gEasyChatStruct->unk1C0 = 4;
        }
        gEasyChatStruct->wordSelectRow += gEasyChatStruct->unk1C0;
        gEasyChatStruct->unk1BE = 4;
    }

    return FALSE;
}

void ReduceToValidWordSelectColumn(void)
{
    if (gEasyChatStruct->wordSelectColumn >= gEasyChatStruct->unk99A6[gEasyChatStruct->wordSelectRow])
        gEasyChatStruct->wordSelectColumn = gEasyChatStruct->unk99A6[gEasyChatStruct->wordSelectRow] - 1;
}

void ResetCurrentPhrase(void)
{
    u16 i;

    for (i = 0; i < gEasyChatStruct->maxWords; i++)
        sub_80E7F00(i, EC_EMPTY_WORD);
}

static void SaveCurrentPhrase(void)
{
    u16 i;

    for (i = 0; i < gEasyChatStruct->maxWords; i++)
        gEasyChatStruct->savedPhrase[i] = gEasyChatStruct->currentPhrase[i];
}

bool8 SelectNewWord(void)
{
    u16 easyChatWord = gEasyChatStruct->selectedGroupWords[gEasyChatStruct->wordSelectRow][gEasyChatStruct->wordSelectColumn];

    if (gEasyChatStruct->unk7D != 0
     && gEasyChatStruct->unk7E[gEasyChatStruct->mainCursorRow] > 1
     && GetEasyChatWordStringLength(easyChatWord) == 7)
        return FALSE;

    sub_80E7F00(gEasyChatStruct->unk27, easyChatWord);
    PrintCurrentPhrase();
    return TRUE;
}

void ResetCurrentPhraseToSaved(void)
{
    u16 r5 = 0;
    u16 i;
    u16 j;

    for (i = 0; i < gEasyChatStruct->numRows; i++)
    {
        gEasyChatStruct->unk7E[i] = 0;
        for (j = 0; j < gEasyChatStruct->numColumns; j++)
        {
            gEasyChatStruct->currentPhrase[r5] = gEasyChatStruct->savedPhrase[r5];
            gEasyChatStruct->unk8C[i][j] = 0;
            r5++;
        }
    }
}

void sub_80E7F00(u16 index, u16 easyChatWord)
{
    u16 r5 = index / gEasyChatStruct->numColumns;
    u16 r8 = index % gEasyChatStruct->numColumns;
    u16 r4 = GetEasyChatWordStringLength(gEasyChatStruct->currentPhrase[index]);
    u16 r3 = GetEasyChatWordStringLength(easyChatWord);

    if (r4 == 7)
    {
        if (r3 != 7)
            gEasyChatStruct->unk7E[r5]--;
    }
    else
    {
        if (r3 == 7)
            gEasyChatStruct->unk7E[r5]++;
    }
    r3 = 0;
    gEasyChatStruct->unk8C[r5][r8] = r3;
    gEasyChatStruct->currentPhrase[index] = easyChatWord;
}

u8 DidPhraseChange(void)
{
    u16 r8 = 0;
    u16 i;
    u8 *r1;
    u8 *r2;

    for (i = 0; i < gEasyChatStruct->maxWords; i++)
    {
        CopyEasyChatWordPadded(gEasyChatStruct->unk9E14, gEasyChatStruct->savedPhrase[i], 0);
        CopyEasyChatWordPadded(gEasyChatStruct->unk9E41, gEasyChatStruct->currentPhrase[i], 0);
        r1 = gEasyChatStruct->unk9E14;
        r2 = gEasyChatStruct->unk9E41;
        while (*r1 == *r2 && *r1 != EOS)
        {
            r1++;
            r2++;
        }
        if (*r1 != *r2)
            r8++;
    }
    return r8;
}

static bool8 IsCurrentPhraseEmpty(void)
{
    u16 i;

    for (i = 0; i < gEasyChatStruct->maxWords; i++)
    {
        if (gEasyChatStruct->currentPhrase[i] != EC_EMPTY_WORD)
            return FALSE;
    }
    return TRUE;
}

// CheckMysteryEventPhrase
bool8 sub_80E8094(void)
{
    u16 i;
    u8 *r3;
    u8 *r4;

    for (i = 0; i < 4; i++)
    {
        CopyEasyChatWordPadded(gEasyChatStruct->unk9E14, gEasyChatStruct->currentPhrase[i], 0);
        CopyEasyChatWordPadded(gEasyChatStruct->unk9E41, gMysteryEventPhrase[i], 0);
        r3 = gEasyChatStruct->unk9E14;
        r4 = gEasyChatStruct->unk9E41;
        while (*r3 != EOS && *r4 != EOS)
        {
            if (*r3++ != *r4++)
                return FALSE;
        }
        if (*r3 != EOS || *r4 != EOS)
            return FALSE;
    }
    return TRUE;
}

u8 DidPlayerInputABerryMasterWifePhrase(void)
{
    u16 i;

    for (i = 0; i < 5; i++)
    {
        u8 *ptr;
        u8 *r3;

        ptr = CopyEasyChatWordPadded(gEasyChatStruct->unk9E6E, gEasyChatStruct->currentPhrase[0], 0);
        *ptr++ = CHAR_SPACE;
        CopyEasyChatWordPadded(ptr, gEasyChatStruct->currentPhrase[1], 0);

        ptr = CopyEasyChatWordPadded(gEasyChatStruct->unk9EEE, sBerryMasterWifePhrases[i][0], 0);
        *ptr++ = CHAR_SPACE;
        CopyEasyChatWordPadded(ptr, sBerryMasterWifePhrases[i][1], 0);

        ptr = gEasyChatStruct->unk9E6E;
        r3 = gEasyChatStruct->unk9EEE;
        while (*ptr != EOS && *r3 != EOS)
        {
            if (*ptr++ != *r3++)
                break;
        }
        if (*ptr == EOS && *r3 == EOS)
            return i + 1;
    }
    return 0;
}

void BufferCurrentPhraseToStringVar2(void)
{
    u8 *ptr;

    ptr = CopyEasyChatWordPadded(gStringVar2, gEasyChatStruct->unk9C7C, 0);
    *ptr++ = CHAR_SPACE;
    CopyEasyChatWordPadded(ptr, gEasyChatStruct->unk9C7E, 0);
}

void ClosePrompt(void)
{
    PlaySE(SE_SELECT);
    PrintCurrentPhrase();
    Menu_EraseWindowRect(0, 0, 29, 13);
}
