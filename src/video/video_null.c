/**
 *    Name:        video_null.c
 *    Description: a backend of the port's video interface that draws nothing, for the headless second
 *                 world (robotech_world.dll, world.h)
 *    Version:     0.1.0
 *    Created:     17-12-2026
 *    Modified:    17-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The bridge (d3d11_bridge.c) keeps everything of the game's Direct3D that the game sees: what the
 *    console's calls hand back, the game's resources in its memory. What it hands the backend is only
 *    drawn, and nothing drawn is read back into the game's memory. So a world whose backend draws
 *    nothing runs the same game: this one opens no window, makes no device, and answers as a backend
 *    that has one -- the screen is there, a texture or a target is made (a handle of its own, never
 *    written: a lock gives nothing, so the bridge copies no texels), a target can be drawn to -- so the
 *    bridge takes the same paths as with the first backend. It does not wait for a frame's time: the
 *    shown world keeps the pace.
 */
#include <stdlib.h>
#include <string.h>

#include "video.h"

extern int d3d8_format_is_compressed(int format);   /* xboxrecomp's D3D8 layer: the formats in blocks */

struct VideoTexture { unsigned width, height; };
struct VideoDepth { unsigned width, height; };

static int s_open;
static unsigned s_width, s_height;

int video_Open(const VideoMode *mode)
{
    s_open = 1;
    s_width = mode ? mode->width : 640;
    s_height = mode ? mode->height : 480;
    return 1;
}

int video_Ready(void) { return s_open; }
unsigned video_Width(void) { return s_width; }
unsigned video_Height(void) { return s_height; }

void video_Clear(uint32_t count, const VideoRect *rects, uint32_t what, uint32_t color, float z, uint32_t stencil)
{
    (void)count; (void)rects; (void)what; (void)color; (void)z; (void)stencil;
}

void video_SetGamma(const uint8_t ramp[768]) { (void)ramp; }
void video_Pace(double fps) { (void)fps; }
void video_Present(uint32_t flags) { (void)flags; }
int video_Screenshot(VideoImage *image) { (void)image; return 0; }

int video_ReadPixel(unsigned x, unsigned y, uint32_t *value)
{
    (void)x; (void)y; (void)value;
    return 0;
}

VideoTexture *video_TextureCreate(unsigned width, unsigned height, unsigned levels, uint32_t format, int target)
{
    VideoTexture *t = (VideoTexture *)calloc(1, sizeof *t);

    (void)levels; (void)format; (void)target;
    if (t) {
        t->width = width;
        t->height = height;
    }
    return t;
}

void video_TextureRelease(VideoTexture *texture) { free(texture); }

void *video_TextureLock(VideoTexture *texture, unsigned level, int *pitch)
{
    (void)texture; (void)level;
    if (pitch)
        *pitch = 0;
    return NULL;
}

void video_TextureUnlock(VideoTexture *texture, unsigned level) { (void)texture; (void)level; }

int video_FormatInBlocks(uint32_t format)
{
    return d3d8_format_is_compressed((int)format) != 0;
}

VideoTexture *video_CubeCreate(unsigned size, uint32_t format)
{
    return video_TextureCreate(size, size, 1, format, 1);
}

void video_CubeCopyFace(VideoTexture *cube, const VideoTexture *flat) { (void)cube; (void)flat; }

VideoDepth *video_DepthCreate(unsigned width, unsigned height)
{
    VideoDepth *d = (VideoDepth *)calloc(1, sizeof *d);

    if (d) {
        d->width = width;
        d->height = height;
    }
    return d;
}

void video_DepthRelease(VideoDepth *depth) { free(depth); }

int video_SetTarget(VideoTexture *color, VideoDepth *depth)
{
    (void)color; (void)depth;
    return 1;
}

void video_SetTexture(unsigned stage, VideoTexture *texture) { (void)stage; (void)texture; }
void video_SetTransform(VideoTransform which, const float matrix[16]) { (void)which; (void)matrix; }
void video_SetViewport(const VideoViewport *viewport) { (void)viewport; }
void video_SetMaterial(const VideoMaterial *material) { (void)material; }
void video_SetLight(uint32_t index, const VideoLight *light) { (void)index; (void)light; }
void video_LightEnable(uint32_t index, int on) { (void)index; (void)on; }
void video_SetRenderState(VideoRenderState state, uint32_t value) { (void)state; (void)value; }
void video_SetStageState(unsigned stage, VideoStageState state, uint32_t value)
{
    (void)stage; (void)state; (void)value;
}
void video_SetVertexFormat(uint32_t fvf) { (void)fvf; }

void video_Draw(VideoPrimitive primitive, unsigned count, const void *vertices, unsigned stride)
{
    (void)primitive; (void)count; (void)vertices; (void)stride;
}

void video_DrawIndexed(VideoPrimitive primitive, unsigned vertex_count, unsigned count, const uint16_t *indices,
                       const void *vertices, unsigned stride)
{
    (void)primitive; (void)vertex_count; (void)count; (void)indices; (void)vertices; (void)stride;
}

/* the CPU runs the program, as the first backend has it run by default (ROBOTECH_VP_GPU unset) */
int video_ProgramDraw(const VideoProgramDraw *draw)
{
    (void)draw;
    return VIDEO_PROGRAM_NOT_RUN;
}
