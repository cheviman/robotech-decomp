/**
 *    Name:        port_limits.c
 *    Description: the engine's and the game's fixed limits a setting can raise: ROBOTECH_LIMIT_<NAME>=<count>
 *    Version:     0.1.1
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    symbols/limits.txt says what each limit counts, which variables make its room and where the
 *    decompiled C writes its count: tools/decompile.py writes each of those numbers as LIMIT_<NAME>, and
 *    tools/symbols.py header gives symbols.h the counts (port_limit_value[]) and, for each variable with a
 *    home, its address (port_home_va[], what NAME_VA reads). Both start as the original's, so with no
 *    setting the game runs as the original does, bit for bit (the scenarios compare it).
 *
 *    A setting raises one count:
 *      - a count the game keeps in a variable or a record (the missiles that may fly) is only the number;
 *      - a count that is the size of fixed variables (the AI pool, the sound voices) needs room: those
 *        variables move to a home of the new size, with the original's records copied to its start, and
 *        every access of the C follows NAME_VA there. The homes come from xboxrecomp's heap before the game
 *        starts, with the guest's mapped range grown by as much above its 64 MB, so the game keeps all the
 *        memory it had (xbox_SetMapSize: the runtime's heap runs to the end of the mapped range, and the
 *        mirrors of RAM that would cover its other windows are left out). The old place is not used again.
 *
 *    A count may also be set lower than the original's, to reach a limit sooner; a home is only made for
 *    a higher one. What the game cannot hold whatever the setting (a count kept in a byte) is in limits.txt
 *    beside the limit, and the highest count is checked here.
 *
 *    ROBOTECH_LIMITS_REPORT=<N> prints, every N pictures and at the end, what each limit holds, the most it
 *    held, and what is free of the guest's memory: what the game's heap (XAPI's process heap) has free and
 *    has not taken yet, and what is left above everything xboxrecomp's heap handed out. It only reads.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "decomp.h"             /* the guest's memory and symbols.h: the counts, the homes */
#include "port_limits.h"

/* xboxrecomp's memory layout (xbox_memory_layout.h, which does not go with decomp.h's registers) */
extern size_t g_xbox_total_ram;
void xbox_SetMapSize(size_t bytes);
size_t xbox_GetMappedSize(void);
uint32_t xbox_HeapAlloc(uint32_t size, uint32_t alignment);
uint32_t xbox_HeapBlockSize(uint32_t xbox_va);

#define HOME_ALIGN      0x40u
#define MAP_STEP        0x100000u   /* the mapped range grows by whole megabytes */
#define COUNT_MOST      0x100000u   /* no count is set above this */

static uint32_t s_home_bytes[PORT_HOME_COUNT + 1];
static size_t s_extra;              /* bytes the mapped range grew by for the homes */

static uint32_t home_bytes(const PortHomePlace *place, uint32_t count)
{
    return count * place->unit + place->tail;
}

void limits_Configure(void)
{
    int i;
    char setting[64];

    for (i = 0; i < PORT_LIMIT_COUNT; i++) {
        const char *value;
        char *end;
        unsigned long count;

        snprintf(setting, sizeof setting, "ROBOTECH_LIMIT_%s", port_limit_name[i]);
        value = getenv(setting);
        if (!value || !*value)
            continue;
        count = strtoul(value, &end, 0);
        if (*end || count == 0 || count > COUNT_MOST) {
            fprintf(stderr, "[LIMITS] %s=%s: not a count from 1 to %u; the original's %u is kept\n",
                    setting, value, COUNT_MOST, port_limit_original[i]);
            continue;
        }
        if (port_limit_most[i] && count > port_limit_most[i]) {
            fprintf(stderr, "[LIMITS] %s=%s: the game holds %u at most (symbols/limits.txt)\n", setting, value,
                    port_limit_most[i]);
            count = port_limit_most[i];
        }
        port_limit_value[i] = (uint32_t)count;
        fprintf(stderr, "[LIMITS] %s: %u (the original's %u)\n", port_limit_name[i], (unsigned)count,
                port_limit_original[i]);
    }
    for (i = 0; i < PORT_HOME_COUNT; i++) {
        const PortHomePlace *place = &port_home_place[i];

        if (port_limit_value[place->limit] <= port_limit_original[place->limit])
            continue;
        s_home_bytes[i] = home_bytes(place, port_limit_value[place->limit]);
        s_extra += (s_home_bytes[i] + HOME_ALIGN + 0xFFFu) & ~0xFFFu;
    }
    if (s_extra) {
        size_t map = (g_xbox_total_ram + s_extra + MAP_STEP - 1) & ~(size_t)(MAP_STEP - 1);

        xbox_SetMapSize(map);
        fprintf(stderr, "[LIMITS] the guest's mapped range grows to %u MB for %u KB of homes\n",
                (unsigned)(map >> 20), (unsigned)(s_extra >> 10));
    }
}

