#include "global.h"
#include "decoration.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_camera.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_specials.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "fldeff_misc.h"
#include "international_string_util.h"
#include "item_menu.h"
#include "link.h"
#include "list_menu.h"
#include "main.h"
#include "map_name_popup.h"
#include "menu.h"
#include "menu_helpers.h"
#include "metatile_behavior.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "script.h"
#include "secret_base.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "constants/characters.h"
#include "constants/event_bg.h"
#include "constants/decorations.h"
#include "constants/event_objects.h"
#include "constants/field_specials.h"
#include "constants/items.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"
#include "constants/metatile_labels.h"
#include "constants/moves.h"
#include "constants/secret_bases.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/vars.h"

// Values for registryStatus
enum {
    UNREGISTERED,
    REGISTERED,
    NEW, // Protect newly mixed bases unless the incoming base is marked for registration.
};

struct SecretBaseEntranceMetatiles
{
    u16 closedMetatileId;
    u16 openMetatileId;
};

static EWRAM_DATA u8 sCurSecretBaseId = 0;

static void ClearSecretBase(struct SecretBase *secretBase);
static void SetCurSecretBaseId(void);
static u8 GetSecretBaseTypeInFrontOfPlayer_(void);
static void FindMetatileIdMapCoords(s16 *x, s16 *y, u16 metatileId);
static u8 GetNameLength(const u8 *secretBaseOwnerName);
static void SetSecretBaseWarpDestination(void);
static void Task_EnterSecretBase(u8 taskId);
static void EnterNewlyCreatedSecretBase_WaitFadeIn(u8 taskId);
static void EnterNewlyCreatedSecretBase_StartFadeIn(void);
static void Task_EnterNewlyCreatedSecretBase(u8 taskId);
static void Task_WarpOutOfSecretBase(u8 taskId);
static void WarpOutOfSecretBase(void);
static bool8 IsSecretBaseRegistered(u8 secretBaseIdx);
static u8 GetAverageEVs(struct Pokemon *pokemon);
static void ClosePlayerSecretBaseEntrance(void);
static u8 GetNumRegisteredSecretBases(void);
static void Task_ShowSecretBaseRegistryMenu(u8 taskId);
static void BuildRegistryMenuItems(u8 taskId);
static void FinalizeRegistryMenu(u8 taskId);
static void HandleRegistryMenuInput(u8 taskId);
static u8 GetRegisteredSecretBaseIndex(u8 registryIndex);
static void ShowRegistryMenuActions(u8 taskId);
static void HandleRegistryMenuActionsInput(u8 taskId);
static void ShowRegistryMenuDeleteConfirmation(u8 taskId);
static void ShowRegistryMenuDeleteYesNo(u8 taskId);
static void DeleteRegistry_Yes(u8 taskId);
static void DeleteRegistry_No(u8 taskId);
static void ReturnToMainRegistryMenu(u8 taskId);
static void GoToSecretBasePCRegisterMenu(u8 taskId);
static u8 GetSecretBaseOwnerType(u8 secretBaseIdx);
static void SaveSecretBase(u8 secretBaseIdx, struct SecretBase *secretBase);
static bool8 SecretBasesHaveSameTrainerId(struct SecretBase *secretBase1, struct SecretBase *secretBase2);
static bool8 SecretBasesHaveSameTrainerName(struct SecretBase *sbr1, struct SecretBase *sbr2);
static bool8 SecretBasesBelongToSamePlayer(struct SecretBase *secretBase1, struct SecretBase *secretBase2);
static s16 GetSecretBaseIndexFromId(u8 secretBaseId);
static u8 FindAvailableSecretBaseIndex(void);
static u8 FindUnregisteredSecretBaseIndex(void);
static u8 TrySaveFriendsSecretBase(struct SecretBase *secretBase);
static void SortSecretBasesByRegistryStatus(void);
static void TrySaveFriendsSecretBases(struct SecretBase *secretBases, u8 registryStatus);
static bool8 SecretBaseBelongsToPlayer(struct SecretBase *secretBase);
static void DeleteFirstOldBaseFromPlayerInRecordMixingFriendsRecords(struct SecretBase *basesA, struct SecretBase *basesB, struct SecretBase *basesC);
static bool8 ClearDuplicateOwnedSecretBase(struct SecretBase *secretBase, struct SecretBase *secretBases, u8 idx);
static void ClearDuplicateOwnedSecretBases(struct SecretBase *playersBases, struct SecretBase *friendsBasesA, struct SecretBase *friendsBasesB, struct SecretBase *friendsBasesC);
static void SaveRecordMixBases(struct SecretBase *basesA, struct SecretBase *basesB, struct SecretBase *basesC);

static const struct SecretBaseEntranceMetatiles sSecretBaseEntranceMetatiles[] =
{
    {.closedMetatileId = METATILE_General_SecretBase_TreeLeft,  .openMetatileId = METATILE_General_SecretBase_VineLeft},
    {.closedMetatileId = METATILE_General_SecretBase_TreeRight, .openMetatileId = METATILE_General_SecretBase_VineRight},
    {.closedMetatileId = METATILE_General_RedCaveIndent,        .openMetatileId = METATILE_General_RedCaveOpen},
    {.closedMetatileId = METATILE_General_YellowCaveIndent,     .openMetatileId = METATILE_General_YellowCaveOpen},
    {.closedMetatileId = METATILE_General_BlueCaveIndent,       .openMetatileId = METATILE_General_BlueCaveOpen},
    {.closedMetatileId = METATILE_Fallarbor_BrownCaveIndent,    .openMetatileId = METATILE_Fallarbor_BrownCaveOpen},
    {.closedMetatileId = METATILE_Fortree_SecretBase_Shrub,     .openMetatileId = METATILE_Fortree_SecretBase_ShrubOpen},
};

// mapNum, warpId, x, y
// x, y positions are for when the player warps in for the first time (in front of the computer)
static const u8 sSecretBaseEntrancePositions[NUM_SECRET_BASE_GROUPS * 4] =
{
    [SECRET_BASE_RED_CAVE1]    = MAP_NUM(MAP_SECRET_BASE_RED_CAVE1),    0,  1,  3,
    [SECRET_BASE_RED_CAVE2]    = MAP_NUM(MAP_SECRET_BASE_RED_CAVE2),    0,  5,  9,
    [SECRET_BASE_RED_CAVE3]    = MAP_NUM(MAP_SECRET_BASE_RED_CAVE3),    0,  1,  3,
    [SECRET_BASE_RED_CAVE4]    = MAP_NUM(MAP_SECRET_BASE_RED_CAVE4),    0,  7, 13,
    [SECRET_BASE_BROWN_CAVE1]  = MAP_NUM(MAP_SECRET_BASE_BROWN_CAVE1),  0,  2,  3,
    [SECRET_BASE_BROWN_CAVE2]  = MAP_NUM(MAP_SECRET_BASE_BROWN_CAVE2),  0,  9,  2,
    [SECRET_BASE_BROWN_CAVE3]  = MAP_NUM(MAP_SECRET_BASE_BROWN_CAVE3),  0, 13,  4,
    [SECRET_BASE_BROWN_CAVE4]  = MAP_NUM(MAP_SECRET_BASE_BROWN_CAVE4),  0,  1,  2,
    [SECRET_BASE_BLUE_CAVE1]   = MAP_NUM(MAP_SECRET_BASE_BLUE_CAVE1),   0,  1,  3,
    [SECRET_BASE_BLUE_CAVE2]   = MAP_NUM(MAP_SECRET_BASE_BLUE_CAVE2),   0,  1,  2,
    [SECRET_BASE_BLUE_CAVE3]   = MAP_NUM(MAP_SECRET_BASE_BLUE_CAVE3),   0,  3, 15,
    [SECRET_BASE_BLUE_CAVE4]   = MAP_NUM(MAP_SECRET_BASE_BLUE_CAVE4),   0,  3, 14,
    [SECRET_BASE_YELLOW_CAVE1] = MAP_NUM(MAP_SECRET_BASE_YELLOW_CAVE1), 0,  9,  3,
    [SECRET_BASE_YELLOW_CAVE2] = MAP_NUM(MAP_SECRET_BASE_YELLOW_CAVE2), 0,  8,  7,
    [SECRET_BASE_YELLOW_CAVE3] = MAP_NUM(MAP_SECRET_BASE_YELLOW_CAVE3), 0,  3,  6,
    [SECRET_BASE_YELLOW_CAVE4] = MAP_NUM(MAP_SECRET_BASE_YELLOW_CAVE4), 0,  5,  9,
    [SECRET_BASE_TREE1]        = MAP_NUM(MAP_SECRET_BASE_TREE1),        0,  2,  3,
    [SECRET_BASE_TREE2]        = MAP_NUM(MAP_SECRET_BASE_TREE2),        0,  5,  6,
    [SECRET_BASE_TREE3]        = MAP_NUM(MAP_SECRET_BASE_TREE3),        0, 15,  3,
    [SECRET_BASE_TREE4]        = MAP_NUM(MAP_SECRET_BASE_TREE4),        0,  4, 10,
    [SECRET_BASE_SHRUB1]       = MAP_NUM(MAP_SECRET_BASE_SHRUB1),       0,  3,  3,
    [SECRET_BASE_SHRUB2]       = MAP_NUM(MAP_SECRET_BASE_SHRUB2),       0,  1,  2,
    [SECRET_BASE_SHRUB3]       = MAP_NUM(MAP_SECRET_BASE_SHRUB3),       0,  7,  8,
    [SECRET_BASE_SHRUB4]       = MAP_NUM(MAP_SECRET_BASE_SHRUB4),       0,  9,  6,
};

