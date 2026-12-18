/* Fullscreen backdrop sky, horizon band, and depth-layered fog sprite drawers. */
#include "gfx/backdrop_quad.h"
#include "core/game.h"
#include "gfx/sprite_draw.h"

extern void core_draw_tex_sprite_ctx1(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
extern void core_draw_flat_screen_prim(s32 *color, SpriteVertex *verts, u32 prim);

static f32 backdrop_scroll_x;
static f32 backdrop_scroll_y;
static f32 backdrop_scroll_z;

void Backdrop_DrawSkyQuad(void) {
    s32 color[4];
    SpriteVertex verts[2];
    f32 tex_uv[4];

    color[0] = 0x80;
    color[1] = 0x80;
    color[2] = 0x80;
    color[3] = 0x80;
    tex_uv[0] = 0.01f;
    tex_uv[1] = 0.01f;
    tex_uv[2] = 0.99f;
    tex_uv[3] = 0.99f;
    verts[0].pos_x = 0x6C80;
    verts[0].pos_y = 0x7940;
    verts[0].pos_z = 0x10;
    verts[1].pos_x = 0x7C80;
    verts[1].pos_y = 0x7D40;
    verts[1].pos_z = 0xFFFFFF;
    verts[0].pad = 0;
    verts[1].pad = 0;
    core_draw_tex_sprite_ctx1(color, verts, 0x8007F405E1313840ULL, tex_uv, 0x304B4000U);
}

void Backdrop_DrawHorizonBand(void) {
    s32 base_x;
    s32 band;
    s32 color[4];
    SpriteVertex verts[2];
    f32 tex_uv[4];

    base_x = -(s32)(gfx_stage_cam_angles[0] * 163.0f) + 0x200;
    color[0] = 0x80;
    color[1] = 0x80;
    color[2] = 0x80;
    color[3] = 0x80;
    tex_uv[0] = 0.01f;
    tex_uv[1] = 0.01f;
    tex_uv[2] = 0.98f;
    tex_uv[3] = 0.98f;
    for (band = 0; band < 3; band++) {
        s32 next_x;

        next_x = base_x + 0x400;
        verts[0].pos_x = base_x << 4;
        verts[0].pos_y = 0x7900;
        verts[0].pos_z = 0x10;
        verts[0].pad = 0;
        verts[1].pos_x = next_x << 4;
        verts[1].pos_y = 0x8100;
        verts[1].pos_z = 0x10;
        verts[1].pad = 0;
        core_draw_tex_sprite_ctx1(color, verts, 0x8007680629341A40ULL, tex_uv, 0x304B4000U);
        base_x = next_x;
    }
}

void Backdrop_DrawDepthFogLayers(void) {
    s32 color[4];
    SpriteVertex verts[2];
    s32 layer;

    backdrop_scroll_x -= player_render_work.fog_scroll_delta[0];
    backdrop_scroll_y += player_render_work.fog_scroll_delta[1];
    backdrop_scroll_z += player_render_work.fog_scroll_delta[2];
    (void)backdrop_scroll_x;
    (void)backdrop_scroll_y;
    (void)backdrop_scroll_z;
    color[0] = 0x80;
    color[1] = 0x80;
    color[2] = 0x80;
    color[3] = 8;
    layer = 0;
    do {
        s32 depth;

        layer++;
        depth = (layer * layer * 3) << 4;
        depth += 0x7FFF;
        verts[0].pos_x = 0x6C00;
        verts[0].pos_y = 0x7600;
        verts[0].pos_z = depth;
        verts[0].pad = 0;
        verts[1].pos_x = 0x9400;
        verts[1].pos_y = 0x8A00;
        verts[1].pos_z = depth;
        verts[1].pad = 0;
        core_draw_flat_screen_prim(color, verts, 0x21234000U);
    } while (layer < 0x20);
}
