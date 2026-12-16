#ifndef GUARD_RESET_RTC_SCREEN_H
#define GUARD_RESET_RTC_SCREEN_H

void CB2_InitResetRtcScreen(void);

#if DEBUG
void Debug_StartResetRtcScreen(void);
void Task_DebugDisplayRtcInfo(u8 taskId);
void Debug_StartSetRtcTime(void);
#endif // DEBUG

#endif // GUARD_RESET_RTC_SCREEN_H
