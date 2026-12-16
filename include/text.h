#ifndef GUARD_TEXT_H
#define GUARD_TEXT_H

#include "constants/characters.h"

enum
{
    FONT_BRAILLE = 6,
};

struct WindowTemplate
{
    u8 bg;
    u8 charBaseIndex;
    u8 mapBaseIndex;
    u8 priority;
    u8 paletteNum;
    u8 fgColor;
    u8 bgColor;
    u8 shadowColor;
    u8 fontId;
    u8 textMode;
    u8 spacing;
    u8 tilemapLeft;
    u8 tilemapTop;
    u8 width;
    u8 height;
    u8 *tileData;
    u16 *tilemap;
    u32 maybeUnused;
};

struct Window
{
 /*0x00*/ u8 textMode;
 /*0x01*/ u8 fontId;
 /*0x02*/ u8 language;
 /*0x03*/ u8 fgColor;
 /*0x04*/ u8 bgColor;
 /*0x05*/ u8 shadowColor;
 /*0x06*/ u8 paletteNum;
 /*0x07*/ u8 tilemapLeft;
 /*0x08*/ u8 tilemapTop;
 /*0x09*/ u8 width;
 /*0x0A*/ u8 height;
 /*0x0B*/ u8 clipRightAfterGlyph;
 /*0x0C*/ u8 scrollLineToggle;
 /*0x0D*/ u8 delayCounter;
 /*0x0E*/ u8 spacing;
 /*0x0F*/ u8 clipLeftAtLineStart;
 /*0x10*/ u8 cursorX;
 /*0x11*/ u8 cursorY;
 /*0x12*/ u8 left;
 /*0x14*/ u16 top; // padded to 0x14
 /*0x16*/ u16 state;
 /*0x18*/ u16 downArrowCounter;
 /*0x1A*/ u16 tileDataStartOffset;
 /*0x1C*/ u16 tileDataOffset;
 /*0x1E*/ u16 textIndex;
 /*0x20*/ const u8 *text;
 /*0x24*/ u8 *tileData;
 /*0x28*/ u16 *tilemap;
 /*0x2C*/ const struct WindowTemplate *template;
};

extern struct Window gSharedTextWindow;

extern vu16 *const gBGControlRegs[];
extern vu16 *const gBGHOffsetRegs[];
extern vu16 *const gBGVOffsetRegs[];

extern const u16 gBgLayerDisplayFlags[];

extern const struct WindowTemplate gDefaultMenuWindowTemplate;
extern const struct WindowTemplate gBattleAndEvolutionWindowTemplate;
extern const struct WindowTemplate gBoldTextWindowTemplate;
extern const struct WindowTemplate gPartyMenuWindowTemplate;
extern const struct WindowTemplate gPartyMenuMonDataWindowTemplate;
extern const struct WindowTemplate gPartyMenuActionWindowTemplate;
extern const struct WindowTemplate gMenuTextWindowTemplate;
extern const struct WindowTemplate gPokemonStorageWindowTemplate;
extern const struct WindowTemplate gWindowTemplate_81E6D1C;
extern const struct WindowTemplate gPokemonStorageBoxTextWindowTemplate;
extern const struct WindowTemplate gEasyChatInputSelectWindowTemplate;
extern const struct WindowTemplate gEasyChatWordSelectLongWordWindowTemplate;
extern const struct WindowTemplate gEasyChatTitleAndPhraseWindowTemplate;
extern const struct WindowTemplate gEasyChatMessageWindowTemplate;
extern const struct WindowTemplate gWindowTemplate_TrainerCard;
extern const struct WindowTemplate gWindowTemplate_TrainerCard_Back_Values;
extern const struct WindowTemplate gMenuWindowTemplate;
extern const struct WindowTemplate gBerryTagWindowTemplate;
extern const struct WindowTemplate gPokeblockCaseWindowTemplate;
extern const struct WindowTemplate gPokeblockWindowTemplate;
extern const struct WindowTemplate gSummaryScreenWindowTemplate;
extern const struct WindowTemplate gNamingScreenWindowTemplate;
extern const struct WindowTemplate gNamingScreenKeyboardLowerWindowTemplateBg1;
extern const struct WindowTemplate gNamingScreenKeyboardLowerWindowTemplateBg2;
extern const struct WindowTemplate gNamingScreenKeyboardUpperWindowTemplateBg1;
extern const struct WindowTemplate gNamingScreenKeyboardUpperWindowTemplateBg2;
extern const struct WindowTemplate gNamingScreenKeyboardSymbolsWindowTemplateBg1;
extern const struct WindowTemplate gNamingScreenKeyboardSymbolsWindowTemplateBg2;
extern const struct WindowTemplate gNamingScreenTextEntryWindowTemplate;
extern const struct WindowTemplate gBerryBlenderWindowTemplate;
extern const struct WindowTemplate gTradeAndHatchMessageWindowTemplate;
extern const struct WindowTemplate gContestResultsWindowTemplate;
extern const struct WindowTemplate gWindowTemplate_81E6FBC;
extern const struct WindowTemplate gContestMainWindowTemplate;
extern const struct WindowTemplate gContestMenuWindowTemplate;
extern const struct WindowTemplate gWindowTemplate_81E7010;
extern const struct WindowTemplate gPokedexCryAndSizeWindowTemplate;
extern const struct WindowTemplate gPokedexListWindowTemplate;
extern const struct WindowTemplate gPokedexInfoAndSearchWindowTemplate;
extern const struct WindowTemplate gPokenavConditionWindowTemplate;
extern const struct WindowTemplate gMenuWindowTemplateBg0;
extern const struct WindowTemplate gPokenavRibbonsSummaryWindowTemplate;
extern const struct WindowTemplate gPokenavListWindowTemplate;
extern const struct WindowTemplate gPokenavTrainerEyesNameWindowTemplate;
extern const struct WindowTemplate gPokenavInfoWindowTemplate;
extern const struct WindowTemplate gSlotMachineMainWindowTemplate;
extern const struct WindowTemplate gSlotMachineInfoBoxWindowTemplate;
extern const struct WindowTemplate gWindowTemplate_ContestPainting;
extern const struct WindowTemplate gInGameTradeWindowTemplate;
extern const struct WindowTemplate gHallOfFameAndLinkErrorWindowTemplate;
extern const struct WindowTemplate gHallOfFameAndOptionsWindowTemplate;
extern const struct WindowTemplate gBattleWindowTemplateBg1;
extern const struct WindowTemplate gBattleWindowTemplateBg2;
extern const struct WindowTemplate gCreditsWindowTemplate;
extern const struct WindowTemplate gPokenavAndRegionMapWindowTemplate;
extern const struct WindowTemplate gMoveTutorMenuFramesWindowTemplate;
extern const struct WindowTemplate gTradeMenuTextWindowTemplate;
extern const struct WindowTemplate gContestResultsTextWindowTemplate;
extern const struct WindowTemplate gTradeNicknameWindowTemplate;

