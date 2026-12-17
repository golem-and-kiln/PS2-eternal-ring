/* 3D positional sound effect triggers and status menu clock/element panel rendering. */
#include "common.h"
#include "eeregs.h"
#include "sound/sound_se_status_ui.h"
#include <math.h>
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#include <string.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

static s32 sound_submit_se_3d_at(s8 state, s8 flags, s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y,
                                 f32 pos_z, f32 range) {
    se_voice_scratch_ptr->state = state;
    se_voice_scratch_ptr->sound_id = sound_id;
    se_voice_scratch_ptr->se_id = se_id;
    se_voice_scratch_ptr->program = (program != 0) ? program : 0x3C;
    se_voice_scratch_ptr->flags = flags;
    se_voice_scratch_ptr->range = range;
    se_voice_scratch_ptr->local_pos[0] = pos_x;
    se_voice_scratch_ptr->local_pos[1] = pos_y;
    se_voice_scratch_ptr->local_pos[2] = pos_z;
    se_voice_scratch_ptr->pos = NULL;
    return item_play_se_voice();
}

static void sound_wait_gif_dma(void) {
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

static void sound_set_quad_rect(s32 (*coords)[4], s32 left, s32 top, s32 right, s32 bottom) {
    coords[0][0] = left * 16;
    coords[0][1] = bottom * 16;
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][0] = left * 16;
    coords[1][1] = top * 16;
    coords[1][2] = 0;
    coords[1][3] = 0;
    coords[2][0] = right * 16;
    coords[2][1] = bottom * 16;
    coords[2][2] = 0;
    coords[2][3] = 0;
    coords[3][0] = right * 16;
    coords[3][1] = top * 16;
    coords[3][2] = 0;
    coords[3][3] = 0;
}

static s32 sound_clock_pulse_shade(s32 frame_offset) {
    s32 phase;

    phase = (ring_menu_work.frame_count + frame_offset) % 64;
    if (phase >= 32) {
        phase = 64 - phase;
    }
    return phase + 0x60;
}

static void sound_fill_rgba(s32 *rgba, s32 red, s32 green, s32 blue, s32 alpha) {
    rgba[0] = red;
    rgba[1] = green;
    rgba[2] = blue;
    rgba[3] = alpha;
}

s32 sound_play_se_3d_at(s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y, f32 pos_z, f32 range) {
    return sound_submit_se_3d_at(1, 0, se_id, sound_id, program, pos_x, pos_y, pos_z, range);
}

s32 sound_play_se_3d_loop_at(s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y, f32 pos_z, f32 range) {
    return sound_submit_se_3d_at(2, 1, se_id, sound_id, program, pos_x, pos_y, pos_z, range);
}

void sound_draw_menu_vline(s32 pos_x, s32 pos_y, s32 height) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    sound_fill_rgba(rgba, 0x80, 0x80, 0x80, 0x80);
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    ring_upload_menu_texture(0x16, 0, 0);
    tex_uv[0] = 0.08f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.16f;
    tex_uv[3] = 0.999f;
    coords[0][0] = (pos_x + 0x6C0) * 16;
    coords[0][1] = (pos_y + 0x790) * 16;
    coords[1][0] = (pos_x + 0x6C3) * 16;
    coords[1][1] = (pos_y + height + 0x790) * 16;
    item_gfx_draw_sprite_quad(rgba, coords, 0x4007880555306640ULL, tex_uv, 0x302B4000, 1);
    sound_wait_gif_dma();
}

