/* Model shadow projection/submission and stage model, particle, and input update handlers. */
#include "common.h"
#include "gfx/model_shadow_stage.h"
#include "eeregs.h"
#include <stdint.h>

static void gfx_mark_shadow_clip_flag(GfxSprProjVertex *proj) {
    if (proj->screen_z > 0xFFFFFFU ||
        (((u32)(proj->screen_x | proj->screen_y)) & 0xFFFF0000U) != 0U) {
        proj->clip_flags |= 0x8000U;
    }
}

static void gfx_spawn_stage_particle_list(const f32 (*positions)[3], s32 count) {
    f32 pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GfxStageColorVec scale;
    GfxStageColorVec color;
    s32 i;

    scale = stage_particle_unit_scale_vec;
    color = stage_particle_neutral_color_vec;

    effect_particle_params.life = 2;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = 0x02000000U;

    for (i = 0; i < count; i++) {
        pos[0] = positions[i][0];
        pos[1] = positions[i][1];
        pos[2] = positions[i][2];
        effect_spawn_particle(0x1B, 0xE, pos, vel, &scale, &color);
    }
}

s32 gfx_find_anim_part_index(ModelInstance *model, s32 part_id) {
    ModelAnimEntry *entries;
    s32 i;

    if ((model->render_flags & 1U) == 0U || model->part_count == 0U) {
        return part_id;
    }

    entries = model->anim->tracks[model->anim->active_slot];
    for (i = 0; i < (s32)model->part_count; i++) {
        if ((s32)entries[i].part_index == part_id) {
            return i;
        }
    }
    return 0;
}

