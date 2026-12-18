/**
 *    Name:        bink_bridge.c
 *    Description: the game's Bink (RAD's, statically linked into it) answered by the port: its movies played
 *                 through the port's movie interface
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    RAD's Bink is replaced at the API the game calls, with none of its code (PENDING.md, decision 7, and
 *    "The libraries"): the 9 entries the game reaches (tools/console/xbox/tools/lib_boundary.py) are answered
 *    here, and `bink` is in ROBOTECH_XDK_OUT, so a function of the library that ran would stop the game and
 *    say which. The movies are the disc's, turned into a free format as the assets are extracted
 *    (tools/assets/movies.py), and this plays them through the port's movie interface (movie/movie.h), as
 *    the D3D bridge draws through video.h: nothing here names a format or a platform.
 *
 *    What the game asks of Bink, read from the engine's movie player (symbols.txt: vcMovieOpen,
 *    vcMovieDrawFrame, vcMovieIsPlaying, vcMovieClose, and vcMovieSetSoundSystem before them):
 *      - BinkOpen(name, flags) hands back a movie's record in the game's memory, 0 when there is none. The
 *        game reads four words of it: the width (+0) and the height (+4), which size the texture it makes
 *        and the quad it draws, the frames (+8) and the frame it is at (+0x0C), counted from 1.
 *      - BinkWait says whether it is still too early for the next frame; where it is not, the game has
 *        BinkDoFrame decode the frame the record is at, locks its texture (linear X8R8G8B8, the movie's
 *        size), has BinkCopyToBuffer copy the frame there (surface type 3, 32 bits a pixel, B G R X in
 *        memory), draws it on the whole screen, shows it, and has BinkNextFrame go on to the next one.
 *        Then the frame it is at equal to the frames is the end (vcMovieDrawFrame hands back -1): as with
 *        RAD's, the last frame is decoded and never shown.
 *      - BinkSetVolume(movie, 0, volume) sets the sound, 32768 as recorded; BinkClose lets go of it.
 *      - BinkSetSoundSystem(BinkOpenDirectSound, the engine's DirectSound) hands Bink the game's DirectSound
 *        to play the movies' sound on; the port plays it on its own mixer, so it only says yes.
 *    Each entry is stdcall: its arguments on the guest stack above the return address, popped as it returns.
 *
 *    The time: a frame is due 1/fps of a second after the one before, from when the first was decoded; the
 *    clock is the port's (clock_Read), the game's virtual one in the scenarios and the host's otherwise. A
 *    movie that falls behind by two frames or more drops the ones it is late for at BinkNextFrame (they are
 *    decoded, not shown), as RAD's skips its copies, so the picture keeps to the sound.
 *
 *    The sound: the movie's own track, decoded as it plays into a ring the mixer reads (sound_mixer.c, a
 *    voice of the host's memory), kept a second ahead of what is heard. Its level: the volume given, as a
 *    2D DirectSound buffer of the console's is heard (dsound_bridge.c: its 600 hundredths of a decibel of
 *    headroom and its mixbin's), which is how RAD's played it through the game's DirectSound.
 *
 *    ROBOTECH_MOVIES_DIR=<folder> is where the movies converted from the disc are (tools/assets/movies.py;
 *    assets/movies by default); empty, no movie is found, as with a game folder without them, and the game
 *    goes on as it does then (tools/scenario.py's `movies no`). ROBOTECH_TRACE_MOVIES=1 logs each movie
 *    opened and closed, with its frames shown and dropped.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <xbox/xboxrecomp.h>

#include "bink_bridge.h"
#include "clock_bridge.h"
#include "d3d_resources.h"
#include "sound_mixer.h"
#include "movie/movie.h"

extern RECOMP_TLS uint32_t g_esp, g_eax;
extern ptrdiff_t g_xbox_mem_offset;

/* The movie's record in the game's memory: the words the game reads. */
#define RECORD_WIDTH        0x00u
#define RECORD_HEIGHT       0x04u
#define RECORD_FRAMES       0x08u
#define RECORD_FRAME_NUM    0x0Cu
#define RECORD_BYTES        0x40u

#define SURFACE_32          3u          /* BinkCopyToBuffer's surface type: 32 bits, B G R X */
#define SURFACE_32_ALPHA    5u          /* 32 bits, B G R A */
#define VOLUME_UNITY        32768.0     /* BinkSetVolume's level of the sound as recorded */
/* a 2D buffer of the console's DirectSound: 600 hundredths of a decibel of headroom, and its mixbin's */
#define DSOUND_2D_GAIN      (0.501187f * 0.5f)
#define MOVIES_KEPT         4           /* movies open at once: the game plays one at a time */
#define SOUND_AHEAD         1u          /* seconds of sound decoded ahead of what is heard */
#define SOUND_RING          2u          /* seconds the ring holds */
#define SOUND_CHUNK         4608u       /* frames decoded at a time */
#define LATE_FRAMES         2u          /* frames behind at which the ones it is late for are dropped */
#define CLOCK_RATE          1000000u    /* the clock read in microseconds */