void sound_draw_clock_header(s32 pos_x, s32 pos_y) {
    static const f32 corner_angles[4] = {
        5.497787f,
        3.926990509033203f,
        0.7853981f,
        2.356194496154785f,
    };
    s32 dial_x[4];
    s32 dial_y[4];
    s32 coords[4][4];
    s32 rgba[4];
    s32 rgba_a[4];
    s32 rgba_b[4];
    f32 tex_uv[4];
    char day_buf[0x40];
    const char *stage_name;
    const char *day_fmt;
    f32 hour_angle;
    f32 angle;
    u32 hour;
    s32 center_x;
    s32 center_y;
    s32 time_icon;
    s32 shade_a;
    s32 shade_b;
    s32 day;
    s32 i;

    center_x = pos_x + 0x6F8;
    center_y = pos_y + 0x7C8;
    hour = (game_clock_state[0] >> 24) & 0xFF;
    hour_angle = ((f32)hour * 6.283185f) / 24.0f;
    for (i = 0; i < 4; i++) {
        angle = corner_angles[i] - hour_angle;
        dial_x[i] = (s32)(sinf(angle) * 62.22539520263672f);
        dial_y[i] = (s32)(cosf(angle) * 31.11269760131836f);
    }

    item_draw_menu_window(pos_x, pos_y, 0xA0, 0x34, 0x80);
    sound_w49_i_draw_hline(pos_x + 6, pos_y + 0x1F, 0xD8, 0x80);
    stage_name = sound_stage_name_table[current_stage_id];
    item_draw_font_text_blend((pos_x + 0x70) - ((s32)strlen(stage_name) * 6), pos_y + 0x12, stage_name);

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    sound_fill_rgba(rgba, 0x80, 0x80, 0x80, 0x80);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.999f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.001f;
    ring_upload_menu_texture(0x18, 0, 0);
    sound_set_quad_rect(coords, pos_x + 0x6CC, pos_y + 0x7B2, pos_x + 0x724, pos_y + 0x7DE);
    effect_draw_textured_quad_uniform(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
    sound_wait_gif_dma();

    ring_upload_menu_texture(0x19, 0, 0);
    for (i = 0; i < 4; i++) {
        coords[i][0] = (center_x + dial_x[i]) * 16;
        coords[i][1] = (center_y + dial_y[i]) * 16;
        coords[i][2] = 0;
        coords[i][3] = 0;
    }
    effect_draw_textured_quad_uniform(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
    sound_wait_gif_dma();

    sound_fill_rgba(rgba, 0x60, 0x60, 0x60, 0x80);
    ring_upload_menu_texture(0x1A, 0, 0);
    sound_set_quad_rect(coords, center_x - 0x2C, center_y - 0x16, center_x + 0x2C, center_y + 0x16);
    effect_draw_textured_quad_uniform(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
    sound_wait_gif_dma();

    if (hour >= 18 && hour <= 21) {
        time_icon = 1;
    } else if (hour >= 14 && hour <= 17) {
        time_icon = 0;
    } else if (hour >= 10 && hour <= 13) {
        time_icon = 4;
    } else if (hour >= 6 && hour <= 9) {
        time_icon = 2;
    } else if (hour >= 2 && hour <= 5) {
        time_icon = 3;
    } else {
        time_icon = 5;
    }
    ring_upload_menu_texture(time_icon + 0x1B, 0, 0);

    shade_a = sound_clock_pulse_shade(0);
    shade_b = sound_clock_pulse_shade(0x20);
    sound_fill_rgba(rgba_a, shade_a, shade_a, shade_a, 0x80);
    sound_fill_rgba(rgba_b, shade_b, shade_b, shade_b, 0x80);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.749f;
    tex_uv[3] = 0.749f;
    sound_set_quad_rect(coords, pos_x + 0x72C, pos_y + 0x7C8, pos_x + 0x78C, pos_y + 0x7D4);
    effect_draw_textured_quad_shaded(rgba_a, rgba_b, rgba_b, rgba_a, coords, 0x400788055D30A640ULL, tex_uv, 0x200000);
    sound_wait_gif_dma();

    day = (s16)(game_clock_state[3] & 0xFFFF) + 1;
    if (day >= 1000) {
        day = 999;
    }
    if (day >= 10 && (day / 10) % 10 == 1) {
        day_fmt = "%3dth day";
    } else {
        switch (day % 10) {
            case 1:
                day_fmt = "%3dst day";
                break;
            case 2:
                day_fmt = "%3dnd day";
                break;
            case 3:
                day_fmt = "%3drd day";
                break;
            default:
                day_fmt = "%3dth day";
                break;
        }
    }
    sprintf(day_buf, day_fmt, day);
    item_act_h_draw_text_fmt_b(pos_x + 0x74, pos_y + 0x2E, day_buf);
}

void sound_draw_element_stats(s32 pos_x, s32 pos_y, s32 width, s32 show_preview) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    char text_buf[0x10];
    s32 icon_id;
    s32 row_tex_y;
    s32 row_y;
    s32 base_val;
    s32 preview_val;
    s32 i;

    item_draw_menu_window(pos_x, pos_y, width, 0x3C, 0x80);
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    sound_fill_rgba(rgba, 0x80, 0x80, 0x80, 0x80);
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;

    for (i = 0; i < 7; i++) {
        icon_id = i;
        if (i == 1) {
            icon_id = 3;
        } else if (i == 3) {
            icon_id = 1;
        }
        ring_upload_menu_texture(icon_id + 0xB, 0, 0);

        row_tex_y = pos_y + (i * 0xB) + 0x798;
        coords[0][0] = (pos_x + 0x6D4) * 16;
        coords[0][1] = row_tex_y * 16;
        coords[1][0] = (pos_x + 0x6E4) * 16;
        coords[1][1] = (row_tex_y + 8) * 16;
        item_gfx_draw_sprite_quad(rgba, coords, 0x4007880511306640ULL, tex_uv, 0x302B4000, 1);
        sound_wait_gif_dma();

        sprintf(text_buf, sound_fmt_stat_label, sound_element_stat_names[i]);
        row_y = pos_y + (i * 0xB) + 8;
        item_draw_small_font_text(pos_x + 0x2A, row_y, text_buf, 0, 0x100);

        base_val = sound_player_base_stats.resist_table[i];
        sprintf(text_buf, sound_fmt_stat_val, base_val);
        item_draw_small_font_text(pos_x + 0x7C, row_y, text_buf, 1, 0x100);

        if (show_preview == 1) {
            preview_val = ring_menu_buffer->preview_stats[i];
            if (base_val < preview_val) {
                item_draw_small_font_text(pos_x + 0xAB, row_y, sound_stat_arrow_glyph, 0, 0x100);
                sprintf(text_buf, sound_fmt_stat_val, preview_val);
                item_draw_small_font_text(pos_x + 0xC0, row_y, text_buf, 5, 0x100);
            }
            if (preview_val < base_val) {
                item_draw_small_font_text(pos_x + 0xAB, row_y, sound_stat_arrow_glyph, 0, 0x100);
                sprintf(text_buf, sound_fmt_stat_val, preview_val);
                item_draw_small_font_text(pos_x + 0xC0, row_y, text_buf, 6, 0x100);
            }
        }
    }
}
