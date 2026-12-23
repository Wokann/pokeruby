#include "global.h"
#include "mail.h"
#include "constants/items.h"
#include "overworld.h"
#include "task.h"
#include "scanline_effect.h"
#include "palette.h"
#include "text.h"
#include "menu.h"
#include "menu_helpers.h"
#include "string_util.h"
#include "international_string_util.h"
#include "strings.h"
#include "pokemon_icon.h"
#include "easy_chat.h"
#include "graphics.h"
#include "constants/rgb.h"
#include "debug.h"
#include "data.h"
#include "constants/easy_chat.h"
#include "event_data.h"
#include "constants/species.h"
#include "field_screen_effect.h"
#include "script.h"
#include "sprite.h"
#include "start_menu.h"
#include "ewram.h"

// Bead and Dream mail feature an icon of the Pokémon holding it.
enum {
    ICON_TYPE_NONE,
    ICON_TYPE_BEAD,
    ICON_TYPE_DREAM,
};

struct MailLineLayout
{
    u8 extraYTiles:2;
    u8 numEasyChatWords:2;
    u8 xOffset:4;
};

struct MailLayout
{
    u8 numLines;
    u8 signatureYPos;
    u8 signatureBaseX;
    u8 wordsYPos:4;
    u8 wordsXPos:4;
    const struct MailLineLayout *lines;
};

struct MailGraphics
{
    const u16 *palette;
    const u32 *tiles;
    const u32 *tileMap;
    u32 unused;
    u16 textColor;
    u16 textShadow;
};

struct MailRead
{
    /*0x0000*/ u8 message[8][27];
    /*0x00D8*/ u8 playerName[20];
    /*0x00EC*/ MainCallback exitCallback;
    /*0x00F0*/ MainCallback callback;
    /*0x00F4*/ struct Mail *mail;
    /*0x00F8*/ bool8 hasText;
    /*0x00F9*/ u8 signatureX;
    /*0x00FA*/ u8 mailType;
    /*0x00FB*/ u8 iconType;
    /*0x00FC*/ u8 monIconSpriteId;
    /*0x00FD*/ u8 padFD[1];
    /*0x00FE*/ u8 varFE;
    /*0x00FF*/ u8 language;
    /*0x0100*/ bool8 international;
    /*0x0101*/ u8 pad101[3];
    /*0x0104*/ u8 * (*unusedParserSingle)(u8 *dest, u16 word);
    /*0x0108*/ u8 * (*unusedParserMultiple)(u8 *dest, const u16 *src, u16 length1, u16 length2);
    /*0x010C*/ const struct MailLayout *layout;
};

static bool8 MailReadBuildGraphics(void);
static void CB2_InitMailRead(void);
static void BufferMailText(void);
static void PrintMailText(void);
static void VBlankCB_MailRead(void);
static void CB2_MailRead(void);
static void CB2_WaitForPaletteExitOnKeyPress(void);
static void CB2_ExitOnKeyPress(void);
static void CB2_ExitMailReadFreeVars(void);

// Background is alternating bars of a dark/light color.
// Either blue or red depending on player's gender
static const u16 sBgColors[GENDER_COUNT][2] = {
    [MALE]   = { RGB(13, 22, 26), RGB(5, 13, 20) },
    [FEMALE] = { RGB(28, 15, 17), RGB(20, 6, 14) }
};

static const struct MailGraphics sMailGraphics[] = {
    [ITEM_TO_MAIL(ITEM_ORANGE_MAIL)] = {
        .palette = gMailPalette_Orange,
        .tiles = gMailTiles_Orange,
        .tileMap = gMailTilemap_Orange,
        .unused = 0x2C0,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_HARBOR_MAIL)] = {
        .palette = gMailPalette_Harbor,
        .tiles = gMailTiles_Harbor,
        .tileMap = gMailTilemap_Harbor,
        .unused = 0x2E0,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_GLITTER_MAIL)] = {
        .palette = gMailPalette_Glitter,
        .tiles = gMailTiles_Glitter,
        .tileMap = gMailTilemap_Glitter,
        .unused = 0x400,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_MECH_MAIL)] = {
        .palette = gMailPalette_Mech,
        .tiles = gMailTiles_Mech,
        .tileMap = gMailTilemap_Mech,
        .unused = 0x1E0,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_WOOD_MAIL)] = {
        .palette = gMailPalette_Wood,
        .tiles = gMailTiles_Wood,
        .tileMap = gMailTilemap_Wood,
        .unused = 0x2E0,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_WAVE_MAIL)] = {
        .palette = gMailPalette_Wave,
        .tiles = gMailTiles_Wave,
        .tileMap = gMailTilemap_Wave,
        .unused = 0x300,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_BEAD_MAIL)] = {
        .palette = gMailPalette_Bead,
        .tiles = gMailTiles_Bead,
        .tileMap = gMailTilemap_Bead,
        .unused = 0x140,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_SHADOW_MAIL)] = {
        .palette = gMailPalette_Shadow,
        .tiles = gMailTiles_Shadow,
        .tileMap = gMailTilemap_Shadow,
        .unused = 0x300,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_TROPIC_MAIL)] = {
        .palette = gMailPalette_Tropic,
        .tiles = gMailTiles_Tropic,
        .tileMap = gMailTilemap_Tropic,
        .unused = 0x220,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_DREAM_MAIL)] = {
        .palette = gMailPalette_Dream,
        .tiles = gMailTiles_Dream,
        .tileMap = gMailTilemap_Dream,
        .unused = 0x340,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_FAB_MAIL)] = {
        .palette = gMailPalette_Fab,
        .tiles = gMailTiles_Fab,
        .tileMap = gMailTilemap_Fab,
        .unused = 0x2a0,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_RETRO_MAIL)] = {
        .palette = gMailPalette_Retro,
        .tiles = gMailTiles_Retro,
        .tileMap = gMailTilemap_Retro,
        .unused = 0x520,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    }
};

