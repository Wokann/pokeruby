#include "global.h"
#include "dewford_trend.h"
#include "easy_chat.h"
#include "event_data.h"
#include "ewram.h"
#include "graphics.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "constants/easy_chat.h"
#include "constants/songs.h"
#include "constants/rgb.h"
#include "constants/species.h"

static const u16 sMysteryEventPhrase[] =
{
#if ENGLISH || GERMAN
    EC_WORD_MYSTERY, EC_WORD_EVENT, EC_WORD_IS, EC_WORD_EXCITING
#elif ITALIAN
    EC_WORD_EVENT, EC_WORD_MYSTERY, EC_WORD_IS, EC_WORD_EXCITING
#elif FRENCH
    EC_WORD_EVENT, EC_WORD_MYSTERY, EC_WORD_IS, EC_WORD_EXCITING
#elif SPANISH
    EC_WORD_EVENT, EC_WORD_MYSTERY, EC_WORD_IS, EC_WORD_EXCITING
#endif
};

static const u16 sBerryMasterWifePhrases[][2] = {
#if ENGLISH
    [PHRASE_GREAT_BATTLE - 1]        = {EC_WORD_GREAT, EC_WORD_BATTLE},
    [PHRASE_CHALLENGE_CONTEST - 1]   = {EC_WORD_CHALLENGE, EC_WORD_CONTEST},
    [PHRASE_OVERWHELMING_LATIAS - 1] = {EC_WORD_OVERWHELMING, EC_POKEMON(LATIAS)},
    [PHRASE_COOL_LATIOS - 1]         = {EC_WORD_COOL, EC_POKEMON(LATIOS)},
    [PHRASE_SUPER_HUSTLE - 1]        = {EC_WORD_SUPER, EC_WORD_HUSTLE},
#elif GERMAN
    [PHRASE_GREAT_BATTLE - 1]        = {EC_WORD_GREAT, EC_WORD_FIGHT},
    [PHRASE_CHALLENGE_CONTEST - 1]   = {EC_WORD_CONTEST, EC_WORD_CHALLENGE},
    [PHRASE_OVERWHELMING_LATIAS - 1] = {EC_POKEMON(LATIAS), EC_WORD_OVERWHELMING},
    [PHRASE_COOL_LATIOS - 1]         = {EC_POKEMON(LATIOS), EC_WORD_COOL},
    [PHRASE_SUPER_HUSTLE - 1]        = {EC_WORD_SUPER, EC_EMPTY_WORD},
#elif ITALIAN
    [PHRASE_GREAT_BATTLE - 1]        = {EC_WORD_THIN, EC_WORD_FIGHTING},
    [PHRASE_CHALLENGE_CONTEST - 1]   = {EC_WORD_SUPER, EC_WORD_CONTEST},
    [PHRASE_OVERWHELMING_LATIAS - 1] = {EC_POKEMON(LATIAS), EC_WORD_KIND},
    [PHRASE_COOL_LATIOS - 1]         = {EC_POKEMON(LATIOS), EC_WORD_COOL},
    [PHRASE_SUPER_HUSTLE - 1]        = {EC_WORD_HUSTLE, EC_WORD_YAY},
#elif FRENCH
    [PHRASE_GREAT_BATTLE - 1]        = {EC_WORD_GREAT, EC_WORD_FIGHTING},
    [PHRASE_CHALLENGE_CONTEST - 1]   = {EC_WORD_CONTEST, EC_WORD_CHALLENGE},
    [PHRASE_OVERWHELMING_LATIAS - 1] = {EC_WORD_OVERWHELMING, EC_POKEMON(LATIAS)},
    [PHRASE_COOL_LATIOS - 1]         = {EC_WORD_COOL, EC_POKEMON(LATIOS)},
    [PHRASE_SUPER_HUSTLE - 1]        = {EC_WORD_SUPER, EC_WORD_HUSTLE},
#elif SPANISH
    [PHRASE_GREAT_BATTLE - 1]        = {EC_WORD_LOLLING, EC_WORD_BATTLE},
    [PHRASE_CHALLENGE_CONTEST - 1]   = {EC_WORD_CHALLENGE, EC_WORD_CONTEST},
    [PHRASE_OVERWHELMING_LATIAS - 1] = {EC_WORD_INCREDIBLE, EC_POKEMON(LATIAS)},
    [PHRASE_COOL_LATIOS - 1]         = {EC_WORD_COOLNESS, EC_POKEMON(LATIOS)},
    [PHRASE_SUPER_HUSTLE - 1]        = {EC_WORD_SHINE, EC_WORD_CAN_WIN},
#endif
};

// Ruby keeps the screen, control and word data together in shared memory.
struct EasyChatScreen *const gEasyChatScreen = (struct EasyChatScreen *)(gSharedMem + 0x1000);

static const struct ScanlineEffectParams sEasyChatScanlineParams =
{
    &REG_BG3VOFS,
    SCANLINE_EFFECT_DMACNT_16BIT,
    1
};

static const u8 sEasyChatFrameIdsByType[] =
{
    [EASY_CHAT_TYPE_PROFILE]                 = FRAMEID_GENERAL_2x2,
    [EASY_CHAT_TYPE_BATTLE_START]            = FRAMEID_GENERAL_2x3,
    [EASY_CHAT_TYPE_BATTLE_WON]              = FRAMEID_GENERAL_2x3,
    [EASY_CHAT_TYPE_BATTLE_LOST]             = FRAMEID_GENERAL_2x3,
    [EASY_CHAT_TYPE_MAIL]                    = FRAMEID_MAIL,
    [EASY_CHAT_TYPE_INTERVIEW]               = FRAMEID_INTERVIEW,
    [EASY_CHAT_TYPE_BARD_SONG]               = FRAMEID_GENERAL_2x3,
    [EASY_CHAT_TYPE_FAN_CLUB]                = FRAMEID_INTERVIEW_SHOW_PERSON,
    [EASY_CHAT_TYPE_DUMMY_SHOW]              = FRAMEID_INTERVIEW_SHOW_PERSON,
    [EASY_CHAT_TYPE_TRENDY_PHRASE]           = FRAMEID_COMBINE_TWO_WORDS,
    [EASY_CHAT_TYPE_GABBY_AND_TY]            = FRAMEID_INTERVIEW_SHOW_PERSON,
    [EASY_CHAT_TYPE_CONTEST_INTERVIEW]       = FRAMEID_INTERVIEW_SHOW_PERSON,
    [EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW]  = FRAMEID_INTERVIEW_SHOW_PERSON,
    [EASY_CHAT_TYPE_GOOD_SAYING]             = FRAMEID_COMBINE_TWO_WORDS,
};

// The space after F selects the group for words outside A-Z.
static const u8 sEasyChatKeyboardAlphabet[NUM_ALPHABET_ROWS][16] =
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
    bool8 separateLines;
};

static const struct EasyChatPrompt sEasyChatPrompts[] =
{
    {gText_MakeYourProfileByCombining, gText_FourWordsOrPhrases, TRUE},
    {gText_CombineSixWordsOrPhrases, gText_MaxTwo12LetterPhrasesPerLine, TRUE},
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
#if ITALIAN || FRENCH
    {gText_TheBardsSong2, gText_IsAsShownOkay, TRUE},
#else
    {gText_TheBardsSong2, gText_IsAsShownOkay, FALSE},
#endif
    {gText_TheAnswer, gText_IsAsShownOkay, FALSE},
    {gText_TheTrendySaying, gText_IsAsShownOkay, TRUE},
    {gText_CombineTwoWordsOrPhrases2, gText_ToTeachHerAGoodSaying, TRUE},
    {gText_WithFourPhrases, gText_AndMakeAMessage2, TRUE},
};

