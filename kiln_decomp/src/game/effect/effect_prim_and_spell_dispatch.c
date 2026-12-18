/* Scratchpad GIF rectangle/quad primitive drawers, spell slot/tick dispatch, and gust spell handlers. */
#include "common.h"
#include "effect/effect_prim_and_spell_dispatch.h"
#include "eeregs.h"
#include <math.h>
#include <stdint.h>

static void effect_flush_spr_cursor(u32 cursor_addr) {
    u32 buf_start = spr_dma_buffers[display_context_state];
    s32 qwc = (s32)(cursor_addr - buf_start) >> 4;

    if (qwc != 0) {
        GifDma_SendSprChain(buf_start, (u32)qwc);
        display_context_state = (display_context_state == 0);
    }
}

static void effect_begin_spr_tex_quad(EffectPrimSprWork *spr_work, u64 tex0, u32 prim) {
    u8 *pkt_cursor;
    GsAdPair *ad_pairs;

    spr_work->tex_clut_tag.word2 = EFFECT_PRIM_REG_AD;
    spr_work->tex_setup_tag.word2 = EFFECT_PRIM_REG_AD;
    spr_work->tex_pkt_cursor = spr_dma_buffers[display_context_state];
    spr_work->tex_clut_tag.word0 = GIF_TAG_EOP | 2U;
    spr_work->tex_clut_tag.word1 = EFFECT_PRIM_AD_TAG_REGS;
    spr_work->tex_setup_tag.word0 = GIF_TAG_EOP | 4U;
    spr_work->tex_setup_tag.word1 = EFFECT_PRIM_AD_TAG_REGS;
    spr_work->tex_setup_tag.word3 = 0U;
    spr_work->tex_clut_tag.word3 = 0U;

    pkt_cursor = (u8 *)(uintptr_t)spr_work->tex_pkt_cursor;
    *(EffectPrimSprGifTag *)pkt_cursor = spr_work->tex_setup_tag;
    pkt_cursor += sizeof(EffectPrimSprGifTag);
    spr_work->tex_pkt_cursor = (u32)(uintptr_t)pkt_cursor;

    ad_pairs = (GsAdPair *)pkt_cursor;
    ad_pairs[0].data = 0ULL;
    ad_pairs[0].reg = 0ULL;
    ad_pairs[1].data = 0x60ULL;
    ad_pairs[1].reg = GS_REG_TEX1_1;
    ad_pairs[2].data = tex0;
    ad_pairs[2].reg = GS_REG_TEX0_1;
    ad_pairs[3].data = 0ULL;
    ad_pairs[3].reg = GS_REG_CLAMP_1;
    pkt_cursor += 4 * sizeof(GsAdPair);
    spr_work->tex_pkt_cursor = (u32)(uintptr_t)pkt_cursor;

    *(EffectPrimSprGifTag *)pkt_cursor = spr_work->tex_clut_tag;
    pkt_cursor += sizeof(EffectPrimSprGifTag);
    spr_work->tex_pkt_cursor = (u32)(uintptr_t)pkt_cursor;

    ad_pairs = (GsAdPair *)pkt_cursor;
    ad_pairs[0].data = 4ULL;
    ad_pairs[0].reg = EFFECT_PRIM_GS_REG_TEXCLUT;
    ad_pairs[1].data = tex0;
    ad_pairs[1].reg = GS_REG_TEX2_1;
    pkt_cursor += 2 * sizeof(GsAdPair);
    spr_work->tex_pkt_cursor = (u32)(uintptr_t)pkt_cursor;

    spr_work->prim_tag.word0 = GIF_TAG_EOP | 4U;
    spr_work->prim_tag.word1 = prim | 0x300E4000U;
    spr_work->prim_tag.word2 = EFFECT_PRIM_TEX_REGS;
    spr_work->prim_tag.word3 = 0U;

    *(EffectPrimSprGifTag *)pkt_cursor = spr_work->prim_tag;
    pkt_cursor += sizeof(EffectPrimSprGifTag);
    spr_work->tex_pkt_cursor = (u32)(uintptr_t)pkt_cursor;
}

