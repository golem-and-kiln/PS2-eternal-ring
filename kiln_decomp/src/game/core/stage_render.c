/* Stage model culling, transform/lighting matrix setup, and main scene render passes. */
#include "common.h"
#include "core/stage_render.h"

static void build_static_part_matrices(StageRenderModelSlot *slot) {
    s32 part_idx;

    for (part_idx = 0; part_idx < (s32)slot->part_count; part_idx++) {
        StageRenderPartNode *part = &slot->part_nodes[part_idx];

        ModelXform_BuildPartMatrix(slot, part, part->mat);
        Matrix_Multiply(part->mat, slot->world_mat, part->mat);
    }
}

static void build_hierarchical_part_matrices(StageRenderModelSlot *slot) {
    s32 part_idx;
    s32 part_count = (s32)slot->part_count;

    for (part_idx = 0; part_idx < part_count; part_idx++) {
        StageRenderPartNode *part = &slot->part_nodes[part_idx];

        ModelXform_BuildPartMatrix(slot, part, part->mat);
    }
    for (part_idx = 0; part_idx < part_count; part_idx++) {
        core_propagate_part_matrix(&slot->part_nodes[part_idx]);
    }
    for (part_idx = 0; part_idx < part_count; part_idx++) {
        StageRenderPartNode *part = &slot->part_nodes[part_idx];

        Matrix_Multiply(part->mat, slot->world_mat, part->mat);
    }
}

static void submit_slot_vif1_packet(StageRenderModelSlot *slot, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat,
                                    s32 check_lit_flag) {
    if (check_lit_flag && (slot->flags2 & STAGE_RENDER_FLAG2_LIT_VIEW) != 0) {
        core_send_vif1_lit_model_packet(slot->omd_packet_end, &world_view_matrix, light_mat, color_mat,
                                       slot->light_extra_a, slot->light_extra_b, slot);
    } else {
        core_send_vif1_model_packet(slot->omd_packet_end, light_mat, color_mat, slot);
    }
}

static void render_static_slot(StageRenderModelSlot *slot, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat,
                               s32 check_lit_flag) {
    ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
    build_static_part_matrices(slot);
    LightMatrix_BuildScaled(slot, light_mat, color_mat);
    submit_slot_vif1_packet(slot, light_mat, color_mat, check_lit_flag);
}

