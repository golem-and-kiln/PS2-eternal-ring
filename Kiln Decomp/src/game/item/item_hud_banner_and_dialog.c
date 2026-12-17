/* Scripted dialog text renderer, quick-item/spell bar HUD, and banner message queue. */
#include "common.h"
#include "eeregs.h"
#include "item/item_hud_banner_and_dialog.h"
#include <stdint.h>
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <string.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

#define ITEM_HUD_DIALOG_FONT_PRIM_KANJI 0x4007FF8555307B20ULL
#define ITEM_HUD_DIALOG_FONT_PRIM_ASCII 0x4007FF8551307B20ULL
#define ITEM_HUD_DIALOG_FONT_TEX0_HI    0x306B4000U
#define ITEM_HUD_DIALOG_FONT_DEPTH_Z    0x0124F800
#define ITEM_HUD_DIALOG_PROMPT_PRIM     0x4007F9059D30BA00ULL
#define ITEM_HUD_DIALOG_PROMPT_DEPTH_Z  0x0124F830
#define ITEM_HUD_QUICK_BAR_PANEL_PRIM   0x4007F805DD30B940ULL
#define ITEM_HUD_QUICK_BAR_PANEL_TEX0   0x302B4000U
#define ITEM_HUD_QUICK_BAR_PANEL_DEPTH  0x0124F7F0
#define ITEM_HUD_QUICK_BAR_ICON_PRIM    0x4007FE8555307B00ULL
#define ITEM_HUD_QUICK_BAR_ICON_TEX0    0x306B4000U
#define ITEM_HUD_QUICK_BAR_ICON_DEPTH   0x0124F870
#define ITEM_HUD_BANNER_SLOT_COUNT      0x20

