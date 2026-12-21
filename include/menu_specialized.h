#ifndef GUARD_MENU_SPECIALIZED_H
#define GUARD_MENU_SPECIALIZED_H

#include "global.h"

enum {
    CONDITION_ICON_SELECTED,
    CONDITION_ICON_UNSELECTED,
};

#define MAX_CONDITION_SPARKLES 10

// The number of extra sparkles shown on a Pokémon's condition screen.
// All Pokémon start with 1, so the max here is MAX_CONDITION_SPARKLES - 1
#define GET_NUM_CONDITION_SPARKLES(sheen) ((sheen) != MAX_SHEEN) ? (sheen) / ((u32)MAX_SHEEN / (MAX_CONDITION_SPARKLES - 1) + 1) : MAX_CONDITION_SPARKLES - 1;

#define CONDITION_GRAPH_TOP_Y  56
#define CONDITION_GRAPH_BOTTOM_Y 121
#define CONDITION_GRAPH_HEIGHT  (CONDITION_GRAPH_BOTTOM_Y - CONDITION_GRAPH_TOP_Y + 1)
#define CONDITION_GRAPH_CENTER_X 155
#define CONDITION_GRAPH_CENTER_Y ((CONDITION_GRAPH_BOTTOM_Y + CONDITION_GRAPH_TOP_Y) / 2 + 3)
#define CONDITION_GRAPH_UPDATE_STEPS 10
#define CONDITION_GRAPH_LOAD_MAX 4

// Equivalent to flavor and contest values, but in a different order.
enum {
    CONDITION_COOL,
    CONDITION_TOUGH,
    CONDITION_SMART,
    CONDITION_CUTE,
    CONDITION_BEAUTY,
    CONDITION_COUNT
};

// Yet another order. This one is the same (by coincidence) as the contest categories
enum {
    GRAPH_COOL,
    GRAPH_BEAUTY,
    GRAPH_CUTE,
    GRAPH_SMART,
    GRAPH_TOUGH,
};

struct ConditionGraph
{
    /*0x000*/ u8 conditions[CONDITION_GRAPH_LOAD_MAX][CONDITION_COUNT];
    /*0x014*/ struct UCoords16 savedPositions[CONDITION_GRAPH_LOAD_MAX][CONDITION_COUNT];
    /*0x064*/ struct UCoords16 newPositions[CONDITION_GRAPH_UPDATE_STEPS][CONDITION_COUNT];
    /*0x12C*/ struct UCoords16 curPositions[CONDITION_COUNT];
    /*0x140*/ u16 scanlineRight[CONDITION_GRAPH_HEIGHT][2];
    /*0x248*/ u16 scanlineLeft[CONDITION_GRAPH_HEIGHT][2];
    /*0x350*/ u16 bottom;
    /*0x352*/ u16 updateCounter;
    /*0x354*/ bool8 needsDraw;
    /*0x355*/ u8 scanlineResetState;
};

// Condition graph
void ConditionGraph_InitWindow(void);
void ConditionGraph_InitResetScanline(void);
bool8 ConditionGraph_ResetScanline(void);
void ConditionGraph_Draw(void);
bool8 ConditionGraph_TryUpdate(void);
void ConditionGraph_Update(struct UCoords16 *positions);
void ConditionGraph_CalcPositions(u8 *conditions, struct UCoords16 *positions);
void ConditionGraph_SetNewPositions(struct UCoords16 *old, struct UCoords16 *new);

// Condition menu
bool8 ConditionMenu_UpdateMonEnter(void);
bool8 ConditionMenu_UpdateMonExit(void);
bool8 MoveConditionMonOnscreen(void);
bool8 MoveConditionMonOffscreen(void);
u32 GetBoxOrPartyMonData(u16 boxId, u16 monId, s32 request, u8 *dst);

// Condition sparkles
void CreateConditionSparkleSprites(void);
void DestroyConditionSparkleSprites(void);
void FreeConditionSparkles(void);

#endif // GUARD_MENU_SPECIALIZED_H