void limits_Place(void)
{
    int i;

    for (i = 0; i < PORT_HOME_COUNT; i++) {
        const PortHomePlace *place = &port_home_place[i];
        uint32_t original = port_limit_original[place->limit], home;

        if (!s_home_bytes[i])
            continue;
        home = xbox_HeapAlloc(s_home_bytes[i], HOME_ALIGN);
        if (!home) {
            /* (the count goes back for every variable of the limit: a home is placed or none is) */
            fprintf(stderr, "[LIMITS] no room for a home of %u bytes: %s stays at %u\n", s_home_bytes[i],
                    port_limit_name[place->limit], original);
            port_limit_value[place->limit] = original;
            continue;
        }
        memset((void *)XBOX_PTR(home), 0, s_home_bytes[i]);
        memcpy((void *)XBOX_PTR(home), (const void *)XBOX_PTR(place->original_va), original * place->unit);
        if (place->tail)
            memcpy((void *)XBOX_PTR(home + port_limit_value[place->limit] * place->unit),
                   (const void *)XBOX_PTR(place->original_va + original * place->unit), place->tail);
        port_home_va[i] = home;
        fprintf(stderr, "[LIMITS] home %d of %s: 0x%08X, %u bytes (was 0x%08X)\n", i,
                port_limit_name[place->limit], home, s_home_bytes[i], place->original_va);
    }
    /* a limit whose home could not be placed is back at its count: so are its other homes */
    for (i = 0; i < PORT_HOME_COUNT; i++) {
        const PortHomePlace *place = &port_home_place[i];

        if (port_limit_value[place->limit] == port_limit_original[place->limit])
            port_home_va[i] = place->original_va;
    }
}

/* ── The report ──────────────────────────────────────────────────────────────────────────────────── */

#define DECAL_MGR_CLASS     0x1Fu   /* vcDecalMgr's type: the level's terrain makes one (vcTerrain_Create) */

/* The decal managers alive: the most decals one of their groups holds (which), or the triangles they
 * hold. */
static int32_t decals_held(int triangles)
{
    uint32_t class_ = vcClassByType(DECAL_MGR_CLASS), i, g;
    int32_t most = 0;

    if (!class_ || !vcClass_instances(class_))
        return -1;
    for (i = 0; i < (uint32_t)vcClass_capacity(class_); i++) {
        uint32_t mgr = vcInstance_object(vcClass_instances(class_) + i * vcInstance_SIZE);

        if (!mgr || vcInstance_refs(vcClass_instances(class_) + i * vcInstance_SIZE) <= 0)
            continue;
        if (triangles) {
            if (vcDecalMgr_triangle_count(mgr) > most)
                most = vcDecalMgr_triangle_count(mgr);
            continue;
        }
        for (g = 0; g < (uint32_t)vcDecalMgr_group_count(mgr) && g < 64u; g++)
            if (vcDecalGroup_count(vcDecalMgr_groups(mgr) + g * vcDecalGroup_SIZE) > most)
                most = vcDecalGroup_count(vcDecalMgr_groups(mgr) + g * vcDecalGroup_SIZE);
    }
    return most;
}

/* What a limit holds now, read from the game's own counters; -1 for one nothing counts (the decals asked
 * for in a frame and the recent spots are emptied within the frame). */
static int32_t holds(int limit)
{
    uint32_t i;
    int32_t n = 0;

    switch (limit) {
    case PORT_LIMIT_MISSILES:
        return (int32_t)MissilesAlive;
    case PORT_LIMIT_SOUND_VOICES:
        /* (busy: one with a buffer, SoundSystemInit's, that is not idle; before it, none is) */
        for (i = 0; i < LIMIT_SOUND_VOICES; i++)
            n += SoundVoice_buffer(SoundVoices(i)) != 0u && SoundVoice_idle(SoundVoices(i)) == 0u;
        return n;
    case PORT_LIMIT_DECALS:
        return decals_held(0);
    case PORT_LIMIT_DECAL_TRIANGLES:
        return decals_held(1);
    case PORT_LIMIT_TARGETS:
        return (int32_t)(TargetListPositiveCount > TargetListNegativeCount ? TargetListPositiveCount
                                                                           : TargetListNegativeCount);
    default:
        return -1;
    }
}