static const u8 sEasyChatPromptPairsByType[][2] =
{
    [EASY_CHAT_TYPE_PROFILE]                 = { 0,  6},
    [EASY_CHAT_TYPE_BATTLE_START]            = { 1,  7},
    [EASY_CHAT_TYPE_BATTLE_WON]              = { 1,  8},
    [EASY_CHAT_TYPE_BATTLE_LOST]             = { 1,  9},
    [EASY_CHAT_TYPE_MAIL]                    = { 2, 10},
    [EASY_CHAT_TYPE_INTERVIEW]               = {16, 13},
    [EASY_CHAT_TYPE_BARD_SONG]               = { 4, 12},
    [EASY_CHAT_TYPE_FAN_CLUB]                = { 3, 13},
    [EASY_CHAT_TYPE_DUMMY_SHOW]              = { 3, 13},
    [EASY_CHAT_TYPE_TRENDY_PHRASE]           = { 5, 14},
    [EASY_CHAT_TYPE_GABBY_AND_TY]            = { 3, 13},
    [EASY_CHAT_TYPE_CONTEST_INTERVIEW]       = { 3, 13},
    [EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW]  = { 3, 13},
    [EASY_CHAT_TYPE_GOOD_SAYING]             = {15, 13},
};

static void InitEasyChatScreen(void);
static void InitEasyChatScreenStruct(void);
static void SetUnlockedEasyChatGroups(void);
void InitAlphabetKeyboardGroupIds(void);
void InitEasyChatPromptText(void);
void StartEasyChatFunction(void (*)(void));
void ShowEasyChatTitleAndPortrait(void);
static void VBlankCB_EasyChatScreen(void);
static void CB2_EasyChatScreen(void);
void WaitForEasyChatFadeIn(void);
void RestoreEasyChatPhraseInput(void);
static void HandleEasyChatInput_Phrase(void);
static void DoDeleteAllButton(void);
static void StartConfirmExitPrompt(void);
static void TryConfirmWords(void);
static void OpenKeyboard(void);
static void HandleEasyChatInput_Keyboard(void);
static void CloseKeyboard(void);
static void SwitchKeyboardMode(void);
static void OpenWordSelect(void);
static void HandleEasyChatInput_WordSelect(void);
static void CloseWordSelect(void);
static void ReturnToKeyboard(void);
void ScrollEasyChatList(void);
static void ExitEasyChatScreen(void);
void ResetLongWordRestriction(void);
bool8 MoveMainCursor(void);
static bool8 MoveKeyboardCursor(void);
static void ReduceToValidKeyboardColumn(void);
static void SelectKeyboardGroup(void);
static bool8 MoveWordSelectCursor(void);
static void ReduceToValidWordSelectColumn(void);
static void ResetCurrentPhrase(void);
static void SaveCurrentPhrase(void);
static bool8 SelectNewWord(void);
static void ResetCurrentPhraseToSaved(void);
void SetCurrentPhraseWord(u16, u16);
static u8 DidPhraseChange(void);
static bool8 IsCurrentPhraseEmpty(void);
bool8 DidPlayerInputMysteryEventPhrase(void);
static u8 DidPlayerInputABerryMasterWifePhrase(void);
static void BufferCurrentPhraseToStringVar2(void);
static void ClosePrompt(void);
void LoadEasyChatGfx(void);

void SetMainCursorState(u8);
void CreateRectangleCursorSprites(void);
void DestroyRectangleCursorSprites(void);
void SetWordSelectCursorVisibility(u8);

void HideScrollAndPageIndicators(void);
void SetScrollAndPageIndicatorMode(u8);

void CreateInterviewSceneSprites(u8, u8);
void CreateModeWindowSprite(void);
void UpdateModeWindowAnim(void);
void SetModeWindowAnimForVisibility(u8);
void InitEasyChatBgs(void);
void PrintEasyChatStdMessage(u8);
void PrintTitle(u8);
void PrintCurrentPhrase(void);
void PrintCurrentPhraseAsText(void);
void ClearPhraseWindow(void);
void PrintKeyboardText(void);
void RestoreKeyboardScrollOffset(void);
void ResetLowerWindowScroll(void);
void ClearWordSelectWindow(void);
void PrintInitialWordSelectText(void);
void PrintWordSelectRowsDuringScroll(void);
void PrintKeyboardRowsDuringScroll(void);
void InitLowerWindowScroll(u8);
bool8 UpdateLowerWindowScroll(void);
void ResetLowerWindowAnimState(void);
u8 RunKeyboardOpenAnimation(void);
u8 RunKeyboardCloseAnimation(void);
u8 RunKeyboardModeSwitchCloseAnimation(void);
u8 RunKeyboardModeSwitchOpenAnimation(void);
u8 RunWordSelectOpenAnimation(void);
u8 RunReturnToKeyboardAnimation(void);
u8 RunWordSelectCloseAnimation(void);
void CopyLowerWindowAnimToVram(void);
void UpdateEasyChatScanlineEffect(void);
void SetUnlockedWordsByAlphabet(void);
void LoadEasyChatStrings(void);
void SetSelectedWordGroup(void);
u8 *CopyEasyChatWordPadded(u8 *, u16, u16);

void ShowEasyChatScreen(void)
{
    u16 i;
    u16 *words;
    struct MauvilleManBard *bard;
    u8 displayedPersonType = EASY_CHAT_PERSON_DISPLAY_NONE;
    switch (gSpecialVar_0x8004)
    {
    case EASY_CHAT_TYPE_PROFILE:
        words = gSaveBlock1.easyChatProfile;
        break;
    case EASY_CHAT_TYPE_BATTLE_START:
        words = gSaveBlock1.easyChatBattleStart;
        break;
    case EASY_CHAT_TYPE_BATTLE_WON:
        words = gSaveBlock1.easyChatBattleWon;
        break;
    case EASY_CHAT_TYPE_BATTLE_LOST:
        words = gSaveBlock1.easyChatBattleLost;
        break;
    case EASY_CHAT_TYPE_MAIL:
        words = gSaveBlock1.mail[gSpecialVar_0x8005].words;
        break;
    case EASY_CHAT_TYPE_BARD_SONG:
        bard = &gSaveBlock1.oldMan.bard;
        for (i = 0; i < NUM_BARD_SONG_WORDS; i ++)
            bard->newSongLyrics[i] = bard->songLyrics[i];

        words = bard->newSongLyrics;
        break;
    case EASY_CHAT_TYPE_INTERVIEW:
        // Fan Club Letter and Recent Happenings share this six-word field.
        words = gSaveBlock1.tvShows[gSpecialVar_0x8005].fanclubLetter.words;
        displayedPersonType = gSpecialVar_0x8006;
        break;
    case EASY_CHAT_TYPE_FAN_CLUB:
        words = &gSaveBlock1.tvShows[gSpecialVar_0x8005].fanclubOpinions.words[gSpecialVar_0x8006];
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case EASY_CHAT_TYPE_DUMMY_SHOW:
        words = gSaveBlock1.tvShows[gSpecialVar_0x8005].dummy.words;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_MALE;
        break;
    case EASY_CHAT_TYPE_TRENDY_PHRASE:
        words = NULL;
        break;
    case EASY_CHAT_TYPE_GABBY_AND_TY:
        words = gSaveBlock1.gabbyAndTyData.quote;
        *words = EC_EMPTY_WORD;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case EASY_CHAT_TYPE_CONTEST_INTERVIEW:
        words = &gSaveBlock1.tvShows[gSpecialVar_0x8005].bravoTrainer.words[gSpecialVar_0x8006];
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_MALE;
        break;
    case EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW:
        words = gSaveBlock1.tvShows[gSpecialVar_0x8005].bravoTrainerTower.words;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case EASY_CHAT_TYPE_GOOD_SAYING:
        gEasyChatScreen->temporaryPhrase[0] = EC_EMPTY_WORD;
        gEasyChatScreen->temporaryPhrase[1] = EC_EMPTY_WORD;
        words = gEasyChatScreen->temporaryPhrase;
        break;
    default:
        return;
    }
    DoEasyChatScreen(gSpecialVar_0x8004, words, CB2_ReturnToFieldContinueScript, displayedPersonType);
}

void DoEasyChatScreen(u8 type, u16 *words, MainCallback exitCallback, u8 displayedPersonType)
{
    gEasyChatScreen->exitCallback = exitCallback;
    gEasyChatScreen->savedPhrase = words;
    gEasyChatScreen->type = type;
    gEasyChatScreen->displayedPersonType = displayedPersonType;
    if (type == EASY_CHAT_TYPE_TRENDY_PHRASE)
    {
        gEasyChatScreen->savedPhrase = gEasyChatScreen->temporaryPhrase;
        gEasyChatScreen->temporaryPhrase[0] = gSaveBlock1.dewfordTrends[0].words[0];
        gEasyChatScreen->temporaryPhrase[1] = gSaveBlock1.dewfordTrends[0].words[1];
    }
    SetMainCallback2(InitEasyChatScreen);
}

