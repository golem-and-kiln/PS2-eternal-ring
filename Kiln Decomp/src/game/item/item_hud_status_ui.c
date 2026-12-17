/* In-game HUD sprite quad emitter, bar panel renderer, proximity compass, and HP/MP/spell gauge updater. */
#include "common.h"
#include "eeregs.h"
#include "item/item_hud_status_ui.h"
#include <math.h>
#include <stdint.h>
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

#define ITEM_HUD_SPRITE_TEX0_HI   0x302B4000U
#define ITEM_HUD_FRAME_TEX0       0x4007F885E1313980ULL
#define ITEM_HUD_BAR_PANEL_TEX0   0x4007F805DD30B940ULL
#define ITEM_HUD_COMPASS_TEX0     0x4007F9059D30BA00ULL
#define ITEM_HUD_GAUGE_TEX0       0x4007FA0595307A30ULL
#define ITEM_HUD_DEPTH_FRAME      0x0124F7F0
#define ITEM_HUD_DEPTH_BACK       0x0124F800
#define ITEM_HUD_DEPTH_FILL       0x0124F810
#define ITEM_HUD_DEPTH_TEXT       0x0124F820
#define ITEM_HUD_ACTOR_FLAG_SKIP  0x0005U
#define ITEM_HUD_REGEN_HP_PERIOD  480
#define ITEM_HUD_REGEN_MP_PERIOD  320

static void item_hud_wait_gif_dma_idle(void) {
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

static void item_hud_write_ad_pair(u8 *pkt_cursor, u64 data, u64 reg) {
    ItemHudStatusGifAdPair *pair = (ItemHudStatusGifAdPair *)pkt_cursor;

    pair->data = data;
    pair->reg = reg;
}

void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count) {
    ItemHudStatusSprWork *spr_work = ITEM_HUD_STATUS_SPR_WORK;
    u8 *pkt_base = (u8 *)(uintptr_t)spr_dma_buffers[display_context_state];
    u8 *pkt_cursor = pkt_base;
    s32 i;
    s32 qwc;

    spr_work->pkt_cursor = (u32)(uintptr_t)pkt_base;
    if (count == 1) {
        spr_work->tex_tag_a.word0 = 0x8004U;
        spr_work->tex_tag_a.word1 = 0x10004000U;
        spr_work->tex_tag_a.word2 = 0xEU;
        spr_work->tex_tag_a.word3 = 0U;

        spr_work->tex_tag_b.word0 = 0x8002U;
        spr_work->tex_tag_b.word1 = 0x10004000U;
        spr_work->tex_tag_b.word2 = 0xEU;
        spr_work->tex_tag_b.word3 = 0U;

        *(ItemHudStatusGifTag *)pkt_cursor = spr_work->tex_tag_a;
        pkt_cursor += sizeof(ItemHudStatusGifTag);
        spr_work->pkt_cursor = (u32)(uintptr_t)pkt_cursor;

        item_hud_write_ad_pair(pkt_cursor, 0ULL, 0ULL);
        item_hud_write_ad_pair(pkt_cursor + 0x10, 0ULL, 0x14ULL);
        item_hud_write_ad_pair(pkt_cursor + 0x20, prim, 0x06ULL);
        item_hud_write_ad_pair(pkt_cursor + 0x30, 0ULL, 0x08ULL);
        pkt_cursor += 0x40;
        spr_work->pkt_cursor = (u32)(uintptr_t)pkt_cursor;

        *(ItemHudStatusGifTag *)pkt_cursor = spr_work->tex_tag_b;
        pkt_cursor += sizeof(ItemHudStatusGifTag);
        spr_work->pkt_cursor = (u32)(uintptr_t)pkt_cursor;

        item_hud_write_ad_pair(pkt_cursor, 4ULL, 0x1CULL);
        item_hud_write_ad_pair(pkt_cursor + 0x10, prim, 0x16ULL);
        pkt_cursor += 0x20;
        spr_work->pkt_cursor = (u32)(uintptr_t)pkt_cursor;
    }

    spr_work->prim_tag.word0 = 0x8002U;
    spr_work->prim_tag.word1 = tex0_hi;
    spr_work->prim_tag.word2 = 0x412U;
    spr_work->prim_tag.word3 = 0U;

    *(ItemHudStatusGifTag *)pkt_cursor = spr_work->prim_tag;
    pkt_cursor += sizeof(ItemHudStatusGifTag);
    spr_work->pkt_cursor = (u32)(uintptr_t)pkt_cursor;

    for (i = 0; i < 2; i++) {
        ItemHudStatusSpriteVertex *vert = (ItemHudStatusSpriteVertex *)pkt_cursor;
        f32 *uv_pair = tex_uv + (i * 2);
        s32 *vert_xyz = coords[i];

        vert->stq[0] = uv_pair[0];
        vert->stq[1] = uv_pair[1];
        vert->stq[2] = 1.0f;
        vert->pad_0C = 0U;
        vert->rgba[0] = rgba[0];
        vert->rgba[1] = rgba[1];
        vert->rgba[2] = rgba[2];
        vert->rgba[3] = rgba[3];
        vert->xyz[0] = vert_xyz[0];
        vert->xyz[1] = vert_xyz[1];
        vert->xyz[2] = vert_xyz[2];
        vert->xyz[3] = vert_xyz[3];

        pkt_cursor += sizeof(ItemHudStatusSpriteVertex);
        spr_work->pkt_cursor = (u32)(uintptr_t)pkt_cursor;
    }

    qwc = (s32)((uintptr_t)pkt_cursor - (uintptr_t)pkt_base) >> 4;
    if (qwc != 0) {
        GifDma_SendSprChain(spr_dma_buffers[display_context_state], (u32)qwc);
        display_context_state = (display_context_state == 0);
    }
}