void core_render_stage_models(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    StageRenderModelSlot *visible_actors[STAGE_RENDER_MAX_VISIBLE_ACTORS];
    StageRenderControl *ctrl;
    StageRenderModelSlot *stage_slots;
    StageRenderModelSlot *prop_slots;
    StageRenderModelSlot *extra_slots;
    StageRenderModelSlot *actor_slots;
    u16 slot_count;
    u16 prop_count;
    u16 actor_count;
    u16 extra_count;
    u8 cull_enabled;
    f32 cull_dist;
    s8 layer_filter;
    s32 visible_actor_count;
    s32 i;

    gfx_init_gs_scene_state();

    ctrl = stage_control;
    cull_enabled = ctrl->cull_enabled;
    slot_count = ctrl->slot_count;
    prop_count = ctrl->prop_count;
    actor_count = ctrl->active_slots;
    extra_count = ctrl->extra_count;

    cull_dist = (f32)ctrl->cull_distance_steps * STAGE_RENDER_CULL_STEP_SCALE;
    stage_cull_distance = cull_dist;
    stage_cull_distance_sq = cull_dist * cull_dist;
    Vector_Copy(stage_default_fog_terms, ctrl->fog_vec);
    stage_visible_model_count = 0;

    layer_filter = game_work_state.render_layer_flag;
    sceGsSyncPath(0, 0);

    stage_slots = (StageRenderModelSlot *)(s64)stage_model_slots;
    for (i = 0; i < (s32)slot_count; i++) {
        StageRenderModelSlot *slot = &stage_slots[i];

        if ((slot->flags & (STAGE_RENDER_FLAG_INACTIVE | STAGE_RENDER_FLAG_HIDDEN)) != 0 ||
            (slot->flags2 & STAGE_RENDER_FLAG2_DISABLED) != 0 ||
            (s32)(slot->model_info->render_layer_flags & 1) != (s32)layer_filter) {
            continue;
        }
        if (cull_enabled != 0 && gfx_cull_stage_model_frustum(slot) != 0) {
            continue;
        }
        stage_visible_model_ptrs[stage_visible_model_count++] = slot;
        render_static_slot(slot, light_mat, color_mat, 1);
    }

    prop_slots = (StageRenderModelSlot *)(s64)stage_prop_model_slots;
    for (i = 0; i < (s32)prop_count; i++) {
        StageRenderModelSlot *slot = &prop_slots[i];

        if ((slot->flags & STAGE_RENDER_FLAG_INACTIVE) != 0 ||
            (slot->flags2 & STAGE_RENDER_FLAG2_DISABLED) != 0 ||
            (s32)(slot->model_info->render_layer_flags & 1) != (s32)layer_filter) {
            continue;
        }
        if (cull_enabled != 0 && gfx_cull_prop_model_frustum(slot) != 0) {
            continue;
        }
        render_static_slot(slot, light_mat, color_mat, 1);
    }

    extra_slots = (StageRenderModelSlot *)(s64)script_extra_model_slots;
    for (i = 0; i < (s32)extra_count; i++) {
        StageRenderModelSlot *slot = &extra_slots[i];
        StageRenderModelInfo *info;

        if ((slot->flags & STAGE_RENDER_FLAG_INACTIVE) != 0 ||
            (slot->flags2 & STAGE_RENDER_FLAG2_DISABLED) != 0) {
            continue;
        }
        info = slot->model_info;
        if ((s32)(info->render_layer_flags & 1) != (s32)layer_filter) {
            continue;
        }
        if (info->require_mode_flag != 0 &&
            (game_work_state.mode_flags & STAGE_RENDER_MODE_EXTRA_VISIBLE) == 0) {
            continue;
        }
        if (cull_enabled != 0 && gfx_cull_stage_model_frustum(slot) != 0) {
            continue;
        }
        render_static_slot(slot, light_mat, color_mat, 1);
    }

    for (i = 0; i < STAGE_RENDER_PROP_DROP_COUNT; i++) {
        StageRenderPropDropSlot *drop = &entity_prop_drop_slots[i];

        if (drop->active_id != 0) {
            StageRenderModelSlot *slot = drop->model_slot;

            if (cull_enabled == 0 || gfx_cull_stage_model_frustum(slot) == 0) {
                render_static_slot(slot, light_mat, color_mat, 0);
            }
        }
    }

    if (ctrl->has_vram_pair_chunk != 0) {
        sceGsSyncPath(0, 0);
        tex_ops_a_load_vram_half(2);
    }

    visible_actor_count = 0;
    actor_slots = (StageRenderModelSlot *)(s64)stage_actor_model_slots;
    for (i = 0; i < (s32)actor_count; i++) {
        StageRenderModelSlot *slot = &actor_slots[i];

        if ((slot->flags & (STAGE_RENDER_FLAG_INACTIVE | STAGE_RENDER_FLAG_HIDDEN)) != 0 ||
            (slot->flags2 & STAGE_RENDER_FLAG2_DISABLED) != 0 ||
            (slot->actor_data->state_flags & STAGE_RENDER_ACTOR_HIDDEN_FLAG) != 0) {
            continue;
        }
        if ((s32)(slot->model_info->render_layer_flags & 1) == (s32)layer_filter &&
            (slot->flags & STAGE_RENDER_FLAG_FORCE_HIDE) == 0) {
            visible_actors[visible_actor_count++] = slot;
        }
    }

    stage_visible_actor_count = 0;
    for (i = 0; i < visible_actor_count; i++) {
        StageRenderModelSlot *slot = visible_actors[i];

        if ((slot->render_flags & STAGE_RENDER_RFLAG_SPECIAL_PASS) != 0 ||
            gfx_cull_small_model_frustum(slot) != 0) {
            continue;
        }
        stage_visible_actor_ptrs[stage_visible_actor_count++] = slot->actor_data;
        ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
        build_hierarchical_part_matrices(slot);
        gfx_build_model_light_matrices(slot, light_mat, color_mat);
        submit_slot_vif1_packet(slot, light_mat, color_mat, 1);
    }

    if (ctrl->has_vram_pair_chunk != 0) {
        tex_ops_a_load_vram_half(3);
    }

    for (i = 0; i < visible_actor_count; i++) {
        StageRenderModelSlot *slot = visible_actors[i];

        if ((slot->render_flags & STAGE_RENDER_RFLAG_SPECIAL_PASS) == 0 ||
            gfx_cull_small_model_frustum(slot) != 0) {
            continue;
        }
        stage_visible_actor_ptrs[stage_visible_actor_count++] = slot->actor_data;
        ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
        build_hierarchical_part_matrices(slot);
        if (tex_ops_b_check_depth_cull(slot) != 0) {
            if ((slot->flags2 & STAGE_RENDER_FLAG2_VU0_TEXTURED) != 0) {
                core_render_vu0_model_lit_envmap(slot, 1, STAGE_RENDER_VU0_TEX_PRIM_TAG);
            } else {
                core_render_op2_model(slot, 1);
            }
        } else {
            gfx_build_model_light_matrices(slot, light_mat, color_mat);
            core_send_vif1_model_packet(slot->omd_packet_end, light_mat, color_mat, slot);
        }
    }

    if (ctrl->has_overlay_model != 0) {
        sceGsSyncPath(0, 0);
        gfx_draw_sky_dome_model(&stage_env_overlay_model, 1);
    }
}