static void InitEasyChatScreen(void)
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
        UpdateEasyChatScanlineEffect();
        ScanlineEffect_SetParams(sEasyChatScanlineParams);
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
        CreateModeWindowSprite();
        break;
    case 6:
        ShowEasyChatTitleAndPortrait();
        StartEasyChatFunction(WaitForEasyChatFadeIn);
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

static void InitEasyChatScreenStruct(void)
{
    gEasyChatScreen->frameId = sEasyChatFrameIdsByType[gEasyChatScreen->type];
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
        gEasyChatScreen->maxWords = 4;
        gEasyChatScreen->numColumns = 2;
        gEasyChatScreen->numRows = 2;
        gEasyChatScreen->phraseFrameLeft = 5;
        gEasyChatScreen->phraseFrameTop = 4;
        break;
    case FRAMEID_INTERVIEW:
        gEasyChatScreen->maxWords = 4;
        gEasyChatScreen->numColumns = 1;
        gEasyChatScreen->numRows = 4;
        gEasyChatScreen->phraseFrameLeft = 16;
        gEasyChatScreen->phraseFrameTop = 2;
        break;
    case FRAMEID_GENERAL_2x3:
        gEasyChatScreen->maxWords = EASY_CHAT_BATTLE_WORDS_COUNT;
        gEasyChatScreen->numColumns = 2;
        gEasyChatScreen->numRows = 3;
        gEasyChatScreen->phraseFrameLeft = 4;
        gEasyChatScreen->phraseFrameTop = 3;
        break;
    case FRAMEID_MAIL:
        gEasyChatScreen->maxWords = MAIL_WORDS_COUNT;
        gEasyChatScreen->numColumns = 2;
        gEasyChatScreen->numRows = 5;
        gEasyChatScreen->phraseFrameLeft = 4;
        gEasyChatScreen->phraseFrameTop = 0;
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        gEasyChatScreen->maxWords = 1;
        gEasyChatScreen->numColumns = 1;
        gEasyChatScreen->numRows = 1;
        gEasyChatScreen->phraseFrameLeft = 16;
        gEasyChatScreen->phraseFrameTop = 4;
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        gEasyChatScreen->maxWords = 2;
        gEasyChatScreen->numColumns = 2;
        gEasyChatScreen->numRows = 1;
        gEasyChatScreen->phraseFrameLeft = 5;
        gEasyChatScreen->phraseFrameTop = 3;
        break;
    }
    gEasyChatScreen->mainCursorRow = 0;
    gEasyChatScreen->mainCursorColumn = 0;
    gEasyChatScreen->mainCursorMoved = 0;
    gEasyChatScreen->inAlphabetMode = 0;
    gEasyChatScreen->scrollOffset = 0;
    gEasyChatScreen->scrollSpeedMagnitude = 2;
    SetUnlockedEasyChatGroups();
    SetUnlockedWordsByAlphabet();
    LoadEasyChatStrings();
    ResetCurrentPhraseToSaved();
    InitAlphabetKeyboardGroupIds();
    InitEasyChatPromptText();
}

static void SetUnlockedEasyChatGroups(void)
{
    u16 i = 0;
    u16 row;
    u16 column;

    for (row = 0; ; row++)
    {
        for (column = 0; column < NUM_GROUP_NAME_COLUMNS; column++)
        {
            gEasyChatScreen->unlockedGroupIds[row][column] = i++;
            if (i == EC_GROUP_EVENTS)
                break;
        }
        if (i == EC_GROUP_EVENTS)
            break;
    }
    gEasyChatScreen->numUnlockedGroups = EC_GROUP_ADJECTIVES + 1;

    // Record which optional groups are unlocked before building the alphabet lists.
    while (i < EC_NUM_GROUPS)
    {
        if (IsEasyChatGroupUnlocked(i))
        {
            column++;
            if (column >= NUM_GROUP_NAME_COLUMNS)
            {
                row++;
                column = 0;
            }
            gEasyChatScreen->unlockedGroupIds[row][column] = i;
            gEasyChatScreen->optionalGroupUnlocked[i - EC_GROUP_EVENTS] = TRUE;
            gEasyChatScreen->numUnlockedGroups++;
        }
        else
        {
            gEasyChatScreen->optionalGroupUnlocked[i - EC_GROUP_EVENTS] = FALSE;
        }
        i++;
    }
    gEasyChatScreen->keyboardLastRow = (gEasyChatScreen->numUnlockedGroups + NUM_GROUP_NAME_COLUMNS - 1) / NUM_GROUP_NAME_COLUMNS;
}

void InitAlphabetKeyboardGroupIds(void)
{
    u8 i;
    u8 column;

    for (i = 0; i < ARRAY_COUNT(sEasyChatKeyboardAlphabet); i++)
    {
        const u8 *row = sEasyChatKeyboardAlphabet[i];

        for (column = 0; row[column] != EOS; column++)
        {
            if (row[column] != CHAR_SPACE)
                gEasyChatScreen->alphabetGroupIds[i][column] = row[column] - CHAR_A + 1;
            else
                gEasyChatScreen->alphabetGroupIds[i][column] = CHAR_SPACE;
        }
    }
}

void InitEasyChatPromptText(void)
{
    u8 *pointers[] =
    {
        gEasyChatScreen->instructionsText1, gEasyChatScreen->instructionsText2,
        gEasyChatScreen->confirmText1, gEasyChatScreen->confirmText2,
    };
    u8 *text;
    u16 i;

    for (i = 0; i < 2; i++)
    {
        const struct EasyChatPrompt *prompt = &sEasyChatPrompts[sEasyChatPromptPairsByType[gEasyChatScreen->type][i]];

        text = StringCopy(pointers[i * 2 + 0], prompt->text1);
        if (prompt->separateLines)
        {
            StringCopy(pointers[i * 2 + 1], prompt->text2);
        }
        else
        {
            *text++ = CHAR_SPACE;
            StringCopy(text, prompt->text2);
            *pointers[i * 2 + 1] = EOS;
        }
    }

    for (i = 0; i < 0x24; i++)
        gEasyChatScreen->unusedBuffer[i] = 0;
    gEasyChatScreen->unusedBuffer[i] = 0xFF;

    text = gEasyChatScreen->unusedClearText;
    text[0] = EXT_CTRL_CODE_BEGIN;
    text[1] = EXT_CTRL_CODE_CLEAR;
    text[2] = 0xE0;
    text[3] = EOS;
}

// Default profile phrase
static const u16 sDefaultProfileWords[EASY_CHAT_BATTLE_WORDS_COUNT - 2] = {
#if ENGLISH
    EC_WORD_I_AM,
    EC_WORD_A,
    EC_WORD_POKEMON,
    EC_WORD_GREAT,
#elif GERMAN
    EC_WORD_I_AM,
    EC_WORD_BIG,
    EC_WORD_IN,
    EC_WORD_POKEMON,
#elif ITALIAN
    EC_WORD_ABSENT,
    EC_WORD_LAY,
    EC_WORD_ALL,
    EC_WORD_POKEMON,
#elif FRENCH
    EC_WORD_ADORE,
    EC_WORD_CASE,
    EC_WORD_POKEMON,
    EC_EMPTY_WORD,
#elif SPANISH
    EC_WORD_ISN_T_IT_QUES,
    EC_WORD_BEING,
    EC_WORD_ALT_COLOR,
    EC_WORD_POKEMON,
#endif
};

static const u16 sDefaultBattleStartWords[EASY_CHAT_BATTLE_WORDS_COUNT] = {
#if ENGLISH || GERMAN
    EC_WORD_ARE,
    EC_WORD_YOU,
    EC_WORD_READY,
    EC_WORD_QUES,
    EC_WORD_HERE_I_COME,
    EC_WORD_EXCL,
#elif ITALIAN
    EC_WORD_WILL_BE_HERE,
    EC_WORD_WHERE,
    EC_WORD_STRONG,
    EC_WORD_QUES,
    EC_WORD_HERE_I_COME,
    EC_WORD_EXCL,
#elif FRENCH
    EC_WORD_APOLOGIZE,
    EC_WORD_EXCL,
    EC_WORD_HERE_I_COME,
    EC_WORD_EXCL,
    EC_EMPTY_WORD,
    EC_EMPTY_WORD,
#elif SPANISH
    EC_WORD_QUES_EXCL,
    EC_WORD_HAVE,
    EC_WORD_THOSE_ARE,
    EC_WORD_LIE,
    EC_WORD_FIGHTS,
    EC_WORD_QUES,
#endif
};

