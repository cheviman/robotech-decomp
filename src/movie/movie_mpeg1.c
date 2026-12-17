/**
 *    Name:        movie_mpeg1.c
 *    Description: the movie interface's backend for MPEG-1 video with MP2 sound in an MPEG program stream
 *                 (.mpg), decoded by pl_mpeg
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The format the disc's movies are turned into when the assets are extracted (tools/assets/movies.py):
 *    its patents have run out, and pl_mpeg (Dominic Szablewski, MIT, third_party/pl_mpeg/) decodes it in one
 *    header of plain C, so the same backend builds on every platform the port goes to.
 *
 *    The frames: a movie's every frame is counted as it opens, by the pictures that start in its video
 *    stream (a picture's start code, 00 00 01 00, which the stream's syntax keeps from appearing anywhere
 *    else in it), so the game is told how many there are, as Bink's header told it; the time a stream's
 *    packets give would miss the last ones where they are small (a fade to black) and share a packet.
 */
#include <stdio.h>      /* (before pl_mpeg.h, whose declarations take FILE and do not include it) */
#include <stdlib.h>
#include <string.h>

#define PL_MPEG_IMPLEMENTATION
#include "pl_mpeg.h"

#include "movie.h"

#define EXTENSION       ".mpg"
#define PATH_ROOM       1024

struct Movie {
    plm_t *plm;
    plm_frame_t *frame;             /* the frame decoded last: pl_mpeg's, until the next decode */
    MovieSize size;
    int ended;
    plm_samples_t *samples;         /* the sound decoded last and how much of it is handed on */
    uint32_t samples_used;
    uint8_t *pixels;                /* a whole frame, for a copy of part of one */
};

/* The pictures of the movie's video stream, from its start to its end. */
static uint32_t count_frames(const char *path)
{
    plm_buffer_t *buffer = plm_buffer_create_with_filename(path);
    plm_demux_t *demux;
    plm_packet_t *packet;
    uint32_t window = 0xFFFFFFFFu, frames = 0;
    size_t i;

    if (!buffer)
        return 0;
    demux = plm_demux_create(buffer, 1);
    if (!demux)
        return 0;
    while ((packet = plm_demux_decode(demux)) != NULL) {
        if (packet->type != PLM_DEMUX_PACKET_VIDEO_1)
            continue;
        for (i = 0; i < packet->length; i++) {
            window = window << 8 | packet->data[i];
            if (window == 0x00000100u)
                frames++;
        }
    }
    plm_demux_destroy(demux);
    return frames;
}

Movie *movie_Open(const char *folder, const char *name)
{
    char path[PATH_ROOM];
    Movie *movie;
    size_t length = strlen(folder);

    if (length + 1 + strlen(name) + sizeof EXTENSION > sizeof path)
        return NULL;
    memcpy(path, folder, length);
    if (length && folder[length - 1] != '/' && folder[length - 1] != '\\')
        path[length++] = '/';
    strcpy(path + length, name);
    strcat(path, EXTENSION);

    movie = calloc(1, sizeof *movie);
    if (!movie)
        return NULL;
    movie->plm = plm_create_with_filename(path);
    if (!movie->plm || !plm_has_headers(movie->plm) || plm_get_width(movie->plm) <= 0) {
        movie_Close(movie);
        return NULL;
    }
    plm_set_loop(movie->plm, 0);
    movie->size.width = (uint32_t)plm_get_width(movie->plm);
    movie->size.height = (uint32_t)plm_get_height(movie->plm);
    movie->size.fps = plm_get_framerate(movie->plm);
    movie->size.frames = count_frames(path);
    if (plm_get_num_audio_streams(movie->plm) > 0) {
        plm_set_audio_enabled(movie->plm, 1);
        movie->size.sound_rate = (uint32_t)plm_get_samplerate(movie->plm);
        movie->size.sound_channels = 2;
    } else {
        plm_set_audio_enabled(movie->plm, 0);
    }
    if (!movie->size.frames) {
        movie_Close(movie);
        return NULL;
    }
    return movie;
}

void movie_Size(const Movie *movie, MovieSize *size)
{
    *size = movie->size;
}

int movie_Frame(Movie *movie)
{
    plm_frame_t *frame;

    if (movie->ended)
        return 0;
    frame = plm_decode_video(movie->plm);
    if (!frame) {
        movie->ended = 1;
        return 0;
    }
    movie->frame = frame;
    return 1;
}

void movie_Picture(const Movie *movie, uint8_t *pixels, uint32_t pitch, uint32_t width, uint32_t height)
{
    const plm_frame_t *frame = movie->frame;
    uint32_t x, y;

    if (!frame)
        return;
    if (width > frame->width)
        width = frame->width;
    if (height > frame->height)
        height = frame->height;
    if (width == frame->width && height == frame->height) {
        plm_frame_to_bgra((plm_frame_t *)frame, pixels, (int)pitch);
    } else {
        Movie *m = (Movie *)movie;
        uint32_t whole = frame->width * 4u;

        if (!m->pixels)
            m->pixels = malloc((size_t)whole * frame->height);
        if (!m->pixels)
            return;
        plm_frame_to_bgra((plm_frame_t *)frame, m->pixels, (int)whole);
        for (y = 0; y < height; y++)
            memcpy(pixels + (size_t)y * pitch, m->pixels + (size_t)y * whole, (size_t)width * 4u);
    }
    for (y = 0; y < height; y++) {         /* pl_mpeg leaves the fourth byte as it was */
        uint8_t *row = pixels + (size_t)y * pitch;

        for (x = 0; x < width; x++)
            row[x * 4u + 3u] = 255;
    }
}

uint32_t movie_Sound(Movie *movie, int16_t *out, uint32_t count)
{
    uint32_t given = 0;

    if (!movie->size.sound_rate)
        return 0;
    while (given < count) {
        uint32_t take, i;

        if (!movie->samples || movie->samples_used >= movie->samples->count) {
            movie->samples = plm_decode_audio(movie->plm);
            movie->samples_used = 0;
            if (!movie->samples)
                break;
        }
        take = movie->samples->count - movie->samples_used;
        if (take > count - given)
            take = count - given;
        for (i = 0; i < take * 2u; i++) {
            float s = movie->samples->interleaved[movie->samples_used * 2u + i] * 32768.0f;

            out[given * 2u + i] = (int16_t)(s > 32767.0f ? 32767 : s < -32768.0f ? -32768 : (int)s);
        }
        movie->samples_used += take;
        given += take;
    }
    return given;
}

int movie_End(const Movie *movie)
{
    return movie->ended;
}

void movie_Close(Movie *movie)
{
    if (!movie)
        return;
    if (movie->plm)
        plm_destroy(movie->plm);
    free(movie->pixels);
    free(movie);
}
