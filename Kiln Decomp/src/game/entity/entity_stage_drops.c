/* Stage event render passes, lighting presets, altar gem trail emitter, and prop drop physics. */
#include "common.h"
#include "entity/entity_stage_drops.h"
#include <stdlib.h>

void entity_render_stage_event_fx(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    EntityStageDropModelSlot *stage_slot;
    EntityStageDropModelSlot *actor_slot;
    EntityStageDropWorldFlags *world_flags;
    f32 scale_xz;
    s32 part_idx;
    s32 row;
    s32 col;

    sceGsSyncPath(0, 0);
    stage_slot = &((EntityStageDropModelSlot *)(s64)stage_model_slots)[1];
    ModelXform_BuildInstanceMatrix(stage_slot);
    for (part_idx = 0; part_idx < (s32)stage_slot->part_count; part_idx++) {
        EntityStageDropBone *part_node = &stage_slot->part_nodes[part_idx];

        ModelXform_BuildPartMatrix(stage_slot, part_node, part_node->mat);
        Matrix_Multiply(part_node->mat, stage_slot->world_mat, part_node->mat);
    }
    LightMatrix_BuildScaled(stage_slot, light_mat, color_mat);
    sceGsSyncPath(0, 0);
    gfx_bind_alt_omd_part_matrices(stage_slot);
    gfx_set_gs_alpha(0, 2, 0, 1, 0, 1);
    gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
    game_loop_a_send_vif1_light_packet(stage_slot->alt_packet_end, &world_view_matrix, light_mat, color_mat);
    sceGsSyncPath(0, 0);

    world_flags = (EntityStageDropWorldFlags *)stage_world_flags;
    if (world_flags->event_overlay_on == 1) {
        gfx_set_gs_alpha(2, 0, 0, 1, 0, 1);
        actor_slot = (EntityStageDropModelSlot *)(s64)stage_actor_model_slots;
        Vector_Copy(scale, actor_slot->scale);
        Vector_Copy(pos, game_camera.pos);
        Vector_Copy(rot, game_camera.rot);
        pos[1] = 0.0f;
        scale[1] = 0.0f;
        rot[0] = 0.0f;
        gfx_update_model_anim(actor_slot);

        entity_altar_fx_ctrl.state += 1;
        if (entity_altar_fx_ctrl.state >= 0x33) {
            entity_stage_event_fx_xform.scale_offset += 0.001f;
            entity_stage_event_fx_xform.pos_offset_x += 3.6f;
        }
        pos[0] = game_camera.pos[0] - entity_stage_event_fx_xform.pos_offset_x;
        scale_xz = entity_stage_event_fx_xform.scale_offset + 1.0f;
        scale[0] = scale_xz;
        scale[2] = scale_xz;
        ModelXform_BuildWorldMatrixScaled(actor_slot, pos, rot, scale);

        for (part_idx = 0; part_idx < (s32)actor_slot->part_count; part_idx++) {
            ModelXform_BuildPartMatrix(actor_slot, &actor_slot->part_nodes[part_idx],
                                       actor_slot->part_nodes[part_idx].mat);
        }
        for (part_idx = 0; part_idx < (s32)actor_slot->part_count; part_idx++) {
            core_propagate_part_matrix(&actor_slot->part_nodes[part_idx]);
        }
        for (part_idx = 0; part_idx < (s32)actor_slot->part_count; part_idx++) {
            Matrix_Multiply(actor_slot->part_nodes[part_idx].mat, actor_slot->world_mat,
                            actor_slot->part_nodes[part_idx].mat);
        }
        for (row = 0; row < 4; row++) {
            for (col = 0; col < 4; col++) {
                light_mat[row][col] = 1.0f;
                color_mat[row][col] = 1.0f;
            }
        }
        core_send_vif1_model_packet(actor_slot->omd_packet_end, light_mat, color_mat, actor_slot);
        sceGsSyncPath(0, 0);
    }
}