static const struct MailLineLayout sLineLayouts_Wide[] = {
    { .extraYTiles = 0, .numEasyChatWords = 3, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 3, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 3, .xOffset = 0 }
};

static const struct MailLayout sMailLayouts_Wide[] = {
    [ITEM_TO_MAIL(ITEM_ORANGE_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_HARBOR_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_GLITTER_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_MECH_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_WOOD_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_WAVE_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_BEAD_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_SHADOW_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_TROPIC_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_DREAM_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_FAB_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 16,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_RETRO_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
};

static const struct MailLineLayout sLineLayouts_Tall[] = {
    { .extraYTiles = 0, .numEasyChatWords = 2, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 2, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 2, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 2, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 1, .xOffset = 0 }
};

static const struct MailLayout sMailLayouts_Tall[] = {
    [ITEM_TO_MAIL(ITEM_ORANGE_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_HARBOR_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_GLITTER_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 16,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_MECH_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_WOOD_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_WAVE_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 16,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_BEAD_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 16,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_SHADOW_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_TROPIC_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_DREAM_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_FAB_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 16,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_RETRO_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
};

#if DEBUG

const u8 gDebugMailText_ChooseLayout[] = DTR("レイアウトを　にほんごで　ひょうじ？", "Display using JAPANESE layout?");
const u8 gDebugMailText_JapaneseLayout[] = DTR("にほんご　", "JAPANESE");
const u8 gDebugMailText_OverseasLayout[] = DTR("かいがい　", "OVERSEAS");

const u8 *const gDebugMailLayoutNames[] =
{
    [FALSE] = gDebugMailText_JapaneseLayout,
    [TRUE] = gDebugMailText_OverseasLayout,
};

const u8 gDebugMailText_ChooseImageType[] = DTR("イメージ　タイプを　えらんでね", "Choose an image type");
const u8 gDebugMailText_UnusedStringVar1[] = _("{STR_VAR_1}");
const u8 gDebugMailText_Orange[] = DTR("オレンジ　", "ORANGE ");
const u8 gDebugMailText_Harbor[] = DTR("ハーバー　", "HARBOR ");
const u8 gDebugMailText_Glitter[] = DTR("キラキラ　", "GLITTER");
const u8 gDebugMailText_Mech[] = DTR("メカニカル", "MECH   ");
const u8 gDebugMailText_Wood[] = DTR("ウッディー", "WOOD   ");
const u8 gDebugMailText_Wave[] = DTR("クロス　　", "WAVE   ");
const u8 gDebugMailText_Bead[] = DTR("トレジャー", "BEAD   ");
const u8 gDebugMailText_Shadow[] = DTR("シャドウ　", "SHADOW ");
const u8 gDebugMailText_Tropic[] = DTR("トロピカル", "TROPIC ");
const u8 gDebugMailText_Dream[] = DTR("ドリーム　", "DREAM  ");
const u8 gDebugMailText_Fab[] = DTR("ミラクル　", "FAB    ");
const u8 gDebugMailText_Retro[] = DTR("レトロ　　", "RETRO  ");

const u8 *const gDebugMailImageTypeNames[] =
{
    [ITEM_TO_MAIL(ITEM_ORANGE_MAIL)] = gDebugMailText_Orange,
    [ITEM_TO_MAIL(ITEM_HARBOR_MAIL)] = gDebugMailText_Harbor,
    [ITEM_TO_MAIL(ITEM_GLITTER_MAIL)] = gDebugMailText_Glitter,
    [ITEM_TO_MAIL(ITEM_MECH_MAIL)] = gDebugMailText_Mech,
    [ITEM_TO_MAIL(ITEM_WOOD_MAIL)] = gDebugMailText_Wood,
    [ITEM_TO_MAIL(ITEM_WAVE_MAIL)] = gDebugMailText_Wave,
    [ITEM_TO_MAIL(ITEM_BEAD_MAIL)] = gDebugMailText_Bead,
    [ITEM_TO_MAIL(ITEM_SHADOW_MAIL)] = gDebugMailText_Shadow,
    [ITEM_TO_MAIL(ITEM_TROPIC_MAIL)] = gDebugMailText_Tropic,
    [ITEM_TO_MAIL(ITEM_DREAM_MAIL)] = gDebugMailText_Dream,
    [ITEM_TO_MAIL(ITEM_FAB_MAIL)] = gDebugMailText_Fab,
    [ITEM_TO_MAIL(ITEM_RETRO_MAIL)] = gDebugMailText_Retro,
};

const u8 gDebugMailText_ViewMail[] = DTR("メールをみる", "View MAIL");
const u8 gDebugMailText_RegisterMail[] = DTR("メールとうろく", "Register MAIL");
const u8 gDebugMailText_GiveMail[] = DTR("もたせる", "Give MAIL");
const u8 gDebugMailText_DeleteMail[] = DTR("メールをけす", "Delete MAIL");

#endif

// The mail reader uses the start of shared EWRAM for its state.
static struct MailRead *const sMailRead = (struct MailRead *)gSharedMem;

#if DEBUG
static u8 sDebugMailPreviewActive;
#endif

void ReadMail(struct Mail *mail, MainCallback exitCallback, bool8 hasText)
{
    u16 buffer[2];
    u16 species;

#if DEBUG
    if (sDebugMailPreviewActive != 0)
    {
        sMailRead->language = GAME_LANGUAGE;
        sMailRead->international = gSpecialVar_0x8004;
        sMailRead->unusedParserSingle = CopyEasyChatWord;
        sMailRead->unusedParserMultiple = ConvertEasyChatWordsToString;
        sMailRead->mailType = gSpecialVar_0x8006;
    }
    else
#endif
    {
        sMailRead->language = GAME_LANGUAGE;
        sMailRead->international = TRUE;
        sMailRead->unusedParserSingle = CopyEasyChatWord;
        sMailRead->unusedParserMultiple = ConvertEasyChatWordsToString;
        if (IS_ITEM_MAIL(mail->itemId))
        {
            sMailRead->mailType = ITEM_TO_MAIL(mail->itemId);
        }
        else
        {
            sMailRead->mailType = ITEM_TO_MAIL(FIRST_MAIL_INDEX);
            hasText = FALSE;
        }
    }

    switch (sMailRead->international)
    {
    case FALSE:
    default:
        // The debug mail preview can select the Japanese layout.
        sMailRead->layout = &sMailLayouts_Wide[sMailRead->mailType];
        break;
    case TRUE:
        sMailRead->layout = &sMailLayouts_Tall[sMailRead->mailType];
        break;
    }
    species = MailSpeciesToSpecies(mail->species, buffer);
    if (species > SPECIES_NONE && species < NUM_SPECIES)
    {
        switch (sMailRead->mailType)
        {
        case ITEM_TO_MAIL(ITEM_BEAD_MAIL):
            sMailRead->iconType = ICON_TYPE_BEAD;
            break;
        case ITEM_TO_MAIL(ITEM_DREAM_MAIL):
            sMailRead->iconType = ICON_TYPE_DREAM;
            break;
        default:
            sMailRead->iconType = ICON_TYPE_NONE;
            break;
        }
    }
    else
    {
        sMailRead->iconType = ICON_TYPE_NONE;
    }
    sMailRead->mail = mail;
    sMailRead->exitCallback = exitCallback;
    sMailRead->hasText = hasText;
    SetMainCallback2(CB2_InitMailRead);
}

#define RETURN_UP_STATE break
#define RETURN_SKIP_STATE return FALSE

static bool8 MailReadBuildGraphics(void)
{
    u16 icon;

    switch (gMain.state)
    {
        case 0:
            SetVBlankCallback(NULL);
            ScanlineEffect_Stop();
            REG_DISPCNT = DISPCNT_MODE_0;
            RETURN_UP_STATE;
        case 1:
            CpuFill16(0, (void *)OAM, OAM_SIZE);
            RETURN_UP_STATE;
        case 2:
            ResetPaletteFade();
            RETURN_UP_STATE;
        case 3:
            ResetTasks();
            RETURN_UP_STATE;
        case 4:
            ResetSpriteData();
            RETURN_UP_STATE;
        case 5:
            FreeAllSpritePalettes();
            REG_BG0HOFS = 0;
            REG_BG0VOFS = 0;
            REG_BG1HOFS = 0;
            REG_BG1VOFS = 0;
            REG_BG2VOFS = 0;
            REG_BG2HOFS = 0;
            REG_BG3HOFS = 0;
            REG_BG3VOFS = 0;
            REG_BLDCNT = BLDCNT_EFFECT_NONE;
            REG_BLDALPHA = BLDALPHA_BLEND(0, 0);
            RETURN_UP_STATE;
        case 6:
            Text_LoadWindowTemplate(&gMenuWindowTemplate);
            RETURN_UP_STATE;
        case 7:
            MultistepInitMenuWindowBegin(&gMenuWindowTemplate);
            RETURN_UP_STATE;
        case 8:
            if (MultistepInitMenuWindowContinue() == 0)
                return FALSE;
            RETURN_UP_STATE;
        case 9:
            Menu_EraseScreen();
            RETURN_UP_STATE;
        case 10:
            CpuFill16(1, BG_SCREEN_ADDR(9), BG_SCREEN_SIZE);
            RETURN_UP_STATE;
        case 11:
            LoadPalette(sMailGraphics[sMailRead->mailType].palette, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
            RETURN_UP_STATE;
        case 12:
            LZ77UnCompVram(sMailGraphics[sMailRead->mailType].tileMap, BG_SCREEN_ADDR(8));
            RETURN_UP_STATE;
        case 13:
            LZ77UnCompVram(sMailGraphics[sMailRead->mailType].tiles, BG_CHAR_ADDR(0));

            gPlttBufferUnfaded[BG_PLTT_ID(15) + 1] = sMailGraphics[sMailRead->mailType].textColor;
            gPlttBufferUnfaded[BG_PLTT_ID(15) + 8] = sMailGraphics[sMailRead->mailType].textShadow;
            gPlttBufferUnfaded[BG_PLTT_ID(0) + 10] = sBgColors[gSaveBlock2.playerGender][0];
            gPlttBufferUnfaded[BG_PLTT_ID(0) + 11] = sBgColors[gSaveBlock2.playerGender][1];
            RETURN_UP_STATE;
        case 14:
            if (sMailRead->hasText)
                BufferMailText();
            RETURN_UP_STATE;
        case 15:
            if (sMailRead->hasText)
                PrintMailText();

            SetVBlankCallback(VBlankCB_MailRead);
            gPaletteFade.bufferTransferDisabled = TRUE;
            RETURN_UP_STATE;
        case 16:
            icon = GetIconSpeciesNoPersonality(sMailRead->mail->species);
            switch (sMailRead->iconType)
            {
            case ICON_TYPE_BEAD:
                LoadMonIconPalette(icon);
                sMailRead->monIconSpriteId = CreateMonIconNoPersonality(icon, SpriteCallbackDummy, 96, 128, 0);
                break;
            case ICON_TYPE_DREAM:
                LoadMonIconPalette(icon);
                sMailRead->monIconSpriteId = CreateMonIconNoPersonality(icon, SpriteCallbackDummy, 40, 128, 0);
                break;
            }
            RETURN_UP_STATE;
        case 17:
            if (Overworld_IsRecvQueueAtMax() != TRUE)
            {
                RETURN_UP_STATE;
            }
            RETURN_SKIP_STATE;
        case 18:
            REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x512;
            REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(8)  | BGCNT_16COLOR | BGCNT_TXT256x256;
            REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(9)  | BGCNT_16COLOR | BGCNT_TXT256x256;
            REG_BLDCNT = BLDCNT_EFFECT_NONE;
            REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            gPaletteFade.bufferTransferDisabled = FALSE;
            sMailRead->callback = CB2_WaitForPaletteExitOnKeyPress;
            return TRUE;
        default:
            return FALSE;
    }
    gMain.state++;
    return FALSE;
}

static void CB2_InitMailRead(void)
{
    do
    {
        if (MailReadBuildGraphics() == TRUE)
        {
            SetMainCallback2(CB2_MailRead);
            break;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static u8 *CopyAndConvertMailPlayerName(u8 *dest, u8 *src)
{
    u16 length;

    StringCopy(dest, src);
    ConvertInternationalPlayerName(dest);

    length = StringLength(dest);

    return dest + length;
}

static void BufferMailText(void)
{
    u16 i;
    u8 numWords;
    u8 *ptr;

    // Convert the easy chat words to strings line by line and buffer them to message
    numWords = 0;
    for (i = 0; i < sMailRead->layout->numLines; i ++)
    {
        ConvertEasyChatWordsToString(sMailRead->message[i], &sMailRead->mail->words[numWords], sMailRead->layout->lines[i].numEasyChatWords, 1);
        numWords += sMailRead->layout->lines[i].numEasyChatWords;
    }

    // Buffer the signature
    ptr = sMailRead->playerName;
    if (!sMailRead->international)
    {
        ptr = CopyAndConvertMailPlayerName(ptr, sMailRead->mail->playerName);
        StringCopy(ptr, gText_FromSpace);
        sMailRead->signatureX = sMailRead->layout->signatureBaseX - StringLength(sMailRead->playerName);
    }
    else
    {
        ptr = StringCopy(ptr, gText_FromSpace);
        CopyAndConvertMailPlayerName(ptr, sMailRead->mail->playerName);
        sMailRead->signatureX = sMailRead->layout->signatureBaseX;
    }
}

static void PrintMailText(void)
{
    u16 i;
    u8 x;
    u8 y = 0;

    for (i = 0; i < sMailRead->layout->numLines; i ++)
    {
        if (sMailRead->message[i][0] == EOS || sMailRead->message[i][0] == CHAR_SPACE)
            continue;

        x = sMailRead->layout->lines[i].xOffset;
        y += sMailRead->layout->lines[i].extraYTiles;
        Menu_PrintText(sMailRead->message[i], sMailRead->layout->wordsXPos + x, sMailRead->layout->wordsYPos + y);
        y += 2;
    }

    Menu_PrintText(sMailRead->playerName, sMailRead->signatureX, sMailRead->layout->signatureYPos);
}

static void VBlankCB_MailRead(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_MailRead(void)
{
    if (sMailRead->iconType != ICON_TYPE_NONE)
    {
        AnimateSprites();
        BuildOamBuffer();
    }
    sMailRead->callback();
}

static void CB2_WaitForPaletteExitOnKeyPress(void)
{
    if (!UpdatePaletteFade())
    {
        sMailRead->callback = CB2_ExitOnKeyPress;
    }
}

static void CB2_ExitOnKeyPress(void)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sMailRead->callback = CB2_ExitMailReadFreeVars;
    }
}

static void CB2_ExitMailReadFreeVars(void)
{
    if (!UpdatePaletteFade())
    {
        SetMainCallback2(sMailRead->exitCallback);
        switch (sMailRead->iconType)
        {
        case ICON_TYPE_DREAM:
        case ICON_TYPE_BEAD:
            FreeMonIconPalette(GetIconSpeciesNoPersonality(sMailRead->mail->species));
            FreeAndDestroyMonIconSprite(&gSprites[sMailRead->monIconSpriteId]);
            break;
        }
#if !DEBUG
        memset(sMailRead, 0, sizeof(struct MailRead));
#endif
        ResetPaletteFade();
    }
}

#if DEBUG

void Task_DebugMailChooseLayout(u8);
void Task_DebugMailRunMenuCallback(u8);
void CB2_DebugMailInitMenu(void);
void DebugMailDrawActionMenu(void);

void Task_DebugMailPreviewAfterFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        sDebugMailPreviewActive = TRUE;
        Menu_EraseScreen();
        DestroyTask(taskId);
        if (gSaveBlock1.mail[gSpecialVar_0x8005].itemId == ITEM_NONE)
            ReadMail(&gSaveBlock1.mail[gSpecialVar_0x8005], CB2_DebugMailInitMenu, FALSE);
        else
            ReadMail(&gSaveBlock1.mail[gSpecialVar_0x8005], CB2_DebugMailInitMenu, TRUE);
    }
}

void Task_DebugMailChooseImageType(u8 taskId)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_DOWN))
    {
        gSpecialVar_0x8006 = (gSpecialVar_0x8006 + ((s32)ARRAY_COUNT(sMailGraphics) - 1)) % (s32)ARRAY_COUNT(sMailGraphics);
        Menu_DrawStdWindowFrame(1, 1, 10, 4);
        Menu_PrintText(gDebugMailImageTypeNames[gSpecialVar_0x8006], 2, 2);
    }
    else if (JOY_NEW(DPAD_UP | DPAD_RIGHT))
    {
        gSpecialVar_0x8006 = (gSpecialVar_0x8006 + 1) % (s32)ARRAY_COUNT(sMailGraphics);
        Menu_DrawStdWindowFrame(1, 1, 10, 4);
        Menu_PrintText(gDebugMailImageTypeNames[gSpecialVar_0x8006], 2, 2);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_DebugMailPreviewAfterFade;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        Menu_DisplayDialogueFrame();
        Menu_PrintText(gDebugMailText_ChooseLayout, 4, 15);
        Menu_PrintText(gDebugMailLayoutNames[gSpecialVar_0x8004], 2, 2);
        gTasks[taskId].func = Task_DebugMailChooseLayout;
    }
}

void Task_DebugMailChooseLayout(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        gSpecialVar_0x8004 ^= 1;
        Menu_PrintText(gDebugMailLayoutNames[gSpecialVar_0x8004], 2, 2);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (gMain.watchedKeysPressed)
        {
            gMain.watchedKeysPressed = FALSE;
            Menu_DisplayDialogueFrame();
            Menu_PrintText(gDebugMailText_ChooseLayout, 4, 15);
            Menu_DrawStdWindowFrame(1, 1, 10, 4);
            Menu_PrintText(gDebugMailLayoutNames[gSpecialVar_0x8004], 2, 2);
        }
        else
        {
            Menu_DisplayDialogueFrame();
            Menu_PrintText(gDebugMailText_ChooseImageType, 4, 15);
            Menu_DrawStdWindowFrame(1, 1, 10, 4);
            Menu_PrintText(gDebugMailImageTypeNames[gSpecialVar_0x8006], 2, 2);
            gTasks[taskId].func = Task_DebugMailChooseImageType;
        }
    }
}

#define tSpecies data[0]

void Task_DebugMailEditSpecies(u8 taskId)
{
    u8 speciesFormat[] = _("{STR_VAR_1}　{STR_VAR_2}");
    u8 assignedMailFormat[] = DTR("メール{STR_VAR_1}　{STR_VAR_2}", "MAIL{STR_VAR_1} {STR_VAR_2}");
    bool8 redrawSpecies = FALSE;

    if (JOY_NEW(A_BUTTON))
    {
        ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_0x8005, STR_CONV_MODE_LEADING_ZEROS, 1);
        StringCopy(gStringVar2, gSpeciesNames[gTasks[taskId].tSpecies]);
        gSaveBlock1.mail[gSpecialVar_0x8005].species = gTasks[taskId].tSpecies;
        StringExpandPlaceholders(gStringVar4, assignedMailFormat);
        Menu_DisplayDialogueFrame();
        Menu_PrintText(gStringVar4, 4, 15);
        DestroyTask(taskId);
        CreateTask(Task_DebugMailRunMenuCallback, 0);
        DebugMailDrawActionMenu();
        return;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        DestroyTask(taskId);
        Menu_EraseScreen();
        CreateTask(Task_DebugMailRunMenuCallback, 0);
        DebugMailDrawActionMenu();
        return;
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_DOWN))
    {
        gTasks[taskId].tSpecies = (gTasks[taskId].tSpecies + (NUM_SPECIES - 1)) % NUM_SPECIES;
        redrawSpecies = TRUE;
    }
    else if (JOY_NEW(DPAD_UP | DPAD_RIGHT))
    {
        gTasks[taskId].tSpecies = (gTasks[taskId].tSpecies + 1) % NUM_SPECIES;
        redrawSpecies = TRUE;
    }

    if (redrawSpecies)
    {
        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tSpecies, STR_CONV_MODE_LEADING_ZEROS, 3);
        StringCopy(gStringVar2, gSpeciesNames[gTasks[taskId].tSpecies]);
        StringExpandPlaceholders(gStringVar4, speciesFormat);
        Menu_DrawStdWindowFrame(0, 0, 12, 3);
        Menu_PrintText(gStringVar4, 1, 1);
    }
}

