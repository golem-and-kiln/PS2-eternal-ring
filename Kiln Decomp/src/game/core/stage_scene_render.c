/* Stage scene overlay render pass, lighting/clear setup, and model slot allocation. */
#include "common.h"
#include "core/stage_scene_render.h"

static void build_static_part_matrices(StageSceneModelSlot *slot) {
    s32 part_idx;

    for (part_idx = 0; part_idx < (s32)slot->part_count; part_idx++) {
        StageScenePartNode *part = &slot->part_nodes[part_idx];

        ModelXform_BuildPartMatrix(slot, part, part->mat);
        Matrix_Multiply(part->mat, slot->world_mat, part->mat);
    }
}

static void submit_slot_vif1_packet(StageSceneModelSlot *slot, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat) {
    if ((slot->flags2 & STAGE_SCENE_FLAG2_LIT_VIEW) != 0) {
        core_send_vif1_lit_model_packet(slot->omd_packet_end, &world_view_matrix, light_mat, color_mat,
                                       slot->light_extra_a, slot->light_extra_b, slot);
    } else {
        core_send_vif1_model_packet(slot->omd_packet_end, light_mat, color_mat, slot);
    }
}

static void submit_actor_vif1_pass(StageSceneModelSlot *slot, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat) {
    gfx_build_model_light_matrices(slot, light_mat, color_mat);
    sceGsSyncPath(0, 0);
    gfx_set_gs_test(1, 2, 0xFF, 0, 0, 0, 1, 3, 1);

    if ((slot->flags & STAGE_SCENE_FLAG_ALPHA_FIX) != 0) {
        gfx_set_gs_alpha(1, 0, 2, 0, slot->alpha_fix, 1);
    } else {
        gfx_set_gs_alpha(0, 2, 0, 1, 0x40, 1);
    }

    submit_slot_vif1_packet(slot, light_mat, color_mat);
}

static void draw_quadrant_fade_wipe(s32 outer_rgb, s32 inner_rgb) {
    s32 coords[3][4];
    s32 rgba[3][4];
    s32 tex_uv[4][4];
    s32 row_idx;
    s32 col_idx;

    gfx_set_gs_alpha(0, 2, 0, 1, 0, 1);
    sceGsSyncPath(0, 0);

    for (row_idx = 0; row_idx < 2; row_idx++) {
        for (col_idx = 0; col_idx < 2; col_idx++) {
            if (row_idx != 0) {
                coords[0][0] = 0x9400;
                coords[0][1] = 0x8700;
            } else {
                coords[0][0] = 0x6C00;
                coords[0][1] = 0x7900;
            }

            if (col_idx != 0) {
                coords[1][0] = 0x6C00;
                coords[1][1] = 0x8700;
            } else {
                coords[1][0] = 0x9400;
                coords[1][1] = 0x7900;
            }

            coords[0][2] = STAGE_SCENE_WIPE_Z;
            coords[0][3] = 0;
            coords[1][2] = STAGE_SCENE_WIPE_Z;
            coords[1][3] = 0;
            coords[2][0] = 0x8000;
            coords[2][1] = 0x8000;
            coords[2][2] = STAGE_SCENE_WIPE_Z;
            coords[2][3] = 0;

            rgba[0][0] = inner_rgb;
            rgba[0][1] = inner_rgb;
            rgba[0][2] = inner_rgb;
            rgba[0][3] = 0x80;
            rgba[1][0] = inner_rgb;
            rgba[1][1] = inner_rgb;
            rgba[1][2] = inner_rgb;
            rgba[1][3] = 0x80;
            rgba[2][0] = outer_rgb;
            rgba[2][1] = outer_rgb;
            rgba[2][2] = outer_rgb;
            rgba[2][3] = 0x80;

            gfx_draw_textured_tri_spr(&rgba[0][0], &coords[0][0], 0, &tex_uv[0][0], STAGE_SCENE_WIPE_PRIM_TAG);
        }
    }
}