void gfx_draw_model_shadow(ModelInstance *model) {
    GfxShadowSprWork *spr_work = GFX_SHADOW_SPR_WORK;
    GfxStageColorVec shadow_base = gfx_shadow_base_color;
    s32 shadow_color[4] = { 0, 0, 0, 0x80 };
    s32 part_idx;

    (void)shadow_base;

    ModelXform_BuildShadowViewMatrix(model);
    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelXform_BuildPartMatrix(model, &model->part_nodes[part_idx], model->part_nodes[part_idx].mat);
    }

    if ((model->render_flags & 1U) != 0U) {
        for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
            core_propagate_part_matrix(&model->part_nodes[part_idx]);
        }
    }

    spr_work->prim_tag.word2 = 0x41U;
    spr_work->prim_tag.word3 = 0U;

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        u16 part_def_idx;
        ModelPartDef *active_part;
        u8 *vert_src;
        GfxSprProjVertex *proj_dst;
        s32 triplet_count;
        s32 rem;
        u16 strip_rem;

        if ((model->render_flags & 1U) != 0U) {
            ModelAnimEntry *entries = model->anim->tracks[model->anim->active_slot];

            part_def_idx = entries[part_idx].part_index;
            if (part_def_idx == 0xFFFFU) {
                continue;
            }
        } else {
            part_def_idx = (u16)part_idx;
        }

        spr_work->active_part = &model->part_defs[part_def_idx];
        Matrix_Multiply(spr_work->vu0_mat, model->view_mat, model->part_nodes[part_idx].mat);
        Vu0_LoadMatrix(spr_work->vu0_mat);

        active_part = spr_work->active_part;
        spr_work->vert_count = (s32)active_part->vert_count;
        vert_src = (u8 *)active_part->verts;
        proj_dst = model_proj_vert_buf;

        for (triplet_count = spr_work->vert_count / 3; triplet_count > 0; triplet_count--) {
            Vu0_ProjectToScreen3(proj_dst, proj_dst + 1, proj_dst + 2,
                                 vert_src, vert_src + 0x10, vert_src + 0x20);
            gfx_mark_shadow_clip_flag(&proj_dst[0]);
            gfx_mark_shadow_clip_flag(&proj_dst[1]);
            gfx_mark_shadow_clip_flag(&proj_dst[2]);
            vert_src += 0x30;
            proj_dst += 3;
        }

        for (rem = spr_work->vert_count % 3; rem > 0; rem--) {
            Vu0_ProjectToScreen(proj_dst, vert_src);
            gfx_mark_shadow_clip_flag(proj_dst);
            vert_src += 0x10;
            proj_dst += 1;
        }

        spr_work->strip = (GfxSprStripHeader *)spr_work->active_part->strips;
        for (strip_rem = spr_work->active_part->strip_count; strip_rem != 0U; strip_rem--) {
            GfxSprStripHeader *strip = spr_work->strip;
            u16 tri_vert_count = strip->vert_count;
            u8 *base_ptr = spr_dma_buffers[display_context_state];
            s32 clip_shift = 0;
            s32 qwc;

            spr_work->prim_tag.word0 = (u32)(tri_vert_count | GIF_TAG_EOP);
            spr_work->prim_tag.word1 = (((u32)(strip->prim_flags & 0x7FFU) << 15) | 0x20004000U) & 0xFFE7FFFFU;
            spr_work->strip_vert = (GfxSprStripVertex *)(strip + 1);
            spr_work->pkt_cursor = base_ptr;

            *(GfxSprGifTag *)spr_work->pkt_cursor = spr_work->prim_tag;
            spr_work->pkt_cursor += sizeof(GfxSprGifTag);

            while (tri_vert_count != 0U) {
                GfxSprProjVertex *proj = &model_proj_vert_buf[spr_work->strip_vert->vert_index];
                GfxSprFlatVertex *out_vert = (GfxSprFlatVertex *)spr_work->pkt_cursor;

                out_vert->rgba_r = shadow_color[0];
                out_vert->rgba_g = shadow_color[1];
                out_vert->rgba_b = shadow_color[2];
                out_vert->rgba_a = shadow_color[3];
                out_vert->xyz_x = proj->screen_x;
                out_vert->xyz_y = proj->screen_y;
                out_vert->xyz_z = (s32)proj->screen_z + 0x2000;
                out_vert->xyz_f = (s32)proj->clip_flags;

                clip_shift = ((clip_shift << 1) & 7) | (s32)((proj->clip_flags & 0x8000U) >> 15);
                if (clip_shift != 0) {
                    out_vert->xyz_f |= 0x8000;
                }

                tri_vert_count -= 1;
                spr_work->strip_vert += 1;
                spr_work->pkt_cursor += sizeof(GfxSprFlatVertex);
            }

            base_ptr = spr_dma_buffers[display_context_state];
            spr_work->strip = (GfxSprStripHeader *)spr_work->strip_vert;
            qwc = (s32)(spr_work->pkt_cursor - base_ptr) >> 4;
            if (qwc != 0) {
                GifDma_SendSprChain((u32)(uintptr_t)base_ptr, (u32)qwc);
                display_context_state = (display_context_state == 0);
                spr_work->pkt_cursor = spr_dma_buffers[display_context_state];
            }
        }
    }
}

void gfx_init_stage_elevated_models(void) {
    GfxStageColorVec tint_color = gfx_stage_model_tint_color;
    GfxStageModelSlot *slots = (GfxStageModelSlot *)(uintptr_t)stage_model_slots;
    u16 slot_count = stage_control->slot_count;
    s32 i;

    for (i = 1; i < (s32)slot_count; i++) {
        slots[i].flags2 |= 0x40U;
        slots[i].pos[1] += 1600.0f;
    }

    memory_arena->primary_base = gfx_clone_omd_packet(memory_arena->primary_base, &slots[1]);
    core_set_omd_packet_color(&slots[1], slots[1].omd_packet_end, &tint_color);
}

void gfx_spawn_stage_ambient_particles_a(void) {
    static const f32 particle_positions[4][3] = {
        { 1195.0f, -500.0f, 1882.0f },
        { 3382.0f, -150.0f, 1700.0f },
        { 4200.0f, -450.0f, 5318.0f },
        { 9007.0f, -450.0f, 9011.0f },
    };

    gfx_spawn_stage_particle_list(particle_positions, 4);
}

