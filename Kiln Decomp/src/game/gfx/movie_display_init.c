/* GS dual-field movie display environment setup and teardown (movieDispCreate..Delete). */
#include "gfx/movie.h"
#include "gfx/gs.h"
#include <eeregs.h>
#include <libgraph.h>
#include <stdint.h>

static u32 movie_init_display_packet[0x50];
s32 movie_idle_vblanks = 0;

void MovieDisplay_Init(MovieDisplay *display, s32 screen_x, s32 screen_y, s32 width, s32 height,
                       s32 picture_width, s32 picture_height) {
    s32 field_height = height / 2;
    s32 buffer_width = (width + 63) / 64;
    s32 packet_start;
    s32 packet;

    movie_pictures_enabled = 0;
    movie_picture_vblanks = 0;
    movie_picture_shown = 0;
    movie_start_field = 0;
    movie_path3_busy = 0;
    display->screen_x = screen_x;
    display->screen_y = screen_y;
    display->width = width;
    display->frame_base[0] = 0;
    display->frame_base[1] = (buffer_width * 64 * ROUND_UP(field_height, 32)) >> 11;
    display->height = height;
    display->picture_width = picture_width;
    display->picture_height = picture_height;
    sceGsResetGraph(0, 1, 2, 1);
    sceGsSetDefDispEnv((sceGsDispEnv *)display, 0, width, field_height, 0, 0);
    display->dispfb_lo = (display->dispfb_lo & ~0x7E00) | ((buffer_width & 0x3F) << 9);
    sceGsPutDispEnv((sceGsDispEnv *)display);
    packet_start = (s32)((uintptr_t)movie_init_display_packet & EE_PHYSICAL_ADDRESS_MASK);
    packet = GsPacket_AddGifTag(packet_start | EE_UNCACHED_ALIAS, 0xE, 1, 0, 0, 0, 1, 5);
    packet = GsPacket_AddPrmodecont(packet, 1);
    packet = GsPacket_AddXyOffset(packet, 0, 0);
    packet = GsPacket_AddFrame(packet, display->frame_base[0], ROUND_UP(display->width, 64) / 64, 0, 0);
    packet = GsPacket_AddTest(packet, 0, 0, 0, 0, 0, 0, 0, 0);
    GsPacket_AddClamp(packet, 1, 1, 0, 0, 0, 0);
    *D2_MADR = packet_start;
    *D2_QWC = 6;
    *D2_CHCR = D_CHCR_STR;
    sceGsSyncPath(0, 0);
}

void MovieDisplay_Delete(MovieDisplay *display) {
    (void)display;
}