void item_hud_draw_bar_panel(s32 pos_x, s32 pos_y, s32 height_flags) {
    static const f32 strip_u_start[3] = { 0.01f, 0.5f, 0.75f };
    static const f32 strip_u_end[3] = { 0.499f, 0.749f, 0.99f };
    s32 rgba[4];
    s32 coords[2][4];
    f32 tex_uv[4];
    s32 strip_x[4];
    s32 top_y;
    s32 bot_y;
    f32 v_end;
    s32 i;

    if ((height_flags & 0x100) != 0) {
        return;
    }

    v_end = (f32)height_flags * 0.9999f * 0.015625f;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    rgba[0] = 0x70;
    rgba[1] = 0x70;
    rgba[2] = 0x70;
    rgba[3] = 0x70;

    strip_x[0] = (pos_x + 0x6C0) * 16;
    strip_x[1] = (pos_x + 0x700) * 16;
    strip_x[2] = (pos_x + 0x890) * 16;
    strip_x[3] = (pos_x + 0x8B0) * 16;
    top_y = (pos_y + 0x790) * 16;
    bot_y = (pos_y + height_flags + 0x790) * 16;

    coords[0][2] = ITEM_HUD_DEPTH_FRAME;
    coords[0][3] = 0;
    coords[1][2] = ITEM_HUD_DEPTH_FRAME;
    coords[1][3] = 0;

    for (i = 0; i < 3; i++) {
        coords[0][0] = strip_x[i];
        coords[0][1] = top_y;
        coords[1][0] = strip_x[i + 1];
        coords[1][1] = bot_y;
        tex_uv[0] = strip_u_start[i];
        tex_uv[1] = 0.001f;
        tex_uv[2] = strip_u_end[i];
        tex_uv[3] = v_end;
        item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_BAR_PANEL_TEX0, tex_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);
    }

    item_hud_wait_gif_dma_idle();
}

static s32 item_hud_calc_proximity_threat(void) {
    s32 threat_accum = 0;
    s32 slot_count = (s32)stage_control->active_slots;
    s32 i;

    for (i = 0; i < slot_count; i++) {
        ItemHudStatusActorSlot *slot = &active_actor_slots[i];

        if (slot->slot_id != 0U) {
            ItemHudStatusActor *actor = slot->actor;

            if ((actor->flags & ITEM_HUD_ACTOR_FLAG_SKIP) == 0U) {
                f32 delta[4];
                f32 dist;

                Vector_Subtract(delta, actor->pos, game_camera.pos);
                dist = sqrtf((delta[0] * delta[0]) + (delta[1] * delta[1]) + (delta[2] * delta[2]));
                if (!(dist > 1600.0f)) {
                    threat_accum += (s32)(1600.0f - dist) / 16;
                }
            }
        }
    }

    return threat_accum;
}

