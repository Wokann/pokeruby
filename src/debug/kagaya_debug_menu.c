#if DEBUG

#include "global.h"
#include "debug.h"
#include "field_effect.h"
#include "field_control_avatar.h"
#include "field_player_avatar.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "region_map.h"
#include "script.h"
#include "slot_machine.h"
#include "start_menu.h"
#include "trainer_card.h"
#include "constants/field_effects.h"
#include "constants/rgb.h"
#include "constants/slot_machine.h"

void InitKagayaDebugMenuDisplay(void);
bool8 KagayaDebugMenu_ProcessInput(void);
bool8 KagayaDebugMenu_ShowTrainerCard(void);
bool8 KagayaDebugMenu_ShowTrainerCardAfterFade(void);
bool8 KagayaDebugMenu_ShowTestLinkTrainerCard(void);
bool8 KagayaDebugMenu_ShowTestLinkTrainerCardAfterFade(void);
bool8 KagayaDebugMenu_PlaySlotMachine(void);
bool8 KagayaDebugMenu_PlaySlotMachineAfterFade(void);
bool8 Debug_OpenFlyMapAfterFade(void);

const u8 gText_KagayaDebug_TrainerCard[] = _("Trainer's card");
const u8 gText_KagayaDebug_LinkTrainerCard[] = _("Card to exchange");
const u8 gText_KagayaDebug_SlotMachine[] = _("Slot machine");

const struct MenuAction gMenuActions_KagayaDebug[] =
{
    {gText_KagayaDebug_TrainerCard,     {.u8_void = KagayaDebugMenu_ShowTrainerCard}},
    {gText_KagayaDebug_LinkTrainerCard, {.u8_void = KagayaDebugMenu_ShowTestLinkTrainerCard}},
    {gText_KagayaDebug_SlotMachine,     {.u8_void = KagayaDebugMenu_PlaySlotMachine}},
};

bool8 InitKagayaDebugMenu(void)
{
    InitKagayaDebugMenuDisplay();
    return FALSE;
}

void InitKagayaDebugMenuDisplay(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 14, 7);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(gMenuActions_KagayaDebug), gMenuActions_KagayaDebug);
    InitMenu(0, 1, 1, ARRAY_COUNT(gMenuActions_KagayaDebug), 0, 13);
    gMenuCallback = KagayaDebugMenu_ProcessInput;
}

bool8 KagayaDebugMenu_ProcessInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
    {
        return FALSE;
    }
    else if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    else
    {
        gMenuCallback = gMenuActions_KagayaDebug[input].func.u8_void;
        return FALSE;
    }
}

bool8 KagayaDebugMenu_ShowTrainerCard(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = KagayaDebugMenu_ShowTrainerCardAfterFade;
    return FALSE;
}

bool8 KagayaDebugMenu_ShowTrainerCardAfterFade(void)
{
    if (!UpdatePaletteFade())
    {
        Debug_ShowPlayerTrainerCard(CB2_ReturnToFieldWithOpenMenu);
        CloseMenu();
        LockPlayerFieldControls();
        return TRUE;
    }
    return FALSE;
}

bool8 KagayaDebugMenu_ShowTestLinkTrainerCard(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = KagayaDebugMenu_ShowTestLinkTrainerCardAfterFade;
    return FALSE;
}

bool8 KagayaDebugMenu_ShowTestLinkTrainerCardAfterFade(void)
{
    if (!UpdatePaletteFade())
    {
        Debug_ShowTestLinkTrainerCard(CB2_ReturnToFieldWithOpenMenu);
        CloseMenu();
        LockPlayerFieldControls();
        return TRUE;
    }
    return FALSE;
}

bool8 KagayaDebugMenu_PlaySlotMachine(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = KagayaDebugMenu_PlaySlotMachineAfterFade;
    return FALSE;
}

bool8 KagayaDebugMenu_PlaySlotMachineAfterFade(void)
{
    if (!UpdatePaletteFade())
    {
        Debug_PlaySlotMachine(Random() % NUM_SLOT_MACHINE_IDS, CB2_ReturnToFieldWithOpenMenu);
        CloseMenu();
        LockPlayerFieldControls();
        return TRUE;
    }
    return FALSE;
}

bool8 Debug_TryUseSurf(void)
{
    if (!(gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_SURFING))
    {
        CloseMenu();
        if (IsPlayerFacingSurfableFishableWater())
        {
            gFieldEffectArguments[0] = 0;
            FieldEffectStart(FLDEFF_USE_SURF);
        }
    }
    else
    {
        CloseMenu();
    }
    return TRUE;
}

bool8 Debug_OpenFlyMap(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = Debug_OpenFlyMapAfterFade;
    return FALSE;
}

bool8 Debug_OpenFlyMapAfterFade(void)
{
    if (!UpdatePaletteFade())
    {
        CloseMenu();
        SetMainCallback2(CB2_OpenFlyMap);
        return TRUE;
    }
    return FALSE;
}

bool8 Debug_TryUseDive(void)
{
    u8 diveWarpResult;

    CloseMenu();
    diveWarpResult = TrySetDiveWarp();
    if (diveWarpResult != 0)
    {
        gFieldEffectArguments[0] = 0;
        gFieldEffectArguments[1] = diveWarpResult - 1;
        FieldEffectStart(FLDEFF_USE_DIVE);
    }
    return TRUE;
}

#endif // DEBUG