void effect_draw_solid_rect(s32 pos_x, s32 pos_y, s32 width, s32 height, u32 color_rgb, s32 alpha) {
    EffectPrimSprWork *spr_work = EFFECT_PRIM_SPR_WORK;
    s32 rgba[4];
    s32 coords[2][4];
    u8 *pkt_cursor;
    s32 i;

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 0);

    rgba[0] = (s32)((color_rgb >> 16) & 0xFFU);
    rgba[1] = (s32)((color_rgb & 0xFF00U) >> 8);
    rgba[2] = (s32)(color_rgb & 0xFFU);
    rgba[3] = alpha;

    coords[0][0] = (pos_x + 0x6C0) * 16;
    coords[0][1] = (pos_y + 0x790) * 16;
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][0] = (pos_x + width + 0x6C0) * 16;
    coords[1][1] = (pos_y + height + 0x790) * 16;
    coords[1][2] = 0;
    coords[1][3] = 0;

    spr_work->pkt_cursor = spr_dma_buffers[display_context_state];
    spr_work->prim_tag.word0 = GIF_TAG_EOP | 2U;
    spr_work->prim_tag.word1 = 0x20234000U;
    spr_work->prim_tag.word2 = EFFECT_PRIM_FLAT_REGS;
    spr_work->prim_tag.word3 = 0U;

    pkt_cursor = (u8 *)(uintptr_t)spr_work->pkt_cursor;
    *(EffectPrimSprGifTag *)pkt_cursor = spr_work->prim_tag;
    pkt_cursor += sizeof(EffectPrimSprGifTag);
    spr_work->pkt_cursor = (u32)(uintptr_t)pkt_cursor;

    for (i = 0; i < 2; i++) {
        EffectPrimSprFlatVertex *vert = (EffectPrimSprFlatVertex *)(uintptr_t)spr_work->pkt_cursor;
        s32 comp;

        spr_work->pkt_cursor += (u32)sizeof(EffectPrimSprFlatVertex);
        for (comp = 0; comp < 4; comp++) {
            vert->rgba[comp] = rgba[comp];
            vert->xyz[comp] = coords[i][comp];
        }
    }

    effect_flush_spr_cursor(spr_work->pkt_cursor);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void effect_draw_textured_quad_uniform(s32 *rgba, s32 (*coords)[4], u64 tex0, f32 *tex_uv, u32 prim) {
    EffectPrimSprWork *spr_work = EFFECT_PRIM_SPR_WORK;
    EffectPrimSprTexturedVertex *verts;
    s32 i;

    effect_begin_spr_tex_quad(spr_work, tex0, prim);
    verts = (EffectPrimSprTexturedVertex *)(uintptr_t)spr_work->tex_pkt_cursor;

    for (i = 0; i < 4; i++) {
        verts[i].st_s = (i >= 2) ? tex_uv[2] : tex_uv[0];
        verts[i].st_t = (i & 1) ? tex_uv[1] : tex_uv[3];
        verts[i].st_q = 1.0f;
        verts[i].st_pad = 0U;
        verts[i].rgba_r = rgba[0];
        verts[i].rgba_g = rgba[1];
        verts[i].rgba_b = rgba[2];
        verts[i].rgba_a = rgba[3];
        verts[i].xyz_x = coords[i][0];
        verts[i].xyz_y = coords[i][1];
        verts[i].xyz_z = coords[0][2];
        verts[i].xyz_f = coords[0][3];
    }

    spr_work->tex_pkt_cursor += (u32)(4 * sizeof(EffectPrimSprTexturedVertex));
    effect_flush_spr_cursor(spr_work->tex_pkt_cursor);
}