#define GET_BASE_MAP_NUM(group)    (sSecretBaseEntrancePositions[(group) + 0])
#define GET_BASE_WARP_ID(group)    (sSecretBaseEntrancePositions[(group) + 1])
#define GET_BASE_COMPUTER_X(group) (sSecretBaseEntrancePositions[(group) + 2])
#define GET_BASE_COMPUTER_Y(group) (sSecretBaseEntrancePositions[(group) + 3])

static const struct MenuAction sRegistryMenuActions[] =
{
    {
        .text = gText_DelRegist,
        .func = { .void_u8 = ShowRegistryMenuDeleteConfirmation },
    },
    {
        .text = gText_Exit,
        .func = { .void_u8 = ReturnToMainRegistryMenu },
    },
};

static const struct YesNoFuncTable sDeleteRegistryYesNoFuncs =
{
    .yesFunc = DeleteRegistry_Yes,
    .noFunc = DeleteRegistry_No,
};

static const u8 sSecretBaseOwnerGfxIds[10] =
{
    // Male
    OBJ_EVENT_GFX_YOUNGSTER,
    OBJ_EVENT_GFX_BUG_CATCHER,
    OBJ_EVENT_GFX_RICH_BOY,
    OBJ_EVENT_GFX_CAMPER,
    OBJ_EVENT_GFX_MAN_3,
    // Female
    OBJ_EVENT_GFX_LASS,
    OBJ_EVENT_GFX_GIRL_3,
    OBJ_EVENT_GFX_WOMAN_2,
    OBJ_EVENT_GFX_PICNICKER,
    OBJ_EVENT_GFX_WOMAN_5,
};

static void ClearSecretBase(struct SecretBase *secretBase)
{
    u16 i;
    u16 j;

    secretBase->secretBaseId = 0;
    for (i = 0; i < PLAYER_NAME_LENGTH; i++)
        secretBase->trainerName[i] = EOS;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        secretBase->trainerId[i] = 0x00;
    secretBase->numSecretBasesReceived = 0;
    secretBase->numTimesEntered = 0;
    secretBase->unused = 0;
    secretBase->toRegister = FALSE;
    secretBase->gender = 0;
    secretBase->battledOwnerToday = FALSE;
    secretBase->registryStatus = UNREGISTERED;
    for (i = 0; i < DECOR_MAX_SECRET_BASE; i++)
    {
        secretBase->decorations[i] = DECOR_NONE;
        secretBase->decorationPositions[i] = 0;
    }
    for (i = 0; i < PARTY_SIZE; i++)
    {
        for (j = 0; j < MAX_MON_MOVES; j++)
            secretBase->party.moves[i * MAX_MON_MOVES + j] = MOVE_NONE;
        secretBase->party.personality[i] = 0;
        secretBase->party.EVs[i] = 0;
        secretBase->party.species[i] = SPECIES_NONE;
        secretBase->party.heldItems[i] = ITEM_NONE;
        secretBase->party.levels[i] = 0;
    }
}

void ResetSecretBase(u8 secretBaseIndex)
{
    ClearSecretBase(&gSaveBlock1.secretBases[secretBaseIndex]);
}

void ClearSecretBases(void)
{
    u16 i;
    for (i = 0; i < SECRET_BASES_COUNT; i++)
        ResetSecretBase(i);
}

static void SetCurSecretBaseId(void)
{
    sCurSecretBaseId = gSpecialVar_0x8004;
}

void TrySetCurSecretBaseIndex(void)
{
    u16 i;

    gSpecialVar_Result = FALSE;
    for (i = 0; i < SECRET_BASES_COUNT; i++)
    {
        if (sCurSecretBaseId == gSaveBlock1.secretBases[i].secretBaseId)
        {
            gSpecialVar_Result = TRUE;
            VarSet(VAR_CURRENT_SECRET_BASE, i);
            break;
        }
    }
}

void CheckPlayerHasSecretBase(void)
{
    // The player's secret base is always the first in the array.
    if (gSaveBlock1.secretBases[0].secretBaseId)
        gSpecialVar_Result = TRUE;
    else
        gSpecialVar_Result = FALSE;
}

static u8 GetSecretBaseTypeInFrontOfPlayer_(void)
{
    s16 x, y;
    s16 behavior;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    behavior = MapGridGetMetatileBehaviorAt(x, y) & 0xFFF;
    if (behavior == MB_SECRET_BASE_SPOT_RED_CAVE || behavior == MB_SECRET_BASE_SPOT_RED_CAVE_OPEN)
        return SECRET_BASE_RED_CAVE;

    if (behavior == MB_SECRET_BASE_SPOT_BROWN_CAVE || behavior == MB_SECRET_BASE_SPOT_BROWN_CAVE_OPEN)
        return SECRET_BASE_BROWN_CAVE;

    if (behavior == MB_SECRET_BASE_SPOT_BLUE_CAVE || behavior == MB_SECRET_BASE_SPOT_BLUE_CAVE_OPEN)
        return SECRET_BASE_BLUE_CAVE;

    if (behavior == MB_SECRET_BASE_SPOT_YELLOW_CAVE || behavior == MB_SECRET_BASE_SPOT_YELLOW_CAVE_OPEN)
        return SECRET_BASE_YELLOW_CAVE;

    if (behavior == MB_SECRET_BASE_SPOT_TREE_LEFT  || behavior == MB_SECRET_BASE_SPOT_TREE_LEFT_OPEN
     || behavior == MB_SECRET_BASE_SPOT_TREE_RIGHT || behavior == MB_SECRET_BASE_SPOT_TREE_RIGHT_OPEN)
        return SECRET_BASE_TREE;

    if (behavior == MB_SECRET_BASE_SPOT_SHRUB || behavior == MB_SECRET_BASE_SPOT_SHRUB_OPEN)
        return SECRET_BASE_SHRUB;

    return 0;
}

void GetSecretBaseTypeInFrontOfPlayer(void)
{
    gSpecialVar_0x8007 = GetSecretBaseTypeInFrontOfPlayer_();
}

s16 FindFirstLow12BitMatchIndex(u16 *entries, u8 matchValue)
{
    u16 index;

    for (index = 0; index < 0x200; index++)
    {
        if ((entries[index] & 0xFFF) == matchValue)
            return index;
    }
    return -1;
}

