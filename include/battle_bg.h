#ifndef GUARD_BATTLE_BG_H
#define GUARD_BATTLE_BG_H

#define TAG_VS_LETTERS 10000

void CB2_InitDebugBattleTransition(void);
void InitBattleBgsVideo(void);
void ApplyPlayerChosenFrameToBattleMenu(void);
void DrawMainBattleBackground(void);
void LoadBattleTextboxAndBackground(void);
void InitLinkBattleVsScreen(u8 taskId);
void DrawBattleEntryBackground(void);
bool8 LoadChosenBattleElement(u8 caseId);

#endif // GUARD_BATTLE_BG_H
