#ifndef GUARD_MAUVILLE_OLD_MAN_H
#define GUARD_MAUVILLE_OLD_MAN_H

extern struct BardSong gBardSong;

void SetMauvilleOldMan(void);
u8 GetCurrentMauvilleOldMan(void);
void SetMauvilleOldManObjEventGfx(void);
void ResetMauvilleOldManFlag(void);

#if DEBUG
void DebugSetMauvilleOldMan(u8 oldManId);
#endif // DEBUG

#endif // GUARD_MAUVILLE_OLD_MAN_H