typedef struct {
    uint32_t record;                /* the game's: its address, 0 for a free place */
    Movie *movie;
    MovieSize size;
    uint32_t frame;                 /* the frame the record is at (its +0x0C) */
    uint32_t frames;                /* its frames (+8), less where the movie ends before them */
    uint32_t decoded;               /* frames decoded so far */
    int started;                    /* the first frame decoded: the clock and the sound run */
    uint64_t start;                 /* when, by clock_Read */
    uint32_t shown, dropped;
    float volume;                   /* as BinkSetVolume set it, 1 as recorded */
    MixerVoice voice;
    int16_t *ring;
    int16_t *chunk;
    int sound_ended;
    char name[64];
} BinkMovie;

static BinkMovie s_movies[MOVIES_KEPT];
static uint32_t s_sound_system;     /* BinkSetSoundSystem's: only whether there is one */

static uint32_t arg(int n)
{
    return *(const uint32_t *)((uintptr_t)g_esp + 4u + 4u * (uint32_t)n + g_xbox_mem_offset);
}

static void ret(uint32_t value, int args)
{
    g_eax = value;
    g_esp += 4u + 4u * (uint32_t)args;
}

static uint8_t *guest(uint32_t va)
{
    return (uint8_t *)((uintptr_t)va + g_xbox_mem_offset);
}

static void put32(uint32_t va, uint32_t value)
{
    memcpy(guest(va), &value, 4);
}

static int trace(void)
{
    static int on = -1;

    if (on < 0) {
        const char *e = getenv("ROBOTECH_TRACE_MOVIES");
        on = e && *e == '1';
    }
    return on;
}

static BinkMovie *movie_of(uint32_t record)
{
    int i;

    if (!record)
        return NULL;
    for (i = 0; i < MOVIES_KEPT; i++)
        if (s_movies[i].record == record)
            return &s_movies[i];
    return NULL;
}

/* The folder of the movies converted from the disc; NULL for none. */
static const char *movies_folder(void)
{
    const char *dir = getenv("ROBOTECH_MOVIES_DIR");

    if (!dir)
        return "assets/movies";
    return *dir ? dir : NULL;
}

/* The movie's name in a game path: what follows its last folder, without its extension, in lower case
 * (the converter writes the names so: the disc's file system did not tell the cases apart). */
static void name_of(uint32_t path, char *name, size_t room)
{
    const char *text = (const char *)guest(path);
    const char *start = text, *p, *dot = NULL;
    size_t length, i;

    for (p = text; *p; p++) {
        if (*p == '\\' || *p == '/' || *p == ':')
            start = p + 1, dot = NULL;
        else if (*p == '.')
            dot = p;
    }
    length = (size_t)((dot ? dot : p) - start);
    if (length >= room)
        length = room - 1;
    for (i = 0; i < length; i++)
        name[i] = start[i] >= 'A' && start[i] <= 'Z' ? (char)(start[i] - 'A' + 'a') : start[i];
    name[length] = 0;
}

/* ── The sound ─────────────────────────────────────────────── */

static uint32_t ring_frames(const BinkMovie *b)
{
    uint32_t frames = SOUND_RING * b->size.sound_rate;

    return (frames + MIXER_ADPCM_BLOCK - 1) / MIXER_ADPCM_BLOCK * MIXER_ADPCM_BLOCK;
}

static void set_gains(BinkMovie *b)
{
    float g = b->volume * DSOUND_2D_GAIN;

    memset(b->voice.gain, 0, sizeof b->voice.gain);
    b->voice.gain[0][0] = g;            /* the left channel to the left */
    b->voice.gain[1][1] = g;            /* the right to the right */
}

