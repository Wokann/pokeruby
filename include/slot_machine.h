#ifndef GUARD_SLOT_MACHINE_H
#define GUARD_SLOT_MACHINE_H

void PlaySlotMachine(u8 machineId, MainCallback exitCallback);
void Debug_PlaySlotMachine(u8 machineId, void (*exitCallback)(void));

#endif // GUARD_SLOT_MACHINE_H
