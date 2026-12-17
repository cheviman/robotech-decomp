/**
 *    Name:        movie.h
 *    Description: the port's movie interface: what the answer to the game's Bink plays its movies through
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The game plays its movies with RAD's Bink, which is out of the port with none of its code (PENDING.md,
 *    decision 7). The disc's .bik files are turned into a free format when the assets are extracted
 *    (tools/assets/movies.py), and the game's calls of Bink are answered by the port (bink_bridge.c), which
 *    plays them through this interface, as the D3D bridge draws through video.h and DirectSound's answer
 *    plays through the mixer. A backend decodes one format (movie_mpeg1.c, MPEG-1 video with MP2 sound in an
 *    MPEG program stream, through pl_mpeg); nothing here names a format, a library or a platform.
 *
 *    A movie is found by the name the game gives it, with no folder and no extension ("Intro" for
 *    "d:\media\vcresources\xbox\vcmovie\intro.bik"), in the folder of the movies converted from the disc.
 */
#ifndef MOVIE_H
#define MOVIE_H

#include <stdint.h>

typedef struct Movie Movie;

/* What a movie is: its picture's size, its frames and their rate, and its sound (no sound: a rate of 0). */
typedef struct {
    uint32_t width, height;
    uint32_t frames;                /* every frame of it, the first counted 1 */
    double fps;
    uint32_t sound_rate;            /* sound frames a second */
    uint32_t sound_channels;        /* 1 or 2; movie_Sound hands back 2 */
} MovieSize;

/* Opens the movie of a name in a folder of the host's (UTF-8). NULL when there is none that opens. */
Movie *movie_Open(const char *folder, const char *name);

/* Its size, frames and sound. */
void movie_Size(const Movie *movie, MovieSize *size);

/* Decodes the next frame of the picture; 0 when there is none left (the movie's end). */
int movie_Frame(Movie *movie);

/* The frame decoded last, as 32-bit pixels B, G, R and a fourth byte of 255, into rows of `pitch` bytes:
 * `width` by `height` of it from its top left (no more than the movie's). Nothing before the first frame. */
void movie_Picture(const Movie *movie, uint8_t *pixels, uint32_t pitch, uint32_t width, uint32_t height);

/* Up to `count` frames of the sound that follow the ones handed before, 16-bit, the two sides interleaved;
 * how many it gave, 0 at its end. */
uint32_t movie_Sound(Movie *movie, int16_t *out, uint32_t count);

/* Whether the picture has no frame left. */
int movie_End(const Movie *movie);

void movie_Close(Movie *movie);

#endif
