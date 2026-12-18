/* Altar gem outro particle/audio sequence and stage-specific special render passes. */
#include "common.h"
#include "entity/entity_stage_fx.h"

static void entity_stage_fx_build_slot_lights(EntityStageFxModelSlot *slot,
                                              sceVu0FMATRIX light_mat,
                                              sceVu0FMATRIX color_mat) {
    s32 part_idx;

    ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
    for (part_idx = 0; part_idx < (s32)slot->part_count; part_idx++) {
        EntityStageFxBone *part_node = &slot->part_nodes[part_idx];

        ModelXform_BuildPartMatrix(slot, part_node, part_node->mat);
        Matrix_Multiply(part_node->mat, slot->world_mat, part_node->mat);
    }
    LightMatrix_BuildScaled(slot, light_mat, color_mat);
}

static void entity_stage_fx_draw_overlay_quad(s32 (*rgba)[4], u64 tex0, f32 *tex_uv,
                                              s32 base_x0, s32 base_x1, s32 offset_x) {
    s32 coords[4][4];

    coords[0][0] = (base_x0 + offset_x) << 4;
    coords[0][1] = 0x7900;
    coords[0][2] = 0xFFFFFF;
    coords[0][3] = 0;
    coords[1][0] = (base_x1 + offset_x) << 4;
    coords[1][1] = 0x7900;
    coords[1][2] = 0xFFFFFF;
    coords[1][3] = 0;
    coords[2][0] = (base_x0 - offset_x) << 4;
    coords[2][1] = 0x8700;
    coords[2][2] = 0xFFFFFF;
    coords[2][3] = 0;
    coords[3][0] = (base_x1 - offset_x) << 4;
    coords[3][1] = 0x8700;
    coords[3][2] = 0xFFFFFF;
    coords[3][3] = 0;
    core_draw_tex_quad_rgba(rgba[0], coords, tex0, tex_uv, 0x302A4000);
    sceGsSyncPath(0, 0);
}

static void entity_stage_fx_draw_tinted_slot(EntityStageFxModelSlot *slot, f32 *tint,
                                             sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat,
                                             s32 sync_before_send) {
    core_set_omd_packet_color(slot, slot->omd_packet_end, tint);
    entity_stage_fx_build_slot_lights(slot, light_mat, color_mat);
    if (sync_before_send) {
        sceGsSyncPath(0, 0);
    }
    core_send_vif1_model_packet(slot->omd_packet_end, light_mat, color_mat, slot);
}