static void item_hud_draw_status_digits(s32 *rgba, s32 top_y, s32 bot_y, s32 value) {
    char digit_buf[16];
    s32 coords[2][4];
    f32 tex_uv[4];
    s32 pos_x = 0x78A0;
    s32 i;

    coords[0][1] = top_y;
    coords[0][2] = ITEM_HUD_DEPTH_TEXT;
    coords[0][3] = 0;
    coords[1][1] = bot_y;
    coords[1][2] = ITEM_HUD_DEPTH_TEXT;
    coords[1][3] = 0;

    sprintf(digit_buf, item_hud_fmt_value, value);
    for (i = 0; i < 3; i++) {
        u8 glyph = (u8)digit_buf[i];

        if (glyph != ' ') {
            item_act_f_set_digit_uv(tex_uv, glyph);
            coords[0][0] = pos_x;
            coords[1][0] = pos_x + 0x100;
            item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_COMPASS_TEX0, tex_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);
        }
        pos_x += 0x100;
    }
}

static void item_hud_draw_compass(const s32 *compass_x, const s32 *compass_y, s32 hud_alpha) {
    s32 rgba[4];
    s32 quad_coords[4][4];
    f32 tex_uv[4];
    u32 pulse_phase = game_frame_counter & 0x3FU;
    s32 base_rgb = (pulse_phase < 0x20U) ? (s32)(pulse_phase + 0x10U) : (s32)(0x50U - pulse_phase);
    s32 threat_accum;
    s32 threat_level;
    s32 i;

    rgba[0] = base_rgb;
    rgba[1] = base_rgb + 0x50;
    rgba[2] = base_rgb;
    rgba[3] = hud_alpha;

    threat_accum = item_hud_calc_proximity_threat();
    threat_level = (threat_accum >= 0xF1) ? 0x50 : (threat_accum / 3);
    if (threat_level >= 0x29) {
        rgba[0] += (threat_level - 0x28) * 3;
        rgba[1] = (rgba[1] + 0x28) - threat_level;
    }
    if (threat_level < 0x28) {
        rgba[2] += (0x28 - threat_level) * 2;
    }

    for (i = 0; i < 4; i++) {
        quad_coords[i][0] = (compass_x[i] + 0x6E8) * 16;
        quad_coords[i][1] = (compass_y[i] + 0x7A5) * 16;
        quad_coords[i][2] = ITEM_HUD_DEPTH_BACK;
        quad_coords[i][3] = 0;
    }

    tex_uv[0] = 0.75f;
    tex_uv[1] = 0.5f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    effect_draw_textured_quad_uniform(rgba, quad_coords, ITEM_HUD_COMPASS_TEX0, tex_uv, 0x00200000U);
    item_hud_wait_gif_dma_idle();
}

