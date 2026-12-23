#include "global.h"
#include "main.h"
#include "decompress.h"
#include "battle_setup.h"
#include "overworld.h"
#include "pokenav.h"
#include "battle.h"
#include "data.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "text.h"
#include "international_string_util.h"
#include "string_util.h"

struct TrainerEyesLeagueTrainer
{
    u16 opponentId;
    mapsec_u16_t regionMapSectionId;
};

static const struct TrainerEyesLeagueTrainer sTrainerEyesLeagueTrainers[TRAINER_EYES_LEAGUE_COUNT] = {
    [TRAINER_EYES_ROXANNE]       = {TRAINER_ROXANNE,       MAPSEC_RUSTBORO_CITY},
    [TRAINER_EYES_BRAWLY]        = {TRAINER_BRAWLY,        MAPSEC_DEWFORD_TOWN},
    [TRAINER_EYES_WATTSON]       = {TRAINER_WATTSON,       MAPSEC_MAUVILLE_CITY},
    [TRAINER_EYES_FLANNERY]      = {TRAINER_FLANNERY,      MAPSEC_LAVARIDGE_TOWN},
    [TRAINER_EYES_NORMAN]        = {TRAINER_NORMAN,        MAPSEC_PETALBURG_CITY},
    [TRAINER_EYES_WINONA]        = {TRAINER_WINONA,        MAPSEC_FORTREE_CITY},
    [TRAINER_EYES_TATE_AND_LIZA] = {TRAINER_TATE_AND_LIZA, MAPSEC_MOSSDEEP_CITY},
    [TRAINER_EYES_WALLACE]       = {TRAINER_WALLACE,       MAPSEC_SOOTOPOLIS_CITY},
    [TRAINER_EYES_SIDNEY]        = {TRAINER_SIDNEY,        MAPSEC_EVER_GRANDE_CITY},
    [TRAINER_EYES_PHOEBE]        = {TRAINER_PHOEBE,        MAPSEC_EVER_GRANDE_CITY},
    [TRAINER_EYES_GLACIA]        = {TRAINER_GLACIA,        MAPSEC_EVER_GRANDE_CITY},
    [TRAINER_EYES_DRAKE]         = {TRAINER_DRAKE,         MAPSEC_EVER_GRANDE_CITY},
    [TRAINER_EYES_STEVEN]        = {TRAINER_STEVEN,        MAPSEC_EVER_GRANDE_CITY}
};

static void LoadTrainerEyesPortraitGfx(u8 loadId);

void BuildTrainerEyesList(void)
{
    u16 i;

    gPokenavState->numRegistered = 0;

    for (i = 0; i < REMATCH_TABLE_ENTRIES; i++)
    {
        if (HasTrainerBeenFought(gRematchTable[i].trainerIds[0]))
        {
            gPokenavState->trainerEyesEntries[gPokenavState->numRegistered].opponentId = gRematchTable[i].trainerIds[0];
            gPokenavState->trainerEyesEntries[gPokenavState->numRegistered].rematchTableIdx = i;
            gPokenavState->trainerEyesEntries[gPokenavState->numRegistered].rematchNo = gSaveBlock1.trainerRematches[i];
            gPokenavState->trainerEyesEntries[gPokenavState->numRegistered].regionMapSectionId = Overworld_GetMapHeaderByGroupAndId(gRematchTable[i].mapGroup, gRematchTable[i].mapNum)->regionMapSectionId;
            gPokenavState->numRegistered++;
        }
    }

    for (i = 0; i < ARRAY_COUNT(sTrainerEyesLeagueTrainers); i++)
    {
        if (HasTrainerBeenFought(sTrainerEyesLeagueTrainers[i].opponentId))
        {
            gPokenavState->trainerEyesEntries[gPokenavState->numRegistered].opponentId = sTrainerEyesLeagueTrainers[i].opponentId;
            gPokenavState->trainerEyesEntries[gPokenavState->numRegistered].regionMapSectionId = sTrainerEyesLeagueTrainers[i].regionMapSectionId;
            gPokenavState->trainerEyesEntries[gPokenavState->numRegistered].rematchNo = 0;
            gPokenavState->trainerEyesEntries[gPokenavState->numRegistered].rematchTableIdx = i + REMATCH_TABLE_ENTRIES;
            gPokenavState->numRegistered++;
        }
    }

    gPokenavState->selectedIndexOffset = 0;
    gPokenavState->windowTopIndex = 0;
    gPokenavState->listSelectedIndex = 0;
    gPokenavState->lastVisibleListIndex = gPokenavState->numRegistered <= POKENAV_LIST_ROWS ? gPokenavState->numRegistered - 1 : POKENAV_LIST_ROWS - 1;
    gPokenavState->lastListIndex = gPokenavState->numRegistered - 1;
    gPokenavState->hasListScrollArrows = gPokenavState->lastListIndex >= POKENAV_LIST_ROWS;
}

