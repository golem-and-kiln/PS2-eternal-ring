/* Sub-menu fullscreen overlay quad draw helper (0x00101C00 - 0x00101CC0). */
#include "common.h"
#include "core/core_w44_b.h"

void core_w44_b_draw_menu_overlay(void) {
    s32 color[4];
    CoreW44BSpriteVertex verts[2];
    f32 tex_uv[4];

    sceGsSyncPath(0, 0);
    color[2] = 0x40;
    color[1] = 0x40;
    color[0] = 0x40;
    color[3] = 0x80;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.6248f;
    tex_uv[3] = 0.8748f;
    verts[0].pos_x = 0x6C00;
    verts[0].pos_y = 0x7900;
    verts[0].pos_z = 0x10;
    verts[0].pad = 0;
    verts[1].pos_x = 0x9400;
    verts[1].pos_y = 0x8700;
    verts[1].pos_z = 0xFFFFFF;
    verts[1].pad = 0;
    core_draw_tex_sprite_ctx1(color, verts, 0x8007F40628029180ULL, tex_uv, 0x304B4000U);
}