void InitEasyChatPhrases(void)
{
    u16 i, j;

    for (i = 0; i < ARRAY_COUNT(sDefaultProfileWords); i++)
        gSaveBlock1.easyChatProfile[i] = sDefaultProfileWords[i];

    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
        gSaveBlock1.easyChatBattleStart[i] = sDefaultBattleStartWords[i];

    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
    {
        gSaveBlock1.easyChatBattleWon[i] = EC_EMPTY_WORD;
        gSaveBlock1.easyChatBattleLost[i] = EC_EMPTY_WORD;
    }

    for (i = 0; i < MAIL_COUNT; i++)
    {
        for (j = 0; j < MAIL_WORDS_COUNT; j++)
            gSaveBlock1.mail[i].words[j] = EC_EMPTY_WORD;
    }

    // BUG: Clearing 64 bytes overwrites the 3 padding bytes after the 5-byte bitfield
    // and the first 56 bytes of oldMan. NewGameInitData calls SetMauvilleOldMan next.
    for (i = 0; i < 64; i++)
        gSaveBlock1.unlockedTrendySayings[i] = 0;
}

void StartEasyChatFunction(void (*func)(void))
{
    gEasyChatScreen->screenCallback = func;
    gEasyChatScreen->funcState = 0;
}

void InitKeyboardSelection(void)
{
    u16 i;

    if (gEasyChatScreen->inAlphabetMode == 0)
    {
        for (i = 0; i < gEasyChatScreen->keyboardLastRow; i++)
            gEasyChatScreen->keyboardRowLengths[i] = NUM_GROUP_NAME_COLUMNS;
        gEasyChatScreen->keyboardRowLengths[i - 1] = gEasyChatScreen->numUnlockedGroups % NUM_GROUP_NAME_COLUMNS;
        if (gEasyChatScreen->keyboardRowLengths[i - 1] == 0)
            gEasyChatScreen->keyboardRowLengths[i - 1] = NUM_GROUP_NAME_COLUMNS;
    }
    else
    {
        gEasyChatScreen->keyboardRowLengths[0] = NUM_ALPHABET_COLUMNS;
        gEasyChatScreen->keyboardRowLengths[1] = NUM_ALPHABET_COLUMNS - 1;
        gEasyChatScreen->keyboardRowLengths[2] = NUM_ALPHABET_COLUMNS;
        gEasyChatScreen->keyboardRowLengths[3] = NUM_ALPHABET_COLUMNS;
    }
    gEasyChatScreen->keyboardRow = 0;
    gEasyChatScreen->keyboardColumn = 0;
    gEasyChatScreen->keyboardScrollOffset = 0;
    gEasyChatScreen->inButtonWindow = 0;
    ResetLowerWindowScroll();
}

void InitWordSelectSelection(void)
{
    SetSelectedWordGroup();
    if (gEasyChatScreen->inAlphabetMode == 0)
    {
        u16 i;
        u8 groupId;

        groupId = gEasyChatScreen->selectedGroupId;
        gEasyChatScreen->numWordSelectRows = (gEasyChatScreen->numUnlockedWordsByGroup[groupId] + 1) / NUM_WORD_SELECT_COLUMNS;
        for (i = 0; i < gEasyChatScreen->numWordSelectRows; i++)
            gEasyChatScreen->wordSelectRowLengths[i] = NUM_WORD_SELECT_COLUMNS;
        i--;
        gEasyChatScreen->wordSelectRowLengths[i] = gEasyChatScreen->numUnlockedWordsByGroup[groupId] % NUM_WORD_SELECT_COLUMNS;
        if (gEasyChatScreen->wordSelectRowLengths[i] == 0)
            gEasyChatScreen->wordSelectRowLengths[i] = NUM_WORD_SELECT_COLUMNS;
    }
    else
    {
        u16 i;
        u8 groupId;

        groupId = gEasyChatScreen->selectedGroupId;
        gEasyChatScreen->numWordSelectRows = (gEasyChatScreen->numUnlockedAlphabetWords[groupId] + 1) / NUM_WORD_SELECT_COLUMNS;
        for (i = 0; i < gEasyChatScreen->numWordSelectRows; i++)
            gEasyChatScreen->wordSelectRowLengths[i] = NUM_WORD_SELECT_COLUMNS;
        i--;
        gEasyChatScreen->wordSelectRowLengths[i] = gEasyChatScreen->numUnlockedAlphabetWords[groupId] % NUM_WORD_SELECT_COLUMNS;
        if (gEasyChatScreen->wordSelectRowLengths[i] == 0)
            gEasyChatScreen->wordSelectRowLengths[i] = NUM_WORD_SELECT_COLUMNS;
    }
    gEasyChatScreen->wordSelectRow = 0;
    gEasyChatScreen->wordSelectColumn = 0;
    gEasyChatScreen->wordSelectScrollOffset = 0;
    ResetLowerWindowScroll();
}

void ShowEasyChatTitleAndPortrait(void)
{
    switch (gEasyChatScreen->type)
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
        PrintTitle(gEasyChatScreen->type);
        break;
    case EASY_CHAT_TYPE_INTERVIEW:
    case EASY_CHAT_TYPE_FAN_CLUB:
    case EASY_CHAT_TYPE_DUMMY_SHOW:
    case EASY_CHAT_TYPE_GABBY_AND_TY:
    case EASY_CHAT_TYPE_CONTEST_INTERVIEW:
    case EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW:
        PrintTitle(gEasyChatScreen->type);
        CreateInterviewSceneSprites(gEasyChatScreen->displayedPersonType, gEasyChatScreen->frameId);
        break;
    }
}

static void VBlankCB_EasyChatScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    CopyLowerWindowAnimToVram();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void CB2_EasyChatScreen(void)
{
    gEasyChatScreen->screenCallback();
    AnimateSprites();
    BuildOamBuffer();
    UpdateEasyChatScanlineEffect();
}

void WaitForEasyChatFadeIn(void)
{
    if (!UpdatePaletteFade())
        StartEasyChatFunction(RestoreEasyChatPhraseInput);
}

void RestoreEasyChatPhraseInput(void)
{
    HideScrollAndPageIndicators();
    SetMainCursorState(0);
    PrintEasyChatStdMessage(0);
    StartEasyChatFunction(HandleEasyChatInput_Phrase);
}

static void HandleEasyChatInput_Phrase(void)
{
    gEasyChatScreen->mainCursorMoved = MoveMainCursor();
    if (gEasyChatScreen->mainCursorMoved)
        PlaySE(SE_SELECT);
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (gEasyChatScreen->mainCursorRow == gEasyChatScreen->numRows)
        {
            switch (gEasyChatScreen->mainCursorColumn)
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
            gEasyChatScreen->selectedPhraseWordIndex = gEasyChatScreen->mainCursorRow * gEasyChatScreen->numColumns + gEasyChatScreen->mainCursorColumn;
            ResetLongWordRestriction();
            StartEasyChatFunction(OpenKeyboard);
            return;
        }
    }
    if (JOY_NEW(B_BUTTON))
    {
        StartEasyChatFunction(StartConfirmExitPrompt);
    }
}

static void DoDeleteAllButton(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        SetMainCursorState(2);
        if (gEasyChatScreen->type == EASY_CHAT_TYPE_BARD_SONG)
        {
            PrintEasyChatStdMessage(6);
            gEasyChatScreen->funcState = 100;
        }
        else
        {
            PrintEasyChatStdMessage(2);
            DisplayYesNoMenu(23, 8, 1);
            Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
            gEasyChatScreen->funcState++;
        }
        break;
    case 1:
        switch (Menu_ProcessYesNoInputNoWrap())
        {
        case 0:
            ResetCurrentPhrase();
            ClearPhraseWindow();
            PrintCurrentPhrase();
            gEasyChatScreen->funcState++;
            break;
        case MENU_B_PRESSED:
        case 1:
            gEasyChatScreen->funcState++;
            break;
        }
        break;
    case 2:
        ClosePrompt();
        StartEasyChatFunction(RestoreEasyChatPhraseInput);
        break;
    case 100:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
            StartEasyChatFunction(RestoreEasyChatPhraseInput);
        break;
    }
}

