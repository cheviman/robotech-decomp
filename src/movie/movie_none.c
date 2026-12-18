/**
 *    Name:        movie_none.c
 *    Description: the movie interface's backend for a build without a decoder: there is no movie to open
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    CMakeLists.txt builds it in place of movie_mpeg1.c when third_party/pl_mpeg/pl_mpeg.h is not there.
 *    Every movie is then one that does not open, and the game goes on past it as the original does past a
 *    movie missing from the disc (bink_bridge.c: BinkOpen hands back 0).
 */
#include <stddef.h>

#include "movie.h"

Movie *movie_Open(const char *folder, const char *name)
{
    (void)folder;
    (void)name;
    return NULL;
}

/* (none of these is reached: there is never a movie) */
void movie_Size(const Movie *movie, MovieSize *size)
{
    (void)movie;
    size->width = size->height = size->frames = 0;
    size->fps = 0.0;
    size->sound_rate = size->sound_channels = 0;
}

int movie_Frame(Movie *movie)
{
    (void)movie;
    return 0;
}

void movie_Picture(const Movie *movie, uint8_t *pixels, uint32_t pitch, uint32_t width, uint32_t height)
{
    (void)movie;
    (void)pixels;
    (void)pitch;
    (void)width;
    (void)height;
}

uint32_t movie_Sound(Movie *movie, int16_t *out, uint32_t count)
{
    (void)movie;
    (void)out;
    (void)count;
    return 0;
}

int movie_End(const Movie *movie)
{
    (void)movie;
    return 1;
}

void movie_Close(Movie *movie)
{
    (void)movie;
}
