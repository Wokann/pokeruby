#if DEBUG

#include "global.h"
#include "constants/rgb.h"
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
#include "constants/slot_machine.h"
void InitKagayaDebugMenu_B(void);
u8 debug_sub_80B061C(void);
u8 KagayaDebugMenu_TrainerCard(void);
u8 debug_sub_80B068C(void);
u8 KagayaDebugMenu_CardToExchange(void);
u8 debug_sub_80B06E0(void);
u8 KagayaDebugMenu_SlotMachine(void);
u8 Kagaya_80B0734(void);
u8 debug_sub_80B07DC(void);

const u8 Str_83EBB34[] = _("Trainer's card");
const u8 Str_83EBB43[] = _("Card to exchange");
const u8 Str_83EBB54[] = _("Slot machine");

const struct MenuAction _83EBB64[] =
{
	{ Str_83EBB34, KagayaDebugMenu_TrainerCard },
	{ Str_83EBB43, KagayaDebugMenu_CardToExchange },
	{ Str_83EBB54, KagayaDebugMenu_SlotMachine },
};

u8 InitKagayaDebugMenu_A(void)
{
    InitKagayaDebugMenu_B();
    return FALSE;
}

void InitKagayaDebugMenu_B(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 14, 7);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(_83EBB64), _83EBB64);
    InitMenu(0, 1, 1, ARRAY_COUNT(_83EBB64), 0, 13);
    gMenuCallback = debug_sub_80B061C;
}

u8 debug_sub_80B061C(void)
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
        gMenuCallback = _83EBB64[input].func;
        return FALSE;
    }
}

u8 KagayaDebugMenu_TrainerCard(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = debug_sub_80B068C;
    return FALSE;
}

u8 debug_sub_80B068C(void)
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

u8 KagayaDebugMenu_CardToExchange(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = debug_sub_80B06E0;
    return FALSE;
}

u8 debug_sub_80B06E0(void)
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

u8 KagayaDebugMenu_SlotMachine(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = Kagaya_80B0734;
    return FALSE;
}

u8 Kagaya_80B0734(void)
{
    if (!UpdatePaletteFade())
    {
        debug_sub_811609C(Random() % NUM_SLOT_MACHINE_IDS, CB2_ReturnToFieldWithOpenMenu);
        CloseMenu();
        LockPlayerFieldControls();
        return TRUE;
    }
    return FALSE;
}

u8 debug_sub_80B0770(void)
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

u8 debug_sub_80B07B0(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = debug_sub_80B07DC;
    return FALSE;
}

u8 debug_sub_80B07DC(void)
{
    if (!UpdatePaletteFade())
    {
        CloseMenu();
        SetMainCallback2(CB2_OpenFlyMap);
        return TRUE;
    }
    return FALSE;
}

u8 debug_sub_80B0800(void)
{
    u8 r2;

    CloseMenu();
    r2 = TrySetDiveWarp();
    if (r2 != 0)
    {
        gFieldEffectArguments[0] = 0;
        gFieldEffectArguments[1] = r2 - 1;
        FieldEffectStart(FLDEFF_USE_DIVE);
    }
    return TRUE;
}

#endif // DEBUG
