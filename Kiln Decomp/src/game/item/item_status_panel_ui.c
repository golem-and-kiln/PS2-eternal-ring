/* Small bitmap font renderer, dual-option label drawer, and player status/attribute UI panels. */
#include "common.h"
#include "eeregs.h"
#include "item/item_status_panel_ui.h"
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

static void item_wait_gif_dma_idle(void) {
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

static void item_draw_status_attrib_values(s32 base_x, s32 pos_y, const s16 *values, s32 scale) {
    char text_buf[0x20];
    s32 col_x;
    s32 i;

    col_x = base_x + 0xE0;
    for (i = 0; i < 7; i++) {
        sprintf(text_buf, sound_fmt_stat_val, values[i]);
        item_draw_small_font_text(col_x, pos_y, text_buf, item_act_b_get_stat_color(values[i]), scale);
        col_x += 0x38;
    }
}

void item_draw_small_font_text(s32 pos_x, s32 pos_y, const char *text, s32 color_idx, s32 scale) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 uv_steps[8];
    const ItemSmallFontColor *palette_entry;
    s32 char_step;
    s32 glyph_idx;
    s32 draw_x;
    s32 row;
    s32 col;
    u8 cur_char;

    memcpy(uv_steps, item_small_font_uv_steps, sizeof(uv_steps));
    char_step = 0x10;
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    palette_entry = &item_small_font_palette[color_idx];
    rgba[0] = (palette_entry->red * scale) / 256;
    rgba[1] = (palette_entry->green * scale) / 256;
    rgba[2] = (palette_entry->blue * scale) / 256;
    rgba[3] = 0x80;
    ring_upload_menu_texture(9, 0, 0);

    while (*text != '\0') {
        cur_char = (u8)*text;
        if (cur_char == ' ') {
            text++;
            pos_x += char_step;
        } else if (cur_char == '~') {
            text++;
            char_step = 0x0D;
        } else {
            glyph_idx = 0;
            if (cur_char != item_small_font_char_map[0]) {
                glyph_idx = 1;
                while (glyph_idx < 0x40 && (u8)*text != item_small_font_char_map[glyph_idx]) {
                    glyph_idx++;
                }
            }
            text++;
            draw_x = pos_x;
            pos_x += char_step;

            row = glyph_idx / 8;
            col = glyph_idx - row * 8;
            tex_uv[0] = uv_steps[col];
            tex_uv[1] = uv_steps[row];
            tex_uv[2] = tex_uv[0] + 0.1249f;
            tex_uv[3] = tex_uv[1] + 0.1249f;
            Texture_SendTexFlush();

            coords[0][0] = (draw_x + 0x6C0) * 16;
            coords[0][1] = (pos_y + 0x790) * 16;
            coords[1][0] = (draw_x + 0x6D0) * 16;
            coords[1][1] = (pos_y + 0x798) * 16;
            item_gfx_draw_sprite_quad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x302B4000U, 1);
        }
    }
    item_wait_gif_dma_idle();
}

void item_draw_dual_option_labels(s32 pos_x, s32 pos_y, s32 shade_a, s32 shade_b) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 shade;
    s32 x_offset;
    s32 i;

    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    ring_upload_menu_texture(5, 0, 0);

    for (i = 0; i < 2; i++) {
        shade = (i != 0) ? shade_b : shade_a;
        rgba[0] = shade;
        rgba[1] = shade;
        rgba[2] = shade;
        rgba[3] = 0x80;

        tex_uv[0] = 0.0f;
        tex_uv[1] = (i == 1) ? 0.0f : 0.5f;
        tex_uv[2] = 1.0f;
        tex_uv[3] = (i == 1) ? 0.499f : 0.999f;

        x_offset = i * 0x60 + 0x6C0;
        coords[0][0] = (pos_x + x_offset) * 16;
        coords[0][1] = (pos_y + 0x790) * 16;
        coords[1][0] = (pos_x + x_offset + 0x40) * 16;
        coords[1][1] = (pos_y + 0x7A0) * 16;
        item_gfx_draw_sprite_quad(rgba, coords, 0x4007880599306640ULL, tex_uv, 0x302B4000U, 1);
        item_wait_gif_dma_idle();
    }
}