void core_render_stage_scene(s32 stage_id) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    StageSceneControl *ctrl = stage_control;
    StageSceneEnv *stage_env = &ctrl->env;
    StageSceneModelSlot *stage_slots;
    StageSceneModelSlot *prop_slots;
    StageSceneModelSlot *actor_slots;
    u16 slot_count = ctrl->slot_count;
    u16 prop_count = ctrl->prop_count;
    s32 actor_count = (s32)ctrl->active_slots;
    u8 cull_enabled = stage_env->cull_enabled;
    s32 layer_filter = (s32)game_work_state.render_layer_flag;
    s32 pulse_green;
    s32 pulse_yellow;
    s32 pulse_magenta;
    s32 pulse_white;
    s32 fade_mode;
    s32 fade_alpha;
    s32 outer_rgb;
    s32 inner_rgb;
    s32 clamped_rgb;
    s32 inv_rgb;
    s32 part_idx;
    s32 i;

    (void)stage_id;
    sceGsSyncPath(0, 0);
    gfx_set_gs_alpha(1, 0, 2, 0, 0x40, 1);
    gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);

    stage_slots = (StageSceneModelSlot *)(s64)stage_model_slots;
    for (i = 0; i < (s32)slot_count; i++) {
        StageSceneModelSlot *slot = &stage_slots[i];

        if ((slot->flags & (STAGE_SCENE_FLAG_INACTIVE | STAGE_SCENE_FLAG_HIDDEN)) != 0 ||
            (s32)(slot->model_info->render_layer_flags & 1) != layer_filter ||
            (slot->flags2 & STAGE_SCENE_FLAG2_OVERLAY_PASS) == 0) {
            continue;
        }
        if (cull_enabled != 0 && gfx_cull_stage_model_frustum(slot) != 0) {
            continue;
        }
        stage_visible_model_ptrs[stage_visible_model_count++] = slot;
        ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
        build_static_part_matrices(slot);
        LightMatrix_BuildScaled(slot, light_mat, color_mat);
        submit_slot_vif1_packet(slot, light_mat, color_mat);
    }

    prop_slots = (StageSceneModelSlot *)(s64)stage_prop_model_slots;
    for (i = 0; i < (s32)prop_count; i++) {
        StageSceneModelSlot *slot = &prop_slots[i];

        if ((slot->flags & STAGE_SCENE_FLAG_INACTIVE) != 0 ||
            (s32)(slot->model_info->render_layer_flags & 1) != layer_filter ||
            (slot->flags2 & STAGE_SCENE_FLAG2_OVERLAY_PASS) == 0) {
            continue;
        }
        if (cull_enabled != 0 && gfx_cull_prop_model_frustum(slot) != 0) {
            continue;
        }
        ModelXform_BuildInstanceMatrix(slot);
        build_static_part_matrices(slot);
        LightMatrix_BuildScaled(slot, light_mat, color_mat);
        submit_slot_vif1_packet(slot, light_mat, color_mat);
    }

    actor_slots = (StageSceneModelSlot *)(s64)stage_actor_model_slots;
    for (i = 0; i < actor_count; i++) {
        StageSceneModelSlot *slot = &actor_slots[i];

        if ((slot->flags & (STAGE_SCENE_FLAG_INACTIVE | STAGE_SCENE_FLAG_HIDDEN)) != 0 ||
            (s32)(slot->model_info->render_layer_flags & 1) != layer_filter ||
            (slot->actor_data->state_flags & STAGE_SCENE_ACTOR_HIDDEN_FLAG) != 0 ||
            (slot->flags2 & STAGE_SCENE_FLAG2_OVERLAY_PASS) == 0 ||
            (slot->flags & STAGE_SCENE_FLAG_FORCE_HIDE) != 0 ||
            gfx_cull_small_model_frustum(slot) != 0) {
            continue;
        }

        ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
        for (part_idx = 0; part_idx < (s32)slot->part_count; part_idx++) {
            StageScenePartNode *part = &slot->part_nodes[part_idx];

            ModelXform_BuildPartMatrix(slot, part, part->mat);
        }
        for (part_idx = 0; part_idx < (s32)slot->part_count; part_idx++) {
            core_propagate_part_matrix(&slot->part_nodes[part_idx]);
        }
        for (part_idx = 0; part_idx < (s32)slot->part_count; part_idx++) {
            StageScenePartNode *part = &slot->part_nodes[part_idx];

            Matrix_Multiply(part->mat, slot->world_mat, part->mat);
        }

        if ((slot->render_flags & STAGE_SCENE_RFLAG_SPECIAL_PASS) == 0) {
            submit_actor_vif1_pass(slot, light_mat, color_mat);
        } else if (tex_ops_b_check_depth_cull(slot) != 0) {
            sceGsSyncPath(0, 0);
            gfx_set_gs_test(1, 2, 0xFF, 0, 0, 0, 1, 3, 1);

            if ((slot->flags2 & STAGE_SCENE_FLAG2_VU0_TEXTURED) != 0) {
                gfx_set_gs_alpha(1, 0, 2, 0, slot->alpha_fix, 1);
                core_render_vu0_model_lit_envmap(slot, 1, STAGE_SCENE_VU0_TEX_PRIM_TAG);
            } else {
                if ((slot->flags & STAGE_SCENE_FLAG_ALPHA_FIX) != 0) {
                    gfx_set_gs_alpha(1, 0, 2, 0, slot->alpha_fix, 1);
                } else {
                    gfx_set_gs_alpha(0, 2, 2, 1, 0xA0, 1);
                    gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
                }
                core_render_op2_model(slot, 1);
            }
        } else {
            submit_actor_vif1_pass(slot, light_mat, color_mat);
        }
    }

    sceGsSyncPath(0, 0);
    gfx_set_gs_alpha(0, 2, 0, 1, 0, 2);
    gfx_set_gs_test(1, 2, 0xFF, 1, 0, 0, 1, 3, 2);
    pulse_white = 0;
    pulse_magenta = 0;
    pulse_yellow = 0;
    pulse_green = 0;
    gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 2);

    if (game_work_state.damage_flash_timer != 0) {
        ui_draw_damage_flash_and_shake();
    }

    switch (game_work_state.overlay_queue[0]) {
    case 1:
        pulse_green = (s32)game_work_state.overlay_queue[0];
        if (game_work_state.cooldown_timers[0] == 0) {
            stage_shift_overlay_queue();
        }
        break;
    case 2:
        pulse_yellow = 1;
        if (game_work_state.cooldown_timers[1] == 0) {
            stage_shift_overlay_queue();
        }
        break;
    case 4:
        pulse_magenta = 1;
        if (game_work_state.cooldown_timers[3] == 0) {
            stage_shift_overlay_queue();
        }
        break;
    case 3:
        pulse_white = 1;
        if (game_work_state.cooldown_timers[2] == 0) {
            stage_shift_overlay_queue();
        }
        break;
    default:
        break;
    }

    if (game_work_state.cooldown_timers[0] != 0) {
        ui_update_poison_overlay_and_drain(pulse_green);
    }
    if (game_work_state.cooldown_timers[1] != 0) {
        ui_w28_j_draw_pulse_yellow(pulse_yellow);
    }
    if (game_work_state.cooldown_timers[3] != 0) {
        ui_w28_j_draw_pulse_magenta(pulse_magenta);
    }
    if (game_work_state.cooldown_timers[2] != 0) {
        ui_draw_status_pulse_gray(pulse_white);
    }

    gfx_set_gs_alpha(0, 2, 0, 1, 0, 2);
    gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 2);

    if (stage_env->prim_mode != 0) {
        gfx_render_fogged_scene_draw_queue(stage_env);
    } else {
        gfx_render_scene_draw_queue(stage_env);
    }

    sceGsSyncPath(0, 0);
    stage_post_scene_callbacks[current_stage_id]();
    gfx_set_gs_test(1, 2, 0xFF, 1, 0, 0, 1, 1, 1);

    if (player_render_work.death_fade_trigger != 0) {
        game_work_state.fade_mode = 3;
        game_work_state.clock_pause_b = 1;
    }

    gfx_set_gs_test(0, 0, 0xFF, 1, 0, 0, 1, 1, 2);
    fade_mode = (s32)game_work_state.fade_mode;
    switch (fade_mode) {
    case 1:
        gfx_set_gs_alpha(2, 0, 0, 1, 0x80, 2);
        fade_alpha = (s32)game_work_state.fade_alpha + (s32)game_work_state.fade_speed;
        game_work_state.fade_alpha = (fade_alpha >= 0xFF) ? 0xFF : (s16)fade_alpha;
        clamped_rgb = (s32)game_work_state.fade_alpha;
        Sprite_DrawFullscreenQuad(clamped_rgb, clamped_rgb, clamped_rgb, 0x80);
        sceGsSyncPath(0, 0);
        break;
    case 2:
        gfx_set_gs_alpha(2, 0, 0, 1, 0x80, 2);
        fade_alpha = (s32)game_work_state.fade_alpha + (s32)game_work_state.fade_speed;
        if (fade_alpha >= 0xFF) {
            game_work_state.fade_mode = 0;
            game_work_state.fade_alpha = 0xFF;
        } else {
            game_work_state.fade_alpha = (s16)fade_alpha;
        }
        inv_rgb = 0xFF - (s32)game_work_state.fade_alpha;
        Sprite_DrawFullscreenQuad(inv_rgb, inv_rgb, inv_rgb, 0x80);
        sceGsSyncPath(0, 0);
        break;
    case 3:
        gfx_set_gs_alpha(2, 0, 0, 1, 0x80, 2);
        fade_alpha = (s32)game_work_state.fade_alpha + 1;
        if (fade_alpha >= 0xA1) {
            fade_alpha += 2;
        }
        game_work_state.fade_alpha = (s16)fade_alpha;
        clamped_rgb = (fade_alpha >= 0xFF) ? 0xFF : fade_alpha;
        Sprite_DrawFullscreenQuad(0, clamped_rgb, clamped_rgb, 0x80);
        sceGsSyncPath(0, 0);
        Sprite_DrawFullscreenQuad(clamped_rgb, clamped_rgb, clamped_rgb, 0x80);
        sceGsSyncPath(0, 0);
        if ((s32)game_work_state.fade_alpha >= 0x200) {
            game_work_state.cam_anchor_flag_b = (s8)fade_mode;
        }
        break;
    case 4:
        fade_alpha = (s32)game_work_state.fade_alpha + (s32)game_work_state.fade_speed;
        game_work_state.fade_alpha = (s16)fade_alpha;
        outer_rgb = (fade_alpha <= 0) ? 0 : fade_alpha;
        if (outer_rgb >= 0xFF) {
            outer_rgb = 0xFF;
        }
        inner_rgb = fade_alpha - 0xFF;
        if (inner_rgb <= 0) {
            inner_rgb = 0;
        }
        if (inner_rgb >= 0xFF) {
            inner_rgb = 0xFF;
        }
        draw_quadrant_fade_wipe(outer_rgb, inner_rgb);
        sceGsSyncPath(0, 0);
        break;
    case 5:
        gfx_set_gs_alpha(0, 2, 0, 1, 0x80, 2);
        fade_alpha = (s32)game_work_state.fade_alpha + (s32)game_work_state.fade_speed;
        if (fade_alpha >= 0xFF) {
            game_work_state.fade_mode = 0;
            game_work_state.fade_alpha = 0xFF;
        } else {
            game_work_state.fade_alpha = (s16)fade_alpha;
        }
        inv_rgb = 0xFF - (s32)game_work_state.fade_alpha;
        Sprite_DrawFullscreenQuad(inv_rgb, inv_rgb, inv_rgb, 0x80);
        sceGsSyncPath(0, 0);
        break;
    case 6:
        fade_alpha = (s32)game_work_state.fade_alpha + (s32)game_work_state.fade_speed;
        game_work_state.fade_alpha = (s16)fade_alpha;
        outer_rgb = (fade_alpha <= 0) ? 0 : fade_alpha;
        if (outer_rgb >= 0xFF) {
            outer_rgb = 0xFF;
        }
        inner_rgb = fade_alpha - 0xFF;
        if (inner_rgb <= 0) {
            inner_rgb = 0;
        }
        if (inner_rgb >= 0xFF) {
            if (inner_rgb >= 0x190) {
                game_work_state.fade_speed = 2;
                game_work_state.fade_mode = 5;
                game_work_state.fade_alpha = 0;
            }
            inner_rgb = 0xFF;
        }
        draw_quadrant_fade_wipe(outer_rgb, inner_rgb);
        sceGsSyncPath(0, 0);
        break;
    case 0:
        game_work_state.fade_alpha = 0;
        break;
    default:
        break;
    }

    if (game_work_state.letterbox_enabled != 0) {
        gfx_draw_letterbox_bars(game_work_state.letterbox_top, game_work_state.letterbox_bottom);
    }
}

