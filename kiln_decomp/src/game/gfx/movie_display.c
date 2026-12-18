/* GS movie field display switch, framebuffer clear, and shared movie playback state flags. */
#include "gfx/movie.h"
#include "gfx/gs.h"
#include <eeregs.h>
#include <libgraph.h>
#include <stdint.h>

volatile s32 movie_pictures_enabled = 0;
volatile s32 movie_picture_vblanks = 0;
volatile s32 movie_picture_shown = 0;
volatile s32 movie_start_field = 0;
volatile s32 movie_path3_busy = 0;

static u32 movie_clear_packet[0x70];

void MovieDisplay_ShowField(MovieDisplay *display, s32 second) {
    s32 frame_base;

    if (second) {
        frame_base = display->frame_base[1];
    } else {
        frame_base = display->frame_base[0];
    }
    display->dispfb_lo = (display->dispfb_lo & ~0x1FF) | (frame_base & 0x1FF);
    sceGsPutDispEnv((sceGsDispEnv *)display);
}

void MovieDisplay_Clear(MovieDisplay *display, u32 color) {
    s32 rect[4];
    s32 packet_start = (s32)((uintptr_t)movie_clear_packet & EE_PHYSICAL_ADDRESS_MASK);
    s32 packet;

    rect[0] = 0;
    rect[1] = 0;
    rect[2] = display->width << 4;
    rect[3] = (((display->height + 15) / 16) * 16 * 2) << 4;
    packet = GsPacket_AddGifTag(packet_start | EE_UNCACHED_ALIAS, 0xE, 1, 0, 0, 0, 1, 6);
    packet = GsPacket_AddScissor((s64)packet, 0, (u32)display->width, 0, (u64)(u32)(display->height << 1));
    packet = GsPacket_AddColorSprite(packet, rect, color);
    GsPacket_AddScissor((s64)packet, 0, (u32)(display->width - 1), 0, (u64)(u32)(display->height - 1));
    *D2_MADR = packet_start;
    *D2_QWC = 7;
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY;
    sceGsSyncPath(0, 0);
}
