/**
 *    Name:        world.h
 *    Description: a second world of the game in the same process (ROBOTECH_SECOND_WORLD): which world this
 *                 module is, its settings, and the turn the two take at each frame (world.c)
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    A world is the game's guest memory, the CPU's registers and everything the runtime and the port's
 *    bridges keep for it. All of that is this program's data, so a second world is a second copy of the
 *    program's data: the same code built again as a module (robotech_world.dll), loaded once, with its own
 *    statics, its own thread-local registers and its own guest memory (build/tanda-1216/m-worlds/report.md
 *    has the census of that state and why it is done this way). The executable is the world shown; the
 *    module is the second one, headless: it draws through a backend that draws nothing (video_null.c) and
 *    opens no sound device, and reads the same disc, the same pad script and the same clock tied to the
 *    frames.
 *
 *    The two take turns at each frame presented: the shown world presents frame n, the second one runs up
 *    to its frame n and presents it, and the shown world goes on. Only one runs the game's code at a time,
 *    as if one thread stepped both.
 */
#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>

#define WORLD_PATH 520
#define WORLD_FEED_ENTRIES 4096

/* A thing the shown world read of the host for the game (world_Feed). */
typedef struct {
    uint16_t kind, size;
    uint8_t data[28];
} WorldFeedEntry;

enum {
    WORLD_FEED_PADS = 1,            /* the ports with a pad (input_bridge.c) */
    WORLD_FEED_PAD,                 /* a pad's buttons and sticks */
};

/* What the shown world hands the second one: whose turn it is and where the second keeps its things. */
typedef struct WorldLink {
    uint32_t size;                  /* sizeof(WorldLink), for a module of another build */
    void *turn_shown, *turn_second; /* auto-reset events: the world whose turn it is runs */
    volatile long frames;           /* the frames the second world has presented */
    volatile long ended;            /* 1 once it ended its recordings at the shown world's last frame */
    volatile long failed;           /* 1 when it could not start: the shown world goes on alone */
    char game_dir[WORLD_PATH];      /* the disc's folder, the shown world's */
    char save_dir[WORLD_PATH];      /* its own copy of the hard disk */
    /* what the shown world read of the host, in order: written by it, read by the second one a turn later */
    volatile long feed_in, feed_out;
    volatile long feed_apart;       /* 1 once the second world asked for something the shown one did not read */
    WorldFeedEntry feed[WORLD_FEED_ENTRIES];
} WorldLink;

/* 0 for the world shown (the executable), 1 for the second one (the module). */
int world_Index(void);
/* The second world draws nothing and plays nothing. */
int world_Headless(void);
/* A setting as this world reads it. The world shown reads the environment. The second one does too,
 * but for what would make it write over the shown world's files or end the run: the recordings, the
 * dumps, the watch and the last frame are its own (ROBOTECH_SECOND_WORLD_STATE, _SOUND) or none. */
const char *world_Getenv(const char *name);

/* The world shown, before the game starts: brings the second one up when ROBOTECH_SECOND_WORLD=1. */
void world_StartSecond(const char *game_dir, const char *save_dir);
/* A frame was presented (d3d11_bridge.c): the turn goes to the other world, and comes back. */
void world_Presented(unsigned frame);
/* Something read of the host for the game (the pads): the shown world hands it to the second one, which
 * gets in `data` what the shown world read at the same call, instead of reading the host itself; so the
 * second world plays what was played, with no script too. Alone, nothing. */
void world_Feed(int kind, void *data, unsigned size);

/* The module's side: this module is the second world, linked to the shown one by `link`. */
void world_BecomeSecond(WorldLink *link);

#endif