void effect_draw_textured_quad_shaded(s32 *rgba0, s32 *rgba1, s32 *rgba2, s32 *rgba3, s32 (*coords)[4],
                                      u64 tex0, f32 *tex_uv, u32 prim) {
    EffectPrimSprWork *spr_work = EFFECT_PRIM_SPR_WORK;
    s32 *vert_colors[4];
    EffectPrimSprTexturedVertex *verts;
    s32 i;

    vert_colors[0] = rgba0;
    vert_colors[1] = rgba1;
    vert_colors[2] = rgba2;
    vert_colors[3] = rgba3;

    effect_begin_spr_tex_quad(spr_work, tex0, prim);
    verts = (EffectPrimSprTexturedVertex *)(uintptr_t)spr_work->tex_pkt_cursor;

    for (i = 0; i < 4; i++) {
        verts[i].st_s = (i >= 2) ? tex_uv[2] : tex_uv[0];
        verts[i].st_t = (i & 1) ? tex_uv[1] : tex_uv[3];
        verts[i].st_q = 1.0f;
        verts[i].st_pad = 0U;
        verts[i].rgba_r = vert_colors[i][0];
        verts[i].rgba_g = vert_colors[i][1];
        verts[i].rgba_b = vert_colors[i][2];
        verts[i].rgba_a = vert_colors[i][3];
        verts[i].xyz_x = coords[i][0];
        verts[i].xyz_y = coords[i][1];
        verts[i].xyz_z = coords[0][2];
        verts[i].xyz_f = coords[0][3];
    }

    spr_work->tex_pkt_cursor += (u32)(4 * sizeof(EffectPrimSprTexturedVertex));
    effect_flush_spr_cursor(spr_work->tex_pkt_cursor);
}

EffectPrimSpellSlot *effect_alloc_spell_slot(s32 *out_slot_id) {
    s32 i;

    for (i = 0; i < EFFECT_PRIM_SPELL_SLOT_MAX; i++) {
        if (menu_spell_slots[i].active == 0U) {
            *out_slot_id = i + 1;
            return &menu_spell_slots[i];
        }
    }
    return NULL;
}

s32 effect_check_target_in_view(EffectPrimTargetView *target, f32 *out_dist) {
    f32 look_yaw;
    f32 look_pitch;
    f32 diff_yaw;
    f32 diff_pitch;

    item_calc_aim_angles(game_camera.pos, target->pos, &look_yaw, &look_pitch);

    diff_yaw = fabsf(look_yaw - game_camera.rot[0]);
    if (diff_yaw > 3.1415927410125732f) {
        diff_yaw = 6.2831854820251465f - diff_yaw;
    }

    diff_pitch = fabsf(look_pitch - game_camera.rot[1]);
    if (diff_pitch > 3.1415927410125732f) {
        diff_pitch = 6.2831854820251465f - diff_pitch;
    }

    *out_dist = Vec_Distance3D(game_camera.pos, target->pos);
    if ((diff_yaw > 0.3926991f) || (diff_pitch > 0.7853982f)) {
        return -1;
    }
    return 0;
}

void effect_update_all_spells(void) {
    u16 slot_count;
    s32 target_count;
    s32 i;

    effect_w33_c_copy_camera_ground_pos();
    effect_targetable_actor_count = 0;

    slot_count = stage_control->active_slots;
    if (slot_count != 0U) {
        target_count = 0;
        for (i = 0; i < (s32)slot_count; i++) {
            EffectPrimActorSlot *actor_slot = &active_actor_slots[i];
            u16 actor_flags;

            if (actor_slot->slot_active == 0U || actor_slot->active == 0U || actor_slot->health <= 0 ||
                (actor_slot->status_flags & 0x80U) != 0U) {
                continue;
            }
            actor_flags = actor_slot->actor->flags;
            if ((actor_flags & 2U) == 0U && (actor_flags & 1U) == 0U) {
                effect_targetable_actor_slots[target_count++] = actor_slot;
            }
        }
        effect_targetable_actor_count = target_count;
    }

    for (i = 0; i < EFFECT_PRIM_SPELL_SLOT_MAX; i++) {
        EffectPrimSpellSlot *spell = &menu_spell_slots[i];

        if (spell->active != 0U) {
            effect_spell_update_funcs[spell->spell_id](spell);
            spell->timer -= 1U;
            if (spell->timer == 0U) {
                spell->active = 0U;
            }
        }
    }
}

