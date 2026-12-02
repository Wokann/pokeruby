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

    gPokenavStructPtr->numRegistered = 0;

    for (i = 0; i < REMATCH_TABLE_ENTRIES; i++)
    {
        if (HasTrainerBeenFought(gRematchTable[i].trainerIds[0]))
        {
            gPokenavStructPtr->trainersEye[gPokenavStructPtr->numRegistered].opponentId = gRematchTable[i].trainerIds[0];
            gPokenavStructPtr->trainersEye[gPokenavStructPtr->numRegistered].rematchTableIdx = i;
            gPokenavStructPtr->trainersEye[gPokenavStructPtr->numRegistered].rematchNo = gSaveBlock1.trainerRematches[i];
            gPokenavStructPtr->trainersEye[gPokenavStructPtr->numRegistered].regionMapSectionId = Overworld_GetMapHeaderByGroupAndId(gRematchTable[i].mapGroup, gRematchTable[i].mapNum)->regionMapSectionId;
            gPokenavStructPtr->numRegistered++;
        }
    }

    for (i = 0; i < ARRAY_COUNT(sGymLeaderTrainersEye); i++)
    {
        {
            if (HasTrainerBeenFought(sGymLeaderTrainersEye[i].opponentId))
            {
                gPokenavStructPtr->trainersEye[gPokenavStructPtr->numRegistered].opponentId = sGymLeaderTrainersEye[i].opponentId;
                gPokenavStructPtr->trainersEye[gPokenavStructPtr->numRegistered].regionMapSectionId = sGymLeaderTrainersEye[i].regionMapSectionId;
                gPokenavStructPtr->trainersEye[gPokenavStructPtr->numRegistered].rematchNo = 0;
                gPokenavStructPtr->trainersEye[gPokenavStructPtr->numRegistered].rematchTableIdx = i + REMATCH_TABLE_ENTRIES;
                gPokenavStructPtr->numRegistered++;
            }
        }
    }

    gPokenavStructPtr->selectedIndexOffset = 0;
    gPokenavStructPtr->windowTopIndex = 0;
    gPokenavStructPtr->unk876E = 0;
    gPokenavStructPtr->unk8772 = gPokenavStructPtr->numRegistered <= 8 ? gPokenavStructPtr->numRegistered - 1 : 7;
    gPokenavStructPtr->unk8774 = gPokenavStructPtr->numRegistered - 1;
    gPokenavStructPtr->unk87C9 = gPokenavStructPtr->unk8774 < 8 ? 0 : 1;
}

void sub_80F6DB8(void)
{
    s32 r1 = 0;
    gPokenavStructPtr->loadId = r1;
    sub_80F6E04(0);
    gPokenavStructPtr->unkD15A = -72;
    sub_80F2F7C(0);
    gPokenavStructPtr->currIndex = gPokenavStructPtr->unk876E;
}

void sub_80F6E04(u8 loadId)
{
    u16 index = gPokenavStructPtr->trainersEye[gPokenavStructPtr->unk876E].opponentId;
    u8 trainerPic = gTrainers[index].trainerPic;
    DecompressPicFromTable_2(&gTrainerFrontPicTable[trainerPic], gTrainerFrontPicCoords[trainerPic].size, 1, gPokenavStructPtr->unk131E4, gPokenavStructPtr->unkD1E4[loadId], trainerPic);
    LZ77UnCompWram(gTrainerFrontPicPaletteTable[trainerPic].data, gPokenavStructPtr->unk0[loadId]);
}

bool8 sub_80F6E9C(void)
{
    if (gPokenavStructPtr->unkD15A == 0)
    {
        return FALSE;
    }
    if ((gPokenavStructPtr->unkD15A += 8) >= 0)
    {
        gPokenavStructPtr->unkD15A = 0;
        return FALSE;
    }
    return TRUE;
}

bool8 sub_80F6ED4(void)
{
    if (gPokenavStructPtr->unkD15A == -72)
    {
        return FALSE;
    }
    if ((gPokenavStructPtr->unkD15A -= 8) <= -72)
    {
        gPokenavStructPtr->unkD15A = -72;
        return FALSE;
    }
    return TRUE;
}

void sub_80F6F10(void)
{
    gPokenavStructPtr->unkD15E = 0;
    gPokenavStructPtr->unkD15F = 0;
    REG_BLDCNT = BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 0;
    REG_WININ = WININ_WIN0_ALL | WININ_WIN1_ALL;
    REG_WINOUT = WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ | WINOUT_WINOBJ_BG_ALL | WINOUT_WINOBJ_OBJ;
    sub_80F6FB8(0);
}

void sub_80F6F64(void)
{
    if (++gPokenavStructPtr->unkD15E > 8)
    {
        gPokenavStructPtr->unkD15E = 0;
        ++gPokenavStructPtr->unkD15F;
        if (gPokenavStructPtr->unkD15F & 1)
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
    const struct Trainer *trainer = &gTrainers[gPokenavStructPtr->trainersEye[index].opponentId];
    u8 *str2 = str;

    str2 = str;
    if (index < gPokenavStructPtr->numRegistered)
    {
#if ENGLISH
        str2 = StringCopy(str2, gTrainerClassNames[trainer->trainerClass]);
#elif GERMAN
        str2 = StringCopy(str2, GetGermanTrainerClassName(0, gPokenavStructPtr->trainersEye[index].opponentId));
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
    gPokenavStructPtr->unk876E += delta;
    if (gPokenavStructPtr->unk876E < 0)
    {
        gPokenavStructPtr->unk876E = gPokenavStructPtr->unk8774;
    }
    if (gPokenavStructPtr->unk876E > gPokenavStructPtr->unk8774)
    {
        gPokenavStructPtr->unk876E = 0;
    }
    gPokenavStructPtr->unkBC94 = delta;
    gPokenavStructPtr->currIndex = gPokenavStructPtr->unk876E;
    gPokenavStructPtr->helperState = 0;
}

bool8 sub_80F70FC(void)
{
    switch (gPokenavStructPtr->helperState)
    {
    case 0:
        if (!sub_80F6ED4())
            gPokenavStructPtr->helperState++;
        break;
    case 1:
        sub_80F6E04(0);
        gPokenavStructPtr->helperState++;
        break;
    case 2:
        sub_80F2F7C(0);
        gPokenavStructPtr->helperState++;
        break;
    case 3:
        sub_80F700C(gPokenavStructPtr->unk8788, gPokenavStructPtr->unk876E);
        sub_80F43D4(gPokenavStructPtr->unk8788);
        sub_80F105C();
        sub_80F0FFC(gPokenavStructPtr->unk876E);
        gPokenavStructPtr->helperState++;
        break;
    case 4:
        LoadTrainerEyesDescriptionLines();
        gPokenavStructPtr->unkBC95 = 0;
        gPokenavStructPtr->helperState++;
        // fallthrough
    case 5:
        if (gPokenavStructPtr->unkBC95 < 2){
            sub_80F0D5C();
            gPokenavStructPtr->unkBC95++;
            break;
        }
        gPokenavStructPtr->helperState++;
        // fallthrough
    case 6:
        if (!sub_80F6E9C() && !sub_80F0D5C())
            gPokenavStructPtr->helperState++;
        break;
    default:
        return FALSE;
    }

    return TRUE;
}

void CalculateNumAdditionalSparkles(u8 monIndex)
{
    u8 sheen = GetMonData(&gPlayerParty[monIndex], MON_DATA_SHEEN);
    gPokenavStructPtr->numSparkles[gPokenavStructPtr->loadId] = GET_NUM_CONDITION_SPARKLES(sheen);
}