void entity_step_altar_gem_outro(EntityStageFxGemSlot *gem, s32 gem_idx) {
    EntityStageFxMagicEntry *magic_entries;
    f32 pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 scale[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 color[4] = { 0.0f, 0.0f, 0.0f, 128.0f };
    f32 fade_scale;
    f32 shrink_scale;
    s32 gem_timer;
    u32 phase;

    fade_scale = 1.0f;

    magic_entries = (EntityStageFxMagicEntry *)magic_info_table;
    gem_timer = gem->timer;
    if (gem_timer < 0x258) {
        if (gem_timer < 0x3C) {
            fade_scale = (f32)gem_timer / 60.0f;
        } else if ((u32)(gem_timer - 0x3C) >= 0xF0U) {
            if ((u32)(gem_timer - 0x12C) < 0x12CU) {
                fade_scale = ((f32)(gem_timer - 0x12C) / 300.0f) + 1.0f;
            } else {
                fade_scale = 2.0f;
            }
        }
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 0;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        menu_spell_get_palette_color(color, magic_entries[gem->gem_id].element, fade_scale);
        Vector_Copy(pos, gem->pos);
        scale[0] = fade_scale;
        scale[1] = fade_scale;
        scale[2] = fade_scale;
        pos[2] -= 16.0f;
        phase = (game_frame_counter + (u32)(gem_idx * 0x14)) % 120U;
        vel[2] = (((f32)phase / 120.0f) * 6.2831855f) + (-3.1415927f);
        effect_spawn_particle(0x21, 9, pos, vel, scale, color);
    }

    gem_timer = gem->timer;
    if ((u32)(gem_timer - 0x78) < 0x78U) {
        gem->pos[1] -= 0.1f;
    } else if ((u32)(gem_timer - 0x12C) < 0x12CU) {
        s32 group_start = (gem_idx < 3) ? 0 : 3;
        s32 i;

        for (i = group_start; i < group_start + 3; i++) {
            if ((gem_idx != i) && (entity_altar_gem_slots[i].gem_id != 0)) {
                entity_spawn_altar_gem_trail(gem->timer, entity_altar_gem_slots[gem_idx].pos,
                                             entity_altar_gem_slots[i].pos);
            }
        }
        shrink_scale = gem->scale[2] - 0.0011333333f;
        gem->scale[0] = shrink_scale;
        gem->scale[1] = shrink_scale;
        gem->scale[2] = shrink_scale;
    } else {
        switch (gem_timer) {
        case 0x258:
            effect_particle_params.ctrl = 0;
            effect_particle_params.fade = gem_idx;
            menu_spell_get_palette_color(color, magic_entries[gem->gem_id].element, 2.0f);
            scale[0] = 2.0f;
            scale[1] = 2.0f;
            scale[2] = 2.0f;
            effect_spawn_particle(0x21, 0x30, entity_altar_gem_slots[gem_idx].pos, vel, scale, color);
            break;
        case 0x304:
            entity_altar_gem_se_handles[gem_idx] = sound_ops_a_play_se_loop(0xBF0, 0x3C0028);
            break;
        case 0x3E8:
            Sound_StopOrFadeSeSlot(entity_altar_gem_se_handles[gem_idx], 1);
            entity_altar_gem_se_handles[gem_idx] = 0;
            Sound_StopOrFadeSeSlot(entity_altar_loop_se_handle, 1);
            entity_altar_loop_se_handle = 0;
            sound_ops_a_play_se_simple(0xBF1, 0x3C007F);
            break;
        case 0x542:
            entity_altar_craft_done = 1;
            break;
        }
    }
}

void entity_dispatch_stage_fx(void) {
    entity_stage_fx_table[current_stage_id]();
    if (stage_control->fog_apply_flag != 0) {
        sceGsSyncPath(0, 0);
        gfx_set_gs_alpha(0, 2, 0, 1, 0, 1);
        gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 2, 1);
        GsState_SetFogColor(stage_control->fog_red, stage_control->fog_green, stage_control->fog_blue);
        GsState_SetTexA(0, 1, 0x80);
        core_render_actor_stage_shadows();
    }
}