static void item_hud_wait_gif_dma_idle(void) {
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

static s32 item_map_dialog_ascii_glyph(u8 glyph_char) {
    if ((u32)(glyph_char - '0') < 10U) {
        return (s32)(glyph_char - 0x30U);
    }
    if ((u32)(glyph_char - 'A') < 26U) {
        return (s32)(glyph_char - 0x37U);
    }
    if ((u32)(glyph_char - 'a') < 26U) {
        return (s32)(glyph_char - 0x3DU);
    }

    switch (glyph_char) {
    case '.':
        return 0x3E;
    case ',':
        return 0x3F;
    case '(':
        return 0x40;
    case ')':
        return 0x41;
    case '!':
        return 0x42;
    case '?':
        return 0x43;
    case '\'':
        return 0x44;
    case '"':
    case '^':
        return 0x45;
    case '-':
        return 0x46;
    case ':':
        return 0x47;
    case '&':
        return 0x48;
    case '%':
        return 0x49;
    case '[':
        return 0x4A;
    case ']':
        return 0x4B;
    case '/':
        return 0x4C;
    default:
        return -1;
    }
}

static void item_draw_dialog_glyph_quad(s32 *rgba, s32 (*coords)[4], s32 x0, s32 y0, s32 x1, s32 y1, u64 prim,
                                        f32 *tex_uv) {
    coords[0][0] = x0 * 16;
    coords[0][1] = y0 * 16;
    coords[0][2] = ITEM_HUD_DIALOG_FONT_DEPTH_Z;
    coords[1][0] = x1 * 16;
    coords[1][1] = y1 * 16;
    coords[1][2] = ITEM_HUD_DIALOG_FONT_DEPTH_Z;
    item_gfx_draw_sprite_quad(rgba, coords, prim, tex_uv, ITEM_HUD_DIALOG_FONT_TEX0_HI, 1);
}

void item_draw_dialog_script_text(s32 flags) {
    s32 shadow_rgba[4] = { 0x40, 0x40, 0x40, 0x80 };
    s32 coords[2][4];
    f32 tex_uv[4];
    u32 masked_flags = (u32)flags & 0xFFFFU;
    s32 fade_mode = (masked_flags & 0x100U) != 0U;
    s32 token_count;
    s32 pos_x;
    s32 pos_y;
    s32 prev_clut_mode;
    s32 i;

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.75f;
    tex_uv[3] = 0.75f;
    coords[0][3] = 0;
    coords[1][3] = 0;

    item_font_text_rgba[0] = 0x80;
    item_font_text_rgba[1] = 0x80;
    item_font_text_rgba[2] = 0x80;
    item_font_text_rgba[3] = fade_mode ? (s32)script_external_state.alpha : 0x80;
    shadow_rgba[3] = fade_mode ? (s32)script_external_state.alpha : 0x80;

    token_count = fade_mode ? script_external_state.count : (s32)script_external_state.revealed_chars;
    pos_x = 0x7C;
    pos_y = 0x9F;
    prev_clut_mode = 0xFF;

    for (i = 0; i < token_count; i++) {
        u32 token = script_external_state.tokens[i];
        u32 opcode = token >> 16;
        u32 operand = token & 0xFFFFU;

        switch (opcode) {
        case 0:
            if ((operand & 0xFF00U) != 0U) {
                s32 glyph_row = (s32)((operand & 0xFF00U) >> 8) - 1;
                s32 glyph_col = (s32)(operand & 0xFFU) - 1;
                s32 glyph_idx = glyph_row * 42 + glyph_col;
                s32 upload_flags = (prev_clut_mode != 0x10) ? 0x11 : 0x10;

                item_act_h_upload_glyph_tex(item_font_glyph_buf + (glyph_idx * 0x240 + 0x800), item_font_glyph_buf,
                                            upload_flags);
                Texture_SendTexFlush();

                if (fade_mode) {
                    gfx_set_gs_alpha(2, 0, 0, 1, 0, 1);
                    item_draw_dialog_glyph_quad(shadow_rgba, coords, pos_x + 0x6C2, pos_y + 0x791, pos_x + 0x6DA,
                                                pos_y + 0x79D, ITEM_HUD_DIALOG_FONT_PRIM_KANJI, tex_uv);
                    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
                }

                item_draw_dialog_glyph_quad(item_font_text_rgba, coords, pos_x + 0x6C0, pos_y + 0x790, pos_x + 0x6D8,
                                            pos_y + 0x79C, ITEM_HUD_DIALOG_FONT_PRIM_KANJI, tex_uv);
                item_hud_wait_gif_dma_idle();
                pos_x += 0x18;
                prev_clut_mode = 0x10;
            } else {
                u8 glyph_char = (u8)(operand & 0xFFU);

                if (glyph_char == ' ') {
                    pos_x += 0xC;
                } else {
                    s32 glyph_idx = item_map_dialog_ascii_glyph(glyph_char);

                    if (glyph_idx >= 0) {
                        s32 upload_flags = (prev_clut_mode != 0x20) ? 0x21 : 0x20;

                        item_act_h_upload_glyph_tex(item_font_glyph_buf + (glyph_idx * 0x180 + 0xB1B00),
                                                    item_font_glyph_buf + 0x400, upload_flags);
                        Texture_SendTexFlush();
                        item_draw_dialog_glyph_quad(item_font_text_rgba, coords, pos_x + 0x6C0, pos_y + 0x790,
                                                    pos_x + 0x6CC, pos_y + 0x79C, ITEM_HUD_DIALOG_FONT_PRIM_ASCII,
                                                    tex_uv);
                        pos_x += 0xC;
                        prev_clut_mode = 0x20;
                    }
                }
            }
            break;

        case 1:
            item_font_text_rgba[0] = (s32)((operand & 0xF00U) >> 5);
            item_font_text_rgba[1] = (s32)((operand & 0xF0U) >> 1);
            item_font_text_rgba[2] = (s32)((operand & 0xFU) << 3);
            break;

        case 2:
            item_font_text_rgba[0] = 0x60;
            item_font_text_rgba[1] = 0x60;
            item_font_text_rgba[2] = 0x60;
            break;

        case 4:
            pos_x = 0x7C;
            pos_y += 0xC;
            break;

        case 6:
            pos_x = ((0x180 - ((s32)operand * 0xC)) >> 1) + 0x7C;
            break;

        case 3:
        case 5:
        default:
            break;
        }
    }

    if (script_external_state.count == (s32)script_external_state.revealed_chars && script_external_state.state == 1 &&
        (masked_flags & 0x10U) == 0U) {
        s32 prompt_rgba[4];
        s32 prompt_coords[2][4];
        f32 prompt_uv[4];
        u32 pulse = game_frame_counter & 0x3FU;
        s32 wave = (pulse < 0x20U) ? (s32)pulse : (s32)(0x40U - pulse);

        gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

        prompt_rgba[0] = wave + 0x30;
        prompt_rgba[1] = wave + 0x50;
        prompt_rgba[2] = wave + 0x60;
        prompt_rgba[3] = 0x80;

        prompt_uv[0] = 0.75f;
        prompt_uv[1] = 0.5f;
        prompt_uv[2] = 0.999f;
        prompt_uv[3] = 0.999f;

        prompt_coords[0][0] = 0x8C00;
        prompt_coords[0][1] = 0x8500;
        prompt_coords[0][2] = ITEM_HUD_DIALOG_PROMPT_DEPTH_Z;
        prompt_coords[0][3] = 0;
        prompt_coords[1][0] = 0x8E00;
        prompt_coords[1][1] = 0x8600;
        prompt_coords[1][2] = ITEM_HUD_DIALOG_PROMPT_DEPTH_Z;
        prompt_coords[1][3] = 0;

        item_gfx_draw_sprite_quad(prompt_rgba, prompt_coords, ITEM_HUD_DIALOG_PROMPT_PRIM, prompt_uv,
                                  ITEM_HUD_QUICK_BAR_PANEL_TEX0, 1);
    }

    item_hud_wait_gif_dma_idle();
}

void item_hud_open_quick_item_bar(void) {
    item_quick_bar_state.timer = (item_quick_bar_state.timer != 0) ? 0xA4 : 0xB4;
    if (item_quick_bar_state.slot != (s32)game_work_state.active_spell_slot) {
        game_work_state.spell_charge_gauge = 0;
    }
    item_quick_bar_state.slot = (s32)game_work_state.active_spell_slot;
}

void item_hud_draw_quick_item_bar(void) {
    static const s32 strip_x[4] = { 0x8640, 0x87C0, 0x91C0, 0x9280 };
    static const f32 strip_uv[3][4] = {
        { 0.01f, 0.0f, 0.499f, 0.999f },
        { 0.5f, 0.001f, 0.749f, 0.999f },
        { 0.75f, 0.001f, 0.999f, 1.0f },
    };
    s32 rgba[4];
    s32 coords[2][4];
    f32 tex_uv[4];
    s32 timer;
    s32 bar_alpha;
    u8 spell_id;
    u32 pulse;
    s32 highlight_rgb;
    s32 i;

    if (game_work_state.stream_lock_flags == 0U && game_work_state.spell_bar_trigger == 1) {
        item_quick_bar_state.timer = 0xA0;
    }

    timer = item_quick_bar_state.timer;
    if (timer == 0) {
        return;
    }

    if (timer >= 0xA5) {
        bar_alpha = (0xB4 - timer) * 8;
    } else if (timer <= 0x10) {
        bar_alpha = timer * 8;
    } else {
        bar_alpha = 0x80;
    }

    spell_id = game_work_state.equipped_spells[item_quick_bar_state.slot];
    if (spell_id != 0U) {
        char *spell_name = spell_entry_table[spell_id].name;
        s32 name_len = (s32)strlen(spell_name);
        s32 text_x = ((0x90 - (name_len * 8)) >> 1) + 0x1BC;

        item_act_h_draw_text_fmt_d(text_x, 0x1C, (s32)(uintptr_t)spell_name, bar_alpha / 16);
    }

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = bar_alpha;

    coords[0][1] = 0x7940;
    coords[0][2] = ITEM_HUD_QUICK_BAR_PANEL_DEPTH;
    coords[0][3] = 0;
    coords[1][1] = 0x7AC0;
    coords[1][2] = ITEM_HUD_QUICK_BAR_PANEL_DEPTH;
    coords[1][3] = 0;

    for (i = 0; i < 3; i++) {
        coords[0][0] = strip_x[i];
        coords[1][0] = strip_x[i + 1];
        tex_uv[0] = strip_uv[i][0];
        tex_uv[1] = strip_uv[i][1];
        tex_uv[2] = strip_uv[i][2];
        tex_uv[3] = strip_uv[i][3];
        item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_QUICK_BAR_PANEL_PRIM, tex_uv, ITEM_HUD_QUICK_BAR_PANEL_TEX0,
                                  1);
        item_hud_wait_gif_dma_idle();
    }

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    pulse = game_frame_counter & 0x1FU;
    highlight_rgb = ((pulse < 0x10U) ? (s32)(pulse * 6U) : (s32)((0x20U - pulse) * 6U)) + 0x40;

    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;

    coords[0][1] = 0x7980;
    coords[0][2] = ITEM_HUD_QUICK_BAR_ICON_DEPTH;
    coords[0][3] = 0;
    coords[1][1] = 0x7A80;
    coords[1][2] = ITEM_HUD_QUICK_BAR_ICON_DEPTH;
    coords[1][3] = 0;

    for (i = 0; i < 5; i++) {
        u8 slot_spell_id = equipped_spell_slots[i];

        if (slot_spell_id != 0U) {
            s32 alpha_fade = 0x80 - bar_alpha;
            s32 icon_alpha = (item_quick_bar_state.slot == i) ? (highlight_rgb - alpha_fade) : (0x20 - alpha_fade);

            rgba[0] = 0x80;
            rgba[1] = 0x80;
            rgba[2] = 0x80;
            rgba[3] = (icon_alpha >= 0) ? icon_alpha : 0;

            item_upload_icon_tex((s32)slot_spell_id);
            Texture_SendTexFlush();

            coords[0][0] = ((i * 0x20) + 0x878) * 16;
            coords[1][0] = ((i * 0x20) + 0x898) * 16;
            item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_QUICK_BAR_ICON_PRIM, tex_uv, ITEM_HUD_QUICK_BAR_ICON_TEX0,
                                      1);
            item_hud_wait_gif_dma_idle();
        }
    }

    timer -= 1;
    item_quick_bar_state.timer = (timer > 0) ? timer : 0;
}

void item_hud_push_banner_message(const char *text, s32 color_id) {
    s32 i;

    for (i = 0; i < ITEM_HUD_BANNER_SLOT_COUNT; i++) {
        if (item_banner_slots[i].active == 0) {
            break;
        }
    }

    if (i != ITEM_HUD_BANNER_SLOT_COUNT) {
        ItemHudBannerSlot *slot = &item_banner_slots[i];

        slot->active = 1;
        slot->timer = 0xAA;
        slot->color_id = color_id;
        slot->fade_step = 0;
        slot->fade_state = 0;
        strcpy(slot->text, text);
    }
}