void InitTrainerEyesPortrait(void)
{
    s32 initialLoadId = 0;
    gPokenavState->loadId = initialLoadId;
    LoadTrainerEyesPortraitGfx(0);
    gPokenavState->trainerEyesPortraitXOffset = -72;
    CreateOrUpdateTrainerEyesPortrait(0);
    gPokenavState->currIndex = gPokenavState->listSelectedIndex;
}

static void LoadTrainerEyesPortraitGfx(u8 loadId)
{
    u16 trainerId = gPokenavState->trainerEyesEntries[gPokenavState->listSelectedIndex].opponentId;
    u8 trainerPic = gTrainers[trainerId].trainerPic;
    DecompressPicFromTable_2(&gTrainerFrontPicTable[trainerPic], gTrainerFrontPicCoords[trainerPic].size, 1, gPokenavState->spriteGfxScratchBuffer, gPokenavState->spriteGfxBuffers[loadId], trainerPic);
    LZ77UnCompWram(gTrainerFrontPicPaletteTable[trainerPic].data, gPokenavState->portraitPaletteBuffers[loadId]);
}

bool8 SlideTrainerEyesPortraitIn(void)
{
    if (gPokenavState->trainerEyesPortraitXOffset == 0)
    {
        return FALSE;
    }
    if ((gPokenavState->trainerEyesPortraitXOffset += 8) >= 0)
    {
        gPokenavState->trainerEyesPortraitXOffset = 0;
        return FALSE;
    }
    return TRUE;
}

bool8 SlideTrainerEyesPortraitOut(void)
{
    if (gPokenavState->trainerEyesPortraitXOffset == -72)
    {
        return FALSE;
    }
    if ((gPokenavState->trainerEyesPortraitXOffset -= 8) <= -72)
    {
        gPokenavState->trainerEyesPortraitXOffset = -72;
        return FALSE;
    }
    return TRUE;
}

void InitTrainerEyesRematchIconFlash(void)
{
    gPokenavState->rematchIconFlashFrameCounter = 0;
    gPokenavState->rematchIconFlashPhase = 0;
    REG_BLDCNT = BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 0;
    REG_WININ = WININ_WIN0_ALL | WININ_WIN1_ALL;
    REG_WINOUT = WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ | WINOUT_WINOBJ_BG_ALL | WINOUT_WINOBJ_OBJ;
    SetTrainerEyesRematchIconWindow(FALSE);
}

void UpdateTrainerEyesRematchIconFlash(void)
{
    if (++gPokenavState->rematchIconFlashFrameCounter > 8)
    {
        gPokenavState->rematchIconFlashFrameCounter = 0;
        ++gPokenavState->rematchIconFlashPhase;
        if (gPokenavState->rematchIconFlashPhase & 1)
            REG_BLDY = 6;
        else
            REG_BLDY = 0;
    }
}

void SetTrainerEyesRematchIconWindow(bool8 singleRow)
{
    if (!singleRow)
    {
        REG_WIN0H = WIN_RANGE(232, DISPLAY_WIDTH);
        REG_WIN0V = WIN_RANGE(8, 136);
    }
    else
    {
        REG_WIN0H = WIN_RANGE(232, DISPLAY_WIDTH);
        REG_WIN0V = WIN_RANGE(8, 24);
    }
}