u8 *core_init_stage_lighting_env(u8 *arena_tail) {
    StageSceneControl *stage_ctrl = memory_arena->stage_ctrl;
    StageSceneEnv *stage_env = &stage_ctrl->env;
    u64 clear_rgbaq = (u64)stage_env->clear_color[0]
                    | ((u64)stage_env->clear_color[1] << 8)
                    | ((u64)stage_env->clear_color[2] << 16)
                    | ((u64)0x80 << 24)
                    | ((u64)1 << 32);
    s32 row_idx;

    game_dbuff.clear0.rgbaq = clear_rgbaq;
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;

    for (row_idx = 0; row_idx < 3; row_idx++) {
        s32 col_idx;

        for (col_idx = 0; col_idx < 4; col_idx++) {
            entity_color_matrix[row_idx][col_idx] = stage_env->color_rows[row_idx][col_idx];
        }
    }
    if (stage_env->ambient_enabled != 0) {
        entity_color_matrix[3][0] = stage_env->ambient_color[0];
        entity_color_matrix[3][1] = stage_env->ambient_color[1];
        entity_color_matrix[3][2] = stage_env->ambient_color[2];
    } else {
        entity_color_matrix[3][0] = 0.0f;
        entity_color_matrix[3][1] = 0.0f;
        entity_color_matrix[3][2] = 0.0f;
    }

    for (row_idx = 0; row_idx < 4; row_idx++) {
        Vector_Copy(stage_saved_light_dir_matrix[row_idx], model_light_dir_matrix[row_idx]);
    }
    for (row_idx = 0; row_idx < 4; row_idx++) {
        Vector_Copy(stage_saved_color_matrix[row_idx], entity_color_matrix[row_idx]);
    }

    for (row_idx = 0; row_idx < 3; row_idx++) {
        s32 col_idx;

        for (col_idx = 0; col_idx < 4; col_idx++) {
            model_light_dir_matrix[row_idx][col_idx] = stage_env->light_dir_rows[row_idx][col_idx];
        }
    }
    Vector_Copy(stage_default_clear_color, stage_env->clear_color);
    Vector_Copy(stage_default_fog_vec, stage_env->fog_vec);
    Vector_CopyQuadword(stage_default_fog_rgb, stage_env->fog_rgb);
    stage_tex_alt_bank_active = 0;
    return arena_tail;
}

