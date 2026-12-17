/* Config menu cursor, toggle badge, menu loop, and scratchpad GIF primitive helpers. */
#include "common.h"
#include "effect/effect_config_menu_and_prim.h"
#include "eeregs.h"
#include <math.h>
#include <stdint.h>
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#endif
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

static void effect_wait_gif_dma_idle(void) {
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

static void effect_begin_spr_flat_packet(EffectMenuSprWork *spr_work, u32 nloop, u32 tag_hi) {
    u8 *pkt_base = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
    u8 *pkt_cursor;

    spr_work->prim_tag.word0 = nloop | 0x8000U;
    spr_work->pkt_cursor = (u32)(uintptr_t)pkt_base;
    spr_work->prim_tag.word1 = tag_hi;
    spr_work->prim_tag.word2 = 0x41U;
    spr_work->prim_tag.word3 = 0U;

    pkt_cursor = (u8 *)(uintptr_t)spr_work->pkt_cursor;
    *(EffectMenuSprGifTag *)pkt_cursor = spr_work->prim_tag;
    pkt_cursor += sizeof(EffectMenuSprGifTag);
    spr_work->pkt_cursor = (u32)(uintptr_t)pkt_cursor;
}

static void effect_flush_spr_packet(EffectMenuSprWork *spr_work) {
    u32 buf_start = spr_dma_buffers[display_context_state];
    s32 qwc = (s32)(spr_work->pkt_cursor - buf_start) >> 4;

    if (qwc != 0) {
        GifDma_SendSprChain(buf_start, (u32)qwc);
        display_context_state = (display_context_state == 0);
    }
}

void effect_draw_menu_toggle_badge(s32 active_row, s32 pos_x, s32 pos_y, s32 shade) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    rgba[0] = shade;
    rgba[1] = shade;
    rgba[2] = shade;
    rgba[3] = 0x80;
    ring_upload_menu_texture(0x34, 0, 0);

    tex_uv[0] = 0.001f;
    tex_uv[1] = (active_row != 0) ? 0.5f : 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = (active_row != 0) ? 0.999f : 0.499f;

    coords[0][0] = (pos_x + 0x6C0) * 16;
    coords[0][1] = (pos_y + 0x78C) * 16;
    coords[1][0] = (pos_x + 0x700) * 16;
    coords[1][1] = (pos_y + 0x79C) * 16;

    item_gfx_draw_sprite_quad(rgba, coords, 0x400788059930A640ULL, tex_uv, 0x302B4000U, 1);
    effect_wait_gif_dma_idle();
}