static void FindMetatileIdMapCoords(s16 *x, s16 *y, u16 metatileId)
{
    s16 i, j;

    for (j=0; j<gMapHeader.mapLayout->height; j++)
    {
        for (i=0; i<gMapHeader.mapLayout->width; i++)
        {
            if ((gMapHeader.mapLayout->map[j * gMapHeader.mapLayout->width + i] & MAPGRID_METATILE_ID_MASK) == metatileId)
            {
                *x = i;
                *y = j;
                return;
            }
        }
    }
}

// Opens or closes the secret base entrance metatile in front of the player.
void ToggleSecretBaseEntranceMetatile(void)
{
    u16 i;
    s16 x, y;
    s16 metatileId;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    metatileId = MapGridGetMetatileIdAt(x, y);

    // Look for entrance metatiles to open
    for (i = 0; i < ARRAY_COUNT(sSecretBaseEntranceMetatiles); i++)
    {
        if (sSecretBaseEntranceMetatiles[i].closedMetatileId == metatileId)
        {
            MapGridSetMetatileIdAt(x, y, sSecretBaseEntranceMetatiles[i].openMetatileId | MAPGRID_IMPASSABLE);
            CurrentMapDrawMetatileAt(x, y);
            return;
        }
    }

    // Look for entrance metatiles to close
    for (i = 0; i < ARRAY_COUNT(sSecretBaseEntranceMetatiles); i++)
    {
        if (sSecretBaseEntranceMetatiles[i].openMetatileId == metatileId)
        {
            MapGridSetMetatileIdAt(x, y, sSecretBaseEntranceMetatiles[i].closedMetatileId | MAPGRID_IMPASSABLE);
            CurrentMapDrawMetatileAt(x, y);
            return;
        }
    }
}

static u8 GetNameLength(const u8 *secretBaseOwnerName)
{
    u8 i;
    for (i = 0; i < PLAYER_NAME_LENGTH; i++)
    {
        if (secretBaseOwnerName[i] == EOS)
            return i;
    }

    return PLAYER_NAME_LENGTH;
}

void SetPlayerSecretBase(void)
{
    u8 nameLength;
    u16 i;

    gSaveBlock1.secretBases[0].secretBaseId = sCurSecretBaseId;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        gSaveBlock1.secretBases[0].trainerId[i] = gSaveBlock2.playerTrainerId[i];
    VarSet(VAR_CURRENT_SECRET_BASE, 0);
    nameLength = GetNameLength(gSaveBlock2.playerName);
    memset(gSaveBlock1.secretBases[0].trainerName, EOS, PLAYER_NAME_LENGTH);
    StringCopyN(gSaveBlock1.secretBases[0].trainerName, gSaveBlock2.playerName, nameLength);
    gSaveBlock1.secretBases[0].gender = gSaveBlock2.playerGender;
    VarSet(VAR_SECRET_BASE_MAP, gMapHeader.regionMapSectionId);
}

// Set the 'open' entrance metatile for any occupied secret base on this map
void SetOccupiedSecretBaseEntranceMetatiles(struct MapEvents const *events)
{
    u16 bgId;
    u16 i, j;
    s16 tile_id;

    for (bgId = 0; bgId < events->bgEventCount; bgId++)
    {
        if (events->bgEvents[bgId].kind == BG_EVENT_SECRET_BASE)
        {
            for (j = 0; j < SECRET_BASES_COUNT; j++)
            {
                if (gSaveBlock1.secretBases[j].secretBaseId == events->bgEvents[bgId].bgUnion.secretBaseId)
                {
                    tile_id = MapGridGetMetatileIdAt(events->bgEvents[bgId].x + MAP_OFFSET, events->bgEvents[bgId].y + MAP_OFFSET);
                    for (i = 0; i < ARRAY_COUNT(sSecretBaseEntranceMetatiles); i++)
                    {
                        if (sSecretBaseEntranceMetatiles[i].closedMetatileId == tile_id)
                        {
                            MapGridSetMetatileIdAt(events->bgEvents[bgId].x + MAP_OFFSET, events->bgEvents[bgId].y + MAP_OFFSET, sSecretBaseEntranceMetatiles[i].openMetatileId | MAPGRID_IMPASSABLE);
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
}

static void SetSecretBaseWarpDestination(void)
{
    s8 secretBaseGroup = SECRET_BASE_ID_TO_GROUP(sCurSecretBaseId);
    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_SECRET_BASE_RED_CAVE1), GET_BASE_MAP_NUM(secretBaseGroup), GET_BASE_WARP_ID(secretBaseGroup));
}

#define tState data[0]

static void Task_EnterSecretBase(u8 taskId)
{
    u16 secretBaseIdx;

    switch (gTasks[taskId].tState)
    {
    case 0:
        gTasks[taskId].tState = 1;
        break;
    case 1:
        if (!gPaletteFade.active)
            gTasks[taskId].tState = 2;
        break;
    case 2:
        secretBaseIdx = VarGet(VAR_CURRENT_SECRET_BASE);
        if (gSaveBlock1.secretBases[secretBaseIdx].numTimesEntered < 255)
            gSaveBlock1.secretBases[secretBaseIdx].numTimesEntered++;
        SetSecretBaseWarpDestination();
        WarpIntoMap();
        gFieldCallback = FieldCB_ContinueScriptHandleMusic;
        SetMainCallback2(CB2_LoadMap);
        DestroyTask(taskId);
        break;
    }
}

#undef tState

void EnterSecretBase(void)
{
    CreateTask(Task_EnterSecretBase, 0);
    FadeScreen(FADE_TO_BLACK, 0);
    SetDynamicWarp(0, gSaveBlock1.location.mapGroup, gSaveBlock1.location.mapNum, WARP_ID_NONE);
}

bool8 SecretBaseMapPopupEnabled(void)
{
    if (gMapHeader.mapType == MAP_TYPE_SECRET_BASE && VarGet(VAR_INIT_SECRET_BASE) == 0)
        return FALSE;

    return TRUE;
}

static void EnterNewlyCreatedSecretBase_WaitFadeIn(u8 taskId)
{
    ObjectEventTurn(&gObjectEvents[gPlayerAvatar.objectEventId], DIR_NORTH);
    if (IsWeatherNotFadingIn() == TRUE)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
}

static void EnterNewlyCreatedSecretBase_StartFadeIn(void)
{
    s16 x, y;

    LockPlayerFieldControls();
    HideMapNamePopUpWindow();
    FindMetatileIdMapCoords(&x, &y, METATILE_SecretBase_PC);
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, METATILE_SecretBase_PC | MAPGRID_IMPASSABLE);
    CurrentMapDrawMetatileAt(x + MAP_OFFSET, y + MAP_OFFSET);
    FadeInFromBlack();
    CreateTask(EnterNewlyCreatedSecretBase_WaitFadeIn, 0);
}

static void Task_EnterNewlyCreatedSecretBase(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        s8 secretBaseGroup = SECRET_BASE_ID_TO_GROUP(sCurSecretBaseId);
        SetWarpDestination(
            gSaveBlock1.location.mapGroup,
            gSaveBlock1.location.mapNum,
            WARP_ID_NONE,
            GET_BASE_COMPUTER_X(secretBaseGroup),
            GET_BASE_COMPUTER_Y(secretBaseGroup));
        WarpIntoMap();
        gFieldCallback = EnterNewlyCreatedSecretBase_StartFadeIn;
        SetMainCallback2(CB2_LoadMap);
        DestroyTask(taskId);
    }
}

void EnterNewlyCreatedSecretBase(void)
{
    u8 taskid = CreateTask(Task_EnterNewlyCreatedSecretBase, 0);
    gTasks[taskid].data[0] = 0;
    FadeScreen(FADE_TO_BLACK, 0);
}

bool8 CurMapIsSecretBase(void)
{
    if (gSaveBlock1.location.mapGroup == MAP_GROUP(MAP_SECRET_BASE_SHRUB4) && (u8)(gSaveBlock1.location.mapNum) <= MAP_NUM(MAP_SECRET_BASE_SHRUB4))
        return TRUE;
    return FALSE;
}

void InitSecretBaseAppearance(bool8 hidePC)
{
    u16 secretBaseIdx;
    u16 x, y;

    if (CurMapIsSecretBase())
    {
        secretBaseIdx = VarGet(VAR_CURRENT_SECRET_BASE);
        for (x = 0; x < DECOR_MAX_SECRET_BASE; x++)
        {
            if (gSaveBlock1.secretBases[secretBaseIdx].decorations[x] > DECOR_NONE
             && gSaveBlock1.secretBases[secretBaseIdx].decorations[x] <= NUM_DECORATIONS
             && gDecorations[gSaveBlock1.secretBases[secretBaseIdx].decorations[x]].permission != DECORPERM_SPRITE)
            {
                ShowDecorationOnMap(
                    (gSaveBlock1.secretBases[secretBaseIdx].decorationPositions[x] >> 4) + MAP_OFFSET,
                    (gSaveBlock1.secretBases[secretBaseIdx].decorationPositions[x] & 0xF) + MAP_OFFSET,
                    gSaveBlock1.secretBases[secretBaseIdx].decorations[x]);
            }
        }

        if (secretBaseIdx != 0)
        {
            // Another player's secret base. Change PC type to the "Register" PC.
            FindMetatileIdMapCoords(&x, &y, METATILE_SecretBase_PC);
            MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, METATILE_SecretBase_RegisterPC | MAPGRID_IMPASSABLE);
        }
        else if (hidePC == TRUE && VarGet(VAR_SECRET_BASE_INITIALIZED) == 1)
        {
            // Change PC to regular ground tile.
            FindMetatileIdMapCoords(&x, &y, METATILE_SecretBase_PC);
            MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, METATILE_SecretBase_Ground | MAPGRID_IMPASSABLE);
        }
    }
}