static void item_hud_draw_mp_and_hp(s32 hud_alpha) {
    s32 rgba[4];
    s32 coords[2][4];
    f32 tex_uv[4];
    s32 mp_pct;
    s32 hp_pct;

    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.1875f;

    if (game_work_state.max_mp > 0) {
        rgba[0] = 0x25;
        rgba[1] = 0x2B;
        rgba[2] = 0x17;
        rgba[3] = hud_alpha;
        coords[0][0] = 0x71C0;
        coords[0][1] = 0x7BA0;
        coords[0][2] = ITEM_HUD_DEPTH_BACK;
        coords[0][3] = 0;
        coords[1][0] = 0x79C0;
        coords[1][1] = 0x7BF0;
        coords[1][2] = ITEM_HUD_DEPTH_BACK;
        coords[1][3] = 0;
        item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_GAUGE_TEX0, tex_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);

        rgba[0] = 0x6F;
        rgba[1] = 0x80;
        rgba[2] = 0x44;
        coords[0][2] = ITEM_HUD_DEPTH_FILL;
        coords[1][0] = (((s32)game_work_state.cur_mp << 7) / (s32)game_work_state.max_mp + 0x71C) * 16;
        coords[1][2] = ITEM_HUD_DEPTH_FILL;
        item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_GAUGE_TEX0, tex_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);
    }

    if (item_hud_prev_hp == 0x270F) {
        item_hud_prev_hp = game_work_state.cur_hp;
    } else if (item_hud_prev_hp != game_work_state.cur_hp) {
        item_hud_hp_trail_val = item_hud_prev_hp;
        item_hud_hp_trail_timer = 1;
    }

    rgba[0] = 0x2C;
    rgba[1] = 0x28;
    rgba[2] = 0x16;
    rgba[3] = hud_alpha;
    coords[0][0] = 0x71C0;
    coords[0][1] = 0x7B20;
    coords[0][2] = ITEM_HUD_DEPTH_BACK;
    coords[0][3] = 0;
    coords[1][0] = 0x79C0;
    coords[1][1] = 0x7B70;
    coords[1][2] = ITEM_HUD_DEPTH_BACK;
    coords[1][3] = 0;
    item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_GAUGE_TEX0, tex_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);

    if (item_hud_hp_trail_timer != 0) {
        rgba[0] = 0x85 - ((item_hud_hp_trail_timer * 0x59) / 64);
        rgba[1] = 0x77 - ((item_hud_hp_trail_timer * 0x4F) / 64);
        rgba[2] = 0x43 - ((item_hud_hp_trail_timer * 0x2D) / 64);
        coords[0][0] = (((s32)game_work_state.cur_hp << 7) / (s32)game_work_state.max_hp + 0x71C) * 16;
        coords[0][2] = ITEM_HUD_DEPTH_FILL;
        coords[1][0] = ((item_hud_hp_trail_val << 7) / (s32)game_work_state.max_hp + 0x71C) * 16;
        coords[1][2] = ITEM_HUD_DEPTH_FILL;
        item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_GAUGE_TEX0, tex_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);

        item_hud_hp_trail_timer += 1;
        if (item_hud_hp_trail_timer >= 0x40) {
            item_hud_hp_trail_timer = 0;
        }
    }

    rgba[0] = 0x85;
    rgba[1] = 0x77;
    rgba[2] = 0x43;
    coords[0][0] = 0x71C0;
    coords[0][2] = ITEM_HUD_DEPTH_FILL;
    coords[1][0] = (((s32)game_work_state.cur_hp << 7) / (s32)game_work_state.max_hp + 0x71C) * 16;
    coords[1][2] = ITEM_HUD_DEPTH_FILL;
    item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_GAUGE_TEX0, tex_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);

    rgba[0] = 0x70;
    rgba[1] = 0x70;
    rgba[2] = 0x70;
    mp_pct = (game_work_state.max_mp != 0) ? (((s32)game_work_state.cur_mp * 100) / (s32)game_work_state.max_mp) : 0;
    if (mp_pct < 50) {
        rgba[2] = 0x20;
    }
    if (mp_pct < 20) {
        rgba[1] = 0x20;
        rgba[2] = 0x18;
    }
    item_hud_draw_status_digits(rgba, 0x7B60, 0x7C20, game_work_state.cur_mp);

    rgba[0] = 0x70;
    rgba[1] = 0x70;
    rgba[2] = 0x70;
    hp_pct = ((s32)game_work_state.cur_hp * 100) / (s32)game_work_state.max_hp;
    if (hp_pct < 50) {
        rgba[2] = 0x20;
    }
    if (hp_pct < 20) {
        rgba[1] = 0x20;
        rgba[2] = 0x18;
    }
    if (item_hud_hp_flash_timer != 0) {
        item_hud_hp_flash_timer -= 1;
        if ((item_hud_hp_flash_timer & 3) == 0) {
            rgba[0] = 0xF0;
            rgba[1] = 0x60;
            rgba[2] = 0x60;
        }
    }
    item_hud_draw_status_digits(rgba, 0x7AD0, 0x7B90, game_work_state.cur_hp);
}