extern u16 gBGTilemapBuffers[NUM_BACKGROUNDS][BG_SCREEN_SIZE / sizeof(u16)];

extern u8 gTileBuffer[];

void LoadFontDefaultPalette(const struct WindowTemplate *winConfig);
void Text_LoadWindowTemplate(const struct WindowTemplate *winConfig);
u16 InitWindowTileData(struct Window *win, u16 startOffset);
u32 MultistepInitWindowTileData(struct Window *win, u16 startOffset);
bool32 MultistepLoadFont(void);
void Text_InitWindowWithTemplate(struct Window *win, const struct WindowTemplate *winConfig);
void Text_InitWindow(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
void Text_InitWindowAtPixelPosition(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u16 top, u32 clipLeftAtLineStart);
void Text_SetWindowText(struct Window *win, const u8 *text);
void Text_StartPrinter(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
u8 Text_PrintWindowToEnd(struct Window *win);
u8 Text_PrintWindowSimple(struct Window *win);
u8 Text_InitWindowAndPrintText(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
u8 Text_InitWindowAndPrintChar(struct Window *win, u8 c, u16 tileDataStartOffset, u8 left, u8 top);
void RenderTextHandleBold(u8 *pixels, const u8 *str);
u8 GetBoldTextWidth(u8 *str);
u8 *AlignBoldTextInteger(u8 *dest, s32 value, u8 alignAmount, u8 alignType);
u8 *AlignBoldTextString(u8 *dest, const u8 *src, u8 alignAmount, u8 alignType);
u8 Text_UpdateWindow(struct Window *win);
u8 Text_UpdateWindowInBattle(struct Window *win);
u8 Text_UpdateWindowAutoscroll(struct Window *win);
u8 Contest_RunTextPrinter(struct Window *win);
u32 Text_UpdateWindowOverrideLineLength(struct Window *win, u8 lineLength);
void Text_ClearWindow(struct Window *win);
u16 Text_GetWindowTilemapEntry(struct Window *win, u8 x, u8 y);
void Text_FillWindowBorder(struct Window *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void DrawWindowRect_DefaultPalette(struct Window *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
void Text_FillWindowRect(struct Window *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void Text_FillWindowRectDefPalette(struct Window *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
void Text_EraseWindowRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
void Text_BlankWindowRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
u8 *AlignIntWithClearTo(struct Window *win, u8 *dest, s32 value, u8 alignAmount, u8 alignType);
u8 *AlignIntWithClear(struct Window *win, u8 *dest, s32 value, u8 alignAmount, u8 alignType);
u8 *AlignString(struct Window *win, u8 *dest, const u8 *src, u8 alignAmount, u8 alignType);
u8 GetStringWidth(struct Window *win, const u8 *str);
u8 Text_InitWindowAtPixelPositionAndPrint(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u16 top, u32 clipLeftAtLineStart);
u8 Text_InitWindow_RightAligned(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 right, u8 top);
u8 Text_InitWindow_Centered(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top, u16 a6);
u8 Text_GetWindowPaletteNum(struct Window *win);
void Text_GetTextColors(struct Window *win, u8 *fgColor, u8 *bgColor, u8 *shadowColor);
void Text_RenderToTileBuffer(const struct WindowTemplate *winConfig, u8 *tileData, const u8 *text);
u8 Text_GetStringWidthFromWindowTemplate(const struct WindowTemplate *winConfig, const u8 *s);
u8 Text_PrintWithLineClearing(struct Window *win, u8 *dest, const u8 *src, u16 tileDataStartOffset, u8 left, u16 top, u8 width, u32 clipLeftAtLineStart);

extern const u16 gSharedMenuPalette[];
extern const u16 gFontDefaultPalette[];

#endif // GUARD_TEXT_H
