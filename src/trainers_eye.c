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
#include "de_string_util.h"
#include "string_util.h"

struct TrainersEyeGymLeadersAndE4
{
    u16 opponentId;
    u16 regionMapSectionId;
};

static const struct TrainersEyeGymLeadersAndE4 sGymLeaderTrainersEye[13] = {
    {TRAINER_ROXANNE,       MAPSEC_RUSTBORO_CITY},
    {TRAINER_BRAWLY,        MAPSEC_DEWFORD_TOWN},
    {TRAINER_WATTSON,       MAPSEC_MAUVILLE_CITY},
    {TRAINER_FLANNERY,      MAPSEC_LAVARIDGE_TOWN},
    {TRAINER_NORMAN,        MAPSEC_PETALBURG_CITY},
    {TRAINER_WINONA,        MAPSEC_FORTREE_CITY},
    {TRAINER_TATE_AND_LIZA, MAPSEC_MOSSDEEP_CITY},
    {TRAINER_WALLACE,       MAPSEC_SOOTOPOLIS_CITY},
    {TRAINER_SIDNEY,        MAPSEC_EVER_GRANDE_CITY},
    {TRAINER_PHOEBE,        MAPSEC_EVER_GRANDE_CITY},
    {TRAINER_GLACIA,        MAPSEC_EVER_GRANDE_CITY},
    {TRAINER_DRAKE,         MAPSEC_EVER_GRANDE_CITY},
    {TRAINER_STEVEN,        MAPSEC_EVER_GRANDE_CITY}
};

void sub_80F6E04(u8);

void sub_80F6C20(void)
{
    u16 i;

    gPokenavState->numRegistered = 0;

    for (i = 0; i < REMATCH_TABLE_ENTRIES; i++)
    {
        if (HasTrainerBeenFought(gRematchTable[i].trainerIds[0]))
        {
            gPokenavState->trainersEye[gPokenavState->numRegistered].opponentId = gRematchTable[i].trainerIds[0];
            gPokenavState->trainersEye[gPokenavState->numRegistered].rematchTableIdx = i;
            gPokenavState->trainersEye[gPokenavState->numRegistered].rematchNo = gSaveBlock1.trainerRematches[i];
            gPokenavState->trainersEye[gPokenavState->numRegistered].regionMapSectionId = Overworld_GetMapHeaderByGroupAndId(gRematchTable[i].mapGroup, gRematchTable[i].mapNum)->regionMapSectionId;
            gPokenavState->numRegistered++;
        }
    }

    for (i = 0; i < ARRAY_COUNT(sGymLeaderTrainersEye); i++)
    {
        {
            if (HasTrainerBeenFought(sGymLeaderTrainersEye[i].opponentId))
            {
                gPokenavState->trainersEye[gPokenavState->numRegistered].opponentId = sGymLeaderTrainersEye[i].opponentId;
                gPokenavState->trainersEye[gPokenavState->numRegistered].regionMapSectionId = sGymLeaderTrainersEye[i].regionMapSectionId;
                gPokenavState->trainersEye[gPokenavState->numRegistered].rematchNo = 0;
                gPokenavState->trainersEye[gPokenavState->numRegistered].rematchTableIdx = i + REMATCH_TABLE_ENTRIES;
                gPokenavState->numRegistered++;
            }
        }
    }

    gPokenavState->selectedIndexOffset = 0;
    gPokenavState->windowTopIndex = 0;
    gPokenavState->listSelectedIndex = 0;
    gPokenavState->lastVisibleListIndex = gPokenavState->numRegistered <= 8 ? gPokenavState->numRegistered - 1 : 7;
    gPokenavState->lastListIndex = gPokenavState->numRegistered - 1;
    gPokenavState->hasListScrollArrows = gPokenavState->lastListIndex < 8 ? 0 : 1;
}

void sub_80F6DB8(void)
{
    s32 r1 = 0;
    gPokenavState->loadId = r1;
    sub_80F6E04(0);
    gPokenavState->trainerEyesPortraitXOffset = -72;
    CreateOrUpdateTrainerEyesPortrait(0);
    gPokenavState->currIndex = gPokenavState->listSelectedIndex;
}