#undef tSpecies

void Task_DebugMailPromptForSpecies(u8 taskId)
{
    u8 speciesPrompt[] = DTR("メール{STR_VAR_1}を　だれに　もたせる？", "Give MAIL {STR_VAR_1} to who?");
    u8 initialSpeciesFormat[] = _("000　{STR_VAR_1}");

    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_0x8005, STR_CONV_MODE_RIGHT_ALIGN, 1);
    StringExpandPlaceholders(gStringVar4, speciesPrompt);
    Menu_DisplayDialogueFrame();
    Menu_PrintText(gStringVar4, 4, 15);

    StringCopy(gStringVar1, gSpeciesNames[SPECIES_NONE]);
    StringExpandPlaceholders(gStringVar4, initialSpeciesFormat);
    Menu_DrawStdWindowFrame(0, 0, 12, 3);
    // Menu_PrintText expands STR_VAR_1 itself, so the format string also works here.
    Menu_PrintText(initialSpeciesFormat, 1, 1);

    gTasks[taskId].func = Task_DebugMailEditSpecies;
}

u8 DebugOpenMailMenu(void)
{
    CloseMenu();
    ScriptContext_Stop();
    LockPlayerFieldControls();
    sDebugMailPreviewActive = FALSE;
    gSpecialVar_0x8004 = gSpecialVar_0x8005 = gSpecialVar_0x8006 = 0;
    SetMainCallback2(CB2_DebugMailInitMenu);
    return 1;
}