void StopTrainerEyesRematchIconFlash(void)
{
    REG_BLDCNT = BLDCNT_EFFECT_NONE;
    REG_BLDY = 0;
}

void BufferTrainerEyesListRowText(u8 *str, u16 index)
{
    const struct Trainer *trainer = &gTrainers[gPokenavState->trainerEyesEntries[index].opponentId];
    u8 *dest = str;

    if (index < gPokenavState->numRegistered)
    {
#if ENGLISH
        dest = StringCopy(dest, gTrainerClassNames[trainer->trainerClass]);
#else
        dest = StringCopy(dest, GetLocalizedTrainerClassName(0, gPokenavState->trainerEyesEntries[index].opponentId));
#endif

        dest[0] = EXT_CTRL_CODE_BEGIN;
        dest[1] = EXT_CTRL_CODE_CLEAR_TO;
        dest[2] = 0x4B;
        dest += 3;
        dest = StringCopy(dest, trainer->trainerName);
    }

    dest[0] = EXT_CTRL_CODE_BEGIN;
    dest[1] = EXT_CTRL_CODE_CLEAR_TO;
    dest[2] = 0x80;
    dest[3] = EOS;
}

void ChangeTrainerEyesDetailSelection(s8 delta)
{
    gPokenavState->listSelectedIndex += delta;
    if (gPokenavState->listSelectedIndex < 0)
    {
        gPokenavState->listSelectedIndex = gPokenavState->lastListIndex;
    }
    if (gPokenavState->listSelectedIndex > gPokenavState->lastListIndex)
    {
        gPokenavState->listSelectedIndex = 0;
    }
    gPokenavState->detailSelectionDelta = delta;
    gPokenavState->currIndex = gPokenavState->listSelectedIndex;
    gPokenavState->helperState = 0;
}

bool8 UpdateTrainerEyesDetailSelection(void)
{
    switch (gPokenavState->helperState)
    {
    case 0:
        if (!SlideTrainerEyesPortraitOut())
            gPokenavState->helperState++;
        break;
    case 1:
        LoadTrainerEyesPortraitGfx(0);
        gPokenavState->helperState++;
        break;
    case 2:
        CreateOrUpdateTrainerEyesPortrait(0);
        gPokenavState->helperState++;
        break;
    case 3:
        BufferTrainerEyesListRowText(gPokenavState->pokenavTextBuffer, gPokenavState->listSelectedIndex);
        UpdateTrainerEyesNameSprites(gPokenavState->pokenavTextBuffer);
        RedrawSelectedTrainerEyesListRow();
        PrintTrainerEyesLocation(gPokenavState->listSelectedIndex);
        gPokenavState->helperState++;
        break;
    case 4:
        LoadTrainerEyesDescriptionLines();
        gPokenavState->trainerEyesDetailDrawCount = 0;
        gPokenavState->helperState++;
        // fallthrough
    case 5:
        if (gPokenavState->trainerEyesDetailDrawCount < 2)
        {
            PrintTrainerEyesDescriptionStep();
            gPokenavState->trainerEyesDetailDrawCount++;
            break;
        }
        gPokenavState->helperState++;
        // fallthrough
    case 6:
        if (!SlideTrainerEyesPortraitIn() && !PrintTrainerEyesDescriptionStep())
            gPokenavState->helperState++;
        break;
    default:
        return FALSE;
    }

    return TRUE;
}

// All Pokémon start with 1 sparkle (added by CreateConditionSparkleSprites), so the number here +1
// is the total number of sparkles that appear
void CalculateNumAdditionalSparkles(u8 monIndex)
{
    u8 sheen = GetMonData(&gPlayerParty[monIndex], MON_DATA_SHEEN);
    gPokenavState->numSparkles[gPokenavState->loadId] = GET_NUM_CONDITION_SPARKLES(sheen);
}