void InitSecretBaseDecorationSprites(void)
{
    u8 *decorations;
    u8 *decorationPositions;
    u8 i;
    u8 objectEventId = 0;
    u8 metatileBehavior;
    u8 permission;
    u8 numDecorations;
    u16 secretBaseIdx = VarGet(VAR_CURRENT_SECRET_BASE);

    if (!CurMapIsSecretBase())
    {
        decorations = gSaveBlock1.playerRoomDecorations;
        decorationPositions = gSaveBlock1.playerRoomDecorationPositions;
        numDecorations = DECOR_MAX_PLAYERS_HOUSE;
    }
    else
    {
        decorations = gSaveBlock1.secretBases[secretBaseIdx].decorations;
        decorationPositions = gSaveBlock1.secretBases[secretBaseIdx].decorationPositions;
        numDecorations = DECOR_MAX_SECRET_BASE;
    }

    for (i = 0; i < numDecorations; i++)
    {
        if (decorations[i] != DECOR_NONE)
        {
            permission = gDecorations[decorations[i]].permission;
            if (permission == DECORPERM_SPRITE)
            {
                for (objectEventId = 0; objectEventId < gMapHeader.events->objectEventCount; objectEventId++)
                {
                    if (gMapHeader.events->objectEvents[objectEventId].flagId == gSpecialVar_0x8004 + FLAG_DECORATION_1)
                        break;
                }
                if (objectEventId != gMapHeader.events->objectEventCount)
                {
                    gSpecialVar_0x8006 = decorationPositions[i] >> 4;
                    gSpecialVar_0x8007 = decorationPositions[i] & 0xF;
                    metatileBehavior = MapGridGetMetatileBehaviorAt(gSpecialVar_0x8006 + MAP_OFFSET, gSpecialVar_0x8007 + MAP_OFFSET);
                    if (MetatileBehavior_HoldsSmallDecoration(metatileBehavior) == TRUE || MetatileBehavior_HoldsLargeDecoration(metatileBehavior) == TRUE)
                    {
                        gSpecialVar_Result = VAR_OBJ_GFX_ID_0 + (gMapHeader.events->objectEvents[objectEventId].graphicsId - OBJ_EVENT_GFX_VAR_0);
                        VarSet(gSpecialVar_Result, gDecorations[decorations[i]].tiles[0]);
                        gSpecialVar_Result = gMapHeader.events->objectEvents[objectEventId].localId;
                        FlagClear(gSpecialVar_0x8004 + FLAG_DECORATION_1);
                        TrySpawnObjectEvent(gSpecialVar_Result, gSaveBlock1.location.mapNum, gSaveBlock1.location.mapGroup);
                        TryMoveObjectEventToMapCoords(gSpecialVar_Result, gSaveBlock1.location.mapNum, gSaveBlock1.location.mapGroup, gSpecialVar_0x8006, gSpecialVar_0x8007);
                        TryOverrideObjectEventTemplateCoords(gSpecialVar_Result, gSaveBlock1.location.mapNum, gSaveBlock1.location.mapGroup);
                        gSpecialVar_0x8004 ++;
                    }
                }
            }
        }
    }
}

void SetSecretBaseOwnerGfxId(void)
{
    int curBase = VarGet(VAR_CURRENT_SECRET_BASE);
    VarSet(VAR_OBJ_GFX_ID_F, sSecretBaseOwnerGfxIds[GetSecretBaseOwnerType(curBase)]);
}

void SetCurSecretBaseIdFromPosition(const struct MapPosition *position, const struct MapEvents *events)
{
    s16 i;
    for (i = 0; i < events->bgEventCount; i++)
    {
        if (events->bgEvents[i].kind == BG_EVENT_SECRET_BASE
          && position->x == events->bgEvents[i].x + MAP_OFFSET
          && position->y == events->bgEvents[i].y + MAP_OFFSET)
        {
            sCurSecretBaseId = events->bgEvents[i].bgUnion.secretBaseId;
            break;
        }
    }
}

void WarpIntoSecretBase(const struct MapPosition *position, const struct MapEvents *events)
{
    SetCurSecretBaseIdFromPosition(position, events);
    TrySetCurSecretBaseIndex();
    ScriptContext_SetupScript(SecretBase_EventScript_Enter);
}

bool8 TrySetCurSecretBase(void)
{
    SetCurSecretBaseId();
    TrySetCurSecretBaseIndex();
    if (gSpecialVar_Result == TRUE)
        return FALSE;

    return TRUE;
}

static void Task_WarpOutOfSecretBase(u8 taskId)
{
    switch (gTasks[taskId].data[0])
    {
    case 0:
        LockPlayerFieldControls();
        gTasks[taskId].data[0] = 1;
        break;
    case 1:
        if (!gPaletteFade.active)
            gTasks[taskId].data[0] = 2;
        break;
    case 2:
        SetWarpDestinationToDynamicWarp(WARP_ID_SECRET_BASE);
        WarpIntoMap();
        gFieldCallback = FieldCB_DefaultWarpExit;
        SetMainCallback2(CB2_LoadMap);
        UnlockPlayerFieldControls();
        DestroyTask(taskId);
        break;
    }
}

static void WarpOutOfSecretBase(void)
{
    CreateTask(Task_WarpOutOfSecretBase, 0);
    FadeScreen(FADE_TO_BLACK, 0);
}

void IsCurSecretBaseOwnedByAnotherPlayer(void)
{
    if (gSaveBlock1.secretBases[0].secretBaseId != sCurSecretBaseId)
        gSpecialVar_Result = TRUE;
    else
        gSpecialVar_Result = FALSE;
}

u8 GetSecretBaseIndexFromIdOrZero(u8 secretBaseId)
{
    s16 secretBaseIndex;

    for (secretBaseIndex = 0; secretBaseIndex < SECRET_BASES_COUNT; secretBaseIndex++)
    {
        if (gSaveBlock1.secretBases[secretBaseIndex].secretBaseId == secretBaseId)
            return secretBaseIndex;
    }
    return 0;
}

u8 *GetSecretBaseName(u8 *dest, u8 secretBaseIdx)
{
    *StringCopyN(dest, gSaveBlock1.secretBases[secretBaseIdx].trainerName, GetNameLength(gSaveBlock1.secretBases[secretBaseIdx].trainerName)) = EOS;

#if ENGLISH
    return StringAppend(dest, gText_ApostropheSBase);
#else
    return LocalizedStringFormatName(dest, gText_ApostropheSBase);
#endif
}