void CB2_DebugMailMain(void)
{
    UpdatePaletteFade();
    RunTasks();
}

void CB2_DebugMailExit(void)
{
    gMain.watchedKeysPressed = 0;
    gMain.watchedKeysMask = 0;
    gFieldCallback = FieldCB_DefaultWarpExit;
    SetMainCallback2(CB2_ReturnToField);
}

void Task_DebugMailRunMenuCallback(u8 taskId)
{
    if (gMenuCallback() == TRUE)
    {
        CloseMenu();
        DestroyTask(taskId);
    }
}

u8 DebugMailChoosePreviewSlot(void)
{
    s8 input = Menu_ProcessInput();

    switch (input)
    {
    case MENU_B_PRESSED:
        Menu_EraseScreen();
        DebugMailDrawActionMenu();
        return 0;
    case MENU_NOTHING_CHOSEN:
        return 0;
    default:
        gSpecialVar_0x8005 = input;
        gSpecialVar_0x8006 %= (s32)ARRAY_COUNT(sMailGraphics);
        CreateTask(Task_DebugMailChooseLayout, 0);
        // Task_DebugMailChooseLayout uses this flag to show the layout prompt on the first A press.
        gMain.watchedKeysPressed = TRUE;
        gMain.watchedKeysMask = 0;
        return 1;
    }
}