void entity_render_stage_outro_fx(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    EntityStageDropModelSlot *actor_slot;
    s32 prev_timer;
    s32 next_timer;
    s32 part_idx;

    if (entity_altar_fx_ctrl.state == 1) {
        prev_timer = entity_altar_fx_ctrl.timer;
        next_timer = prev_timer + 1;
        entity_altar_fx_ctrl.timer = next_timer;
        if ((u32)(prev_timer - 0x3F7) < 0x20U) {
            if (next_timer == 0x3F8) {
                game_work_state.fade_mode = 4;
                game_work_state.fade_alpha = 0;
            }
            game_work_state.fade_alpha += 8;
        } else if ((u32)(prev_timer - 0x421) < 0x100U) {
            if (next_timer == 0x422) {
                game_work_state.fade_speed = (u8)entity_altar_fx_ctrl.state;
                game_work_state.fade_mode = 5;
                game_work_state.fade_alpha = 0;
                item_act_c_upload_slot_icon();
            }
        }
        if (entity_altar_fx_ctrl.timer == 0x522) {
            game_work_state.fade_alpha = 0;
            game_work_state.fade_mode = 0;
        }
        if ((u32)(entity_altar_fx_ctrl.timer - 0x522) < 0x20U) {
            stage_control->fog_near += 8.8f;
            stage_control->fog_far -= 2400.0f;
        }
        if (entity_altar_fx_ctrl.timer == 0x542) {
            Vector_Copy(stage_control->fog_vec, stage_default_fog_vec);
        }
    }

    if (entity_stage_actor_fx_active == 1) {
        actor_slot = &((EntityStageDropModelSlot *)(s64)stage_actor_model_slots)[9];
        actor_slot->scale[0] = 0.3f;
        actor_slot->scale[1] = 0.3f;
        actor_slot->scale[2] = 0.3f;
        ModelXform_BuildWorldMatrixScaled(actor_slot, actor_slot->pos, actor_slot->rot, actor_slot->scale);
        for (part_idx = 0; part_idx < (s32)actor_slot->part_count; part_idx++) {
            EntityStageDropBone *part_node = &actor_slot->part_nodes[part_idx];

            ModelXform_BuildPartMatrix(actor_slot, part_node, part_node->mat);
            Matrix_Multiply(part_node->mat, actor_slot->world_mat, part_node->mat);
        }
        LightMatrix_BuildScaled(actor_slot, light_mat, color_mat);
        sceGsSyncPath(0, 0);
        gfx_bind_omd_part_matrices(actor_slot);
        gfx_set_gs_alpha(0, 1, 0, 1, 0x40, 1);
        gfx_set_gs_test(1, 2, 0, 1, 0, 0, 1, 3, 1);
        game_loop_a_send_vif1_light_packet(actor_slot->omd_packet_end, &world_view_matrix, light_mat, color_mat);
        sceGsSyncPath(0, 0);
    }
}

void entity_set_stage_light_preset(s32 preset) {
    sceVu0FMATRIX color_rows;
    f32 clear_rgb[3];
    f32 light_scale;
    f32 clear_val;
    u64 clear_rgbaq;
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        color_rows[row][0] = 0.0f;
        color_rows[row][1] = 0.0f;
        color_rows[row][2] = 0.0f;
        color_rows[row][3] = 1.0f;
    }

    switch (preset) {
    case 0:
        light_scale = 1.0f;
        clear_val = 255.0f;
        break;
    case 1:
    case 5:
        light_scale = 1.0f;
        clear_val = 0.0f;
        break;
    case 2:
        light_scale = 0.5f;
        clear_val = 0.0f;
        break;
    case 3:
        light_scale = 0.48f;
        clear_val = 0.0f;
        break;
    case 4:
        light_scale = 0.35f;
        clear_val = 0.0f;
        break;
    default:
        light_scale = 0.0f;
        clear_val = 0.0f;
        break;
    }

    if ((u32)preset < 6U) {
        for (row = 0; row < 3; row++) {
            color_rows[row][0] = light_scale;
            color_rows[row][1] = light_scale;
            color_rows[row][2] = light_scale;
        }
    }

    clear_rgb[0] = clear_val;
    clear_rgb[1] = clear_val;
    clear_rgb[2] = clear_val;
    clear_rgbaq = (u64)(f32)clear_rgb[0]
                | ((u64)(f32)clear_rgb[1] << 8)
                | ((u64)(f32)clear_rgb[2] << 16)
                | ((u64)0x80 << 24)
                | ((u64)1 << 32);

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 4; col++) {
            entity_color_matrix[row][col] = color_rows[row][col];
        }
    }
    game_dbuff.clear0.rgbaq = clear_rgbaq;
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
}