u8 *GetSecretBaseMapName(u8 *dest)
{
    sCurSecretBaseId = gSaveBlock1.secretBases[VarGet(VAR_CURRENT_SECRET_BASE)].secretBaseId;
    return GetSecretBaseName(dest, VarGet(VAR_CURRENT_SECRET_BASE));
}

void CopyCurSecretBaseOwnerName_StrVar1(void)
{
    u8 *name = gSaveBlock1.secretBases[(u8)VarGet(VAR_CURRENT_SECRET_BASE)].trainerName;
    *StringCopyN(gStringVar1, name, GetNameLength(name)) = EOS;
}

static bool8 IsSecretBaseRegistered(u8 secretBaseIdx)
{
    if (gSaveBlock1.secretBases[secretBaseIdx].registryStatus)
        return TRUE;

    return FALSE;
}

static u8 GetAverageEVs(struct Pokemon *pokemon)
{
    u16 evTotal;
    evTotal  = GetMonData(pokemon, MON_DATA_HP_EV);
    evTotal += GetMonData(pokemon, MON_DATA_ATK_EV);
    evTotal += GetMonData(pokemon, MON_DATA_DEF_EV);
    evTotal += GetMonData(pokemon, MON_DATA_SPEED_EV);
    evTotal += GetMonData(pokemon, MON_DATA_SPATK_EV);
    evTotal += GetMonData(pokemon, MON_DATA_SPDEF_EV);
    return (u8)(evTotal / NUM_STATS);
}

void SetPlayerSecretBaseParty(void)
{
    u16 i;
    u16 partyId = 0;
    struct SecretBaseParty *party = &gSaveBlock1.secretBases[0].party;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u16 moveIndex;
        for (moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
            party->moves[i * MAX_MON_MOVES + moveIndex] = MOVE_NONE;

        party->species[i] = SPECIES_NONE;
        party->heldItems[i] = ITEM_NONE;
        party->levels[i] = 0;
        party->personality[i] = 0;
        party->EVs[i] = 0;

        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            for (moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
                party->moves[partyId * MAX_MON_MOVES + moveIndex] = GetMonData(&gPlayerParty[i], MON_DATA_MOVE1 + moveIndex);

            party->species[partyId] = GetMonData(&(gPlayerParty[i]), MON_DATA_SPECIES);
            party->heldItems[partyId] = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
            party->levels[partyId] = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
            party->personality[partyId] = GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY);
            party->EVs[partyId] = GetAverageEVs(&gPlayerParty[i]);
            partyId++;
        }
    }
}

void ClearAndLeaveSecretBase(void)
{
    u16 temp = gSaveBlock1.secretBases[0].numSecretBasesReceived;
    ResetSecretBase(0);
    gSaveBlock1.secretBases[0].numSecretBasesReceived = temp;
    WarpOutOfSecretBase();
}

void MoveOutOfSecretBase(void)
{
    IncrementGameStat(GAME_STAT_MOVED_SECRET_BASE);
    ClearAndLeaveSecretBase();
}

static void ClosePlayerSecretBaseEntrance(void)
{
    u16 i;
    u16 j;
    s16 metatileId;
    const struct MapEvents *events = gMapHeader.events;

    for (i = 0; i < events->bgEventCount; i++)
    {
        if (events->bgEvents[i].kind == BG_EVENT_SECRET_BASE
         && gSaveBlock1.secretBases[0].secretBaseId == events->bgEvents[i].bgUnion.secretBaseId)
        {
            metatileId = MapGridGetMetatileIdAt(events->bgEvents[i].x + MAP_OFFSET, events->bgEvents[i].y + MAP_OFFSET);
            for (j = 0; j < ARRAY_COUNT(sSecretBaseEntranceMetatiles); j++)
            {
                if (sSecretBaseEntranceMetatiles[j].openMetatileId == metatileId)
                {
                    MapGridSetMetatileIdAt(events->bgEvents[i].x + MAP_OFFSET,
                                           events->bgEvents[i].y + MAP_OFFSET,
                                           sSecretBaseEntranceMetatiles[j].closedMetatileId | MAPGRID_IMPASSABLE);
                    break;
                }
            }

            DrawWholeMapView();
            break;
        }
    }
}

// When the player moves to a new secret base by interacting with a new secret base
// entrance in the overworld.
void MoveOutOfSecretBaseFromOutside(void)
{
    u16 temp;

    ClosePlayerSecretBaseEntrance();
    IncrementGameStat(GAME_STAT_MOVED_SECRET_BASE);

    temp = gSaveBlock1.secretBases[0].numSecretBasesReceived;
    ResetSecretBase(0);
    gSaveBlock1.secretBases[0].numSecretBasesReceived = temp;
}

static u8 GetNumRegisteredSecretBases(void)
{
    s16 i;
    u8 count = 0;
    for (i = 1; i < SECRET_BASES_COUNT; i++)
    {
        if (IsSecretBaseRegistered(i) == TRUE)
            count++;
    }

    return count;
}

void GetCurSecretBaseRegistrationValidity(void)
{
    if (IsSecretBaseRegistered(GetSecretBaseIndexFromIdOrZero(sCurSecretBaseId)) == TRUE)
        gSpecialVar_Result = 1;
    else if (GetNumRegisteredSecretBases() > 9)
        gSpecialVar_Result = 2;
    else
        gSpecialVar_Result = 0;
}

void ToggleCurSecretBaseRegistry(void)
{
    gSaveBlock1.secretBases[GetSecretBaseIndexFromIdOrZero(sCurSecretBaseId)].registryStatus ^= 1;
    FlagSet(FLAG_SECRET_BASE_REGISTRY_ENABLED);
}

void ShowSecretBaseDecorationMenu(void)
{
    CreateTask(DoSecretBaseDecorationMenu, 0);
}

void ShowSecretBaseRegistryMenu(void)
{
    CreateTask(Task_ShowSecretBaseRegistryMenu, 0);
}

#define tNumBases       data[0]
#define tSelectedRow    data[1]
#define tScrollOffset   data[2]
#define tMaxVisibleRow  data[3]
#define tSelectedBaseId data[4]

static void Task_ShowSecretBaseRegistryMenu(u8 taskId)
{
    s16 *data;

    LockPlayerFieldControls();
    ResetScrollIndicatorState();
    LoadScrollIndicatorPalette();

    data = gTasks[taskId].data;
    tNumBases = GetNumRegisteredSecretBases();
    if (tNumBases != 0)
    {
        if (tNumBases > 7)
            tMaxVisibleRow = 7;
        else
            tMaxVisibleRow = tNumBases;

        tSelectedRow = 0;
        tScrollOffset = 0;

        Menu_EraseWindowRect(0, 0, 29, 19);
        FinalizeRegistryMenu(taskId);
        gTasks[taskId].func = HandleRegistryMenuInput;
    }
    else
    {
        DisplayItemMessageOnField(taskId, gText_NoRegistry, GoToSecretBasePCRegisterMenu, 0);
    }
}

static void BuildRegistryMenuItems(u8 taskId)
{
    u8 i;
    s16 *data = gTasks[taskId].data;
    u8 registeredCountOrBaseIndex = 0;
    u8 displayRow = 0;

    for (i = 1; i < SECRET_BASES_COUNT; i++)
    {
        if (registeredCountOrBaseIndex == tScrollOffset)
        {
            registeredCountOrBaseIndex = i;
            break;
        }

        if (IsSecretBaseRegistered(i) == TRUE)
            registeredCountOrBaseIndex++;
    }

    for (i = registeredCountOrBaseIndex; i < SECRET_BASES_COUNT; i++)
    {
        if (IsSecretBaseRegistered(i) == TRUE)
        {
            GetSecretBaseName(gStringVar1, i);
            Menu_BlankWindowRect(18, 2 * displayRow + 2, 28, 2 * displayRow + 3);
            Menu_PrintText(gStringVar1, 18, 2 * displayRow + 2);
            if (++displayRow == 8)
                break;
        }
    }

    if (displayRow < 8)
    {
        Menu_BlankWindowRect(18, 2 * displayRow + 2, 28, 2 * displayRow + 3);
        Menu_PrintText(gText_Exit, 18, 2 * displayRow + 2);
        DestroyScrollIndicatorArrow(SCROLL_ARROW_DOWN);
        if (displayRow != 7)
        {
            Menu_BlankWindowRect(18, (displayRow + 1) * 2 + 2, 28, 18);
        }
    }
    else
    {
        CreateScrollIndicatorArrow(SCROLL_ARROW_DOWN, 0xbc, 0x98);
    }

    if (tScrollOffset == 0)
        DestroyScrollIndicatorArrow(SCROLL_ARROW_UP);
    else
        CreateScrollIndicatorArrow(SCROLL_ARROW_UP, 0xbc, 0x08);
}