u8 DebugMailOpenEasyChatAfterFade(void)
{
    if (!gPaletteFade.active)
    {
        gSpecialVar_0x8004 = EASY_CHAT_TYPE_MAIL;
        ShowEasyChatScreen();
        return 1;
    }
    return 0;
}

#define DEBUG_MAIL_REGISTERED_ITEM 0xFFFF

u8 DebugMailChooseRegistrationSlot(void)
{
    u8 cannotRegisterMessage[] = DTR("せいきの　データが　とうろくずみ　です\n"
                    "しんき　とうろく　できません",
                    "Normal data is registered.\n"
                    "Cannot register new data.");
    s8 input = Menu_ProcessInput();

    switch (input)
    {
    case MENU_B_PRESSED:
        Menu_EraseScreen();
        break;
    case MENU_NOTHING_CHOSEN:
        return 0;
    default:
        gSpecialVar_0x8005 = input;
        if (IS_ITEM_MAIL(gSaveBlock1.mail[input].itemId))
        {
            Menu_EraseScreen();
            Menu_DisplayDialogueFrame();
            Menu_PrintText(cannotRegisterMessage, 4, 15);
        }
        else
        {
            gSaveBlock1.mail[gSpecialVar_0x8005].itemId = DEBUG_MAIL_REGISTERED_ITEM;
            StringCopy(gSaveBlock1.mail[gSpecialVar_0x8005].playerName, gSaveBlock2.playerName);
            *(u32 *)gSaveBlock1.mail[gSpecialVar_0x8005].trainerId = *(u32 *)gSaveBlock2.playerTrainerId;
            gMenuCallback = DebugMailOpenEasyChatAfterFade;
            return 0;
        }
        break;
    }
    DebugMailDrawActionMenu();
    return 0;
}