void entity_spawn_altar_gem_trail(s32 timer, f32 *src_pos, f32 *dst_pos) {
    f32 vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 scale[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    f32 color[4] = { 128.0f, 128.0f, 128.0f, 128.0f };
    f32 dist;
    f32 factor;
    f32 fade_rgb;

    dist = Vec_Distance3D(src_pos, dst_pos);
    effect_particle_extra.param_00 = dist;
    if (dist < 30.0f) {
        return;
    }

    if (timer >= 0x1C3) {
        timer = 0x1C2;
    }
    factor = (f32)(timer - 0x12C) / 150.0f;
    fade_rgb = factor * 96.0f;
    effect_particle_extra.param_04 = dst_pos[0];
    effect_particle_extra.param_08 = dst_pos[1];
    effect_particle_extra.param_0C = dst_pos[2];
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.param_10 = 1;
    effect_particle_params.param_14 = 0x64;
    effect_particle_params.param_18 = 0;
    effect_particle_params.ctrl = 0;
    scale[0] = 0.25f;
    scale[1] = 0.25f;
    scale[2] = 0.125f;
    color[0] = fade_rgb;
    color[1] = fade_rgb;
    color[2] = factor * 192.0f;
    effect_spawn_particle(0xB, 0x2B, src_pos, vel, scale, color);
}

void entity_init_stage_prop_drops(s32 stage_id) {
    EntityStageDropModelSlot *extra_slots;
    EntityStageDropModelSlot *prop_slots;
    const u8 *stage_bits;
    u16 extra_count;
    s32 i;

    extra_count = stage_control->extra_slot_count;
    extra_slots = (EntityStageDropModelSlot *)(s64)script_extra_model_slots;
    prop_slots = (EntityStageDropModelSlot *)(s64)stage_prop_model_slots;
    stage_bits = (const u8 *)stage_field_state_b + (stage_id * 0x10);

    for (i = 0; i < (s32)extra_count; i++) {
        EntityStageDropModelSlot *extra_slot = &extra_slots[i];
        EntityStageDropModelInfo *model_info = extra_slot->model_info;

        switch (model_info->drop_kind) {
        case 1:
            if ((stage_bits[i >> 3] >> (i & 7)) & 1) {
                extra_slot->flags |= 3;
            }
            break;
        case 2: {
            EntityStageDropModelSlot *prop_slot = &prop_slots[model_info->prop_slot_idx];
            EntityStageDropPlacement *placement = &stage_prop_placements[prop_slot->model_info->placement_idx];

            if ((placement->state_flag != 1) || ((stage_bits[i >> 3] >> (i & 7)) & 1)) {
                extra_slot->flags |= 3;
            }
            break;
        }
        case 3:
            extra_slot->flags |= 3;
            break;
        }
    }

    for (i = 0; i < 0x80; i++) {
        entity_prop_drop_slots[i].model_slot = &entity_prop_drop_models[i];
        entity_prop_drop_slots[i].timer = 0;
        entity_prop_drop_slots[i].active_id = 0;
    }
}

void entity_spawn_prop_drop(s32 model_id, s32 drop_mode, f32 *pos, f32 *rot) {
    EntityStageDropModelSlot *extra_slots;
    EntityStageDropModelSlot *dst_slot;
    EntityPropDropSlot *drop;
    u16 extra_count;
    s32 src_idx;
    s32 drop_idx;
    f32 floor_y;

    extra_slots = (EntityStageDropModelSlot *)(s64)script_extra_model_slots;
    extra_count = stage_control->extra_slot_count;
    for (src_idx = 0; src_idx < (s32)extra_count; src_idx++) {
        if (extra_slots[src_idx].model_id == model_id) {
            break;
        }
    }

    for (drop_idx = 0; drop_idx < 0x80; drop_idx++) {
        if (entity_prop_drop_slots[drop_idx].active_id == 0) {
            break;
        }
    }

    drop = &entity_prop_drop_slots[drop_idx];
    dst_slot = drop->model_slot;
    drop->active_id = (u16)(drop_idx + 1);
    drop->mode = (u8)drop_mode;

    *dst_slot = extra_slots[src_idx];
    dst_slot->flags &= 0xFFFC;
    drop->bounce_count = 0;
    drop->bounce_pad[0] = 0;
    drop->bounce_pad[1] = 0;
    drop->bounce_pad[2] = 0;
    drop->floor_y = 0.0f;
    drop->vel_y = 0.0f;
    drop->vel_x = 0.0f;
    drop->vel_z = 0.0f;

    Vector_Copy(dst_slot->pos, pos);
    Vector_Copy(dst_slot->rot, rot);
    ModelXform_BuildWorldMatrixScaled(dst_slot, dst_slot->pos, dst_slot->rot, dst_slot->scale);

    if (drop_mode == 1) {
        if (!core_find_stage_floor_y(pos, &floor_y)) {
            floor_y = 65536.0f;
        }
        drop->floor_y = floor_y;
    }
}

void entity_update_prop_drops(void) {
    EntityStageDropModelSlot *extra_slots;
    EntityStageDropModelSlot *prop_slots;
    const u8 *stage_bits;
    u16 extra_count;
    s32 i;

    for (i = 0; i < 0x80; i++) {
        EntityPropDropSlot *drop = &entity_prop_drop_slots[i];

        if ((drop->active_id != 0) && (drop->mode == 1) && (drop->bounce_count < 5)) {
            EntityStageDropModelSlot *model_slot = drop->model_slot;

            drop->timer += 1;
            drop->vel_y += 0.3f;
            if (drop->vel_y > 30.0f) {
                drop->vel_y = 30.0f;
            }
            model_slot->pos[1] += drop->vel_y;
            model_slot->pos[0] += drop->vel_x;
            model_slot->pos[2] += drop->vel_z;
            if (model_slot->pos[1] > drop->floor_y) {
                model_slot->pos[1] = drop->floor_y;
                if (model_slot->model_id == 0xD0) {
                    drop->bounce_count = 4;
                }
                drop->bounce_count += 1;
                if (drop->bounce_count < 4) {
                    drop->vel_y *= -0.6f;
                    drop->vel_x = (f32)(0x20 - (rand() % 0x40)) * 0.05f;
                    drop->vel_z = (f32)(0x20 - (rand() % 0x40)) * 0.05f;
                }
            }
        }
    }

    extra_count = stage_control->extra_slot_count;
    extra_slots = (EntityStageDropModelSlot *)(s64)script_extra_model_slots;
    prop_slots = (EntityStageDropModelSlot *)(s64)stage_prop_model_slots;
    stage_bits = (const u8 *)stage_field_state_b + (current_stage_id * 0x10);

    for (i = 0; i < (s32)extra_count; i++) {
        EntityStageDropModelSlot *extra_slot = &extra_slots[i];
        EntityStageDropModelInfo *model_info = extra_slot->model_info;

        if (model_info->drop_kind == 2) {
            EntityStageDropModelSlot *prop_slot = &prop_slots[model_info->prop_slot_idx];
            EntityStageDropPlacement *placement = &stage_prop_placements[prop_slot->model_info->placement_idx];

            if ((placement->state_flag == 1) && !((stage_bits[i >> 3] >> (i & 7)) & 1)) {
                extra_slot->flags &= 0xFFFC;
            } else {
                extra_slot->flags |= 3;
            }
        }
    }
}
