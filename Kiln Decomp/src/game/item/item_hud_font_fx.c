/* Spell charge gauge update, particle batch renderer, icon texture upload, and HUD font renderer. */
#include "common.h"
#include "eeregs.h"
#include "item/item_hud_font_fx.h"
#include "math/vu0.h"
#include <libgraph.h>
#include <stdint.h>

#define ITEM_PARTICLE_POOL_COUNT 0x800
#define ITEM_PARTICLE_BATCH_SIZE 0x80
#define ITEM_SJIS_ALT_LUT_OFFSET 0x8000
#define ITEM_SJIS_ALT_LUT_COUNT  0x4EB
#define ITEM_FONT_QUAD_DEPTH_Z   0x0124F800
#define ITEM_FONT_QUAD_PRIM_BIG_ASCII  0x4007FF8551307B20ULL
#define ITEM_FONT_QUAD_PRIM_BIG_KANJI  0x4007FF8555307B20ULL
#define ITEM_FONT_QUAD_PRIM_SMALL      0x4007FF8511307B20ULL
#define ITEM_FONT_QUAD_TEX0_HI         0x306B4000U

static void item_wait_gif_dma_idle(void) {
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

static s32 item_map_ascii_font_glyph(u8 glyph_char) {
    if ((u32)(glyph_char - '0') < 10U) {
        return glyph_char - 0x30;
    }
    if ((u32)(glyph_char - 'A') < 26U) {
        return glyph_char - 0x37;
    }
    if ((u32)(glyph_char - 'a') < 26U) {
        return glyph_char - 0x3D;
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

static void item_lookup_sjis_font_glyph(const u8 *text_cursor, s32 alt_sjis_mode, u8 *out_col, u8 *out_row) {
    if (alt_sjis_mode == 0) {
        u32 lut_idx = (((u32)(text_cursor[0] & 0x7FU) << 7) + (u32)(text_cursor[1] & 0x7FU)) * 2U;

        *out_col = item_font_sjis_lut[lut_idx];
        *out_row = item_font_sjis_lut[lut_idx + 1U];
    } else {
        s32 entry_idx;

        for (entry_idx = 0; entry_idx < ITEM_SJIS_ALT_LUT_COUNT; entry_idx++) {
            const u8 *entry = item_font_sjis_lut + ITEM_SJIS_ALT_LUT_OFFSET + entry_idx * 2;

            if (entry[1] == text_cursor[0] && entry[0] == text_cursor[1]) {
                break;
            }
        }
        *out_row = (u8)(entry_idx / 42);
        *out_col = (u8)(entry_idx % 42);
    }
}

static void item_draw_font_quad(s32 x0, s32 y0, s32 x1, s32 y1, s32 (*coords)[4], u64 prim, f32 *tex_uv) {
    coords[0][0] = x0 * 16;
    coords[0][1] = y0 * 16;
    coords[0][2] = ITEM_FONT_QUAD_DEPTH_Z;
    coords[1][0] = x1 * 16;
    coords[1][1] = y1 * 16;
    coords[1][2] = ITEM_FONT_QUAD_DEPTH_Z;
    item_gfx_draw_sprite_quad(item_font_text_rgba, coords, prim, tex_uv, ITEM_FONT_QUAD_TEX0_HI, 1);
}

static void item_draw_font_text_internal(s32 pos_x, s32 pos_y, const char *text, s32 blend_op, s32 allow_small_ascii) {
    s32 coords[2][4];
    f32 tex_uv[4];
    s32 start_x = pos_x;
    s32 prev_clut_mode = 0xFF;
    s32 alt_sjis_mode = 0;
    s32 small_mode = 0;
    const u8 *cursor = (const u8 *)text;

    gfx_set_gs_alpha(0, blend_op, 0, 1, 0, 1);
    item_font_text_rgba[0] = 0x70;
    item_font_text_rgba[1] = 0x70;
    item_font_text_rgba[2] = 0x70;
    item_font_text_rgba[3] = 0x80;

    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.75f;
    tex_uv[3] = 0.75f;
    coords[0][3] = 0;
    coords[1][3] = 0;

    while (*cursor != 0) {
        u8 glyph_char = *cursor;

        if ((glyph_char & 0x80U) != 0U) {
            u8 glyph_col;
            u8 glyph_row;
            s32 glyph_idx;

            item_lookup_sjis_font_glyph(cursor, alt_sjis_mode, &glyph_col, &glyph_row);
            cursor += 2;
            glyph_idx = (s32)glyph_row * 42 + (s32)glyph_col;

            if (small_mode == 0) {
                s32 upload_flags = (prev_clut_mode != 0x10) ? 0x11 : 0x10;

                prev_clut_mode = 0x10;
                item_act_h_upload_glyph_tex(item_font_glyph_buf + (glyph_idx * 0x240 + 0x800),
                                            item_font_glyph_buf, upload_flags);
                Texture_SendTexFlush();
                item_draw_font_quad(pos_x + 0x6C0, pos_y + 0x790, pos_x + 0x6D8, pos_y + 0x79C,
                                    coords, ITEM_FONT_QUAD_PRIM_BIG_KANJI, tex_uv);
                pos_x += 0x18;
            } else {
                tex_uv[0] = 0.0f;
                tex_uv[1] = 0.999f;
                tex_uv[2] = 0.999f;
                tex_uv[3] = 0.0f;
                item_act_h_upload_small_glyph(glyph_idx, 1);
                Texture_SendTexFlush();
                item_draw_font_quad(pos_x + 0x6C0, pos_y + 0x790, pos_x + 0x6CF, pos_y + 0x798,
                                    coords, ITEM_FONT_QUAD_PRIM_SMALL, tex_uv);
                pos_x += 0x10;
            }
            item_wait_gif_dma_idle();
        } else if (glyph_char == ' ') {
            pos_x += (allow_small_ascii != 0 && small_mode != 0) ? 8 : 0xC;
            cursor += 1;
        } else if (glyph_char == 1) {
            alt_sjis_mode = 1;
            cursor += 1;
        } else if (glyph_char == 2) {
            small_mode = 1;
            cursor += 1;
        } else {
            s32 glyph_idx = item_map_ascii_font_glyph(glyph_char);

            if (glyph_idx >= 0) {
                if (allow_small_ascii != 0 && small_mode == 1) {
                    if ((glyph_idx & 1) == 0) {
                        tex_uv[0] = 0.0f;
                        tex_uv[1] = 0.999f;
                        tex_uv[2] = 0.499f;
                    } else {
                        tex_uv[0] = 0.5f;
                        tex_uv[1] = 0.999f;
                        tex_uv[2] = 0.999f;
                    }
                    tex_uv[3] = 0.0f;
                    cursor += 1;
                    item_act_h_upload_small_glyph((glyph_idx / 2) + 0x4C2, 1);
                    Texture_SendTexFlush();
                    item_draw_font_quad(pos_x + 0x6C0, pos_y + 0x790, pos_x + 0x6C7, pos_y + 0x798,
                                        coords, ITEM_FONT_QUAD_PRIM_SMALL, tex_uv);
                    pos_x += 8;
                } else {
                    s32 upload_flags = (prev_clut_mode != 0x20) ? 0x21 : 0x20;

                    prev_clut_mode = 0x20;
                    cursor += 1;
                    item_act_h_upload_glyph_tex(item_font_glyph_buf + (glyph_idx * 0x180 + 0xB1B00),
                                                item_font_glyph_buf + 0x400, upload_flags);
                    Texture_SendTexFlush();
                    item_draw_font_quad(pos_x + 0x6C0, pos_y + 0x790, pos_x + 0x6CC, pos_y + 0x79C,
                                        coords, ITEM_FONT_QUAD_PRIM_BIG_ASCII, tex_uv);
                    pos_x += 0xC;
                }
            } else if (glyph_char == '_') {
                item_font_text_rgba[0] = (s32)(cursor[1] - '0') * 0x10;
                item_font_text_rgba[1] = (s32)(cursor[2] - '0') * 0x10;
                item_font_text_rgba[2] = (s32)(cursor[3] - '0') * 0x10;
                cursor += 4;
            } else if (glyph_char == '@') {
                item_font_text_rgba[3] = (s32)(cursor[1] - '0') * 0x10;
                cursor += 2;
            } else if (glyph_char == '\n') {
                pos_x = start_x;
                pos_y += (small_mode == 0) ? 0xC : 8;
                cursor += 1;
            } else {
                cursor += 1;
            }
        }
    }
}

void item_update_spell_charge_gauge(void) {
    u8 spell_id;
    s32 charge_ticks;
    s32 scale_num;
    const ItemHudSpellEntry *spell_entries;

    if (game_work_state.spell_seal_timer > 0) {
        game_work_state.spell_charge_gauge = -1;
        return;
    }

    scale_num = (game_work_state.mode_flags & 0x100U) ? 8 : 10;
    spell_id = game_work_state.equipped_spells[game_work_state.active_spell_slot];
    if (spell_id == 0 || spell_id == 0x7F) {
        game_work_state.spell_charge_timer = 0U;
        game_work_state.spell_charge_gauge = 0;
        return;
    }

    if (game_work_state.spell_charge_gauge <= 0) {
        game_work_state.spell_charge_gauge = 1;
        game_work_state.spell_charge_timer = 1U;
        spell_entries = (const ItemHudSpellEntry *)spell_entry_table;
        charge_ticks = ((s32)spell_entries[spell_id].cooldown * scale_num) / 8;
        game_work_state.spell_cooldown = (s16)((charge_ticks > 10) ? charge_ticks : 10);
        return;
    }

    if (game_work_state.charge_paused == 0) {
        game_work_state.spell_charge_timer += 1U;
    }
    if ((s16)game_work_state.spell_charge_timer >= game_work_state.spell_cooldown) {
        game_work_state.spell_charge_timer = (u16)game_work_state.spell_cooldown;
    }

    game_work_state.spell_charge_gauge =
        (s16)(((s32)(s16)game_work_state.spell_charge_timer * 100) / (s32)game_work_state.spell_cooldown);
    if (game_work_state.spell_charge_gauge == 0) {
        game_work_state.spell_charge_gauge = 1;
    }
}

void item_step_particle_drift(ItemHudParticle *particle) {
    f32 vel_x = particle->vel[0];
    f32 vel_y = particle->vel[1];
    f32 vel_z = particle->vel[2];

    particle->pos[0] += vel_x;
    particle->pos[1] += vel_y;
    particle->pos[2] += vel_z;
    particle->color_q.timer -= 2;
    particle->vel[0] = vel_x * 0.99f;
    particle->vel[1] = vel_y * 1.01f;
    particle->vel[2] = vel_z * 0.99f;
}

void item_render_particles(void) {
    ItemHudSprWork *spr_work = ITEM_HUD_SPR_WORK;
    ItemHudParticle *particle = item_particle_pool;
    s32 batch_start;

    Vu0_LoadMatrix(&world_view_matrix);
    spr_work->prim_tag.word0 = 0x8000U;
    spr_work->prim_tag.word1 = 0x20204000U;
    spr_work->prim_tag.word2 = 0x41U;
    spr_work->prim_tag.word3 = 0U;

    for (batch_start = 0; batch_start < ITEM_PARTICLE_POOL_COUNT; batch_start += ITEM_PARTICLE_BATCH_SIZE) {
        ItemHudProjVertex *proj_vert = model_proj_vert_buf;
        u8 *pkt_base = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
        ItemHudGifTag *pkt_tag = (ItemHudGifTag *)pkt_base;
        u8 *pkt_cursor = pkt_base + sizeof(ItemHudGifTag);
        s32 vert_count;
        s32 i;

        *pkt_tag = spr_work->prim_tag;

        for (i = 0; i < ITEM_PARTICLE_BATCH_SIZE; i++) {
            if (particle->active != 0) {
                Vu0_ProjectToScreen(proj_vert, particle->pos);
                if ((((u32)(proj_vert->screen_x | proj_vert->screen_y)) & 0xFFFF0000U) == 0U &&
                    (u32)proj_vert->screen_z <= 0xFFFFFFU) {
                    ItemHudParticleVertex *out_vert = (ItemHudParticleVertex *)pkt_cursor;

                    out_vert->color_q = particle->color_q;
                    out_vert->xyz = *proj_vert;
                    pkt_cursor += sizeof(ItemHudParticleVertex);
                    proj_vert += 1;
                }
                if (particle->persist == 0) {
                    particle->active = 0;
                }
            }
            particle += 1;
        }

        vert_count = (s32)(proj_vert - model_proj_vert_buf);
        if (vert_count != 0) {
            pkt_tag->word0 = (u32)vert_count | 0x8000U;
            GifDma_SendSprChain(spr_dma_buffers[display_context_state], (u32)(pkt_cursor - pkt_base) >> 4);
            display_context_state = (display_context_state == 0);
            spr_work->spr_pkt_addr = spr_dma_buffers[display_context_state];
        }
    }
}

void item_upload_icon_tex(s32 icon_id) {
    sceGsLoadImage load_img;
    s32 slot_idx = (icon_id != 0x7F) ? icon_id : 0;

    sceGsSetDefLoadImage(&load_img, 0x3B00, 0, 0x13, 0, 0, 0x20, 0x20);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, item_icon_atlas_buf + (slot_idx << 11));
    item_wait_gif_dma_idle();

    sceGsSetDefLoadImage(&load_img, 0x3FF4, 1, 0, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, item_icon_clut_buf + (slot_idx << 11));
    item_wait_gif_dma_idle();
}

void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text) {
    item_draw_font_text_internal(pos_x, pos_y, text, 1, 1);
}

void item_draw_font_text_add(s32 pos_x, s32 pos_y, const char *text) {
    item_draw_font_text_internal(pos_x, pos_y, text, 2, 0);
}
