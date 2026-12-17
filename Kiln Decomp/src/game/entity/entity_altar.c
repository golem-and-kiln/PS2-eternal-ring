/* Altar stage ring rotation, portal vortex spawning, and gem crafting presentation. */
#include "common.h"
#include "entity/entity_altar.h"
#include <stdlib.h>

void entity_cull_stage_props_by_cam_y(void) {
    EntityAltarModelSlot *prop_slot;
    u16 prop_count;
    f32 threshold_y;
    s32 i;

    prop_count = stage_control->prop_count;
    prop_slot = (EntityAltarModelSlot *)(s64)stage_prop_model_slots;
    if (game_camera_pos_y < -2000.0f) {
        threshold_y = game_camera_pos_y + 1000.0f;
        for (i = 0; i < (s32)prop_count; i++, prop_slot++) {
            prop_slot->flags &= 0xFFFE;
            if (prop_slot->pos[1] > threshold_y) {
                prop_slot->flags |= 0x0001;
            }
        }
    } else {
        for (i = 0; i < (s32)prop_count; i++, prop_slot++) {
            prop_slot->flags &= 0xFFFE;
        }
    }
}

void entity_update_altar_rings_and_sentinel(void) {
    EntityAltarModelSlot *model_slots;
    EntityAltarModelSlot *prop_slots;
    EntityAltarModelSlot *actor_slot;
    s32 i;

    model_slots = (EntityAltarModelSlot *)(s64)stage_model_slots;
    model_slots[1].flags |= 0x0001;
    model_slots[3].flags |= 0x0001;
    model_slots[4].flags |= 0x0001;
    model_slots[5].flags |= 0x0001;
    model_slots[6].flags |= 0x0001;

    entity_altar_step_angle(&model_slots[1].rot[1], 0.015f);
    entity_altar_step_angle(&model_slots[3].rot[1], -0.015f);
    entity_altar_step_angle(&model_slots[4].rot[1], -0.005f);
    entity_altar_step_angle(&model_slots[5].rot[1], 0.005f);
    entity_altar_step_angle(&model_slots[6].rot[1], 0.0f);

    prop_slots = (EntityAltarModelSlot *)(s64)stage_prop_model_slots;
    prop_slots[1].flags |= 0x0001;
    prop_slots[2].flags |= 0x0001;
    for (i = 0; i < 2; i++) {
        f32 bone_delta = (i == 0) ? 0.01f : -0.01f;
        f32 prop_delta = (i == 0) ? -0.005f : 0.005f;
        EntityAltarModelSlot *prop = &prop_slots[1 + i];

        entity_altar_step_angle(&prop->part_nodes[1].rot[1], bone_delta);
        entity_altar_step_angle(&prop->part_nodes[2].rot[1], -bone_delta);
        entity_altar_step_angle(&prop->rot[2], prop_delta);
    }

    actor_slot = &((EntityAltarModelSlot *)(s64)stage_actor_model_slots)[2];
    actor_slot->part_nodes[0x15].hidden = 1;
    actor_slot->part_nodes[0x15].aim_flag = 1;
    for (i = 0; i < 3; i++) {
        entity_w31_a_update_actor_matrices(actor_slot);
        entity_aim_bone_clamped_rad(actor_slot, 0x15, 2, game_camera.pos, NULL, 1.0f);
    }
}

void entity_shift_vram_and_sentinel_flags(void) {
    EntityAltarModelSlot *actor_slots;

    gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);
    actor_slots = (EntityAltarModelSlot *)(s64)stage_actor_model_slots;
    actor_slots[1].flags |= 0x0100;
    actor_slots[2].flags |= 0x0100;
    if (actor_slots[1].pos[0] < -510.0f) {
        actor_slots[1].flags |= 0x0002;
    } else if (!(actor_slots[1].flags & 0x0001)) {
        actor_slots[1].flags &= 0xFFFD;
    }

    actor_slots = (EntityAltarModelSlot *)(s64)stage_actor_model_slots;
    if (actor_slots[2].pos[0] < -510.0f) {
        actor_slots[2].flags |= 0x0002;
    } else {
        actor_slots[2].flags &= 0xFFFD;
    }
}

void entity_spawn_altar_portal_vortexes(void) {
    f32 pos[4] = { 0.0f, 32.0f, 0.0f, 1.0f };
    f32 rot[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    effect_particle_params.life = 3;
    effect_particle_params.fade = 1;
    effect_particle_params.param_08 = -750;
    effect_particle_extra.param_00 = 256.0f;
    pos[0] = -1850.0f;
    pos[1] = -1555.0f;
    pos[2] = 2600.0f;
    rot[0] = 0.0f;
    rot[1] = -1.5f;
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    effect_w29_b_spawn_spell(0x25, pos, rot, 0, 0);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 1;
    effect_particle_params.param_08 = 50;
    effect_particle_extra.param_00 = 768.0f;
    pos[0] = 400.0f;
    pos[1] = -750.0f;
    pos[2] = 400.0f;
    rot[0] = 0.0f;
    rot[1] = 0.1f;
    rot[2] = 0.0f;
    effect_w29_b_spawn_spell(0x25, pos, rot, 0, 0);

    gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);
}

