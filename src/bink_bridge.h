/**
 *    Name:        bink_bridge.h
 *    Description: the game's Bink answered by the port (bink_bridge.c), entry by entry for recomp_manual.c
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 */
#ifndef BINK_BRIDGE_H
#define BINK_BRIDGE_H

/* Each replaces the entry of RAD's Bink of its name: stdcall, it pops its arguments. */
void bink_BinkSetSoundSystem(void);
void bink_BinkOpenDirectSound(void);
void bink_BinkOpen(void);
void bink_BinkSetVolume(void);
void bink_BinkWait(void);
void bink_BinkDoFrame(void);
void bink_BinkCopyToBuffer(void);
void bink_BinkNextFrame(void);
void bink_BinkClose(void);

#endif
