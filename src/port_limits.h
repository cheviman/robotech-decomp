/**
 *    Name:        port_limits.h
 *    Description: the engine's and the game's fixed limits a setting can raise (port_limits.c)
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 */
#ifndef PORT_LIMITS_H
#define PORT_LIMITS_H

#include <stdint.h>

/* Reads the ROBOTECH_LIMIT_<NAME> settings and, when a raised count needs a bigger home for its
 * variables, grows the guest's mapped range by what the homes take. Before xbox_MemoryLayoutInit. */
void limits_Configure(void);

/* Gives each variable whose count was raised its home, with the original's records copied in, and
 * points its NAME_VA there. After xbox_MemoryLayoutInit, before the game's first instruction. */
void limits_Place(void);

/* ROBOTECH_LIMITS_REPORT=<N>: every N pictures, and at the end, what the limits hold and what is free of
 * the guest's memory, on stderr. Called as each picture is presented. */
void limits_Report(uint32_t picture);
void limits_ReportEnd(void);

#endif
