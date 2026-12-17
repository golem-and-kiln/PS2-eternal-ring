/* Stage model placement binding, room PVS visibility culling, actor shadow projection, and passive spell flags. */
#include "common.h"
#include "core/stage_room_and_shadows.h"

void core_bind_model_placement(void *model_ptr, void *placement_ptr) {
    CoreStageVisModelSlot *model = (CoreStageVisModelSlot *)model_ptr;
    CoreStageVisPlacement *placement = (CoreStageVisPlacement *)placement_ptr;

    model->model_info = placement;
    model->flags2 = placement->flags;
    sceVu0CopyVector(model->pos, placement->pos);
    sceVu0CopyVector(model->rot, placement->rot);
    Vector_Copy(model->scale, placement->scale);
    model->saved_scale_w = model->scale[3];
    model->scale[3] = 1.0f;
    if ((model->flags2 & CORE_STAGE_VIS_FLAG2_LIT_LIGHTING) != 0) {
        model->light_extra_a[0] = (f32)placement->light_dir[0];
        model->light_extra_a[1] = (f32)placement->light_dir[1];
        model->light_extra_a[2] = (f32)placement->light_dir[2];
        model->light_extra_a[3] = (f32)placement->light_dir[3];
        model->light_extra_b[0] = (f32)placement->light_color[0];
        model->light_extra_b[1] = (f32)placement->light_color[1];
        model->light_extra_b[2] = (f32)placement->light_color[2];
        model->light_extra_b[3] = (f32)placement->light_color[3];
    }
    ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
    model->alpha_fix = 0;
    if ((model->render_flags & CORE_STAGE_VIS_RFLAG_HAS_ANIM) != 0) {
        model->anim->active_slot = 0;
    }
}

void core_update_room_visibility(void) {
    u8 cur_room;
    u8 *room_pvs;
    CoreStageVisModelSlot *slots;
    u16 slot_count;
    s32 vis_count;
    s32 i;

    if (game_work_state.room_id == game_work_state.prev_room_id) {
        return;
    }

    cur_room = (u8)game_work_state.room_id;
    slot_count = stage_control->slot_count;
    slots = (CoreStageVisModelSlot *)(s64)stage_model_slots;
    room_pvs = stage_control->room_vis_table[cur_room];

    for (vis_count = 0; vis_count < CORE_STAGE_VIS_ROOM_PVS_MAX; vis_count++) {
        if (room_pvs[vis_count] == CORE_STAGE_VIS_ROOM_PVS_END) {
            break;
        }
    }

    if (vis_count == 0 || slot_count == 0) {
        return;
    }

    for (i = 0; i < (s32)slot_count; i++) {
        CoreStageVisModelSlot *slot = &slots[i];
        u8 slot_room = slot->model_info->room_id;

        if (slot_room == cur_room) {
            slot->flags &= (u16)~CORE_STAGE_VIS_FLAG_HIDDEN;
        } else {
            s32 vis_idx;

            for (vis_idx = 0; vis_idx < vis_count; vis_idx++) {
                if (room_pvs[vis_idx] == slot_room) {
                    break;
                }
            }
            if (vis_idx == vis_count) {
                slot->flags |= CORE_STAGE_VIS_FLAG_HIDDEN;
            } else {
                slot->flags &= (u16)~CORE_STAGE_VIS_FLAG_HIDDEN;
            }
        }
    }
}