void effect_gust_spell_charge_update(EffectPrimSpellSlot *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0x79;
        spell->timer = 0x79U;
    }
}

void effect_gust_spell_fly_update(EffectPrimSpellSlot *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    EffectPrimVec4 work_scale;
    EffectPrimVec4 work_color;
    f32 jitter_val;
    s32 hit_flags;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit_flags = effect_check_spell_hit(spell, 2, 1.0f);

    switch (hit_flags) {
    case 0x1:
    case 0x100:
    case 0x200:
        sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0x1FU;
        spell->state = 2;
        spell->active_flag = 0;
        return;
    case 0:
        effect_particle_params.life = 2;
        effect_particle_params.fade = 1;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 =
            ((f32)(game_frame_counter & 0x3FU) * 0.015625f * 6.2831854820251465f) + (-3.1415927410125732f);
        effect_particle_extra.color[0] = 60.0f;
        effect_particle_extra.color[1] = 60.0f;
        effect_particle_extra.color[2] = 92.0f;
        work_scale.vec[0] = 1.6f;
        work_scale.vec[1] = 3.0f;
        work_color.vec[0] = 32.0f;
        work_color.vec[1] = 32.0f;
        work_color.vec[2] = 32.0f;
        work_color.vec[3] = 128.0f;
        effect_spawn_particle(0x22, 0x14, spell->pos, spell->rot, work_scale.vec, work_color.vec);

        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = 0.12f;
        effect_particle_extra.param_04 = 0.02f;
        effect_particle_extra.param_08 =
            ((f32)(game_frame_counter & 0x3FU) * 0.015625f * 6.2831854820251465f) + (-3.1415927410125732f);
        effect_particle_extra.color[0] = 0.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 160.0f;

        jitter_val = wind_spell_jitter_table[game_frame_counter & 0xFFU] * 0.7f;
        work_rot[0] = (-spell->rot[0] + 0.35f) - jitter_val;
        work_rot[1] = (spell->rot[1] + 3.1415927410125732f + 0.35f) - jitter_val;
        work_rot[2] = 0.1f;
        work_rot[3] = 1.0f;
        work_scale.vec[0] = 1.5f;
        work_scale.vec[1] = 0.0f;
        work_color.vec[0] = 192.0f;
        work_color.vec[1] = 192.0f;
        work_color.vec[2] = 192.0f;
        work_color.vec[3] = 128.0f;

        if ((game_frame_counter & 1U) == 0U) {
            effect_spawn_particle(4, 0x14, spell->pos, work_rot, work_scale.vec, work_color.vec);
        }

        if ((spell->timer & 0x1FU) == 0U || (spell->timer & 0xFU) == 0U) {
            effect_particle_params.life = 0x3C;
            effect_particle_params.fade = 0x23;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_00 = (spell->speed * sinf(spell->rot[0])) + 0.2f;
            effect_particle_extra.param_04 = 0.03f;
            effect_particle_extra.param_08 =
                ((f32)(game_frame_counter & 0x3FU) * 0.015625f * 6.2831854820251465f) + (-3.1415927410125732f);
            effect_particle_extra.color[0] = 0.0f;
            effect_particle_extra.color[1] = 8.0f;
            effect_particle_extra.color[2] = 8.0f;
            work_rot[0] = -1.5707963705062866f;
            work_rot[1] = (spell->rot[1] + 3.1415927410125732f + 0.6f) -
                          (wind_spell_jitter_table[(u8)game_frame_counter] * 1.2f);
            work_rot[2] = 0.0f;
            work_rot[3] = 1.0f;
            work_scale.vec[0] = 1.0f;
            work_scale.vec[1] = 0.0f;
            work_color.vec[0] = 64.0f;
            work_color.vec[1] = 64.0f;
            work_color.vec[2] = 64.0f;
            work_color.vec[3] = 128.0f;
            effect_spawn_particle(3, 0x14, spell->pos, work_rot, work_scale.vec, work_color.vec);
        }
        break;
    default:
        break;
    }
}
