#ifndef GUARD_SLOT_MACHINE_H
#define GUARD_SLOT_MACHINE_H

void PlaySlotMachine(u8 machineId, MainCallback exitCallback);

#if DEBUG
void Debug_PlaySlotMachine(u8 machineId, MainCallback exitCallback);
#endif // DEBUG

#endif // GUARD_SLOT_MACHINE_H