/* The ring kept SOUND_AHEAD seconds ahead of what the mixer has played of it. */
static void feed(BinkMovie *b)
{
    uint32_t ring, ahead;
    uint64_t heard, filled;

    if (!b->ring || b->sound_ended)
        return;
    ring = b->voice.ring;
    ahead = SOUND_AHEAD * b->size.sound_rate;
    for (;;) {
        uint32_t want, got, at, first;

        mixer_Lock();
        /* with the virtual clock, the mix brought up to the game's time, as RAD's sound thread's calls of
         * DirectSound brought it (a frame of a movie is two of the frames' time); otherwise nothing */
        mixer_Sync(0);
        heard = b->voice.playing ? mixer_Frame(&b->voice) : 0;
        filled = b->voice.filled;
        mixer_Unlock();
        if (filled >= heard + ahead)
            return;
        want = (uint32_t)(heard + ahead - filled);
        if (want > SOUND_CHUNK)
            want = SOUND_CHUNK;
        if (filled + want > heard + ring)       /* never over what is still to be heard */
            return;
        got = movie_Sound(b->movie, b->chunk, want);
        if (!got) {
            b->sound_ended = 1;
            return;
        }
        at = (uint32_t)(filled % ring);
        first = got < ring - at ? got : ring - at;
        mixer_Lock();
        memcpy(b->ring + (size_t)at * 2u, b->chunk, (size_t)first * 4u);
        memcpy(b->ring, b->chunk + (size_t)first * 2u, (size_t)(got - first) * 4u);
        b->voice.filled = filled + got;
        mixer_Unlock();
    }
}

static void sound_open(BinkMovie *b)
{
    uint32_t ring;

    if (!b->size.sound_rate)
        return;
    ring = ring_frames(b);
    b->ring = calloc((size_t)ring * 2u, sizeof *b->ring);
    b->chunk = malloc((size_t)SOUND_CHUNK * 2u * sizeof *b->chunk);
    if (!b->ring || !b->chunk) {
        free(b->ring);
        free(b->chunk);
        b->ring = b->chunk = NULL;
        return;
    }
    memset(&b->voice, 0, sizeof b->voice);
    b->voice.encoding = MIXER_PCM16;
    b->voice.channels = 2;
    b->voice.rate = b->size.sound_rate;
    b->voice.block_align = 4;
    b->voice.start = 0;
    b->voice.end = 0xFFFFFFFFu;         /* as long as the movie: past what is filled it is silent */
    b->voice.ratio = 1.0;
    b->voice.host = b->ring;
    b->voice.ring = ring;
    b->voice.filled = 0;
    set_gains(b);
}

static void sound_start(BinkMovie *b)
{
    if (!b->ring)
        return;
    feed(b);
    mixer_Lock();
    mixer_Play(&b->voice, 0);
    mixer_Unlock();
}

static void sound_close(BinkMovie *b)
{
    if (!b->ring)
        return;
    mixer_Lock();
    mixer_Stop(&b->voice);
    mixer_Unlock();
    free(b->ring);
    free(b->chunk);
    b->ring = b->chunk = NULL;
}

/* ── The time ──────────────────────────────────────────────── */

/* When a frame is due, in CLOCK_RATE units from the first. */
static uint64_t due(const BinkMovie *b, uint32_t frame)
{
    return (uint64_t)((double)(frame - 1u) * CLOCK_RATE / b->size.fps);
}

static uint64_t elapsed(const BinkMovie *b)
{
    uint64_t now = clock_Read(CLOCK_RATE);

    return now > b->start ? now - b->start : 0;
}

/* ── The entries ───────────────────────────────────────────── */

/* BinkSetSoundSystem(open, param): stdcall, 2 arguments. Whether a sound system is set. */
void bink_BinkSetSoundSystem(void)
{
    uint32_t open = arg(0);

    if (open)
        s_sound_system = open;
    ret(s_sound_system != 0, 2);
}

/* BinkOpenDirectSound(dsound): stdcall, 1 argument. What BinkSetSoundSystem is handed to open the movies'
 * sound with: the game only hands it on, and the port plays the sound itself. */
void bink_BinkOpenDirectSound(void)
{
    ret(1, 1);
}

/* BinkOpen(name, flags): stdcall, 2 arguments. The movie's record, 0 when there is none. */
void bink_BinkOpen(void)
{
    uint32_t path = arg(0);
    const char *folder = movies_folder();
    BinkMovie *b = NULL;
    char name[64];
    Movie *movie;
    uint32_t record;
    int i;

    /* RAD's reads its timer as it opens a movie, whether it finds it or not (RADTimerRead: the counter
     * once); with the virtual clock a read moves the game's time on, so this one does too. */
    (void)clock_Read(CLOCK_RATE);
    name_of(path, name, sizeof name);
    for (i = 0; i < MOVIES_KEPT; i++)
        if (!s_movies[i].record) {
            b = &s_movies[i];
            break;
        }
    movie = b && folder ? movie_Open(folder, name) : NULL;
    if (!movie) {
        if (trace())
            fprintf(stderr, "[MOVIE] %s: none in %s\n", name, folder ? folder : "(no folder)");
        ret(0, 2);
        return;
    }
    record = d3dres_Alloc(RECORD_BYTES);
    if (!record) {
        movie_Close(movie);
        ret(0, 2);
        return;
    }
    memset(b, 0, sizeof *b);
    b->record = record;
    b->movie = movie;
    movie_Size(movie, &b->size);
    if (b->size.fps <= 0.0)
        b->size.fps = 30.0;
    b->frames = b->size.frames;
    b->frame = 1;
    b->volume = 1.0f;
    snprintf(b->name, sizeof b->name, "%s", name);
    put32(record + RECORD_WIDTH, b->size.width);
    put32(record + RECORD_HEIGHT, b->size.height);
    put32(record + RECORD_FRAMES, b->frames);
    put32(record + RECORD_FRAME_NUM, b->frame);
    sound_open(b);
    if (trace())
        fprintf(stderr, "[MOVIE] %s: %ux%u, %u frames at %.3f a second, sound %u Hz\n", name, b->size.width,
                b->size.height, b->frames, b->size.fps, b->size.sound_rate);
    ret(record, 2);
}

