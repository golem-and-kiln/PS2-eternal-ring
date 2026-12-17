/* Element icon drawing and no-op stub (0x0016B438 - 0x0016B5E3). */
#include "common.h"
#include "effect/effect_emit_a.h"
#include "eeregs.h"

void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha) {
    s32 coords[2][4];
    s32 color[4];
    f32 tex_uv[4];
    s32 row;
    f32 u_base;
    f32 v_base;

    row = elem_idx / 4;
    v_base = (f32)row * 0.25f;
    u_base = (f32)(elem_idx - (row * 4)) * 0.25f;
    coords[0][3] = 0;
    coords[0][2] = 0;
    coords[1][3] = 0;
    coords[1][2] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    color[3] = alpha;
    color[2] = shade + 0x10;
    color[1] = color[2];
    color[0] = color[2];
    ring_upload_menu_texture(0x29, 0, 0);
    tex_uv[2] = u_base + 0.1874f;
    tex_uv[3] = v_base + 0.1874f;
    coords[0][0] = (pos_x + 0x6C0) * 16;
    coords[0][1] = (pos_y + 0x790) * 16;
    coords[1][0] = (pos_x + 0x6D8) * 16;
    coords[1][1] = (pos_y + 0x79C) * 16;
    tex_uv[0] = u_base;
    tex_uv[1] = v_base;
    item_gfx_draw_sprite_quad(color, coords, 0x40078805DD312640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void effect_emit_a_noop(void) {
    volatile s32 stack_pad[16];
    (void)stack_pad;
}