void core_render_actor_stage_shadows(void) {
    u8 actor_culled[CORE_STAGE_VIS_MAX_VISIBLE_ACTORS];
    f32 actor_weights[CORE_STAGE_VIS_MAX_VISIBLE_ACTORS];
    f32 band_height;
    f32 inv_band_height;
    f32 band_offset;
    f32 min_weight;
    s32 model_idx;

    if (stage_visible_model_count == 0 || stage_visible_actor_count == 0) {
        return;
    }

    band_height = stage_meta_table[current_stage_id].shadow_band_height;
    inv_band_height = 1.0f / band_height;
    band_offset = stage_meta_table[current_stage_id].shadow_band_offset;

    if (stage_visible_model_count > 0) {
        min_weight = stage_shadow_min_weight;
        for (model_idx = 0; model_idx < stage_visible_model_count; model_idx++) {
            CoreStageVisModelSlot *model = stage_visible_model_ptrs[model_idx];
            f32 band_top_y = model->pos[1] + band_offset;
            f32 mesh_radius = model->hmd_data->bounding_radius;
            s32 culled_count = 0;
            s32 actor_idx;

            for (actor_idx = stage_visible_actor_count - 1; actor_idx >= 0; actor_idx--) {
                CoreStageVisActorSlot *actor_slot = stage_visible_actor_ptrs[actor_idx];
                CoreStageVisModelSlot *actor_model = actor_slot->actor;
                f32 actor_scale;
                f32 shadow_weight;

                if ((actor_model->flags & CORE_STAGE_VIS_ACTOR_NO_SHADOW) != 0) {
                    actor_culled[actor_idx] = 1;
                    culled_count++;
                    continue;
                }

                actor_culled[actor_idx] = (band_top_y < actor_model->pos[1]) ? 1 : 0;
                if (actor_culled[actor_idx] != 0) {
                    culled_count++;
                    continue;
                }

                actor_culled[actor_idx] = ((band_top_y + band_height) < actor_model->pos[1]) ? 1 : 0;
                if (actor_culled[actor_idx] != 0) {
                    culled_count++;
                    continue;
                }

                if (actor_slot->target_floor_y < game_camera.pos[1]) {
                    actor_culled[actor_idx] = 1;
                    culled_count++;
                    continue;
                }

                actor_scale = actor_model->enemy_def->min_scale_threshold;
                if (actor_scale < CORE_STAGE_VIS_MIN_ACTOR_SCALE) {
                    actor_culled[actor_idx] = 1;
                    culled_count++;
                    continue;
                }

                actor_culled[actor_idx] = (u8)core_test_slot_xz_bounds(
                    model, actor_model->pos, (actor_scale * CORE_STAGE_VIS_SHADOW_RANGE_PAD) + mesh_radius);
                if (actor_culled[actor_idx] != 0) {
                    culled_count++;
                    continue;
                }

                shadow_weight = actor_scale *
                                (band_height - (actor_slot->target_floor_y - actor_model->pos[1])) *
                                inv_band_height;
                actor_weights[actor_idx] = shadow_weight;
                if (shadow_weight < min_weight) {
                    actor_culled[actor_idx] = 1;
                    culled_count++;
                }
            }

            if (culled_count != stage_visible_actor_count) {
                CoreStageVisModelSlot *linked_model = model->linked_model;

                for (actor_idx = stage_visible_actor_count - 1; actor_idx >= 0; actor_idx--) {
                    if (actor_culled[actor_idx] == 0) {
                        gfx_draw_projected_shadow(linked_model, stage_visible_actor_ptrs[actor_idx]->actor,
                                                  actor_weights[actor_idx]);
                    }
                }
            }
        }
    }

    sceGsSyncPath(0, 0);
}

void core_recalc_equipped_ring_flags(void) {
    s32 i;

    game_work_state.mode_flags = 0;
    for (i = 5; i < 10; i++) {
        switch (game_work_state.equipped_spells[i]) {
        case 0x12:
            game_work_state.mode_flags |= 0x0001U;
            break;
        case 0x13:
            game_work_state.mode_flags |= 0x0002U;
            break;
        case 0x14:
            game_work_state.mode_flags |= 0x0004U;
            break;
        case 0x26:
            game_work_state.mode_flags |= 0x0008U;
            break;
        case 0x27:
            game_work_state.mode_flags |= 0x0010U;
            break;
        case 0x28:
            game_work_state.mode_flags |= 0x0020U;
            break;
        case 0x3A:
            game_work_state.mode_flags |= 0x0040U;
            break;
        case 0x3B:
            game_work_state.mode_flags |= 0x0100U;
            break;
        case 0x3C:
            game_work_state.mode_flags |= 0x0200U;
            break;
        case 0x4E:
            game_work_state.mode_flags |= 0x0400U;
            break;
        case 0x4F:
            game_work_state.mode_flags |= 0x0800U;
            break;
        case 0x50:
            game_work_state.mode_flags |= 0x1000U;
            break;
        case 0x5A:
            game_work_state.mode_flags |= 0x2000U;
            break;
        case 0x64:
            game_work_state.mode_flags |= 0x4000U;
            break;
        default:
            break;
        }
    }
}