static void item_hud_draw_spell_charge_gauge(s32 hud_alpha) {
    if (game_work_state.spell_charge_gauge > 0) {
        s32 rgba[4];
        s32 coords[2][4];
        f32 tex_uv[4];

        if (game_work_state.spell_charge_gauge == 100) {
            u32 pulse = game_frame_counter & 0x1FU;
            s32 wave = (pulse < 0x10U) ? (s32)(pulse * 2U) : (s32)((0x20U - pulse) * 2U);

            rgba[0] = wave + 0x58;
            rgba[1] = wave + 0x90;
            rgba[2] = wave + 0x58;
        } else {
            rgba[0] = ((s32)game_work_state.spell_charge_gauge << 5) / 100 + 0x30;
            rgba[1] = ((s32)game_work_state.spell_charge_gauge * 0x30) / 100 + 0x40;
            rgba[2] = rgba[1];
        }
        rgba[3] = hud_alpha;

        tex_uv[0] = 0.0f;
        tex_uv[1] = 0.5f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.6f;

        coords[0][0] = 0x7100;
        coords[0][1] = 0x7A90;
        coords[0][2] = ITEM_HUD_DEPTH_TEXT;
        coords[0][3] = 0;
        coords[1][0] = (((s32)game_work_state.spell_charge_gauge * 0x8A) / 100 + 0x710) * 16;
        coords[1][1] = 0x7AD0;
        coords[1][2] = ITEM_HUD_DEPTH_TEXT;
        coords[1][3] = 0;
        item_gfx_draw_sprite_quad(rgba, coords, ITEM_HUD_GAUGE_TEX0, tex_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);
    } else if (game_work_state.spell_charge_gauge < 0) {
        item_act_h_draw_text_fmt_b(0x90, 0x17, item_hud_seal_label);
    }
}

void item_hud_update_and_draw(void) {
    static const f32 corner_angles[4] = {
        5.497787f,
        3.926990509033203f,
        0.7853981f,
        2.356194496154785f,
    };
    s32 compass_x[4];
    s32 compass_y[4];
    f32 cam_yaw = game_camera.rot[1];
    s32 hud_alpha = 0x80 - (((s32)game_work_state.hud_opacity << 7) / 100);
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 angle = corner_angles[i] - cam_yaw;

        compass_x[i] = (s32)(sinf(angle) * 22.627416610717773f);
        compass_y[i] = (s32)(cosf(angle) * 11.313708305358887f);
    }

    FlushCache(0);

    if (game_work_state.cam_anchor_flag_a == 0 && game_work_state.stream_load_state == 0) {
        s32 frame_rgba[4];
        s32 frame_coords[2][4];
        f32 frame_uv[4];

        item_hud_draw_area_banner();
        item_hud_draw_quick_item_bar();
        gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

        frame_rgba[0] = 0x70;
        frame_rgba[1] = 0x70;
        frame_rgba[2] = 0x70;
        frame_rgba[3] = hud_alpha;
        frame_uv[0] = 0.0f;
        frame_uv[1] = 0.0f;
        frame_uv[2] = 0.999f;
        frame_uv[3] = 0.999f;
        frame_coords[0][0] = 0x6BC0;
        frame_coords[0][1] = 0x7920;
        frame_coords[0][2] = ITEM_HUD_DEPTH_FRAME;
        frame_coords[0][3] = 0;
        frame_coords[1][0] = 0x7BC0;
        frame_coords[1][1] = 0x7D20;
        frame_coords[1][2] = ITEM_HUD_DEPTH_FRAME;
        frame_coords[1][3] = 0;
        item_gfx_draw_sprite_quad(frame_rgba, frame_coords, ITEM_HUD_FRAME_TEX0, frame_uv, ITEM_HUD_SPRITE_TEX0_HI, 1);

        item_hud_draw_compass(compass_x, compass_y, hud_alpha);
        item_hud_draw_mp_and_hp(hud_alpha);
        item_hud_draw_spell_charge_gauge(hud_alpha);
    }

    item_update_spell_charge_gauge();

    if ((game_work_state.mode_flags & 0x2000U) != 0U &&
        (game_work_state.hud_frame_ticks % ITEM_HUD_REGEN_HP_PERIOD) == (ITEM_HUD_REGEN_HP_PERIOD - 1)) {
        player_add_hp(1);
    }
    if ((game_work_state.mode_flags & 0x4000U) != 0U &&
        (game_work_state.hud_frame_ticks % ITEM_HUD_REGEN_MP_PERIOD) == (ITEM_HUD_REGEN_MP_PERIOD - 1)) {
        player_add_mp(1);
    }

    game_work_state.hud_frame_ticks += 1;
    item_hud_prev_hp = game_work_state.cur_hp;
}

void item_hud_step_debug_hp(s32 slow_step) {
    if (slow_step == 0) {
        game_work_state.cur_hp -= 6;
    } else {
        game_work_state.cur_hp -= 2;
    }
    if (game_work_state.cur_hp <= 0) {
        game_work_state.cur_hp = game_work_state.max_hp;
    }
    item_hud_hp_flash_timer = 0x3C;
}