void sub_80F6E04(u8 loadId)
{
    u16 index = gPokenavState->trainersEye[gPokenavState->listSelectedIndex].opponentId;
    u8 trainerPic = gTrainers[index].trainerPic;
    DecompressPicFromTable_2(&gTrainerFrontPicTable[trainerPic], gTrainerFrontPicCoords[trainerPic].size, 1, gPokenavState->spriteGfxScratchBuffer, gPokenavState->spriteGfxBuffers[loadId], trainerPic);
    LZ77UnCompWram(gTrainerFrontPicPaletteTable[trainerPic].data, gPokenavState->portraitPaletteBuffers[loadId]);
}

bool8 sub_80F6E9C(void)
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

bool8 sub_80F6ED4(void)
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

void sub_80F6F10(void)
{
    gPokenavState->unkD15E = 0;
    gPokenavState->unkD15F = 0;
    REG_BLDCNT = BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 0;
    REG_WININ = WININ_WIN0_ALL | WININ_WIN1_ALL;
    REG_WINOUT = WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ | WINOUT_WINOBJ_BG_ALL | WINOUT_WINOBJ_OBJ;
    sub_80F6FB8(0);
}

void sub_80F6F64(void)
{
    if (++gPokenavState->unkD15E > 8)
    {
        gPokenavState->unkD15E = 0;
        ++gPokenavState->unkD15F;
        if (gPokenavState->unkD15F & 1)
            REG_BLDY = 6;
        else
            REG_BLDY = 0;
    }
}

void sub_80F6FB8(bool8 a0)
{
    if (!a0)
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

void sub_80F6FFC(void)
{
    REG_BLDCNT = BLDCNT_EFFECT_NONE;
    REG_BLDY = 0;
}

void sub_80F700C(u8 *str, u16 index)
{
    const struct Trainer *trainer = &gTrainers[gPokenavState->trainersEye[index].opponentId];
    u8 *str2 = str;

    str2 = str;
    if (index < gPokenavState->numRegistered)
    {
#if ENGLISH
        str2 = StringCopy(str2, gTrainerClassNames[trainer->trainerClass]);
#elif GERMAN
        str2 = StringCopy(str2, GetGermanTrainerClassName(0, gPokenavState->trainersEye[index].opponentId));
#endif

        str2[0] = EXT_CTRL_CODE_BEGIN;
        str2[1] = EXT_CTRL_CODE_CLEAR_TO;
        str2[2] = 0x4B;
        str2 += 3;
        str2 = StringCopy(str2, trainer->trainerName);
    }

    str2[0] = EXT_CTRL_CODE_BEGIN;
    str2[1] = EXT_CTRL_CODE_CLEAR_TO;
    str2[2] = 0x80;
    str2[3] = EOS;
}

void sub_80F708C(s8 delta)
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

bool8 sub_80F70FC(void)
{
    switch (gPokenavState->helperState)
    {
    case 0:
        if (!sub_80F6ED4())
            gPokenavState->helperState++;
        break;
    case 1:
        sub_80F6E04(0);
        gPokenavState->helperState++;
        break;
    case 2:
        CreateOrUpdateTrainerEyesPortrait(0);
        gPokenavState->helperState++;
        break;
    case 3:
        sub_80F700C(gPokenavState->pokenavTextBuffer, gPokenavState->listSelectedIndex);
        UpdateTrainerEyesNameSprites(gPokenavState->pokenavTextBuffer);
        RedrawSelectedTrainerEyesListRow();
        PrintTrainerEyesLocation(gPokenavState->listSelectedIndex);
        gPokenavState->helperState++;
        break;
    case 4:
        LoadTrainerEyesDescriptionLines();
        gPokenavState->unkBC95 = 0;
        gPokenavState->helperState++;
        // fallthrough
    case 5:
        if (gPokenavState->unkBC95 < 2){
            PrintTrainerEyesDescriptionStep();
            gPokenavState->unkBC95++;
            break;
        }
        gPokenavState->helperState++;
        // fallthrough
    case 6:
        if (!sub_80F6E9C() && !PrintTrainerEyesDescriptionStep())
            gPokenavState->helperState++;
        break;
    default:
        return FALSE;
    }

    return TRUE;
}

void CalculateNumAdditionalSparkles(u8 monIndex)
{
    u8 sheen = GetMonData(&gPlayerParty[monIndex], MON_DATA_SHEEN);
    gPokenavState->numSparkles[gPokenavState->loadId] = GET_NUM_CONDITION_SPARKLES(sheen);
}