static void FinalizeRegistryMenu(u8 taskId)
{
    u16 *data = gTasks[taskId].data;
    Menu_DrawStdWindowFrame(17, 0, 29, 19);
    InitMenu(0, 18, 2, tMaxVisibleRow + 1, tSelectedRow, 11);

    BuildRegistryMenuItems(taskId);
}

static void HandleRegistryMenuInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (JOY_REPEAT(DPAD_UP))
    {
        if (tSelectedRow)
        {
            PlaySE(SE_SELECT);
            tSelectedRow = Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
        }
        else if (tScrollOffset)
        {
            PlaySE(SE_SELECT);
            tScrollOffset--;
            BuildRegistryMenuItems(taskId);
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (tSelectedRow == tMaxVisibleRow)
        {
            if (tScrollOffset + tSelectedRow != tNumBases)
            {
                PlaySE(SE_SELECT);
                tScrollOffset++;
                BuildRegistryMenuItems(taskId);
            }
        }
        else
        {
            PlaySE(SE_SELECT);
            tSelectedRow = Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (tSelectedRow + tScrollOffset == tNumBases)
        {
            Menu_DestroyCursor();
            Menu_EraseWindowRect(0, 0, 29, 19);
            GoToSecretBasePCRegisterMenu(taskId);
        }
        else
        {
            Menu_DestroyCursor();
            tSelectedBaseId = GetRegisteredSecretBaseIndex(tSelectedRow + tScrollOffset);
            ShowRegistryMenuActions(taskId);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Menu_DestroyCursor();
        Menu_EraseWindowRect(0, 0, 29, 19);
        GoToSecretBasePCRegisterMenu(taskId);
    }
}

u8 GetRegisteredSecretBaseIndex(u8 registryIndex)
{
    u8 secretBaseIndex;
    u8 count = 0;

    for (secretBaseIndex = 1; secretBaseIndex < SECRET_BASES_COUNT; secretBaseIndex++)
    {
        if (IsSecretBaseRegistered(secretBaseIndex) == TRUE)
        {
            if (registryIndex == count)
            {
                return secretBaseIndex;
            }

            count++;
        }
    }

    return 0;
}

static void ShowRegistryMenuActions(u8 taskId)
{
    PauseScrollIndicatorArrow(SCROLL_ARROW_UP);
    PauseScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    Menu_DrawStdWindowFrame(1, 0, 12, 5);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sRegistryMenuActions), sRegistryMenuActions);
    InitMenu(0, 2, 1, ARRAY_COUNT(sRegistryMenuActions), 0, 10);
    gTasks[taskId].func = HandleRegistryMenuActionsInput;
}

static void HandleRegistryMenuActionsInput(u8 taskId)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        if (Menu_GetCursorPos())
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (Menu_GetCursorPos() != (s32)ARRAY_COUNT(sRegistryMenuActions) - 1)
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sRegistryMenuActions[Menu_GetCursorPos()].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        ReturnToMainRegistryMenu(taskId);
    }
}

static void ShowRegistryMenuDeleteConfirmation(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    DestroyScrollIndicatorArrow(SCROLL_ARROW_UP);
    DestroyScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    Menu_DestroyCursor();
    Menu_EraseWindowRect(0, 0, 29, 19);

    GetSecretBaseName(gStringVar1, tSelectedBaseId);
    StringExpandPlaceholders(gStringVar4, gText_OkayToDeleteFromRegistry);
    DisplayItemMessageOnField(taskId, gStringVar4, ShowRegistryMenuDeleteYesNo, 0);
}

static void ShowRegistryMenuDeleteYesNo(u8 taskId)
{
    DisplayYesNoMenu(20, 8, TRUE);
    DoYesNoFuncWithChoice(taskId, &sDeleteRegistryYesNoFuncs);
}

void DeleteRegistry_Yes_Callback(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    Menu_EraseWindowRect(0, 0, 29, 19);

    gSaveBlock1.secretBases[tSelectedBaseId].registryStatus = UNREGISTERED;
    tNumBases--;

    if (tScrollOffset > 0)
        tScrollOffset--;

    if (tNumBases < 8)
        tMaxVisibleRow--;

    FinalizeRegistryMenu(taskId);
    gTasks[taskId].func = HandleRegistryMenuInput;
}

static void DeleteRegistry_Yes(u8 taskId)
{
    Menu_EraseWindowRect(20, 8, 26, 13);
    DisplayItemMessageOnField(taskId, gText_RegisteredDataDeleted, DeleteRegistry_Yes_Callback, 0);
}

static void DeleteRegistry_No(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 29, 19);

    FinalizeRegistryMenu(taskId);
    gTasks[taskId].func = HandleRegistryMenuInput;
}

static void ReturnToMainRegistryMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    InitMenu(0, 18, 2, tMaxVisibleRow + 1, tSelectedRow, 11);
    Menu_EraseWindowRect(1, 0, 12, 5);
    StartScrollIndicatorArrow(SCROLL_ARROW_UP);
    StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);

    gTasks[taskId].func = HandleRegistryMenuInput;
}

static void GoToSecretBasePCRegisterMenu(u8 taskId)
{
    u16 curBaseIndex = VarGet(VAR_CURRENT_SECRET_BASE);

    FreeScrollIndicatorPalette();
    DestroyScrollIndicatorArrow(SCROLL_ARROW_UP);
    DestroyScrollIndicatorArrow(SCROLL_ARROW_DOWN);

    if (curBaseIndex == 0)
        ScriptContext_SetupScript(SecretBase_EventScript_PCCancel);
    else
        ScriptContext_SetupScript(SecretBase_EventScript_ShowRegisterMenu);

    DestroyTask(taskId);
}

#undef tNumBases
#undef tSelectedRow
#undef tScrollOffset
#undef tMaxVisibleRow
#undef tSelectedBaseId

static u8 GetSecretBaseOwnerType(u8 secretBaseIdx)
{
    return (gSaveBlock1.secretBases[secretBaseIdx].trainerId[0] % 5)
         + (gSaveBlock1.secretBases[secretBaseIdx].gender * 5);
}

const u8 *GetSecretBaseTrainerLoseText(void)
{
    u8 ownerType = GetSecretBaseOwnerType(VarGet(VAR_CURRENT_SECRET_BASE));
    if (ownerType == 0)
        return SecretBase_Text_Trainer0Defeated;
    else if (ownerType == 1)
        return SecretBase_Text_Trainer1Defeated;
    else if (ownerType == 2)
        return SecretBase_Text_Trainer2Defeated;
    else if (ownerType == 3)
        return SecretBase_Text_Trainer3Defeated;
    else if (ownerType == 4)
        return SecretBase_Text_Trainer4Defeated;
    else if (ownerType == 5)
        return SecretBase_Text_Trainer5Defeated;
    else if (ownerType == 6)
        return SecretBase_Text_Trainer6Defeated;
    else if (ownerType == 7)
        return SecretBase_Text_Trainer7Defeated;
    else if (ownerType == 8)
        return SecretBase_Text_Trainer8Defeated;
    else
        return SecretBase_Text_Trainer9Defeated;
}

