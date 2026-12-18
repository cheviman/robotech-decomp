/**
 *    Name:        world.c
 *    Description: a second world of the game in the same process (ROBOTECH_SECOND_WORLD=1): the shown
 *                 world brings it up, the two take turns at each frame, and the second one reads its own
 *                 settings
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    world.h has the model. This file is in both: the executable (the world shown) and the module
 *    robotech_world.dll (the second world), each with its own copy of these statics. The module's entry,
 *    which brings the second world up as main.c brings up the first, is world_dll.c.
 *
 *    ROBOTECH_SECOND_WORLD=1 starts the second world. It gets a copy of the hard disk of its own (the
 *    shown world's save folder copied beside it, "<folder>.world-b", before either starts), and writes
 *    nothing of the shown world's: ROBOTECH_SECOND_WORLD_STATE=<file> records its state at each picture
 *    as ROBOTECH_RECORD_STATE records the shown one's, ROBOTECH_SECOND_WORLD_SOUND=<file> its sound. Unset,
 *    nothing of this runs: world_Presented is one test of a null pointer.
 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "world.h"
#include "state_record.h"
#include "sound_mixer.h"

static int s_index;                 /* 0: the world shown; 1: the second one */
static WorldLink *s_link;           /* set while there are two */

/* the turns, measured by the shown world */
static LARGE_INTEGER s_hz, s_turn_started, s_turn_ended;
static double s_second_ms, s_shown_ms;
static unsigned s_turns;

int world_Index(void)
{
    return s_index;
}

int world_Headless(void)
{
    return s_index != 0;
}

const char *world_Getenv(const char *name)
{
    /* what the second world must not share: its own, or nothing */
    static const char *const none[] = {
        "ROBOTECH_RECORD_PICTURES", "ROBOTECH_D3D11_DUMP", "ROBOTECH_D3D11_DUMP_FRAMES", "ROBOTECH_D3D11_PICK",
        "RECOMP_AUDIO_WAV", "ROBOTECH_WATCH", "ROBOTECH_EXIT_FRAME",
    };
    size_t i;

    if (!s_index)
        return getenv(name);
    if (!strcmp(name, "ROBOTECH_RECORD_STATE"))
        return getenv("ROBOTECH_SECOND_WORLD_STATE");
    if (!strcmp(name, "ROBOTECH_RECORD_SOUND"))
        return getenv("ROBOTECH_SECOND_WORLD_SOUND");
    for (i = 0; i < sizeof none / sizeof none[0]; i++)
        if (!strcmp(name, none[i]))
            return NULL;
    return getenv(name);
}

/* ── The shown world's side ────────────────────────────────── */

/* Copies a folder's files and folders into another, made if it is not there; a link inside is not
 * followed. Returns 0 when something could not be copied. */