u8 DebugMailChooseSpeciesEditSlot(void)
{
    u8 cannotEditRegularMailMessage[] = DTR("せいきに　とうろくされたメールデータは\n"
                    "へんこう　できません",
                    "Regularly, registered MAIL data\n"
                    "cannot be changed.");
    s8 input = Menu_ProcessInput();

    switch (input)
    {
    case MENU_B_PRESSED:
        Menu_EraseScreen();
        DebugMailDrawActionMenu();
        return 0;
    case MENU_NOTHING_CHOSEN:
        return 0;
    default:
        gSpecialVar_0x8005 = input;
        if (IS_ITEM_MAIL(gSaveBlock1.mail[input].itemId))
        {
            Menu_EraseScreen();
            Menu_DisplayDialogueFrame();
            Menu_PrintText(cannotEditRegularMailMessage, 4, 15);
            DebugMailDrawActionMenu();
            return 0;
        }
        else
        {
            CreateTask(Task_DebugMailPromptForSpecies, 0);
            return 1;
        }
    }
}

u8 DebugMailChooseDeletionSlot(void)
{
    const u8 unregisteredMailFormat[] = DTR("メール{STR_VAR_1}　とうろく　かいじょ", "UNREGISTER MAIL{STR_VAR_1}");
    const u8 cannotDeleteRegularMailMessage[] = DTR("デバッグメニューから　とうろくした\n"
                           "メール　いがいは　けせません",
                           "You cannot delete REGISTERED MAIL\n"
                           "from the DEBUG MENU");
    s8 input = Menu_ProcessInput();

    switch (input)
    {
    case MENU_B_PRESSED:
        Menu_EraseScreen();
        DebugMailDrawActionMenu();
        return 0;
    case MENU_NOTHING_CHOSEN:
        return 0;
    default:
        gSpecialVar_0x8005 = input;
        if (gSaveBlock1.mail[gSpecialVar_0x8005].itemId != DEBUG_MAIL_REGISTERED_ITEM
         && gSaveBlock1.mail[gSpecialVar_0x8005].itemId != ITEM_NONE)
        {
            Menu_EraseScreen();
            Menu_DisplayDialogueFrame();
            Menu_PrintText(cannotDeleteRegularMailMessage, 4, 15);
            DebugMailDrawActionMenu();
            return 0;
        }
        else
        {
            s8 i;

            gSaveBlock1.mail[gSpecialVar_0x8005].itemId = ITEM_NONE;
            gSaveBlock1.mail[gSpecialVar_0x8005].species = SPECIES_NONE;
            gSaveBlock1.mail[gSpecialVar_0x8005].playerName[0] = EOS;
            *(u32 *)gSaveBlock1.mail[gSpecialVar_0x8005].trainerId = 0;
            for (i = 0; i < MAIL_WORDS_COUNT; i++)
                gSaveBlock1.mail[gSpecialVar_0x8005].words[i] = EC_EMPTY_WORD;
            ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_0x8005, STR_CONV_MODE_RIGHT_ALIGN, 1);
            StringExpandPlaceholders(gStringVar4, unregisteredMailFormat);
            Menu_EraseScreen();
            Menu_DisplayDialogueFrame();
            Menu_PrintText(gStringVar4, 4, 15);
            DebugMailDrawActionMenu();
            return 0;
        }
    }
}