static void StartConfirmExitPrompt(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        SetMainCursorState(2);
        PrintEasyChatStdMessage(3);
        DisplayYesNoMenu(23, 8, 0);
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        if (gEasyChatScreen->type == EASY_CHAT_TYPE_TRENDY_PHRASE
         || gEasyChatScreen->type == EASY_CHAT_TYPE_MAIL
         || gEasyChatScreen->type == EASY_CHAT_TYPE_FAN_CLUB
         || gEasyChatScreen->type == EASY_CHAT_TYPE_DUMMY_SHOW
         || gEasyChatScreen->type == EASY_CHAT_TYPE_GABBY_AND_TY
         || gEasyChatScreen->type == EASY_CHAT_TYPE_CONTEST_INTERVIEW
         || gEasyChatScreen->type == EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW
         || gEasyChatScreen->type == EASY_CHAT_TYPE_INTERVIEW
         || gEasyChatScreen->type == EASY_CHAT_TYPE_GOOD_SAYING)
            gEasyChatScreen->funcState = 2;
        else
            gEasyChatScreen->funcState++;
        break;
    case 1:
        switch (Menu_ProcessYesNoInputNoWrap())
        {
        case 0:
            PrintEasyChatStdMessage(4);
            DisplayYesNoMenu(23, 8, 0);
            Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
            gEasyChatScreen->funcState++;
            break;
        case MENU_B_PRESSED:
        case 1:
            gEasyChatScreen->funcState = 0xFF;
            break;
        }
        break;
    case 2:
        switch (Menu_ProcessYesNoInputNoWrap())
        {
        case 0:
            gSpecialVar_Result = 0;
            StartEasyChatFunction(ExitEasyChatScreen);
            break;
        case MENU_B_PRESSED:
        case 1:
            gEasyChatScreen->funcState = 0xFF;
            break;
        }
        break;
    case 0xFF:
        Menu_DestroyCursor();
        ClosePrompt();
        StartEasyChatFunction(RestoreEasyChatPhraseInput);
        break;
    }
}

static void TryConfirmWords(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        SetMainCursorState(2);
        if (IsCurrentPhraseEmpty())
        {
            PrintEasyChatStdMessage(5);
            gEasyChatScreen->funcState = 10;
            break;
        }
        if (gEasyChatScreen->type == EASY_CHAT_TYPE_TRENDY_PHRASE)
        {
            if (DidPhraseChange() == 0)
            {
                PrintEasyChatStdMessage(8);
                gEasyChatScreen->funcState = 10;
                break;
            }
            if (gEasyChatScreen->currentPhrase[0] == EC_EMPTY_WORD || gEasyChatScreen->currentPhrase[1] == EC_EMPTY_WORD)
            {
                PrintEasyChatStdMessage(9);
                gEasyChatScreen->funcState = 10;
                break;
            }
        }
        if (gEasyChatScreen->type == EASY_CHAT_TYPE_MAIL && DidPhraseChange() == 0)
        {
            StartEasyChatFunction(StartConfirmExitPrompt);
        }
        else
        {
            PrintEasyChatStdMessage(1);
            PrintCurrentPhraseAsText();
            DisplayYesNoMenu(23, 8, 0);
            Menu_MoveCursor(MENU_CURSOR_DELTA_NONE);
            gEasyChatScreen->funcState++;
        }
        break;
    case 1:
        switch (Menu_ProcessYesNoInputNoWrap())
        {
        case 0:
            gSpecialVar_Result = (DidPhraseChange() != 0);
            SaveCurrentPhrase();
            if (gEasyChatScreen->type == EASY_CHAT_TYPE_PROFILE)
                gSpecialVar_0x8004 = DidPlayerInputMysteryEventPhrase();
            if (gEasyChatScreen->type == EASY_CHAT_TYPE_TRENDY_PHRASE)
            {
                // Submit the two words to Dewford Town.
                BufferCurrentPhraseToStringVar2();
                gSpecialVar_0x8004 = TrySetTrendyPhrase(gEasyChatScreen->temporaryPhrase);
            }
            if (gEasyChatScreen->type == EASY_CHAT_TYPE_GOOD_SAYING)
            {
                if (gEasyChatScreen->currentPhrase[0] == EC_EMPTY_WORD || gEasyChatScreen->currentPhrase[1] == EC_EMPTY_WORD)
                    gSpecialVar_Result = 0;
                gSpecialVar_0x8004 = DidPlayerInputABerryMasterWifePhrase();
            }
            StartEasyChatFunction(ExitEasyChatScreen);
            break;
        case MENU_B_PRESSED:
        case 1:
            Menu_DestroyCursor();
            ClosePrompt();
            if (gEasyChatScreen->type == EASY_CHAT_TYPE_BARD_SONG && DidPhraseChange() != 0)
            {
                gEasyChatScreen->funcState = 100;
            }
            else
            {
                PrintCurrentPhrase();
                StartEasyChatFunction(RestoreEasyChatPhraseInput);
            }
            break;
        }
        break;
    case 10:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
            StartEasyChatFunction(RestoreEasyChatPhraseInput);
        break;
    case 100:
        PrintEasyChatStdMessage(7);
        gEasyChatScreen->funcState++;
        // fall through
    case 101:
        if (JOY_NEW(A_BUTTON))
            gEasyChatScreen->funcState++;
        break;
    case 102:
        ResetCurrentPhraseToSaved();
        PrintCurrentPhrase();
        StartEasyChatFunction(RestoreEasyChatPhraseInput);
        break;
    }
}

static void OpenKeyboard(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        SetMainCursorState(1);
        PrintEasyChatStdMessage(10);
        InitKeyboardSelection();
        PrintKeyboardText();
        ResetLowerWindowAnimState();
        gEasyChatScreen->funcState++;
        break;
    case 1:
        if (RunKeyboardOpenAnimation() != 0)
        {
            SetModeWindowAnimForVisibility(1);
            CreateRectangleCursorSprites();
            SetScrollAndPageIndicatorMode(0);
            StartEasyChatFunction(HandleEasyChatInput_Keyboard);
        }
        break;
    }
}

