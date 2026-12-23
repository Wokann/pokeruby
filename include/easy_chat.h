#ifndef GUARD_EASYCHAT_H
#define GUARD_EASYCHAT_H

#include "main.h"

struct Sprite;

enum {
    FRAMEID_GENERAL_2x3,
    FRAMEID_MAIL,
    FRAMEID_INTERVIEW_SHOW_PERSON,
    FRAMEID_COMBINE_TWO_WORDS,
    FRAMEID_GENERAL_2x2,
    FRAMEID_INTERVIEW,
};

struct EasyChatWindowAnimSource
{
    u16 tilemapX;
    u16 tilemapY;
    u16 tilemapXStep;
    u16 tilemapYStep;
    void *tilemap;
};

struct EasyChatScreen
{
    MainCallback exitCallback;  // main cb 2
    u16 *savedPhrase;
    u8 type;
    u8 frameId;
    u8 maxWords;
    u8 displayedPersonType;
    u16 currentPhrase[9];
    void (*screenCallback)(void);
    u16 funcState;
    bool8 inAlphabetMode;
    u8 selectedPhraseWordIndex;
    u16 numUnlockedGroups;
    u8 unlockedGroupIds[11][NUM_GROUP_NAME_COLUMNS];
    u8 alphabetGroupIds[NUM_ALPHABET_ROWS][14];
    u8 optionalGroupUnlocked[EC_NUM_GROUPS - EC_GROUP_EVENTS];
    u8 restrictLongWords;
    u8 longWordCountsByRow[5];
    s8 numColumns;
    s8 numRows;
    s8 mainCursorColumn;
    s8 mainCursorRow;
    bool8 mainCursorMoved;
    u16 phraseFrameLeft;
    u16 phraseFrameTop;
    u8 phraseWordSpacing[(0x96-0x8C)/2][2];
    u8 keyboardCursorMoved;
    u8 filler97;
    struct Sprite *mainCursorSprite;
    struct Sprite *rectangleCursorPrimarySprite;
    struct Sprite *rectangleCursorMiddleSprite;
    struct Sprite *rectangleCursorEndSprite;
    struct Sprite *wordSelectCursorSprite;
    struct Sprite *scrollIndicatorSprites[2];
    struct Sprite *startSelectButtonSprites[2];
    u8 lowerWindowAnimDirty;
    u8 fillerBD;
    u16 lowerWindowAnimState;
    u8 fillerC0[2];
    u16 lowerWindowAnimRectCount;  // length of lowerWindowAnimRects and lowerWindowAnimSources arrays
    u16 lowerWindowAnimFramesRemaining;
    u8 fillerC6[2];
    u16 lowerWindowAnimRects[(0x148-0xC8)/16][8];
    struct EasyChatWindowAnimSource lowerWindowAnimSources[(0x1A8-0x148)/12];
    s8 keyboardRow;
    s8 keyboardColumn;
    s8 keyboardRowLengths[0xB5-0xAA];
    s8 keyboardScrollOffset;
    s8 keyboardLastRow;
    s8 inButtonWindow;
    u8 selectedGroupId;
    u8 wordSelectCursorMoved;
    u16 scrollOffset;
    u16 scrollDest;
    u8 scrollSpeedMagnitude;
    s8 scrollSpeed;
    s8 scrollChange;
    u8 filler1C1[3];
    void (*postScrollCallback)(void);
    u8 wordGroupTilemapBuffer[0x500];
    u8 inputSelectTilemapBuffer[0xB78-0x6C8];
    u16 unlockedAlphabetWords[EC_NUM_ALPHABET_GROUPS][EC_MAX_WORDS_IN_GROUP];
    u16 numUnlockedAlphabetWords[EC_NUM_ALPHABET_GROUPS];  // 0x4142 in English, 0x446C otherwise
    u16 numUnlockedWordsByGroup[EC_NUM_GROUPS];
    const u8 *ecWordStrings[EC_NUM_GROUPS][0x100];  // 0x41A4 in English, 0x44D0 otherwise
    s8 wordSelectRow;
    s8 wordSelectColumn;
    s8 wordSelectRowLengths[130];
    s8 numWordSelectRows;
    s8 wordSelectScrollOffset;
    u16 selectedGroupWords[130][NUM_WORD_SELECT_COLUMNS];
    u8 framePaletteBlendIndex;
    u8 filler9C33;
    u16 framePaletteBlendColors[3][9];
    u8 filler9C6A[2];
    s8 *indicatorScrollOffsetPtr;
    u8 scrollIndicatorsActive;
    s8 indicatorScrollOffsetMax;
    u8 filler9C72[2];
    struct Sprite *modeWindowSprite;
    u8 filler9C78[4];
    u16 temporaryPhrase[2];  // 0x9C7C in English, 0x9FA8 otherwise
    u8 instructionsText1[0xC9-0x80];
    u8 instructionsText2[0xD12-0xCC9];
    u8 confirmText1[0x5B-0x12];
    u8 confirmText2[0xA4-0x5B];
    u8 unusedBuffer[0xC9-0xA4];
    u8 groupNamePrintBuffer[0xE14 - 0xDC9];
    u8 wordPrintBuffer[0xE41 - 0xE14];
    u8 wordCompareBuffer[0x6E - 0x41];
    u8 phrasePrintBuffer[0xEE - 0x6E];
    u8 berryMasterWifePhraseBuffer[0xF6E - 0xEEE];
    u8 unusedClearText[0x8E - 0x6E];  // unknown length
    u8 titlePrintBuffer[7];  // unknown length
};