static int copy_tree(const char *from, const char *to)
{
    char pattern[WORLD_PATH + 4], a[WORLD_PATH * 2], b[WORLD_PATH * 2];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    int ok = 1;

    if (!CreateDirectoryA(to, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
        return 0;
    snprintf(pattern, sizeof pattern, "%s\\*", from);
    h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE)
        return 1;           /* nothing there: an empty disk */
    do {
        if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, ".."))
            continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
            continue;
        snprintf(a, sizeof a, "%s\\%s", from, fd.cFileName);
        snprintf(b, sizeof b, "%s\\%s", to, fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            ok &= copy_tree(a, b);
        else
            ok &= CopyFileA(a, b, FALSE) != 0;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    return ok;
}

/* Empties a folder that this file made, without following a link in it (a junction removed by
 * following it once emptied the game's folder). */
static void empty_tree(const char *dir)
{
    char pattern[WORLD_PATH + 4], path[WORLD_PATH * 2];
    WIN32_FIND_DATAA fd;
    HANDLE h;

    snprintf(pattern, sizeof pattern, "%s\\*", dir);
    h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, ".."))
            continue;
        snprintf(path, sizeof path, "%s\\%s", dir, fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
            /* the link itself goes, never what it points to */
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                RemoveDirectoryA(path);
            else
                DeleteFileA(path);
        } else if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            empty_tree(path);
            RemoveDirectoryA(path);
        } else {
            SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
            DeleteFileA(path);
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

typedef int (*WorldRun)(WorldLink *link);

typedef struct {
    WorldRun run;
    WorldLink *link;
} SecondStart;

static DWORD WINAPI second_thread(LPVOID param)
{
    SecondStart *start = (SecondStart *)param;

    start->run(start->link);
    /* it ended or could not start: the shown world goes on alone */
    InterlockedExchange(&start->link->failed, 1);
    SetEvent(start->link->turn_shown);
    return 0;
}

void world_StartSecond(const char *game_dir, const char *save_dir)
{
    static SecondStart start;
    const char *on = getenv("ROBOTECH_SECOND_WORLD");
    WCHAR module[MAX_PATH];
    WCHAR *slash;
    HMODULE dll;
    WorldLink *link;
    HANDLE thread;

    if (!on || strcmp(on, "1"))
        return;
    link = (WorldLink *)calloc(1, sizeof *link);
    if (!link)
        return;
    link->size = sizeof *link;
    snprintf(link->game_dir, sizeof link->game_dir, "%s", game_dir);
    /* its own hard disk, a copy of the shown world's as it is before either starts */
    if (save_dir && *save_dir) {
        snprintf(link->save_dir, sizeof link->save_dir, "%s.world-b", save_dir);
        empty_tree(link->save_dir);
        if (!copy_tree(save_dir, link->save_dir))
            fprintf(stderr, "[WORLD] the second world's disk %s could not be copied whole\n", link->save_dir);
    }
    /* the module beside the executable */
    GetModuleFileNameW(NULL, module, MAX_PATH);
    slash = wcsrchr(module, L'\\');
    if (slash)
        slash[1] = 0;
    wcsncat(module, L"robotech_world.dll", MAX_PATH - wcslen(module) - 1);
    dll = LoadLibraryW(module);
    start.run = dll ? (WorldRun)(void (*)(void))GetProcAddress(dll, "robotech_world_run") : NULL;
    if (!start.run) {
        fprintf(stderr, "[WORLD] ROBOTECH_SECOND_WORLD: robotech_world.dll %s; the game runs alone\n",
                dll ? "has no robotech_world_run" : "is not beside the executable");
        free(link);
        return;
    }
    link->turn_shown = CreateEventW(NULL, FALSE, FALSE, NULL);
    link->turn_second = CreateEventW(NULL, FALSE, FALSE, NULL);
    start.link = link;
    /* the stack of the thread that runs the game: the executable's main thread has the linker's 1 MB,
     * which the recompiled code is built for; more costs nothing */
    thread = CreateThread(NULL, 16u << 20, second_thread, &start, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
    if (!thread) {
        fprintf(stderr, "[WORLD] the second world's thread could not be made; the game runs alone\n");
        free(link);
        return;
    }
    CloseHandle(thread);
    QueryPerformanceFrequency(&s_hz);
    s_link = link;
    fprintf(stderr, "[WORLD] a second world, headless, takes its turn at each frame (disk %s)\n",
            link->save_dir[0] ? link->save_dir : "(none)");
}

/* ── Both sides ────────────────────────────────────────────── */

static long exit_frame(void)
{
    static long at = -2;

    if (at == -2) {
        const char *e = getenv("ROBOTECH_EXIT_FRAME");
        at = e ? atol(e) : -1;
    }
    return at;
}

void world_Presented(unsigned frame)
{
    LARGE_INTEGER now;

    if (!s_link)
        return;
    if (s_index) {
        /* the second world: its frame is done, the shown world's turn */
        InterlockedExchange(&s_link->frames, (long)frame);
        if (exit_frame() > 0 && (long)frame >= exit_frame() && !s_link->ended) {
            record_End(frame);
            mixer_Finish();
            InterlockedExchange(&s_link->ended, 1);
        }
        SetEvent(s_link->turn_shown);
        WaitForSingleObject(s_link->turn_second, INFINITE);
        return;
    }
    /* the shown world: the second one's turn, up to its own frame */
    QueryPerformanceCounter(&now);
    if (s_turns)
        s_shown_ms += (double)(now.QuadPart - s_turn_ended.QuadPart) * 1000.0 / (double)s_hz.QuadPart;
    s_turn_started = now;
    SetEvent(s_link->turn_second);
    WaitForSingleObject(s_link->turn_shown, INFINITE);
    QueryPerformanceCounter(&s_turn_ended);
    s_second_ms += (double)(s_turn_ended.QuadPart - s_turn_started.QuadPart) * 1000.0 / (double)s_hz.QuadPart;
    s_turns++;
    if (s_link->failed) {
        fprintf(stderr, "[WORLD] the second world ended at its frame %ld, the shown world's %u; the game "
                "goes on alone\n", s_link->frames, frame);
        s_link = NULL;
        return;
    }
    if ((unsigned)s_link->frames != frame) {
        static int told;

        if (!told++)
            fprintf(stderr, "[WORLD] the second world presented its frame %ld at the shown world's %u\n",
                    s_link->frames, frame);
    }
    if (!(s_turns % 600) || (exit_frame() > 0 && (long)frame >= exit_frame()))
        fprintf(stderr, "[WORLD] frame %u: the second world's turn %.2f ms a frame, the shown world's %.2f ms\n",
                frame, s_second_ms / s_turns, s_turns > 1 ? s_shown_ms / (s_turns - 1) : 0.0);
}

/* ── The module's side ─────────────────────────────────────── */

void world_Feed(int kind, void *data, unsigned size)
{
    WorldFeedEntry *e;

    if (!s_link || size > sizeof e->data)
        return;
    if (!s_index) {
        if (s_link->feed_in - s_link->feed_out >= WORLD_FEED_ENTRIES) {
            InterlockedExchange(&s_link->feed_apart, 1);    /* never in a frame: the second one is a turn behind */
            return;
        }
        e = &s_link->feed[s_link->feed_in % WORLD_FEED_ENTRIES];
        e->kind = (uint16_t)kind;
        e->size = (uint16_t)size;
        memcpy(e->data, data, size);
        s_link->feed_in++;
        return;
    }
    if (s_link->feed_out == s_link->feed_in
            || (e = &s_link->feed[s_link->feed_out % WORLD_FEED_ENTRIES])->kind != kind || e->size != size) {
        if (!InterlockedExchange(&s_link->feed_apart, 1))
            fprintf(stderr, "[WORLD] the second world read the host's input (%d) where the shown world did not: "
                    "from here it may not play what was played\n", kind);
        memset(data, 0, size);
        return;
    }
    memcpy(data, e->data, size);
    s_link->feed_out++;
}

void world_BecomeSecond(WorldLink *link)
{
    s_index = 1;
    s_link = link;
}