void gfx_init_stage_uv_swapped_models(void) {
    GfxStageModelSlot *slots = (GfxStageModelSlot *)(uintptr_t)stage_model_slots;

    memory_arena->primary_base = gfx_clone_omd_packet(memory_arena->primary_base, &slots[1]);
    core_swap_omd_packet_uv(&slots[1], slots[1].alt_packet_end);

    core_w29_a_set_packet_prim_bits((CoreW29AModelInstance *)&slots[2], slots[2].omd_packet_end, 0x3C0000);
    memory_arena->primary_base = gfx_clone_omd_packet(memory_arena->primary_base, &slots[2]);
}

void gfx_spawn_stage_ambient_particles_b(void) {
    static const f32 particle_positions[8][3] = {
        { 5500.0f,  -850.0f,  5250.0f },
        { 1900.0f,  -950.0f,  1550.0f },
        { 5900.0f,  -550.0f,  1450.0f },
        { -2400.0f, -950.0f,  1750.0f },
        { -5500.0f, -550.0f,  750.0f  },
        { -4200.0f, -550.0f, -5450.0f },
        { 5600.0f,  -350.0f, -4650.0f },
        { 400.0f,   -650.0f, -6250.0f },
    };

    gfx_spawn_stage_particle_list(particle_positions, 8);
}

void gfx_enable_stage_actor_model_flags(void) {
    GfxStageModelSlot *slots = (GfxStageModelSlot *)(uintptr_t)stage_actor_model_slots;
    s32 i;

    slots[0].flags |= 0x02U;
    for (i = 2; i <= 14; i++) {
        slots[i].flags |= 0x02U;
    }

    slots[0].flags |= 0x80U;
    for (i = 2; i <= 14; i++) {
        slots[i].flags |= (i == 9) ? 0x83U : 0x82U;
    }
}

void gfx_update_stage_scene_and_input(void) {
    stage_update_table[current_stage_id]();

    if (game_work_state.pad_mode_locked == 0) {
        if (menu_state_work_buf.pending != 0) {
            entity_use_consumable_item(menu_state_work_buf.item_id);
            menu_state_work_buf.pending = 0;
            menu_state_work_buf.item_id = 0;
        }

        if (game_work_state.clock_pause_b == 0) {
            if ((pad_buttons_held.raw & PAD_SELECT) != 0U && (pad_buttons_pressed & PAD_SELECT) != 0) {
                if (game_work_state.equipped_item_id != 0) {
                    entity_use_consumable_item(game_work_state.equipped_item_id);
                }
            }

            if ((pad_buttons_held.raw & PAD_CROSS) != 0U && (pad_buttons_pressed & PAD_CROSS) != 0) {
                GfxStageTargetSlot *target = player_render_work.target_slot;

                if (player_render_work.slot_idx_160 != 0xFFU) {
                    u16 script_id = target->meta->interact_script_id;

                    if (script_id == 0U) {
                        player_render_work.slot_flag_162 = 0;
                        game_work_state.cam_anchor_flag_b = 2;
                        game_work_state.clock_pause_b = 1;
                    } else {
                        libdev_spawn_script_vm((s32)script_id, (s32)(uintptr_t)target);
                    }
                } else if (target != NULL) {
                    u16 script_id = target->meta->interact_script_id;

                    if (script_id != 0U) {
                        libdev_spawn_script_vm((s32)script_id, (s32)(uintptr_t)target);
                    }
                }
            }
        }
    }

    if (stage_control->has_overlay_model != 0U) {
        f32 phase_a = (gfx_stage_cam_angles[0] + 3.1415927f) * 0.25f;
        f32 phase_b = (f32)(game_frame_counter & 0x7FFFU) * 3.1415927f * 0.000030517578f;

        stage_env_overlay_model.scale[1] = 640.0f;
        stage_env_overlay_model.scale[0] = 640.0f;
        stage_env_overlay_model.rot[2] = phase_a + phase_b;
    }
}