void entity_load_altar_gem_tex(s32 tex_index) {
    u8 *table_base;
    TextureTableEntry *entries;

    table_base = memory_arena->tex_table;
    entries = (TextureTableEntry *)(table_base + sizeof(TextureTableHeader));
    Texture_LoadTm2((TextureHeader *)(table_base + entries[tex_index - 1].offset));
}

void entity_update_altar_gem_ring(void) {
    f32 default_scale[4] = { 0.34f, 0.34f, 0.34f, 1.0f };
    f32 default_rot[4] = { -1.2f, 0.0f, 0.0f, 1.0f };
    f32 default_positions[6][4] = {
        { -40.0f, -155.038f, 315.668f, 1.0f },
        { -80.0f, -140.45f, 275.668f, 1.0f },
        { -40.0f, -125.856f, 235.668f, 1.0f },
        { 40.0f, -155.038f, 315.668f, 1.0f },
        { 80.0f, -140.45f, 275.668f, 1.0f },
        { 40.0f, -125.856f, 235.668f, 1.0f },
    };
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    EntityAltarModelSlot *actor_slots;
    EntityAltarModelSlot *extra_slots;
    EntityAltarStageCtrl *ctrl;
    EntityAltarGemSlot *gem;
    EntityAltarBone *part_node;
    f32 camera_z;
    u16 extra_count;
    s32 gem_idx;
    s32 slot_idx;
    s32 part_idx;
    u64 clear_rgbaq;

    actor_slots = (EntityAltarModelSlot *)(s64)stage_actor_model_slots;
    extra_count = stage_control->extra_slot_count;
    camera_z = game_camera.pos[2];
    actor_slots[1].flags &= 0xFFFE;
    actor_slots[11].flags &= 0xFFFE;
    actor_slots[12].flags &= 0xFFFE;
    actor_slots[13].flags &= 0xFFFE;
    if (camera_z > -3000.0f) {
        actor_slots[11].flags |= 0x0001;
        actor_slots[13].flags |= 0x0001;
        actor_slots[12].flags |= 0x0001;
    } else if (camera_z > -8000.0f) {
        actor_slots[11].flags |= 0x0001;
    } else if (camera_z > -13000.0f) {
        actor_slots[1].flags |= 0x0001;
    }

    for (gem_idx = 0; gem_idx < 6; gem_idx++) {
        gem = &entity_altar_gem_slots[gem_idx];
        if (gem->gem_id == 0) {
            entity_altar_gem_se_handles[gem_idx] = 0;
            continue;
        }
        extra_slots = (EntityAltarModelSlot *)(s64)script_extra_model_slots;
        for (slot_idx = 0; slot_idx < (s32)extra_count; slot_idx++, extra_slots++) {
            if (extra_slots->model_id == (u16)(gem->gem_id + 0x1F4)) {
                break;
            }
        }
        if (slot_idx == (s32)extra_count) {
            continue;
        }
        if ((u32)(entity_altar_craft_mode - 0xA) < 2U) {
            if (entity_altar_craft_mode == 0xB) {
                entity_step_altar_gem_intro(gem, gem_idx);
            } else {
                entity_step_altar_gem_outro(gem, gem_idx);
            }
            entity_altar_fx_ctrl.active = 1;
        } else {
            entity_altar_fx_ctrl.timer = 0;
            entity_altar_gem_se_handles[gem_idx] = 0;
            entity_altar_fx_ctrl.active = 0;
            if (gem->timer == 0) {
                Vector_Copy(extra_slots->scale, default_scale);
                Vector_Copy(gem->rot, default_rot);
                Vector_Copy(gem->scale, default_scale);
                Vector_Copy(gem->pos, default_positions[gem_idx]);
            } else if (gem->timer < 0x3D) {
                gem->pos[1] += 0.11f;
            }
        }
        sceGsSyncPath(0, 0);
        entity_load_altar_gem_tex(gem->gem_id);
        sceGsSyncPath(0, 0);
        ModelXform_BuildWorldMatrixScaled(extra_slots, gem->pos, gem->rot, gem->scale);
        for (part_idx = 0; part_idx < (s32)extra_slots->part_count; part_idx++) {
            part_node = &extra_slots->part_nodes[part_idx];
            ModelXform_BuildPartMatrix(extra_slots, part_node, part_node->mat);
            Matrix_Multiply(part_node->mat, extra_slots->world_mat, part_node->mat);
        }
        LightMatrix_BuildScaled(extra_slots, light_mat, color_mat);
        Texture_SendTexFlush();
        sceGsSyncPath(0, 0);
        gfx_bind_omd_part_matrices(extra_slots);
        game_loop_a_send_vif1_light_packet(extra_slots->omd_packet_end, &world_view_matrix, light_mat, color_mat);
        gem->timer += 1;
        sceGsSyncPath(0, 0);
    }

    if (((u32)(entity_altar_craft_mode - 0xA) < 2U) && (entity_altar_fx_ctrl.prev_mode != entity_altar_craft_mode)) {
        if (entity_altar_craft_mode != 0xB) {
            sound_ops_a_play_se_simple(0xBEE, 0x3C007F);
        }
        entity_altar_loop_se_handle = sound_ops_a_play_se_loop(0xBEF, 0x3C0050);
    }
    entity_altar_fx_ctrl.prev_mode = entity_altar_craft_mode;

    ctrl = stage_control;
    if ((entity_altar_fx_ctrl.active == 1) && (entity_altar_fx_ctrl.timer < 0x78)) {
        ctrl->fog.fog_near -= 2.2f;
        ctrl->fog.fog_far += 600.0f;
    }

    ctrl->fog.fog_red = (u32)(sin_cos_table[(game_frame_counter & 0x1FF) << 3] * 6.0f + 6.0f);
    ctrl->fog.fog_green = (u32)(sin_cos_table[(game_frame_counter & 0xFF) << 4] * 6.0f + 6.0f);
    ctrl->fog.fog_blue = (u32)(sin_cos_table[(game_frame_counter & 0x7F) << 5] * 6.0f + 6.0f);
    clear_rgbaq = (u64)ctrl->fog.fog_red
                | ((u64)ctrl->fog.fog_green << 8)
                | ((u64)ctrl->fog.fog_blue << 16)
                | ((u64)0x80 << 24)
                | ((u64)1 << 32);
    game_dbuff.clear0.rgbaq = clear_rgbaq;
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
}