void item_draw_status_summary_panel(s32 pos_x, s32 pos_y) {
    char text_buf[0x50];
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 base_y;
    s32 y_level;
    s32 y_hp;
    s32 y_mp;
    s32 y_exp;
    s32 y_next;
    s32 hline_x;
    s32 hp_color;
    s32 mp_color;

    base_y = pos_y + 4;
    y_level = base_y + 9;
    y_hp = base_y + 0x23;
    y_mp = base_y + 0x2D;
    y_exp = base_y + 0x3C;
    y_next = base_y + 0x46;
    hline_x = pos_x + 0x80;

    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;

    item_draw_menu_window(pos_x, base_y, 0x128, 0x34, 0x80);
    sound_w49_i_draw_hline(hline_x, base_y + 0x1F, 0xE4, 0x80);
    sound_w49_i_draw_hline(hline_x, base_y + 0x38, 0xE4, 0x80);
    item_draw_font_text_blend(0x2E, base_y + 5, "Cain Morgan");

    item_draw_small_font_text(0x104, y_level, item_status_label_level_narrow, 2, 0x100);
    sprintf(text_buf, item_status_fmt_level_two, game_work_state.level);
    item_draw_small_font_text(0x154, y_level, text_buf, 0, 0x100);

    item_draw_small_font_text(0xBC, y_hp, item_status_label_hp, 2, 0x100);
    item_draw_small_font_text(0xBC, y_mp, item_status_label_mp, 3, 0x100);
    item_draw_small_font_text(0xBC, y_exp, item_status_label_exp, 4, 0x100);
    item_draw_small_font_text(0xBC, y_next, item_status_label_next, 4, 0x100);

    hp_color = (game_work_state.cur_hp < (game_work_state.max_hp / 6)) ? 5 : 1;
    sprintf(text_buf, sound_fmt_stat_val, game_work_state.cur_hp);
    item_draw_small_font_text(0x114, y_hp, text_buf, hp_color, 0x100);
    sprintf(text_buf, item_status_fmt_max_stat, game_work_state.max_hp);
    item_draw_small_font_text(0x13B, y_hp, text_buf, 1, 0x100);

    mp_color = (game_work_state.cur_mp < (game_work_state.max_mp / 6)) ? 4 : 1;
    sprintf(text_buf, sound_fmt_stat_val, game_work_state.cur_mp);
    item_draw_small_font_text(0x114, y_mp, text_buf, mp_color, 0x100);
    sprintf(text_buf, item_status_fmt_max_stat, game_work_state.max_mp);
    item_draw_small_font_text(0x13B, y_mp, text_buf, 1, 0x100);

    sprintf(text_buf, item_status_fmt_seven_digits, game_work_state.exp);
    item_draw_small_font_text(0x114, y_exp, text_buf, 1, 0x100);
    if (game_work_state.level != 0x63) {
        sprintf(text_buf, item_status_fmt_seven_digits, game_work_state.next_exp);
        item_draw_small_font_text(0x114, y_next, text_buf, 1, 0x100);
    }

    if (game_work_state.status_flag_a != 0) {
        item_act_a_draw_category_label(0, 0xA4, base_y + 0x13);
    }
    if (game_work_state.status_flag_b != 0) {
        item_act_a_draw_category_label(1, 0xDC, base_y + 0x13);
    }
    if (game_work_state.status_flag_c != 0) {
        item_act_a_draw_category_label(2, 0x114, base_y + 0x13);
    }
    if (game_work_state.status_flag_d != 0) {
        item_act_a_draw_category_label(3, 0x14C, base_y + 0x13);
    }

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = 0x80;
    ring_upload_menu_texture(8, 0, 0);

    coords[0][0] = (pos_x + 0x6C4) * 16;
    coords[0][1] = (base_y + 0x7A2) * 16;
    coords[1][0] = (pos_x + 0x744) * 16;
    coords[1][1] = (base_y + 0x7E2) * 16;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    item_gfx_draw_sprite_quad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x302B4000U, 1);
    item_wait_gif_dma_idle();
}