/* BinkSetVolume(movie, track, volume): stdcall, 3 arguments. */
void bink_BinkSetVolume(void)
{
    BinkMovie *b = movie_of(arg(0));
    double volume = (double)(int32_t)arg(2) / VOLUME_UNITY;

    if (b) {
        b->volume = (float)(volume < 0.0 ? 0.0 : volume > 2.0 ? 2.0 : volume);
        if (b->ring) {
            mixer_Lock();
            set_gains(b);
            mixer_Unlock();
        }
    }
    ret(0, 3);
}

/* BinkWait(movie): stdcall, 1 argument. 1 while it is too early for the frame the movie is at. */
void bink_BinkWait(void)
{
    BinkMovie *b = movie_of(arg(0));
    int early = 0;

    if (b && b->started) {
        feed(b);
        early = elapsed(b) < due(b, b->frame);
    }
    ret(early, 1);
}

/* BinkDoFrame(movie): stdcall, 1 argument. Decodes the frame the movie is at (and any it skipped). */
void bink_BinkDoFrame(void)
{
    BinkMovie *b = movie_of(arg(0));

    if (b) {
        while (b->decoded < b->frame) {
            if (!movie_Frame(b->movie)) {
                /* the movie ends before the frames it said: the game sees it end where it does */
                b->frames = b->frame;
                put32(b->record + RECORD_FRAMES, b->frames);
                break;
            }
            b->decoded++;
        }
        if (!b->started) {
            b->started = 1;
            b->start = clock_Read(CLOCK_RATE);
            sound_start(b);
        }
        feed(b);
    }
    ret(0, 1);
}

/* BinkCopyToBuffer(movie, dest, pitch, height, x, y, flags): stdcall, 7 arguments. The frame decoded into
 * the game's memory. */
void bink_BinkCopyToBuffer(void)
{
    BinkMovie *b = movie_of(arg(0));
    uint32_t dest = arg(1), pitch = arg(2), height = arg(3), x = arg(4), y = arg(5);
    uint32_t type = arg(6) & 0xFu;

    if (b && dest && (type == SURFACE_32 || type == SURFACE_32_ALPHA) && x < b->size.width) {
        uint32_t rows = height < b->size.height ? height : b->size.height;

        if (y < rows)
            movie_Picture(b->movie, guest(dest + y * pitch + x * 4u), pitch, b->size.width - x, rows - y);
        b->shown++;
    } else if (b && trace()) {
        fprintf(stderr, "[MOVIE] %s: a copy of surface type %u not done\n", b->name, type);
    }
    ret(0, 7);
}

/* BinkNextFrame(movie): stdcall, 1 argument. On to the next frame, past the ones it is late for. */
void bink_BinkNextFrame(void)
{
    BinkMovie *b = movie_of(arg(0));

    if (b) {
        uint32_t next = b->frame + 1u;

        if (b->started) {
            uint64_t now = elapsed(b);

            while (next < b->frames && now >= due(b, next + LATE_FRAMES)) {
                next++;
                b->dropped++;
            }
        }
        b->frame = next < b->frames ? next : b->frames;
        put32(b->record + RECORD_FRAME_NUM, b->frame);
        feed(b);
    }
    ret(0, 1);
}

/* BinkClose(movie): stdcall, 1 argument. */
void bink_BinkClose(void)
{
    uint32_t record = arg(0);
    BinkMovie *b = movie_of(record);

    if (b) {
        if (trace())
            fprintf(stderr, "[MOVIE] %s: closed at frame %u of %u, %u shown, %u dropped\n", b->name, b->frame,
                    b->frames, b->shown, b->dropped);
        sound_close(b);
        movie_Close(b->movie);
        d3dres_Free(record, RECORD_BYTES);
        memset(b, 0, sizeof *b);
    }
    ret(0, 1);
}