static void HandleEasyChatInput_Keyboard(void)
{
    gEasyChatScreen->keyboardCursorMoved = MoveKeyboardCursor();
    if (gEasyChatScreen->scrollChange != 0)
    {
        PlaySE(SE_SELECT);
        gEasyChatScreen->postScrollCallback = HandleEasyChatInput_Keyboard;
        StartEasyChatFunction(ScrollEasyChatList);
    }
    else
    {
        if (gEasyChatScreen->keyboardCursorMoved)
            PlaySE(SE_SELECT);
        if (JOY_NEW(A_BUTTON))
        {
            if (gEasyChatScreen->inButtonWindow != 0)
            {
                PlaySE(SE_SELECT);
                switch (gEasyChatScreen->keyboardRow)
                {
                case 1:
                    StartEasyChatFunction(SwitchKeyboardMode);
                    break;
                case 2:
                    if (gEasyChatScreen->type != EASY_CHAT_TYPE_BARD_SONG)
                    {
                        SetCurrentPhraseWord(gEasyChatScreen->selectedPhraseWordIndex, EC_EMPTY_WORD);
                        ResetLongWordRestriction();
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
                if (gEasyChatScreen->inAlphabetMode == 0
                 || gEasyChatScreen->numUnlockedAlphabetWords[gEasyChatScreen->alphabetGroupIds[gEasyChatScreen->keyboardRow][gEasyChatScreen->keyboardColumn]] != 0)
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

static void CloseKeyboard(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        DestroyRectangleCursorSprites();
        ResetLowerWindowAnimState();
        HideScrollAndPageIndicators();
        SetModeWindowAnimForVisibility(0);
        gEasyChatScreen->funcState++;
        break;
    case 1:
    case 2:
        gEasyChatScreen->funcState++;
        break;
    case 3:
        if (RunKeyboardCloseAnimation() != 0)
            gEasyChatScreen->funcState++;
        break;
    case 4:
        StartEasyChatFunction(RestoreEasyChatPhraseInput);
        break;
    }
}

static void SwitchKeyboardMode(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        DestroyRectangleCursorSprites();
        ResetLowerWindowAnimState();
        HideScrollAndPageIndicators();
        gEasyChatScreen->funcState++;
        UpdateModeWindowAnim();
        break;
    case 1:
        if (RunKeyboardModeSwitchCloseAnimation() != 0)
        {
            gEasyChatScreen->inAlphabetMode = !gEasyChatScreen->inAlphabetMode;
            InitKeyboardSelection();
            PrintKeyboardText();
            ResetLowerWindowAnimState();
            gEasyChatScreen->funcState++;
        }
        break;
    default:
        gEasyChatScreen->funcState++;
        break;
    case 8:
        if (RunKeyboardModeSwitchOpenAnimation() != 0)
        {
            CreateRectangleCursorSprites();
            SetScrollAndPageIndicatorMode(0);
            StartEasyChatFunction(HandleEasyChatInput_Keyboard);
        }
        break;
    }
}

static void OpenWordSelect(void)
{
    switch (gEasyChatScreen->funcState)
    {
    default:
        gEasyChatScreen->funcState++;
        break;
    case 8:
        SetModeWindowAnimForVisibility(0);
        DestroyRectangleCursorSprites();
        ClearWordSelectWindow();
        InitWordSelectSelection();
        HideScrollAndPageIndicators();
        ResetLowerWindowAnimState();
        gEasyChatScreen->funcState++;
        break;
    case 9:
        if (RunWordSelectOpenAnimation() != 0)
        {
            PrintInitialWordSelectText();
            gEasyChatScreen->funcState++;
        }
        break;
    case 10:
        SetWordSelectCursorVisibility(1);
        SetScrollAndPageIndicatorMode(1);
        StartEasyChatFunction(HandleEasyChatInput_WordSelect);
        break;
    case 11:
        break;
    }
}

static void HandleEasyChatInput_WordSelect(void)
{
    gEasyChatScreen->wordSelectCursorMoved = MoveWordSelectCursor();
    if (gEasyChatScreen->scrollChange != 0)
    {
        PlaySE(SE_SELECT);
        gEasyChatScreen->postScrollCallback = HandleEasyChatInput_WordSelect;
        StartEasyChatFunction(ScrollEasyChatList);
    }
    else
    {
        if (gEasyChatScreen->wordSelectCursorMoved)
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

static void CloseWordSelect(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        if (!SelectNewWord())
        {
            StartEasyChatFunction(HandleEasyChatInput_WordSelect);
        }
        else
        {
            HideScrollAndPageIndicators();
            SetWordSelectCursorVisibility(0);
            gEasyChatScreen->funcState++;
        }
        break;
    case 1:
        gEasyChatScreen->funcState++;
        break;
    case 2:
        ResetLowerWindowAnimState();
        gEasyChatScreen->funcState++;
        break;
    case 3:
        if (RunWordSelectCloseAnimation() != 0)
            gEasyChatScreen->funcState++;
        break;
    case 4:
        if (gEasyChatScreen->type == EASY_CHAT_TYPE_BARD_SONG && DidPhraseChange() != 0)
            StartEasyChatFunction(TryConfirmWords);
        else
            StartEasyChatFunction(RestoreEasyChatPhraseInput);
        break;
    }
}

static void ReturnToKeyboard(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        SetWordSelectCursorVisibility(0);
        HideScrollAndPageIndicators();
        gEasyChatScreen->funcState++;
        break;
    case 1:
        ClearWordSelectWindow();
        ResetLowerWindowAnimState();
        gEasyChatScreen->funcState++;
        break;
    case 2:
        if (RunReturnToKeyboardAnimation() != 0)
        {
            SetModeWindowAnimForVisibility(1);
            RestoreKeyboardScrollOffset();
            gEasyChatScreen->funcState++;
        }
        break;
    case 3:
        CreateRectangleCursorSprites();
        SetScrollAndPageIndicatorMode(0);
        gEasyChatScreen->funcState++;
        break;
    case 4:
        PrintKeyboardText();
        StartEasyChatFunction(HandleEasyChatInput_Keyboard);
        break;
    }
}

void ScrollEasyChatList(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        if (gEasyChatScreen->postScrollCallback == HandleEasyChatInput_Keyboard)
            PrintKeyboardRowsDuringScroll();
        else
            PrintWordSelectRowsDuringScroll();
        InitLowerWindowScroll(gEasyChatScreen->scrollSpeedMagnitude);
        gEasyChatScreen->funcState++;
        break;
    case 1:
        if (UpdateLowerWindowScroll())
        {
            if (gEasyChatScreen->postScrollCallback == HandleEasyChatInput_Keyboard)
            {
                PrintKeyboardRowsDuringScroll();
                gEasyChatScreen->keyboardScrollOffset += gEasyChatScreen->scrollChange;
                ReduceToValidKeyboardColumn();
                gEasyChatScreen->keyboardCursorMoved = TRUE;
            }
            else
            {
                gEasyChatScreen->wordSelectScrollOffset += gEasyChatScreen->scrollChange;
                ReduceToValidWordSelectColumn();
                gEasyChatScreen->wordSelectCursorMoved = 1;
            }
            gEasyChatScreen->scrollSpeedMagnitude = 2;
            StartEasyChatFunction(gEasyChatScreen->postScrollCallback);
        }
        break;
    }
}

static void ExitEasyChatScreen(void)
{
    switch (gEasyChatScreen->funcState)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gEasyChatScreen->funcState++;
        break;
    case 1:
        if (!UpdatePaletteFade())
            SetMainCallback2(gEasyChatScreen->exitCallback);
        break;
    }
}

void ResetLongWordRestriction(void)
{
    if (gEasyChatScreen->type == EASY_CHAT_TYPE_BATTLE_START
     && gEasyChatScreen->longWordCountsByRow[gEasyChatScreen->mainCursorRow] == 2
     && GetEasyChatWordStringLength(gEasyChatScreen->currentPhrase[gEasyChatScreen->selectedPhraseWordIndex]) != 7)
        gEasyChatScreen->restrictLongWords = 1;
    else
        gEasyChatScreen->restrictLongWords = 0;

    // This unconditional reset disables the seven-character word restriction above.
    gEasyChatScreen->restrictLongWords = 0;
}

bool8 MoveMainCursor(void)
{
    bool8 pressedUpDown = FALSE;
    u8 phraseWordIndex;

    if (JOY_NEW(START_BUTTON))
    {
        gEasyChatScreen->mainCursorRow = gEasyChatScreen->numRows;
        gEasyChatScreen->mainCursorColumn = 2;
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_UP))
    {
        gEasyChatScreen->mainCursorRow--;
        if (gEasyChatScreen->mainCursorRow < 0)
            gEasyChatScreen->mainCursorRow = gEasyChatScreen->numRows;
        pressedUpDown = TRUE;
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        gEasyChatScreen->mainCursorRow++;
        if (gEasyChatScreen->mainCursorRow > gEasyChatScreen->numRows)
            gEasyChatScreen->mainCursorRow = 0;
        pressedUpDown = TRUE;
    }

    if (pressedUpDown)
    {
        if (gEasyChatScreen->frameId == FRAMEID_INTERVIEW_SHOW_PERSON)
        {
            if (gEasyChatScreen->mainCursorRow == gEasyChatScreen->numRows)
                gEasyChatScreen->mainCursorColumn = 2;
            else
                gEasyChatScreen->mainCursorColumn = 0;
            return TRUE;
        }
        else
        {
            if (gEasyChatScreen->mainCursorColumn >= gEasyChatScreen->numColumns)
                gEasyChatScreen->mainCursorColumn = gEasyChatScreen->numColumns - 1;
            if (gEasyChatScreen->mainCursorRow != gEasyChatScreen->numRows)
            {
                phraseWordIndex = gEasyChatScreen->mainCursorRow * gEasyChatScreen->numColumns + gEasyChatScreen->mainCursorColumn;
                if (phraseWordIndex >= gEasyChatScreen->maxWords)
                    gEasyChatScreen->mainCursorColumn = phraseWordIndex - gEasyChatScreen->maxWords;
            }
            return TRUE;
        }
    }
    else
    {
        if (JOY_REPEAT(DPAD_LEFT))
        {
            if (--gEasyChatScreen->mainCursorColumn < 0)
            {
                if (gEasyChatScreen->mainCursorRow == gEasyChatScreen->numRows)
                {
                    gEasyChatScreen->mainCursorColumn = 2;
                }
                else
                {
                    gEasyChatScreen->mainCursorColumn = gEasyChatScreen->numColumns - 1;
                    phraseWordIndex = gEasyChatScreen->mainCursorRow * gEasyChatScreen->numColumns + gEasyChatScreen->mainCursorColumn;
                    if (phraseWordIndex >= gEasyChatScreen->maxWords)
                        gEasyChatScreen->mainCursorColumn = phraseWordIndex - gEasyChatScreen->maxWords;
                }
            }
            return TRUE;
        }
        if (JOY_REPEAT(DPAD_RIGHT))
        {
            if (gEasyChatScreen->mainCursorRow == gEasyChatScreen->numRows)
            {
                if (++gEasyChatScreen->mainCursorColumn > 2)
                    gEasyChatScreen->mainCursorColumn = 0;
            }
            else
            {
                if (++gEasyChatScreen->mainCursorColumn >= gEasyChatScreen->numColumns)
                    gEasyChatScreen->mainCursorColumn = 0;
                phraseWordIndex = gEasyChatScreen->mainCursorRow * gEasyChatScreen->numColumns + gEasyChatScreen->mainCursorColumn;
                if (phraseWordIndex >= gEasyChatScreen->maxWords)
                    gEasyChatScreen->mainCursorColumn = phraseWordIndex - gEasyChatScreen->maxWords;
            }
            return TRUE;
        }
    }
    return FALSE;
}

static bool8 MoveKeyboardCursor(void)
{
    bool8 pressedLeftRight = FALSE;
    bool8 pressedUpDown;

    if (gEasyChatScreen->inButtonWindow != 0)
    {
        if (JOY_REPEAT(DPAD_UP))
        {
            gEasyChatScreen->keyboardRow--;
            if (gEasyChatScreen->keyboardRow < 1)
                gEasyChatScreen->keyboardRow = NUM_BUTTON_ROWS;
            return TRUE;
        }
        else if (JOY_REPEAT(DPAD_DOWN))
        {
            gEasyChatScreen->keyboardRow++;
            if (gEasyChatScreen->keyboardRow > NUM_BUTTON_ROWS)
                gEasyChatScreen->keyboardRow = 1;
            return TRUE;
        }
    }
    else
    {
        if (gEasyChatScreen->inAlphabetMode == 1)
        {
            pressedUpDown = FALSE;

            if (JOY_REPEAT(DPAD_UP))
            {
                gEasyChatScreen->keyboardRow--;
                if (gEasyChatScreen->keyboardRow < 0)
                    gEasyChatScreen->keyboardRow = NUM_ALPHABET_ROWS - 1;
                pressedUpDown = TRUE;
            }
            else if (JOY_REPEAT(DPAD_DOWN))
            {
                gEasyChatScreen->keyboardRow++;
                if (gEasyChatScreen->keyboardRow >= NUM_ALPHABET_ROWS)
                    gEasyChatScreen->keyboardRow = 0;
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
            gEasyChatScreen->scrollChange = 0;

            if (JOY_REPEAT(DPAD_UP))
            {
                if (gEasyChatScreen->keyboardRow == 0)
                    return FALSE;
                gEasyChatScreen->keyboardRow--;
                if (gEasyChatScreen->keyboardRow < gEasyChatScreen->keyboardScrollOffset)
                    gEasyChatScreen->scrollChange = -1;
                pressedUpDown = TRUE;
            }
            else if (JOY_REPEAT(DPAD_DOWN))
            {
                if (gEasyChatScreen->keyboardRow >= gEasyChatScreen->keyboardLastRow - 1)
                    return FALSE;
                gEasyChatScreen->keyboardRow++;
                if (gEasyChatScreen->keyboardRow > gEasyChatScreen->keyboardScrollOffset + NUM_GROUP_NAME_ROWS - 1)
                    gEasyChatScreen->scrollChange = 1;
                pressedUpDown = TRUE;
            }

            if (pressedUpDown)
            {
                if (gEasyChatScreen->scrollChange == 0)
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
        if (gEasyChatScreen->keyboardColumn != 0)
            gEasyChatScreen->keyboardColumn--;
        else
            gEasyChatScreen->keyboardColumn = gEasyChatScreen->keyboardRowLengths[gEasyChatScreen->keyboardRow];
        pressedLeftRight = TRUE;
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (gEasyChatScreen->inButtonWindow != 0
         || gEasyChatScreen->keyboardColumn == gEasyChatScreen->keyboardRowLengths[gEasyChatScreen->keyboardRow])
            gEasyChatScreen->keyboardColumn = 0;
        else
            gEasyChatScreen->keyboardColumn++;
        pressedLeftRight = TRUE;
    }

    if (pressedLeftRight)
    {
        s8 wasInButtonWindow = gEasyChatScreen->inButtonWindow;

        gEasyChatScreen->inButtonWindow = (gEasyChatScreen->keyboardColumn == gEasyChatScreen->keyboardRowLengths[gEasyChatScreen->keyboardRow]);
        if (gEasyChatScreen->inButtonWindow != 0)
        {
            gEasyChatScreen->keyboardRow -= gEasyChatScreen->keyboardScrollOffset;
            if (gEasyChatScreen->keyboardRow == 0)
            {
                gEasyChatScreen->keyboardRow = 1;
                gEasyChatScreen->keyboardColumn = gEasyChatScreen->keyboardRowLengths[gEasyChatScreen->keyboardRow];
            }
        }
        else if (wasInButtonWindow != 0)
        {
            gEasyChatScreen->keyboardRow += gEasyChatScreen->keyboardScrollOffset;
            if (gEasyChatScreen->keyboardColumn != 0)
                gEasyChatScreen->keyboardColumn = gEasyChatScreen->keyboardRowLengths[gEasyChatScreen->keyboardRow] - 1;
        }
        return TRUE;
    }

    return FALSE;
}

static void ReduceToValidKeyboardColumn(void)
{
    if (gEasyChatScreen->keyboardColumn >= gEasyChatScreen->keyboardRowLengths[gEasyChatScreen->keyboardRow])
        gEasyChatScreen->keyboardColumn = gEasyChatScreen->keyboardRowLengths[gEasyChatScreen->keyboardRow] - 1;
}

static void SelectKeyboardGroup(void)
{
    if (gEasyChatScreen->inAlphabetMode == 0)
        gEasyChatScreen->selectedGroupId = gEasyChatScreen->unlockedGroupIds[gEasyChatScreen->keyboardRow][gEasyChatScreen->keyboardColumn];
    else
        gEasyChatScreen->selectedGroupId = gEasyChatScreen->alphabetGroupIds[gEasyChatScreen->keyboardRow][gEasyChatScreen->keyboardColumn];
}

static bool8 MoveWordSelectCursor(void)
{
    bool8 pressedUpDown = FALSE;

    gEasyChatScreen->scrollChange = 0;
    if (JOY_REPEAT(DPAD_UP))
    {
        if (gEasyChatScreen->wordSelectRow == 0)
            return FALSE;
        gEasyChatScreen->wordSelectRow--;
        if (gEasyChatScreen->wordSelectRow < gEasyChatScreen->wordSelectScrollOffset)
        {
            gEasyChatScreen->scrollChange = -1;
            return FALSE;
        }
        pressedUpDown = TRUE;
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (gEasyChatScreen->wordSelectRow >= gEasyChatScreen->numWordSelectRows - 1)
            return FALSE;
        gEasyChatScreen->wordSelectRow++;
        if (gEasyChatScreen->wordSelectRow >= gEasyChatScreen->wordSelectScrollOffset + NUM_WORD_SELECT_ROWS)
        {
            gEasyChatScreen->scrollChange = 1;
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
        gEasyChatScreen->wordSelectColumn--;
        if (gEasyChatScreen->wordSelectColumn < 0)
            gEasyChatScreen->wordSelectColumn = gEasyChatScreen->wordSelectRowLengths[gEasyChatScreen->wordSelectRow] - 1;
        return TRUE;
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        gEasyChatScreen->wordSelectColumn++;
        if (gEasyChatScreen->wordSelectColumn >= gEasyChatScreen->wordSelectRowLengths[gEasyChatScreen->wordSelectRow])
            gEasyChatScreen->wordSelectColumn = 0;
        return TRUE;
    }

    if (JOY_NEW(START_BUTTON))
    {
        if (gEasyChatScreen->wordSelectScrollOffset != 0)
        {
            gEasyChatScreen->scrollChange = -gEasyChatScreen->wordSelectScrollOffset;
            if (gEasyChatScreen->scrollChange < -NUM_WORD_SELECT_ROWS)
                gEasyChatScreen->scrollChange = -NUM_WORD_SELECT_ROWS;
        }
        gEasyChatScreen->wordSelectRow += gEasyChatScreen->scrollChange;
        gEasyChatScreen->scrollSpeedMagnitude = 4;
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        if (gEasyChatScreen->wordSelectScrollOffset < gEasyChatScreen->numWordSelectRows - NUM_WORD_SELECT_ROWS)
        {
            gEasyChatScreen->scrollChange = gEasyChatScreen->numWordSelectRows - NUM_WORD_SELECT_ROWS - gEasyChatScreen->wordSelectScrollOffset;
            if (gEasyChatScreen->scrollChange > NUM_WORD_SELECT_ROWS)
                gEasyChatScreen->scrollChange = NUM_WORD_SELECT_ROWS;
        }
        gEasyChatScreen->wordSelectRow += gEasyChatScreen->scrollChange;
        gEasyChatScreen->scrollSpeedMagnitude = 4;
    }

    return FALSE;
}

static void ReduceToValidWordSelectColumn(void)
{
    if (gEasyChatScreen->wordSelectColumn >= gEasyChatScreen->wordSelectRowLengths[gEasyChatScreen->wordSelectRow])
        gEasyChatScreen->wordSelectColumn = gEasyChatScreen->wordSelectRowLengths[gEasyChatScreen->wordSelectRow] - 1;
}

static void ResetCurrentPhrase(void)
{
    u16 i;

    for (i = 0; i < gEasyChatScreen->maxWords; i++)
        SetCurrentPhraseWord(i, EC_EMPTY_WORD);
}

static void SaveCurrentPhrase(void)
{
    u16 i;
    for (i = 0; i < gEasyChatScreen->maxWords; i++)
        gEasyChatScreen->savedPhrase[i] = gEasyChatScreen->currentPhrase[i];
}

static bool8 SelectNewWord(void)
{
    u16 easyChatWord = gEasyChatScreen->selectedGroupWords[gEasyChatScreen->wordSelectRow][gEasyChatScreen->wordSelectColumn];

    if (gEasyChatScreen->restrictLongWords != 0
     && gEasyChatScreen->longWordCountsByRow[gEasyChatScreen->mainCursorRow] > 1
     && GetEasyChatWordStringLength(easyChatWord) == 7)
        return FALSE;

    SetCurrentPhraseWord(gEasyChatScreen->selectedPhraseWordIndex, easyChatWord);
    PrintCurrentPhrase();
    return TRUE;
}

static void ResetCurrentPhraseToSaved(void)
{
    u16 wordIndex = 0;
    u16 i, j;

    // BUG: Mail has nine words, but the 5 by 2 grid copies a tenth word past both arrays.
    for (i = 0; i < gEasyChatScreen->numRows; i++)
    {
        gEasyChatScreen->longWordCountsByRow[i] = 0;
        for (j = 0; j < gEasyChatScreen->numColumns; j++)
        {
            gEasyChatScreen->currentPhrase[wordIndex] = gEasyChatScreen->savedPhrase[wordIndex];
            gEasyChatScreen->phraseWordSpacing[i][j] = 0;
            wordIndex++;
        }
    }
}

void SetCurrentPhraseWord(u16 index, u16 easyChatWord)
{
    u16 row = index / gEasyChatScreen->numColumns;
    u16 column = index % gEasyChatScreen->numColumns;
    u16 oldWordLength = GetEasyChatWordStringLength(gEasyChatScreen->currentPhrase[index]);
    u16 newWordLength = GetEasyChatWordStringLength(easyChatWord);

    if (oldWordLength == 7)
    {
        if (newWordLength != 7)
            gEasyChatScreen->longWordCountsByRow[row]--;
    }
    else
    {
        if (newWordLength == 7)
            gEasyChatScreen->longWordCountsByRow[row]++;
    }
    newWordLength = 0;
    gEasyChatScreen->phraseWordSpacing[row][column] = newWordLength;
    gEasyChatScreen->currentPhrase[index] = easyChatWord;
}

static u8 DidPhraseChange(void)
{
    u16 changedWordCount = 0;
    u16 i;
    u8 *savedWordText;
    u8 *currentWordText;

    for (i = 0; i < gEasyChatScreen->maxWords; i++)
    {
        CopyEasyChatWordPadded(gEasyChatScreen->wordPrintBuffer, gEasyChatScreen->savedPhrase[i], 0);
        CopyEasyChatWordPadded(gEasyChatScreen->wordCompareBuffer, gEasyChatScreen->currentPhrase[i], 0);
        savedWordText = gEasyChatScreen->wordPrintBuffer;
        currentWordText = gEasyChatScreen->wordCompareBuffer;
        while (*savedWordText == *currentWordText && *savedWordText != EOS)
        {
            savedWordText++;
            currentWordText++;
        }
        if (*savedWordText != *currentWordText)
            changedWordCount++;
    }
    return changedWordCount;
}

static bool8 IsCurrentPhraseEmpty(void)
{
    u16 i;

    for (i = 0; i < gEasyChatScreen->maxWords; i++)
    {
        if (gEasyChatScreen->currentPhrase[i] != EC_EMPTY_WORD)
            return FALSE;
    }

    return TRUE;
}

bool8 DidPlayerInputMysteryEventPhrase(void)
{
    u16 i;
    u8 *inputWordText;
    u8 *expectedWordText;

    for (i = 0; i < ARRAY_COUNT(sMysteryEventPhrase); i++)
    {
        CopyEasyChatWordPadded(gEasyChatScreen->wordPrintBuffer, gEasyChatScreen->currentPhrase[i], 0);
        CopyEasyChatWordPadded(gEasyChatScreen->wordCompareBuffer, sMysteryEventPhrase[i], 0);
        inputWordText = gEasyChatScreen->wordPrintBuffer;
        expectedWordText = gEasyChatScreen->wordCompareBuffer;
        while (*inputWordText != EOS && *expectedWordText != EOS)
        {
            if (*inputWordText++ != *expectedWordText++)
                return FALSE;
        }
        if (*inputWordText != EOS || *expectedWordText != EOS)
            return FALSE;
    }

    return TRUE;
}

static u8 DidPlayerInputABerryMasterWifePhrase(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(sBerryMasterWifePhrases); i++)
    {
        u8 *phraseCursor;
        u8 *wifePhraseText;

        phraseCursor = CopyEasyChatWordPadded(gEasyChatScreen->phrasePrintBuffer, gEasyChatScreen->currentPhrase[0], 0);
        *phraseCursor++ = CHAR_SPACE;
        CopyEasyChatWordPadded(phraseCursor, gEasyChatScreen->currentPhrase[1], 0);

        phraseCursor = CopyEasyChatWordPadded(gEasyChatScreen->berryMasterWifePhraseBuffer, sBerryMasterWifePhrases[i][0], 0);
        *phraseCursor++ = CHAR_SPACE;
        CopyEasyChatWordPadded(phraseCursor, sBerryMasterWifePhrases[i][1], 0);

        phraseCursor = gEasyChatScreen->phrasePrintBuffer;
        wifePhraseText = gEasyChatScreen->berryMasterWifePhraseBuffer;
        while (*phraseCursor != EOS && *wifePhraseText != EOS)
        {
            if (*phraseCursor++ != *wifePhraseText++)
                break;
        }
        if (*phraseCursor == EOS && *wifePhraseText == EOS)
            return i + 1;
    }

    return 0;
}

static void BufferCurrentPhraseToStringVar2(void)
{
    u8 *str;

    str = CopyEasyChatWordPadded(gStringVar2, gEasyChatScreen->temporaryPhrase[0], 0);
    *str++ = CHAR_SPACE;
    CopyEasyChatWordPadded(str, gEasyChatScreen->temporaryPhrase[1], 0);
}

static void ClosePrompt(void)
{
    PlaySE(SE_SELECT);
    PrintCurrentPhrase();
    Menu_EraseWindowRect(0, 0, 29, 13);
}