void item_draw_status_detail_panel(s32 pos_x, s32 pos_y) {
    char text_buf[0x90];
    char elem_labels[8][16];
    s32 y_hp;
    s32 y_mp;
    s32 y_level;
    s32 y_basic;
    s32 y_ring;
    s32 y_overall;
    s32 x_hline;
    s32 x_label;
    s32 x_attr;
    s32 x_val;
    s32 x_max;
    s32 x_lvl;
    s32 x_lvl_val;
    s32 hp_color;
    s32 mp_color;
    s32 ring_id;
    s32 spell_id;
    s32 row_y;
    s32 i;
    const ItemStatusRingEntry *ring_entry;
    const ItemStatusSpellEntry *spell_entry;

    memcpy(elem_labels, item_status_elem_labels, sizeof(elem_labels));
    (void)elem_labels;

    x_hline = pos_x + 0x14;
    x_label = pos_x + 0x20;
    x_attr = pos_x + 0x40;
    x_val = pos_x + 0x78;
    x_max = pos_x + 0x9F;
    x_lvl = pos_x + 0x120;
    x_lvl_val = pos_x + 0x178;

    y_level = pos_y + 0x22;
    y_hp = pos_y + 0x2E;
    y_mp = pos_y + 0x37;
    y_basic = pos_y + 0x53;
    y_ring = pos_y + 0x5D;
    y_overall = pos_y + 0xBC;

    item_draw_menu_window(pos_x + 0xC, pos_y + 0x18, 0x220, 0xC, 0x80);
    item_draw_menu_window(pos_x + 0xC, pos_y + 0x45, 0x220, 0x64, 0x80);
    sound_w49_i_draw_hline(x_hline, pos_y + 0x2C, 0x210, 0x80);
    sound_w49_i_draw_hline(x_hline, pos_y + 0x52, 0x24E, 0x40);
    sound_w49_i_draw_hline(x_hline, pos_y + 0x5C, 0x24E, 0x40);
    sound_w49_i_draw_hline(x_hline, pos_y + 0x66, 0x24E, 0x40);
    sound_w49_i_draw_hline(x_hline, pos_y + 0xBA, 0x24E, 0x40);

    item_draw_font_text_blend(x_label, pos_y + 0x1E, "Cain Morgan");
    item_draw_small_font_text(x_lvl, y_level, item_status_label_level, 2, 0x100);
    sprintf(text_buf, item_status_fmt_seven_digits, game_work_state.level);
    item_draw_small_font_text(x_lvl_val, y_level, text_buf, 0, 0x100);

    item_draw_small_font_text(x_label, y_hp, item_status_label_hp, 2, 0x100);
    item_draw_small_font_text(x_label, y_mp, item_status_label_mp, 3, 0x100);

    hp_color = (game_work_state.cur_hp < (game_work_state.max_hp / 6)) ? 5 : 1;
    sprintf(text_buf, sound_fmt_stat_val, game_work_state.cur_hp);
    item_draw_small_font_text(x_val, y_hp, text_buf, hp_color, 0x100);
    sprintf(text_buf, item_status_fmt_max_stat, game_work_state.max_hp);
    item_draw_small_font_text(x_max, y_hp, text_buf, 1, 0x100);

    mp_color = (game_work_state.cur_mp < (game_work_state.max_mp / 6)) ? 4 : 1;
    sprintf(text_buf, sound_fmt_stat_val, game_work_state.cur_mp);
    item_draw_small_font_text(x_val, y_mp, text_buf, mp_color, 0x100);
    sprintf(text_buf, item_status_fmt_max_stat, game_work_state.max_mp);
    item_draw_small_font_text(x_max, y_mp, text_buf, 1, 0x100);

    item_draw_small_font_text(x_lvl, y_hp, item_status_label_exp, 4, 0x100);
    item_draw_small_font_text(x_lvl, y_mp, item_status_label_next, 4, 0x100);
    sprintf(text_buf, item_status_fmt_seven_digits, game_work_state.exp);
    item_draw_small_font_text(x_lvl_val, y_hp, text_buf, 1, 0x100);
    if (game_work_state.level != 0x63) {
        sprintf(text_buf, item_status_fmt_seven_digits, game_work_state.next_exp);
        item_draw_small_font_text(x_lvl_val, y_mp, text_buf, 1, 0x100);
    }

    for (i = 0; i < 7; i++) {
        item_act_b_draw_element_badge(i, pos_x + 0xFC + i * 0x38, pos_y + 0x49);
    }

    item_act_h_draw_text_fmt_b(x_attr, y_basic, "_488Basic Attrib.");
    item_draw_status_attrib_values(pos_x, y_basic, game_work_state.base_attrib, 0xF0);

    ring_id = player_render_work.equipped_ring_id;
    if (ring_id != 0) {
        ring_entry = (const ItemStatusRingEntry *)(ring_info_table + (ring_id << 8));
        item_act_h_draw_text_fmt_b(x_attr, y_ring, ring_entry->name);
        effect_draw_small_badge_tile(pos_x + 0x26, y_ring, 3, 6, 0x80);
        item_draw_status_attrib_values(pos_x, y_ring, ring_entry->attrib, 0xF0);
    } else {
        item_act_h_draw_text_fmt_b(x_attr, y_ring, "NO EQUIP");
    }

    for (i = 0; i < 10; i++) {
        spell_id = equipped_spell_slots[i];
        row_y = pos_y + i * 8 + 0x67;
        if (spell_id == 0) {
            item_act_h_draw_text_fmt_b(x_attr, row_y, "NO EQUIP");
        } else {
            spell_entry = (const ItemStatusSpellEntry *)(spell_entry_table + (spell_id << 8));
            item_draw_status_attrib_values(pos_x, row_y, spell_entry->attrib, 0xF0);
            item_act_h_draw_text_fmt_c(x_attr, row_y, (s32)(s64)spell_entry->name, 0x666);
            effect_draw_small_badge_tile(pos_x + 0x26, row_y, 1, item_get_ring_category(spell_id), 0x80);
        }
    }

    item_act_h_draw_text_fmt_b(x_attr, y_overall, "_885Overall Attrib.");
    item_draw_status_attrib_values(pos_x, y_overall, game_work_state.overall_attrib, 0x100);
}
