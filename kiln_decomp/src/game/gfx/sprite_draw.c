/* Fullscreen GS sprite overlay draw wrappers. */
#include "gfx/sprite_draw.h"
#include <libgraph.h>

extern void core_draw_flat_screen_prim(s32 *color, SpriteVertex *verts, u32 prim);

void Sprite_DrawFullscreenQuad(s32 red, s32 green, s32 blue, s32 alpha) {
    s32 color[4];
    SpriteVertex verts[2];

    color[0] = red;
    color[1] = green;
    color[2] = blue;
    color[3] = alpha;
    verts[0].pos_x = 0x6C00;
    verts[0].pos_y = 0x7600;
    verts[0].pad = 0;
    verts[1].pos_x = 0x9400;
    verts[1].pos_y = 0x8A00;
    verts[1].pos_z = 0xFFFFFF;
    verts[1].pad = 0;
    core_draw_flat_screen_prim(color, verts, 0x21234000);
}

void Sprite_DrawFullscreenOverlayBoth(s32 red, s32 green, s32 blue, s32 alpha) {
    s32 color[4];
    SpriteVertex verts[2];

    color[0] = red;
    color[1] = green;
    color[2] = blue;
    color[3] = alpha;
    verts[0].pos_x = 0x6C00;
    verts[0].pos_y = 0x7600;
    verts[0].pad = 0xFFFF28;
    verts[1].pos_x = 0x9400;
    verts[1].pos_y = 0x8A00;
    verts[1].pos_z = 0xFFFF28;
    verts[1].pad = 0;
    core_draw_flat_screen_prim(color, verts, 0x20034000);
    sceGsSyncPath(0, 0);
    core_draw_flat_screen_prim(color, verts, 0x21034000);
    sceGsSyncPath(0, 0);
}