u8 *core_alloc_stage_model_slots(u8 *arena_tail) {
    StageSceneControl *stage_ctrl = memory_arena->stage_ctrl;
    u16 slot_count = stage_ctrl->slot_count;
    u16 prop_count = stage_ctrl->prop_count;
    u16 actor_count = stage_ctrl->active_slots;
    u16 extra_count = stage_ctrl->extra_count;
    u8 *cursor = arena_tail;
    StageSceneModelSlot *stage_slots;
    StageSceneModelSlot *linked_slots;
    s32 i;

    memory_arena->stage_models = (StageSceneModelSlot *)cursor;
    cursor += (s32)slot_count * STAGE_SCENE_MODEL_SLOT_STRIDE;
    memory_arena->prop_models = (StageSceneModelSlot *)cursor;
    cursor += (s32)prop_count * STAGE_SCENE_MODEL_SLOT_STRIDE;
    memory_arena->actor_models = (StageSceneModelSlot *)cursor;
    cursor += (s32)actor_count * STAGE_SCENE_MODEL_SLOT_STRIDE;
    memory_arena->extra_models = (StageSceneModelSlot *)cursor;
    cursor += (s32)extra_count * STAGE_SCENE_MODEL_SLOT_STRIDE;
    memory_arena->linked_stage_models = (StageSceneModelSlot *)cursor;
    cursor += (s32)slot_count * STAGE_SCENE_MODEL_SLOT_STRIDE;
    memory_arena->linked_actor_models = (StageSceneModelSlot *)cursor;
    cursor += (s32)actor_count * STAGE_SCENE_MODEL_SLOT_STRIDE;

    Memory_ZeroWords(memory_arena->stage_models, (s32)slot_count * STAGE_SCENE_MODEL_SLOT_WORDS);
    Memory_ZeroWords(memory_arena->prop_models, (s32)prop_count * STAGE_SCENE_MODEL_SLOT_WORDS);
    Memory_ZeroWords(memory_arena->actor_models, (s32)actor_count * STAGE_SCENE_MODEL_SLOT_WORDS);
    Memory_ZeroWords(memory_arena->extra_models, (s32)actor_count * STAGE_SCENE_MODEL_SLOT_WORDS);

    stage_slots = memory_arena->stage_models;
    linked_slots = memory_arena->linked_stage_models;
    for (i = 0; i < (s32)slot_count; i++) {
        stage_slots[i].linked_model = &linked_slots[i];
    }

    return cursor;
}

void core_switch_stage_tex_bank(s32 bank_mode) {
    if (bank_mode == 1) {
        Texture_UploadTableAll(memory_arena->tex_table_ptr);
        tex_ops_a_store_vram_pair(0);
        stage_tex_alt_bank_active = 0;
        return;
    }
    Texture_UploadTableAll(memory_arena->tex_end_ptr);
    tex_ops_a_store_vram_pair(0);
    stage_tex_alt_bank_active = 1;
}