// The display and word routines in easy_chat_2.c load this pointer from ROM.
// In the same compilation unit, agbcc folds it into a direct gSharedMem address.
extern struct EasyChatScreen *const gEasyChatScreen;

void InitEasyChatPhrases(void);
void ShowEasyChatScreen(void);
u8 *CopyEasyChatWord(u8 *dest, u16 easyChatWord);
u16 GetEasyChatWordStringLength(u16 easyChatWord);
void InitializeEasyChatWordArray(u16 *words, u16 length);
u8 *ConvertEasyChatWordsToString(u8 *dest, const u16 *src, u16 columns, u16 rows);
u8 *ConvertEasyChatWordsToStringWithScroll(u8 *dest, const u16 *src, u16 columns, u16 rows);
u16 GetRandomEasyChatWordFromGroup(u16 groupId);
u16 UnlockRandomTrendySaying(void);
bool8 IsEasyChatGroupUnlocked(u8 groupId);
u16 EasyChat_GetNumWordsInGroup(u8 groupId);
u16 GetRandomEasyChatWordFromUnlockedGroup(u16 groupId);
void DoEasyChatScreen(u8 type, u16 *words, MainCallback exitCallback, u8 displayedPersonType);
void UnlockTrendySaying(u8 wordIndex);

#ifndef ENGLISH
u32 GetEasyChatWordIndexInGroup(s32 group, s32 wordId);
#endif

// easy_chat_2.c
void LoadEasyChatGfx(void);
void SetMainCursorState(u8 state);
void CreateRectangleCursorSprites(void);
void DestroyRectangleCursorSprites(void);
void SetWordSelectCursorVisibility(u8 visible);
void HideScrollAndPageIndicators(void);
void SetScrollAndPageIndicatorMode(u8 animNum);
void CreateInterviewSceneSprites(u8 displayedPersonType, u8 frameId);
void CreateModeWindowSprite(void);
void UpdateModeWindowAnim(void);
void SetModeWindowAnimForVisibility(u8 visible);
void InitEasyChatBgs(void);
void PrintEasyChatStdMessage(u8 msgId);
void PrintTitle(u8 type);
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
void InitLowerWindowScroll(u8 speed);
bool8 UpdateLowerWindowScroll(void);
void ResetLowerWindowAnimState(void);
bool8 RunKeyboardOpenAnimation(void);
bool8 RunKeyboardCloseAnimation(void);
bool8 RunKeyboardModeSwitchCloseAnimation(void);
bool8 RunKeyboardModeSwitchOpenAnimation(void);
bool8 RunWordSelectOpenAnimation(void);
bool8 RunReturnToKeyboardAnimation(void);
bool8 RunWordSelectCloseAnimation(void);
void CopyLowerWindowAnimToVram(void);
void UpdateEasyChatScanlineEffect(void);
void SetUnlockedWordsByAlphabet(void);
void LoadEasyChatStrings(void);
void SetSelectedWordGroup(void);
u8 *CopyEasyChatWordPadded(u8 *dest, u16 easyChatWord, u16 totalChars);

#endif // GUARD_EASYCHAT_H