void entity_render_stage1_fx(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    EntityStageFxWorldFlags *world_flags;
    EntityStageFxModelSlot *model_slots;
    s32 rgba[4][4];
    f32 tex_uv[4];
    u64 tex0;
    s32 slot_idx;
    s32 offset_x;
    s32 i;
    s32 j;

    sceGsSyncPath(0, 0);
    world_flags = (EntityStageFxWorldFlags *)stage_world_flags;
    if (world_flags->stage1_glow_active != 0) {
        gfx_set_gs_alpha(0, 2, 0, 1, 0, 1);
        gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
        model_slots = (EntityStageFxModelSlot *)(s64)stage_model_slots;
        for (slot_idx = 0x16; slot_idx < 0x1A; slot_idx++) {
            EntityStageFxModelSlot *slot = &model_slots[slot_idx];

            entity_stage_fx_build_slot_lights(slot, light_mat, color_mat);
            sceGsSyncPath(0, 0);
            gfx_bind_omd_part_matrices(slot);
            game_loop_a_send_vif1_light_packet(slot->omd_packet_end, &world_view_matrix, light_mat, color_mat);
        }
        sceGsSyncPath(0, 0);
    }

    if (world_flags->stage1_overlay_mode == 1) {
        offset_x = (s32)(sin_cos_table[(game_frame_counter & 0x7F) << 5] * 8.0f);
        gfx_set_gs_alpha(1, 0, 2, 0, 0x40, 1);
        gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
        sceGsSyncPath(0, 0);

        tex_uv[0] = 0.0f;
        tex_uv[1] = 0.0f;
        tex_uv[2] = 0.625f;
        tex_uv[3] = 0.875f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                rgba[i][j] = 0x80;
            }
        }
        tex0 = (context1_buffer_half != 0) ? 0x8007F406280288C0ULL : 0x8007F40628028000ULL;

        entity_stage_fx_draw_overlay_quad(rgba, tex0, tex_uv, 0x6B8, 0x948, offset_x);

        offset_x = (s32)(sin_cos_table[(game_frame_counter & 0x3F) << 6] * 4.0f);
        entity_stage_fx_draw_overlay_quad(rgba, tex0, tex_uv, 0x6BC, 0x944, offset_x);

        offset_x = (s32)(sin_cos_table[(game_frame_counter & 0x3F) << 6] * -6.0f);
        entity_stage_fx_draw_overlay_quad(rgba, tex0, tex_uv, 0x6BA, 0x946, offset_x);
    }
}

