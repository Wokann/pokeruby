#ifndef GUARD_PLAYER_PC_H
#define GUARD_PLAYER_PC_H

struct PlayerPCItemPageStruct
{
    u8 cursorPos;
    u8 pageItems;
    u8 itemsAbove;
    u8 count;
};

void ReshowPlayerPC(u8 var);
void Mailbox_ReturnToMailListAfterDeposit(void);
void NewGameInitPCItems(void);
void BedroomPC(void);
void PlayerPC(void);
void ItemStorage_ReshowAfterBagMenu(void);

#endif //GUARD_PLAYER_PC_H