enum {
    DEBUG_MAIL_ACTION_VIEW,
    DEBUG_MAIL_ACTION_REGISTER,
    DEBUG_MAIL_ACTION_GIVE,
    DEBUG_MAIL_ACTION_DELETE,
};

void DebugMailDrawSlotList(u8 action)
{
    u8 mailStatusFormat[] = DTR("メール{STR_VAR_1}　{STR_VAR_2}　{STR_VAR_3}", "MAIL{STR_VAR_1} {STR_VAR_2} {STR_VAR_3}");
    u8 mailStatusStrings[9][20];
    struct MenuAction menuActions[ARRAY_COUNT(mailStatusStrings)];
    u8 i;

    for (i = 0; i < (s32)ARRAY_COUNT(menuActions); i++)
    {
        ConvertIntToDecimalStringN(gStringVar1, i, STR_CONV_MODE_RIGHT_ALIGN, 1);
        if (gSaveBlock1.mail[i].itemId == DEBUG_MAIL_REGISTERED_ITEM)
        {
            ConvertIntToDecimalStringN(gStringVar2, 1, STR_CONV_MODE_RIGHT_ALIGN, 1);
        }
        else if (IS_ITEM_MAIL(gSaveBlock1.mail[i].itemId))
        {
            ConvertIntToDecimalStringN(gStringVar2, 2, STR_CONV_MODE_RIGHT_ALIGN, 1);
        }
        else
        {
            ConvertIntToDecimalStringN(gStringVar2, 0, STR_CONV_MODE_RIGHT_ALIGN, 1);
            gSaveBlock1.mail[i].itemId = ITEM_NONE;
        }
        StringCopy(gStringVar3, gSpeciesNames[gSaveBlock1.mail[i].species]);
        StringExpandPlaceholders(mailStatusStrings[i], mailStatusFormat);
        menuActions[i].text = mailStatusStrings[i];
        menuActions[i].func.u8_void = NULL;
    }
    Menu_DrawStdWindowFrame(0, 0, 16, 19);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(menuActions), menuActions);
    InitMenu(0, 1, 1, ARRAY_COUNT(menuActions), 0, 15);
    switch (action)
    {
    case DEBUG_MAIL_ACTION_VIEW:
        gMenuCallback = DebugMailChoosePreviewSlot;
        break;
    case DEBUG_MAIL_ACTION_REGISTER:
        gMenuCallback = DebugMailChooseRegistrationSlot;
        break;
    case DEBUG_MAIL_ACTION_GIVE:
        gMenuCallback = DebugMailChooseSpeciesEditSlot;
        break;
    case DEBUG_MAIL_ACTION_DELETE:
        gMenuCallback = DebugMailChooseDeletionSlot;
        break;
    }
}