static int32_t s_most[PORT_LIMIT_COUNT];
static uint32_t s_every = (uint32_t)-1, s_picture;
static uint32_t s_heap_free_least = (uint32_t)-1, s_ram_left_least = (uint32_t)-1;

/* XAPI's process heap (its copy of RtlCreateHeap): NT's HEAP and HEAP_SEGMENT with a heap entry of 16 bytes,
 * so every field 8 further on than NT 4's (xapi_RtlCreateHeap writes the signature at +0x10, AlignRound 0x1F at
 * +0x50 and AlignMask at +0x54; xapi_RtlpInitializeHeapSegment the segment's at +0x10 and its pages from
 * +0x24): its free blocks (TotalFreeSize, in 16-byte units, at +0x30) and the pages of its segments it has not
 * committed yet (NumberOfUnCommittedPages at +0x30 of each of Segments[] at +0x60), both what its
 * allocations can still take, and the pages its segments reserved (NumberOfPages, +0x24). 0 if it is not one. */
#define HEAP_SIGNATURE          0xEEFFEEFFu
#define SEGMENT_SIGNATURE       0xFFEEFFEEu
#define HEAP_UNIT               16u
static int heap_free(uint32_t *free_bytes, uint32_t *uncommitted, uint32_t *reserved)
{
    uint32_t heap = MEM32(xapi_XapiProcessHeap_VA), i;

    *free_bytes = *uncommitted = *reserved = 0;
    if (heap < 0x10000u || heap >= g_xbox_total_ram || MEM32(heap + 0x10u) != HEAP_SIGNATURE)
        return 0;
    *free_bytes = MEM32(heap + 0x30u) * HEAP_UNIT;
    for (i = 0; i < 64u; i++) {
        uint32_t segment = MEM32(heap + 0x60u + 4u * i);

        if (!segment)
            continue;
        if (segment >= g_xbox_total_ram || MEM32(segment + 0x10u) != SEGMENT_SIGNATURE)
            return 0;
        *reserved += MEM32(segment + 0x24u) * 0x1000u;
        *uncommitted += MEM32(segment + 0x30u) * 0x1000u;
    }
    return 1;
}

/* The bytes of the 64 MB above the highest one xboxrecomp's heap handed out (the game's heap, D3D's and
 * sound's buffers, the threads' stacks), by 4 KB pages from the top. */
static uint32_t ram_left(void)
{
    uint32_t top = (uint32_t)g_xbox_total_ram, at;

    for (at = top - 0x1000u; at >= 0x10000u; at -= 0x1000u)
        if (xbox_HeapBlockSize(at))
            return top - (at + xbox_HeapBlockSize(at));
    return top;
}

static void report(uint32_t picture, int end)
{
    uint32_t free_bytes, uncommitted, reserved, left;
    int i, heap = heap_free(&free_bytes, &uncommitted, &reserved);

    left = ram_left();
    if (heap && free_bytes + uncommitted < s_heap_free_least)
        s_heap_free_least = free_bytes + uncommitted;
    if (left < s_ram_left_least)
        s_ram_left_least = left;
    fprintf(stderr, "[LIMITS] %s %u:", end ? "end, picture" : "picture", picture);
    for (i = 0; i < PORT_LIMIT_COUNT; i++) {
        int32_t now = holds(i);

        if (now < 0)
            continue;
        if (now > s_most[i])
            s_most[i] = now;
        fprintf(stderr, " %s %d/%u (most %d)", port_limit_name[i], now, port_limit_value[i], s_most[i]);
    }
    if (heap)
        fprintf(stderr, "; game heap %u KB reserved, %u KB free + %u KB not taken (least %u KB)",
                reserved >> 10, free_bytes >> 10, uncommitted >> 10, s_heap_free_least >> 10);
    else
        fprintf(stderr, "; game heap not readable");
    fprintf(stderr, "; RAM above the runtime heap %u KB (least %u KB)\n", left >> 10, s_ram_left_least >> 10);
}

void limits_Report(uint32_t picture)
{
    if (s_every == (uint32_t)-1) {
        const char *e = getenv("ROBOTECH_LIMITS_REPORT");

        s_every = e ? (uint32_t)strtoul(e, NULL, 0) : 0;
        if (s_every)
            atexit(limits_ReportEnd);
    }
    s_picture = picture;
    if (s_every && picture % s_every == 0)
        report(picture, 0);
}

void limits_ReportEnd(void)
{
    if (s_every && s_every != (uint32_t)-1)
        report(s_picture, 1);
}