void entity_render_stage23_fx(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    EntityStageFxWorldFlags *world_flags;
    EntityStageFxModelSlot *model_slots;
    EntityStageFxModelSlot *actor_slot;
    EntityStageFxModelSlot *prop_slots;
    s32 fog_rgb[4];
    f32 tint[4];
    f32 pulse_f;
    s32 pulse;
    s32 part_idx;
    s32 prop_idx;
    u64 clear_rgbaq;

    world_flags = (EntityStageFxWorldFlags *)stage_world_flags;
    if (world_flags->stage23_sky_off != 1) {
        sceGsSyncPath(0, 0);
        gfx_set_gs_alpha(0, 2, 2, 1, 0x50, 1);
        gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
        gs_vram_shift_down(0x1F40, 0x100, 0x100, 0x13, 8);
        model_slots = (EntityStageFxModelSlot *)(s64)stage_model_slots;

        if (world_flags->stage23_aura_on == 1) {
            pulse = (s32)(u8)game_frame_counter;
            if (pulse >= 0x81) {
                pulse = 0x100 - pulse;
            }
            if (pulse > 0x78) {
                pulse = 0x78;
            }
            pulse_f = (f32)pulse;
            tint[0] = 255.0f - (2.0f * pulse_f);
            if (tint[0] < 0.0f) {
                tint[0] = 0.0f;
            }
            tint[1] = 128.0f - pulse_f;
            tint[2] = 128.0f - pulse_f;
            tint[3] = 128.0f;
            entity_stage_fx_draw_tinted_slot(&model_slots[4], tint, light_mat, color_mat, 0);

            pulse = (s32)(u8)game_frame_counter;
            if (pulse >= 0x81) {
                pulse = 0x100 - pulse;
            }
            if (pulse <= 7) {
                pulse = 8;
            }
            pulse_f = (f32)pulse;
            tint[0] = 2.0f * pulse_f;
            if (tint[0] > 255.0f) {
                tint[0] = 255.0f;
            }
            tint[1] = pulse_f;
            tint[2] = pulse_f;
            tint[3] = 128.0f;
            entity_stage_fx_draw_tinted_slot(&model_slots[5], tint, light_mat, color_mat, 1);

            pulse = (s32)(game_frame_counter & 0x7F);
            if (pulse >= 0x41) {
                pulse = 0x80 - pulse;
            }
            pulse_f = (f32)pulse;
            tint[0] = pulse_f * 4.0f;
            if (tint[0] > 255.0f) {
                tint[0] = 255.0f;
            }
            tint[1] = 2.0f * pulse_f;
            tint[2] = 2.0f * pulse_f;
            tint[3] = 128.0f;
            entity_stage_fx_draw_tinted_slot(&model_slots[6], tint, light_mat, color_mat, 1);
        }

        sceGsSyncPath(0, 0);
        gfx_set_gs_alpha(0, 2, 2, 1, 0x40, 1);
        gfx_set_gs_test(1, 2, 0xFF, 1, 0, 0, 1, 3, 1);
        tint[0] = 128.0f;
        tint[1] = 128.0f;
        tint[2] = 128.0f;
        tint[3] = 128.0f;
        entity_stage_fx_draw_tinted_slot(&model_slots[3], tint, light_mat, color_mat, 0);

        sceGsSyncPath(0, 0);
        pulse = (s32)(game_frame_counter & 0x7F);
        if (pulse >= 0x41) {
            pulse = 0x80 - pulse;
        }
        tint[0] = (f32)pulse * 4.0f;
        if (tint[0] > 255.0f) {
            tint[0] = 255.0f;
        }
        tint[1] = 128.0f;
        tint[2] = 128.0f;
        tint[3] = 128.0f;
        entity_stage_fx_draw_tinted_slot(&model_slots[1], tint, light_mat, color_mat, 0);

        fog_rgb[0] = (s32)(u32)(sin_cos_table[(game_frame_counter & 0x1FF) << 3] * 16.0f + 16.0f);
        fog_rgb[1] = (s32)(u32)(sin_cos_table[(game_frame_counter & 0xFF) << 4] * 16.0f + 16.0f);
        fog_rgb[2] = (s32)(u32)(sin_cos_table[(game_frame_counter & 0x7F) << 5] * 16.0f + 16.0f);
        fog_rgb[3] = 0;
        Vector_CopyQuadword(&stage_control->fog_red, fog_rgb);
        clear_rgbaq = (u64)(f32)fog_rgb[0]
                    | ((u64)(f32)fog_rgb[1] << 8)
                    | ((u64)(f32)fog_rgb[2] << 16)
                    | ((u64)0x80 << 24)
                    | ((u64)1 << 32);
        game_dbuff.clear0.rgbaq = clear_rgbaq;
        game_dbuff.clear1.rgbaq = clear_rgbaq;
        game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
        game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
        sceGsSyncPath(0, 0);
    }

    if (world_flags->stage23_actor_off != 1) {
        actor_slot = &((EntityStageFxModelSlot *)(s64)stage_actor_model_slots)[2];
        actor_slot->part_nodes[0x15].hidden = 0;
        for (part_idx = 0; part_idx < (s32)actor_slot->part_count; part_idx++) {
            if (part_idx != 0x15) {
                actor_slot->part_nodes[part_idx].hidden = 1;
            }
        }
        gfx_set_gs_alpha(1, 0, 2, 0, 0x40, 1);
        gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
        core_render_op2_model(actor_slot, 1);
        for (part_idx = 0; part_idx < (s32)actor_slot->part_count; part_idx++) {
            if (part_idx != 0x15) {
                actor_slot->part_nodes[part_idx].hidden = 0;
            }
        }
        actor_slot->part_nodes[0x15].hidden = 1;
    }

    if (world_flags->stage23_props_off != 1) {
        gfx_set_gs_alpha(0, 2, 0, 1, 0x80, 1);
        gfx_set_gs_test(1, 2, 0xFF, 1, 0, 0, 1, 3, 1);
        prop_slots = (EntityStageFxModelSlot *)(s64)stage_prop_model_slots;
        for (prop_idx = 1; prop_idx < 3; prop_idx++) {
            EntityStageFxModelSlot *prop_slot = &prop_slots[prop_idx];

            entity_stage_fx_build_slot_lights(prop_slot, light_mat, color_mat);
            core_send_vif1_model_packet(prop_slot->omd_packet_end, light_mat, color_mat, prop_slot);
            sceGsSyncPath(0, 0);
        }
    }
}