void entity_step_altar_gem_intro(EntityAltarGemSlot *gem, s32 gem_idx) {
    EntityAltarMagicEntry *magic_entries;
    f32 pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 scale[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 color[4] = { 0.0f, 0.0f, 0.0f, 128.0f };
    f32 fade_scale;
    f32 life_f;
    f32 spark_scale;
    s32 spark_count;
    s32 i;

    magic_entries = (EntityAltarMagicEntry *)magic_info_table;
    if (gem->timer < 0x3C) {
        fade_scale = (f32)gem->timer / 60.0f;
    } else {
        fade_scale = 1.0f;
    }

    scale[0] = fade_scale;
    scale[1] = fade_scale;
    scale[2] = fade_scale;

    if (gem->timer < 0x12C) {
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 0;
        menu_spell_get_palette_color(color, magic_entries[gem->gem_id].element, fade_scale);
        Vector_Copy(pos, gem->pos);
        pos[2] -= 16.0f;
        effect_spawn_particle(0x22, 9, pos, vel, scale, color);
    }

    if ((u32)(gem->timer - 0x78) < 0x78U) {
        gem->pos[1] = (f32)((f64)gem->pos[1] - 0.1);
        return;
    }

    switch (gem->timer) {
    case 0x12C:
        sound_ops_a_play_se_simple(0xBF2, 0x3C007F);
        gem->scale[0] = 0.0f;
        gem->scale[1] = 0.0f;
        gem->scale[2] = 0.0f;
        for (i = 0; i < 8; i++) {
            effect_particle_params.life = 0x3C;
            effect_particle_params.fade = 0x1E;
            effect_particle_params.param_08 = 0;
            effect_particle_params.param_0C = 0;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 1.0f;
            vel[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.7853982f + 0.7853982f;
            vel[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI - PI;
            entity_altar_step_angle(&vel[1], 0.0f);
            scale[0] = 0.25f;
            scale[1] = 0.25f;
            scale[2] = 0.25f;
            menu_spell_get_palette_color(color, magic_entries[gem->gem_id].element, 1.0f);
            life_f = (f32)effect_particle_params.life;
            effect_particle_extra.param_10 = scale[0] / life_f;
            effect_particle_extra.color[0] = color[0] / life_f;
            effect_particle_extra.color[1] = color[1] / life_f;
            effect_particle_extra.color[2] = color[2] / life_f;
            effect_spawn_particle(0x11, 0x21, gem->pos, vel, scale, color);
        }

        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = (s32)gem->gem_id;
        spark_scale = (f32)((f64)magic_entries[gem->gem_id].power * 0.5);
        scale[0] = spark_scale;
        scale[1] = spark_scale;
        scale[2] = spark_scale;
        spark_count = 0x10 - (s32)magic_entries[gem->gem_id].power * 2;
        for (i = 0; i < spark_count; i++) {
            effect_spawn_particle(0x21, 0x2F, gem->pos, gem->rot, scale, color);
        }

        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        menu_spell_get_palette_color(color, magic_entries[gem->gem_id].element, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, magic_entries[gem->gem_id].element, 1.0f);
        vel[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI - HALF_PI;
        vel[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI - PI;
        vel[2] = 0.0f;
        scale[0] = 0.0f;
        scale[1] = 4.0f;
        effect_spawn_particle(0x17, 0x12, gem->pos, vel, scale, color);
        effect_particle_params.ctrl = 0;
        scale[0] = 0.0f;
        scale[1] = 6.0f;
        effect_spawn_particle(0x17, 0x12, gem->pos, vel, scale, color);
        break;
    case 0x29E:
        entity_altar_gem_se_handles[gem_idx] = sound_ops_a_play_se_loop(0xBF3, 0x3C0028);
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