// Debugging function to test secret base battles.
void Debug_SetSecretBaseTestMon(u8 secretBaseIndex)
{
    u16 monIndex;

    for (monIndex = 0; monIndex < 1; monIndex++)
    {
        gSaveBlock1.secretBases[secretBaseIndex].party.personality[monIndex] = monIndex + 1;
        gSaveBlock1.secretBases[secretBaseIndex].party.moves[monIndex * MAX_MON_MOVES] = monIndex + 1;
        gSaveBlock1.secretBases[secretBaseIndex].party.species[monIndex] = SPECIES_TREECKO;
        gSaveBlock1.secretBases[secretBaseIndex].party.heldItems[monIndex] = monIndex + 1;
        gSaveBlock1.secretBases[secretBaseIndex].party.levels[monIndex] = monIndex + 5;
        gSaveBlock1.secretBases[secretBaseIndex].party.EVs[monIndex] = monIndex * 5;
    }
}

void PrepSecretBaseBattle(void)
{
    u16 curBaseIndex = VarGet(VAR_CURRENT_SECRET_BASE);

    TryGainNewFanFromCounter(FANCOUNTER_BATTLED_AT_BASE);
    CreateSecretBaseEnemyParty(&gSaveBlock1.secretBases[curBaseIndex]);
}

void SetBattledOwnerFromResult(void)
{
    gSaveBlock1.secretBases[VarGet(VAR_CURRENT_SECRET_BASE)].battledOwnerToday = gSpecialVar_Result;
}

void GetSecretBaseOwnerAndState(void)
{
    u16 secretBaseIdx;
    u8 i;

    secretBaseIdx = VarGet(VAR_CURRENT_SECRET_BASE);
    if (!FlagGet(FLAG_DAILY_SECRET_BASE))
    {
        for (i = 0; i < SECRET_BASES_COUNT; i++)
            gSaveBlock1.secretBases[i].battledOwnerToday = FALSE;

        FlagSet(FLAG_DAILY_SECRET_BASE);
    }
    gSpecialVar_0x8004 = GetSecretBaseOwnerType(secretBaseIdx);
    gSpecialVar_Result = gSaveBlock1.secretBases[secretBaseIdx].battledOwnerToday;
}

#define tStepCb  data[0] // See Task_RunPerStepCallback
#define tState   data[1]
#define tPlayerX data[2]
#define tPlayerY data[3]
#define tFldEff  data[4]

void SecretBasePerStepCallback(u8 taskId)
{
    s16 x, y;
    u32 behavior;
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        PlayerGetDestCoords(&tPlayerX, &tPlayerY);
        tState = 1;
        break;
    case 1:
        PlayerGetDestCoords(&x, &y);
        if (x != tPlayerX || y != tPlayerY)
        {
            tPlayerX = x;
            tPlayerY = y;

            behavior = MapGridGetMetatileBehaviorAt(x, y);
            if (MetatileBehavior_IsSecretBaseGlitterMat(behavior) == TRUE)
                DoSecretBaseGlitterMatSparkle();
            else if (MetatileBehavior_IsSecretBaseBalloon(behavior) == TRUE)
                PopSecretBaseBalloon(MapGridGetMetatileIdAt(x, y), x, y);
            else if (MetatileBehavior_IsSecretBaseBreakableDoor(behavior) == TRUE)
                ShatterSecretBaseBreakableDoor(x, y);
            else if (MetatileBehavior_IsSecretBaseSoundMat(behavior) == TRUE)
                PlaySecretBaseMusicNoteMatSound(MapGridGetMetatileIdAt(x, y));
        }
        break;
    case 2:
        // This callback never sets tFldEff or advances to state 2.
        if (!FieldEffectActiveListContains(tFldEff))
            tState = 1;
        break;
    }
}

#undef tStepCb
#undef tState
#undef tPlayerX
#undef tPlayerY
#undef tFldEff

static void SaveSecretBase(u8 secretBaseIdx, struct SecretBase *secretBase)
{
    gSaveBlock1.secretBases[secretBaseIdx] = *secretBase;
    gSaveBlock1.secretBases[secretBaseIdx].registryStatus = NEW;
}

static bool8 SecretBasesHaveSameTrainerId(struct SecretBase *secretBase1, struct SecretBase *secretBase2)
{
    u8 i;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
    {
        if (secretBase1->trainerId[i] != secretBase2->trainerId[i])
            return FALSE;
    }

    return TRUE;
}

static bool8 SecretBasesHaveSameTrainerName(struct SecretBase *sbr1, struct SecretBase *sbr2)
{
    u8 i;
    for (i = 0; i < PLAYER_NAME_LENGTH && (sbr1->trainerName[i] != EOS || sbr2->trainerName[i] != EOS); i++)
    {
        if (sbr1->trainerName[i] != sbr2->trainerName[i])
            return FALSE;
    }

    return TRUE;
}

static bool8 SecretBasesBelongToSamePlayer(struct SecretBase *secretBase1, struct SecretBase *secretBase2)
{
    if (secretBase1->gender == secretBase2->gender
     && SecretBasesHaveSameTrainerId(secretBase1, secretBase2)
     && SecretBasesHaveSameTrainerName(secretBase1, secretBase2))
    {
        return TRUE;
    }

    return FALSE;
}

static s16 GetSecretBaseIndexFromId(u8 secretBaseId)
{
    s16 i;
    for (i = 0; i < SECRET_BASES_COUNT; i++)
    {
        if (gSaveBlock1.secretBases[i].secretBaseId == secretBaseId)
            return i;
    }

    return -1;
}

static u8 FindAvailableSecretBaseIndex(void)
{
    s16 i;
    for (i = 1; i < SECRET_BASES_COUNT; i++)
    {
        if (gSaveBlock1.secretBases[i].secretBaseId == 0)
            return i;
    }

    return 0;
}

static u8 FindUnregisteredSecretBaseIndex(void)
{
    s16 i;
    for (i = 1; i < SECRET_BASES_COUNT; i++)
    {
        if (gSaveBlock1.secretBases[i].registryStatus == UNREGISTERED && gSaveBlock1.secretBases[i].toRegister == FALSE)
            return i;
    }

    return 0;
}

static u8 TrySaveFriendsSecretBase(struct SecretBase *secretBase)
{
    s16 index;

    // Secret base has no location
    if (!secretBase->secretBaseId)
        return 0;

    index = GetSecretBaseIndexFromId(secretBase->secretBaseId);
    if (index != 0)
    {
        // An existing secret base is using this location
        if (index != -1)
        {
            if (gSaveBlock1.secretBases[index].toRegister == TRUE)
                return 0;

            if (gSaveBlock1.secretBases[index].registryStatus != NEW || secretBase->toRegister == TRUE)
            {
                // A base marked for registration can replace a newly mixed base.
                SaveSecretBase(index, secretBase);
                return index;
            }
        }
        // No secret base is using this location, find a spot to save it
        else
        {
            index = FindAvailableSecretBaseIndex();
            if (index != 0)
            {
                // Save in empty space
                SaveSecretBase(index, secretBase);
                return index;
            }

            index = FindUnregisteredSecretBaseIndex();
            if (index != 0)
            {
                // Overwrite unregistered base
                SaveSecretBase(index, secretBase);
                return index;
            }
        }
    }

    // The location is protected or no eligible slot remains.
    return 0;
}

// Put registered bases first after the player's base, and newly mixed bases last.
static void SortSecretBasesByRegistryStatus(void)
{
    u8 i;
    u8 j;
    struct SecretBase temp;
    struct SecretBase *secretBases = gSaveBlock1.secretBases;

    for (i = 1; i < SECRET_BASES_COUNT - 1; i++)
    {
        for (j = i + 1; j < SECRET_BASES_COUNT; j++)
        {
            if ((!secretBases[i].registryStatus && secretBases[j].registryStatus == REGISTERED)
             || (secretBases[i].registryStatus == NEW && secretBases[j].registryStatus != NEW))
            {
                temp = secretBases[i];
                secretBases[i] = secretBases[j];
                secretBases[j] = temp;
            }
        }
    }
}

static void TrySaveFriendsSecretBases(struct SecretBase *secretBases, u8 registryStatus)
{
    u16 i;
    for (i = 1; i < SECRET_BASES_COUNT; i++)
    {
        if (secretBases[i].registryStatus == registryStatus)
            TrySaveFriendsSecretBase(&secretBases[i]);
    }
}

