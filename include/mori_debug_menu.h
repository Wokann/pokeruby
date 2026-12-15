#ifndef GUARD_MORI_DEBUG_MENU_H
#define GUARD_MORI_DEBUG_MENU_H

bool8 MoriDebugMenu_WaitForSearchChildDismissal(void);
u8 MoriDebugMenu_SearchChild(u8 unused1, u8 unused2, u8 *monDataBuffer);
u8 MoriDebugMenu_Egg(void);
u8 MoriDebugMenu_MaleEgg(void);
u8 MoriDebugMenu_1000Steps(void);
u8 MoriDebugMenu_10000Steps(void);
u8 MoriDebugMenu_MoveRelearner(void);
u8 MoriDebugMenu_PreparePartyEggsToHatch(void);
u8 MoriDebugMenu_LongName(void);
u8 MoriDebugMenu_ClearPokeblocks(void);
bool8 MoriDebugMenuProcessInput(void);
s8 InitMoriDebugMenu(void);

#endif // GUARD_MORI_DEBUG_MENU_H