u8 DebugMailHandleActionInput(void)
{
    s8 input = Menu_ProcessInput();

    switch (input)
    {
    case MENU_B_PRESSED:
        SetMainCallback2(CB2_DebugMailExit);
        return 1;
    case MENU_NOTHING_CHOSEN:
        return 0;
    }

    switch (input)
    {
    case DEBUG_MAIL_ACTION_VIEW:
        DebugMailDrawSlotList(input);
        return 0;
    case DEBUG_MAIL_ACTION_REGISTER:
        DebugMailDrawSlotList(input);
        return 0;
    case DEBUG_MAIL_ACTION_GIVE:
        DebugMailDrawSlotList(input);
        return 0;
    case DEBUG_MAIL_ACTION_DELETE:
        DebugMailDrawSlotList(input);
        return 0;
    }

    return 1;
}

const struct MenuAction gDebugMailMenuActions[] =
{
    [DEBUG_MAIL_ACTION_VIEW] = {gDebugMailText_ViewMail},
    [DEBUG_MAIL_ACTION_REGISTER] = {gDebugMailText_RegisterMail},
    [DEBUG_MAIL_ACTION_GIVE] = {gDebugMailText_GiveMail},
    [DEBUG_MAIL_ACTION_DELETE] = {gDebugMailText_DeleteMail},
};

void DebugMailDrawActionMenu(void)
{
    Menu_DrawStdWindowFrame(0, 0, 9, 9);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(gDebugMailMenuActions), gDebugMailMenuActions);
    InitMenu(0, 1, 1, ARRAY_COUNT(gDebugMailMenuActions), 0, 8);
    gMenuCallback = DebugMailHandleActionInput;
}

void CB2_DebugMailInitMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        if (sDebugMailPreviewActive != 0)
        {
            gMain.state = 2;
            sDebugMailPreviewActive = FALSE;
            return;
        }
        else
        {
            ScanlineEffect_Stop();
            ResetPaletteFade();
            SetVBlankCallback(VBlankCB_MailRead);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
        break;
    case 1:
        if (UpdatePaletteFade())
            return;
        break;
    case 2:
        SetVBlankCallback(NULL);
        REG_BG0HOFS = 0;
        REG_BG0VOFS = 0;
        REG_BG1HOFS = 0;
        REG_BG1VOFS = 0;
        REG_BG2VOFS = 0;
        REG_BG2HOFS = 0;
        REG_BG3HOFS = 0;
        REG_BG3VOFS = 0;
        break;
    case 3:
        ResetSpriteData();
        ResetTasks();
        FreeAllSpritePalettes();
        break;
    case 4:
        Text_LoadWindowTemplate(&gMenuTextWindowTemplate);
        InitMenuWindow(&gMenuTextWindowTemplate);
        Menu_EraseScreen();
        break;
    case 5:
        LoadPalette(sMailGraphics[ITEM_TO_MAIL(FIRST_MAIL_INDEX)].palette, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
        LZ77UnCompVram(sMailGraphics[ITEM_TO_MAIL(FIRST_MAIL_INDEX)].tiles, BG_CHAR_ADDR(0));
        DmaFill16(3, 1, BG_SCREEN_ADDR(8), 0x500);
        break;
    case 6:
        REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x512;
        REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(8) | BGCNT_16COLOR | BGCNT_TXT256x256;
        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON;
        DebugMailDrawActionMenu();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_MailRead);
        break;
    case 7:
        if (!UpdatePaletteFade())
            return;
        break;
    case 8:
        CreateTask(Task_DebugMailRunMenuCallback, 0);
        SetMainCallback2(CB2_DebugMailMain);
        break;
    default:
        return;
    }
    gMain.state++;
}

#endif