static bool8 SecretBaseBelongsToPlayer(struct SecretBase *secretBase)
{
    u8 i;

    if (secretBase->secretBaseId == 0)
        return FALSE;

    if (secretBase->secretBaseId && secretBase->gender != gSaveBlock2.playerGender)
        return FALSE;

    // Check if the player's trainer ID matches the owner's trainer ID.
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
    {
        if (secretBase->trainerId[i] != gSaveBlock2.playerTrainerId[i])
            return FALSE;
    }

    for (i = 0; i < PLAYER_NAME_LENGTH && (secretBase->trainerName[i] != EOS || gSaveBlock2.playerName[i] != EOS); i++)
    {
        if (secretBase->trainerName[i] != gSaveBlock2.playerName[i])
            return FALSE;
    }

    return TRUE;
}

#define DELETED_BASE_A  (1 << 0)
#define DELETED_BASE_B  (1 << 1)
#define DELETED_BASE_C  (1 << 2)

static void DeleteFirstOldBaseFromPlayerInRecordMixingFriendsRecords(struct SecretBase *basesA, struct SecretBase *basesB, struct SecretBase *basesC)
{
    u8 i;
    u8 sbFlags = 0;

    for (i = 0; i < SECRET_BASES_COUNT; i++)
    {
        if ((sbFlags & DELETED_BASE_A) == 0)
        {
            if (SecretBaseBelongsToPlayer(&basesA[i]) == TRUE)
            {
                ClearSecretBase(&basesA[i]);
                sbFlags |= DELETED_BASE_A;
            }
        }

        if ((sbFlags & DELETED_BASE_B) == 0)
        {
            if (SecretBaseBelongsToPlayer(&basesB[i]) == TRUE)
            {
                ClearSecretBase(&basesB[i]);
                sbFlags |= DELETED_BASE_B;
            }
        }

        if ((sbFlags & DELETED_BASE_C) == 0)
        {
            if (SecretBaseBelongsToPlayer(&basesC[i]) == TRUE)
            {
                ClearSecretBase(&basesC[i]);
                sbFlags |= DELETED_BASE_C;
            }
        }

        if (sbFlags == (DELETED_BASE_A | DELETED_BASE_B | DELETED_BASE_C))
        {
            break;
        }
    }
}

#undef DELETED_BASE_A
#undef DELETED_BASE_B
#undef DELETED_BASE_C

static bool8 ClearDuplicateOwnedSecretBase(struct SecretBase *secretBase, struct SecretBase *secretBases, u8 idx)
{
    u8 i;

    for (i = 0; i < SECRET_BASES_COUNT; i++)
    {
        if (secretBases[i].secretBaseId != 0)
        {
            if (SecretBasesBelongToSamePlayer(secretBase, &secretBases[i]) == TRUE)
            {
                if (idx == 0)
                {
                    ClearSecretBase(&secretBases[i]);
                    return FALSE;
                }

                if (secretBase->numSecretBasesReceived > secretBases[i].numSecretBasesReceived)
                {
                    ClearSecretBase(&secretBases[i]);
                    return FALSE;
                }

                secretBases[i].toRegister = secretBase->toRegister;
                ClearSecretBase(secretBase);
                return TRUE;
            }
        }
    }

    return FALSE;
}

static void ClearDuplicateOwnedSecretBases(struct SecretBase *playersBases, struct SecretBase *friendsBasesA, struct SecretBase *friendsBasesB, struct SecretBase *friendsBasesC)
{
    u8 i;

    for (i = 1; i < SECRET_BASES_COUNT; i++)
    {
        if (playersBases[i].secretBaseId)
        {
            if (playersBases[i].registryStatus == REGISTERED)
            {
                // Carry the registration over if a duplicate replaces this base.
                playersBases[i].toRegister = TRUE;
            }
            if (!ClearDuplicateOwnedSecretBase(&playersBases[i], friendsBasesA, i))
            {
                if (!ClearDuplicateOwnedSecretBase(&playersBases[i], friendsBasesB, i))
                {
                    ClearDuplicateOwnedSecretBase(&playersBases[i], friendsBasesC, i);
                }
            }
        }
    }
    for (i = 0; i < SECRET_BASES_COUNT; i++)
    {
        if (friendsBasesA[i].secretBaseId)
        {
            friendsBasesA[i].battledOwnerToday = FALSE;
            if (!ClearDuplicateOwnedSecretBase(&friendsBasesA[i], friendsBasesB, i))
            {
                ClearDuplicateOwnedSecretBase(&friendsBasesA[i], friendsBasesC, i);
            }
        }
    }
    for (i = 0; i < SECRET_BASES_COUNT; i++)
    {
        if (friendsBasesB[i].secretBaseId)
        {
            friendsBasesB[i].battledOwnerToday = FALSE;
            ClearDuplicateOwnedSecretBase(&friendsBasesB[i], friendsBasesC, i);
        }
        if (friendsBasesC[i].secretBaseId)
        {
            friendsBasesC[i].battledOwnerToday = FALSE;
        }
    }
}

static void SaveRecordMixBases(struct SecretBase *basesA, struct SecretBase *basesB, struct SecretBase *basesC)
{
    DeleteFirstOldBaseFromPlayerInRecordMixingFriendsRecords(basesA, basesB, basesC);
    ClearDuplicateOwnedSecretBases(gSaveBlock1.secretBases, basesA, basesB, basesC);

    // First try to save the record mixing friends' own bases
    TrySaveFriendsSecretBase(basesA);
    TrySaveFriendsSecretBase(basesB);
    TrySaveFriendsSecretBase(basesC);

    // Then try to save as many of their registered bases as possible
    TrySaveFriendsSecretBases(basesA, REGISTERED);
    TrySaveFriendsSecretBases(basesB, REGISTERED);
    TrySaveFriendsSecretBases(basesC, REGISTERED);

    // Lastly save as many of their unregistered bases as possible
    TrySaveFriendsSecretBases(basesA, UNREGISTERED);
    TrySaveFriendsSecretBases(basesB, UNREGISTERED);
    TrySaveFriendsSecretBases(basesC, UNREGISTERED);
}

void ReceiveSecretBasesData(void *secretBases, size_t recordSize, u8 linkIdx)
{
    if (
#if DEBUG
     gIsDebugMode != 0 ||
#endif
     FlagGet(FLAG_RECEIVED_SECRET_POWER))
    {
        u16 i;

        u8 numLinkedPlayers = GetLinkPlayerCount();
        switch (numLinkedPlayers)
        {
        case 2:
            memset(secretBases + recordSize * 2, 0, recordSize);
            memset(secretBases + recordSize * 3, 0, recordSize);
            break;
        case 3:
            memset(secretBases + recordSize * 3, 0, recordSize);
            break;
        }

        switch (linkIdx)
        {
        case 0:
            SaveRecordMixBases(secretBases + recordSize, secretBases + recordSize * 2, secretBases + recordSize * 3);
            break;
        case 1:
            SaveRecordMixBases(secretBases + recordSize * 2, secretBases + recordSize * 3, secretBases);
            break;
        case 2:
            SaveRecordMixBases(secretBases + recordSize * 3, secretBases, secretBases + recordSize);
            break;
        case 3:
            SaveRecordMixBases(secretBases, secretBases + recordSize, secretBases + recordSize * 2);
            break;
        }

        for (i = 1; i < SECRET_BASES_COUNT; i++)
        {
            // Restore registration for bases that survived the exchange.
            if (gSaveBlock1.secretBases[i].toRegister == TRUE)
            {
                gSaveBlock1.secretBases[i].registryStatus = REGISTERED;
                gSaveBlock1.secretBases[i].toRegister = FALSE;
            }
        }

        SortSecretBasesByRegistryStatus();
        for (i = 1; i < SECRET_BASES_COUNT; i++)
        {
            // Unmark "new" bases, they've been saved now and are no longer important
            if (gSaveBlock1.secretBases[i].registryStatus == NEW)
                gSaveBlock1.secretBases[i].registryStatus = UNREGISTERED;
        }

        if (gSaveBlock1.secretBases[0].numSecretBasesReceived != 0xFFFF)
            gSaveBlock1.secretBases[0].numSecretBasesReceived++;
    }
}
