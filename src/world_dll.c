/**
 *    Name:        world_dll.c
 *    Description: the entry of robotech_world.dll, the game's second world (ROBOTECH_SECOND_WORLD): brings
 *                 it up in this module's copy of the runtime as main.c brings up the first, and runs it
 *    Version:     0.1.1
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The module is the same code as the executable (CMakeLists.txt builds both from one set of objects),
 *    so everything it keeps is its own: the guest's memory, the registers (thread-local, of this module),
 *    the kernel's objects, the files, the bridges. What differs: this entry instead of main.c's, and the
 *    video backend, one that draws nothing (video_null.c), in place of video_d3d11.c. world.c has the
 *    turns; world_Headless() is what keeps its sound device closed.
 *
 *    The guest's memory: the shown world holds the host's low addresses (xboxrecomp maps the base at
 *    0x00010000 when it can, and the guest's whole 4 GB beside it), so this one asks the runtime for a
 *    window of 4 GB wherever the host has one (RECOMP_WIN_PLACEHOLDER, set while it maps). The game's
 *    code reaches it through this module's g_xbox_mem_offset.
 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <xbox/xboxrecomp.h>
#include "clock_bridge.h"
#include "dsound_bridge.h"
#include "port_limits.h"
#include "world.h"

extern RECOMP_TLS uint32_t g_esp;
extern ptrdiff_t g_xbox_mem_offset;
extern void xbe_entry_point(void);
extern int recomp_dispatch_init(void);

static void *load_file(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    void *data = NULL;
    long n;

    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n > 0 && (data = malloc((size_t)n)) != NULL && fread(data, 1, (size_t)n, f) != (size_t)n) {
        free(data);
        data = NULL;
    }
    fclose(f);
    *size = n > 0 ? (size_t)n : 0;
    return data;
}

/* Runs the second world on the calling thread, from its first turn; returns only when it cannot start
 * or the game returns. */
__declspec(dllexport) int robotech_world_run(WorldLink *link)
{
    char xbe_path[WORLD_PATH + 16];
    const char *placeholder;
    void *xbe;
    size_t xbe_size = 0;
    BOOL mapped;

    if (!link || link->size != sizeof *link)
        return 1;
    world_BecomeSecond(link);
    WaitForSingleObject(link->turn_second, INFINITE);
    fprintf(stderr, "[WORLD] the second world starts\n");

    snprintf(xbe_path, sizeof xbe_path, "%s\\default.xbe", link->game_dir);
    xbe = load_file(xbe_path, &xbe_size);
    if (!xbe) {
        fprintf(stderr, "[WORLD] the second world cannot read %s\n", xbe_path);
        return 1;
    }
    /* a window of its own anywhere in the host's addresses, for this mapping only: the shown world has
     * mapped its own, and reads the setting no more */
    /* the fixed limits a setting raises, as the shown world has them (port_limits.c): this module's counts,
     * and its mapped range grown for their homes before it is mapped */
    limits_Configure();
    placeholder = getenv("RECOMP_WIN_PLACEHOLDER");
    if (!placeholder)
        _putenv_s("RECOMP_WIN_PLACEHOLDER", "1");
    mapped = xbox_MemoryLayoutInit(xbe, xbe_size);
    if (!placeholder)
        _putenv_s("RECOMP_WIN_PLACEHOLDER", "");
    if (!mapped) {
        fprintf(stderr, "[WORLD] the second world's memory could not be mapped\n");
        free(xbe);
        return 1;
    }
    g_xbox_mem_offset = xbox_GetMemoryOffset();
    fprintf(stderr, "[WORLD] the second world's memory at host offset 0x%llX\n",
            (unsigned long long)g_xbox_mem_offset);
    limits_Place();             /* the raised limits' homes in this world's memory (port_limits.c) */
    xbox_ContiguousClaim(XBOX_CONTIG_BASE, g_xbox_image_hi);
    dsound_Init();              /* the mixer, with no device (world_Headless) */
    xbox_kernel_init();
    xbox_path_init(link->game_dir, link->save_dir[0] ? link->save_dir : NULL);
    xbox_kernel_bridge_init();
    clock_Init();
    g_esp = XBOX_STACK_TOP;
    if (!recomp_dispatch_init())
        fprintf(stderr, "[WORLD] flat dispatch unavailable in the second world\n");
    xbe_entry_point();
    fprintf(stderr, "[WORLD] the second world's game returned\n");
    return 0;
}