void effect_draw_menu_cursor(s32 pos_x, s32 pos_y, s32 use_depth) {
    static const f32 corner_angles[4] = {
        5.497787f,
        3.926990509033203f,
        0.7853981f,
        2.356194496154785f,
    };
    s32 sprite_coords[2][4];
    s32 quad_coords[4][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 offset_x[4];
    s32 offset_y[4];
    f32 spin_angle;
    s32 depth_z;
    s32 center_x;
    s32 center_y;
    s32 pulse_step;
    s32 shade;
    s32 i;

    spin_angle = (f32)(effect_cursor_spin_frame % 8) * 6.283185f * 0.125f;
    for (i = 0; i < 4; i++) {
        f32 corner_angle = corner_angles[i] - spin_angle;

        offset_x[i] = (s32)(sinf(corner_angle) * 22.627416610717773f);
        offset_y[i] = (s32)(cosf(corner_angle) * 11.313708305358887f);
    }
    effect_cursor_spin_frame += 1;

    depth_z = (use_depth == 1) ? 0x0124F800 : 0;
    for (i = 0; i < 4; i++) {
        quad_coords[i][2] = depth_z;
        quad_coords[i][3] = 0;
    }
    for (i = 0; i < 2; i++) {
        sprite_coords[i][2] = depth_z;
        sprite_coords[i][3] = 0;
    }

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = 0x80;
    ring_upload_menu_texture(0x31, 0, 0);

    center_x = pos_x + 0x6D8;
    center_y = pos_y + 0x7A4;
    for (i = 0; i < 4; i++) {
        quad_coords[i][0] = (center_x + offset_x[i]) * 16;
        quad_coords[i][1] = (center_y + offset_y[i]) * 16;
    }
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;

    effect_draw_textured_quad_uniform(rgba, quad_coords, 0x4007880555306640ULL, tex_uv, 0x00200000U);
    effect_wait_gif_dma_idle();

    pulse_step = effect_cursor_spin_frame % 32;
    if (pulse_step >= 16) {
        pulse_step = 32 - pulse_step;
    }
    rgba[3] = (pulse_step * 4) + 0x40;

    shade = ((ring_menu_work.frame_count % 2) * 0x30) + 0x70;
    rgba[0] = shade;
    rgba[1] = shade;
    rgba[2] = shade;
    ring_upload_menu_texture(0x33, 0, 0);

    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.5f;
    sprite_coords[0][0] = (pos_x + 0x6B0) * 16;
    sprite_coords[0][1] = (pos_y + 0x7AC) * 16;
    sprite_coords[1][0] = (pos_x + 0x6FC) * 16;
    sprite_coords[1][1] = (pos_y + 0x7BC) * 16;

    item_gfx_draw_sprite_quad(rgba, sprite_coords, 0x4007880599306640ULL, tex_uv, 0x306B4000U, 1);
    effect_wait_gif_dma_idle();
}

void effect_open_config_menu(s32 menu_id, s32 initial_selected) {
    EffectEmitAConfigMenu *menu = &effect_config_menus[menu_id];
    s32 i;

    menu->timer = 0;
    menu->state = 1;
    menu->selected = initial_selected;

    for (i = 0; i < 8; i++) {
        menu->sfx_ids[i] = 1;
        menu->cur_x[i] = menu->start_x;
        menu->cur_y[i] = menu->start_y;
    }

    item_act_a_set_cursor_target(menu->target_x - 0x10, menu->target_y + (menu->selected * 0x10),
                                 menu->open_frames);
}

s32 effect_update_config_menu(s32 menu_id, s32 mode) {
    EffectEmitAConfigMenu *menu = &effect_config_menus[menu_id];
    EffectMenuInterp interp;
    char label_buf[0x50];
    s32 half_open;
    s32 alt_style;
    s32 pulse_step;
    s32 highlight_alpha;
    s32 i;

    half_open = (s32)menu->open_frames / 2;
    if (menu->state == 0) {
        return 0;
    }

    alt_style = (menu->flags >> 1) & 1;
    pulse_step = ring_menu_work.frame_count % 32;
    if (pulse_step >= 16) {
        pulse_step = 32 - pulse_step;
    }
    highlight_alpha = (mode == -1) ? 0x90 : ((pulse_step * 3) + 0x78);

    for (i = 0; i < (s32)menu->item_count; i++) {
        s32 timer = menu->timer;

        if (timer <= half_open) {
            interp.start_x = menu->start_x;
            interp.start_y = menu->start_y;
            interp.end_x = menu->target_x;
            interp.end_y = menu->target_y;
            interp.step = timer;
            interp.duration = half_open;
            item_act_g_interp_point(&interp);
            item_draw_menu_bar((s16)interp.cur_x, (s16)interp.cur_y, 0x30, menu->width, alt_style);
            menu->cur_x[i] = (s16)interp.cur_x;
            menu->cur_y[i] = (s16)interp.cur_y;
        } else if (timer <= (s32)menu->open_frames) {
            interp.start_x = menu->target_x;
            interp.start_y = menu->target_y;
            interp.end_x = menu->target_x;
            interp.end_y = menu->target_y + (i * 0x10);
            interp.step = timer - half_open;
            interp.duration = half_open;
            item_act_g_interp_point(&interp);
            item_draw_menu_bar((s16)interp.cur_x, (s16)interp.cur_y, 0x30, menu->width, alt_style);
            sprintf(label_buf, "_333%s", (const char *)menu->labels[i]);
            item_draw_font_text_blend(interp.cur_x + 0x1C, interp.cur_y + 2, label_buf);
            menu->cur_x[i] = (s16)interp.cur_x;
            menu->cur_y[i] = (s16)interp.cur_y;
        } else {
            s16 cur_x;
            s16 cur_y;
            s32 bar_alpha;

            if (i == menu->selected) {
                cur_x = menu->target_x;
            } else {
                cur_x = menu->cur_x[i];
                if (cur_x < (menu->target_x + 8)) {
                    cur_x += 1;
                }
            }
            cur_y = (s16)(menu->target_y + (i * 0x10));
            menu->cur_x[i] = cur_x;
            menu->cur_y[i] = cur_y;

            bar_alpha = (i == menu->selected) ? highlight_alpha : 0x30;
            item_draw_menu_bar(cur_x, cur_y, bar_alpha, menu->width, alt_style);
            if (bar_alpha == highlight_alpha) {
                sprintf(label_buf, "%s", (const char *)menu->labels[i]);
            } else {
                sprintf(label_buf, "_333%s", (const char *)menu->labels[i]);
            }
            item_draw_font_text_blend(menu->cur_x[i] + 0x1C, menu->cur_y[i] + 2, label_buf);
        }
    }

    switch (menu->state) {
    case 1:
        menu->timer += 1;
        if (menu->timer > (s32)menu->open_frames) {
            menu->state = 2;
        }
        return menu->state;
    case 2:
        if (menu->close_req != 0) {
            menu->state = 9;
            menu->timer = menu->open_frames;
            menu->close_req = 0;
            return 8;
        }
        if (mode == -1) {
            return 2;
        }
        if ((menu->flags & 1) != 0) {
            ring_menu_work.pending_slot = (s16)menu_id;
        }
        if (ring_menu_work.input_locked != 0) {
            return 2;
        }
        if ((pad_buttons_held.raw & PAD_CIRCLE) != 0 && (pad_buttons_pressed & PAD_CIRCLE) != 0) {
            item_act_g_play_cancel_sfx(2);
            menu->state = 9;
            menu->timer = menu->open_frames;
            return 8;
        }
        if ((pad_buttons_held.raw & PAD_CROSS) != 0 && (pad_buttons_pressed & PAD_CROSS) != 0) {
            item_act_g_play_cancel_sfx(menu->sfx_ids[menu->selected]);
            return menu->selected + 0x100;
        }
        switch (item_poll_menu_repeat_input(0xA)) {
        case PAD_UP:
            item_act_g_play_cancel_sfx(3);
            if (menu->selected == 0) {
                menu->selected = menu->item_count;
            }
            menu->selected -= 1;
            item_act_a_set_cursor_target(menu->target_x - 0x10, menu->cur_y[menu->selected], 8);
            return menu->selected + 0x200;
        case PAD_DOWN:
            item_act_g_play_cancel_sfx(3);
            menu->selected = (menu->selected == (menu->item_count - 1)) ? 0 : (menu->selected + 1);
            item_act_a_set_cursor_target(menu->target_x - 0x10, menu->cur_y[menu->selected], 8);
            return menu->selected + 0x200;
        default:
            return menu->state;
        }
    case 9:
        menu->timer -= 1;
        if (menu->timer < 0) {
            menu->state = 0;
        }
        return menu->state;
    default:
        return menu->state;
    }
}

void effect_draw_shaded_tri_prim(s32 (*rgba)[4], s32 (*coords)[4], u32 tag_hi) {
    EffectMenuSprWork *spr_work = EFFECT_MENU_SPR_WORK;
    s32 i;

    effect_begin_spr_flat_packet(spr_work, 3U, tag_hi);

    for (i = 0; i < 3; i++) {
        EffectMenuFlatVertex *vert = (EffectMenuFlatVertex *)(uintptr_t)spr_work->pkt_cursor;
        s32 comp;

        spr_work->pkt_cursor += (u32)sizeof(EffectMenuFlatVertex);
        for (comp = 0; comp < 4; comp++) {
            vert->rgba[comp] = rgba[i][comp];
            vert->xyz[comp] = coords[i][comp];
        }
    }

    effect_flush_spr_packet(spr_work);
}

void effect_draw_translucent_rect(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    EffectMenuSprWork *spr_work = EFFECT_MENU_SPR_WORK;
    s32 rgba[4];
    s32 coords[2][4];
    s32 i;

    gfx_set_gs_alpha(2, 0, 0, 1, 0, 0);

    rgba[0] = 0x40;
    rgba[1] = 0x40;
    rgba[2] = 0x40;
    rgba[3] = alpha;

    coords[0][0] = (pos_x + 0x6C0) * 16;
    coords[0][1] = (pos_y + 0x790) * 16;
    coords[0][2] = 0x00124F7F;
    coords[0][3] = 0;
    coords[1][0] = (pos_x + width + 0x6C0) * 16;
    coords[1][1] = (pos_y + height + 0x790) * 16;
    coords[1][2] = 0x00124F7F;
    coords[1][3] = 0;

    effect_begin_spr_flat_packet(spr_work, 2U, 0x20234000U);

    for (i = 0; i < 2; i++) {
        EffectMenuFlatVertex *vert = (EffectMenuFlatVertex *)(uintptr_t)spr_work->pkt_cursor;
        s32 comp;

        spr_work->pkt_cursor += (u32)sizeof(EffectMenuFlatVertex);
        for (comp = 0; comp < 4; comp++) {
            vert->rgba[comp] = rgba[comp];
            vert->xyz[comp] = coords[i][comp];
        }
    }

    effect_flush_spr_packet(spr_work);
    effect_wait_gif_dma_idle();
}
