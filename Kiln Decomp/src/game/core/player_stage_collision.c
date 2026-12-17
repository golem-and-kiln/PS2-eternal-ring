/* Player stage collision detection, step-height resolution, and camera view matrix updates. */
#include "common.h"
#include "core/player_stage_collision.h"
#include <stdint.h>

static void resolve_player_stage_collision_impl(s32 filter_zone);
static void resolve_actor_cylinders(CoreStageModelSlot *actor_slots, u16 actor_count, s32 filter_zone, s32 active_zone, f32 *probe_pos, CorePlayerCollisionAccum *accum);
static void resolve_model_slot_collisions(CoreStageModelSlot *slots, u16 slot_count, s32 filter_zone, s32 active_zone, s32 check_skip_flag, s32 record_ground_slot, f32 *probe_pos, CorePlayerCollisionAccum *accum);
static void transform_collision_vertices(sceVu0FMATRIX matrix, const sceVu0FVECTOR *src_verts, u32 vertex_count);
static void apply_ground_step_resolution(const f32 *probe_pos, const CorePlayerCollisionAccum *accum);

void core_update_player_camera_collision(void) {
    sceVu0FVECTOR neg_cam_pos;
    sceVu0FVECTOR eye_offset;
    f32 pitch_delta;
    f32 pitch;
    f32 neg_pitch;

    eye_offset[0] = 0.0f;
    eye_offset[1] = 0.0f;
    eye_offset[2] = 0.0f;
    eye_offset[3] = 1.0f;
    stage_collision_reset_flag = 0;

    if (!(player_render_work.collision_disabled & 1)) {
        game_camera.pos[1] = (player_render_work.eye_height_offset - player_render_work.height) - player_render_work.eye_drop_offset;
        if (stage_meta_table[current_stage_id].zone_collision_enabled != 0) {
            core_resolve_player_stage_collision_zoned();
        } else {
            core_resolve_player_stage_collision();
        }
    }

    if (((1.5707963705062866f - game_camera.rot[0]) * 0.5f) > 0.0f) {
        if (0.04f < player_render_work.fog_scroll_delta[0]) {
            player_render_work.fog_scroll_delta[0] = 0.04f;
        }
        pitch_delta = player_render_work.fog_scroll_delta[0] + 0.002f;
    } else {
        if (player_render_work.fog_scroll_delta[0] < -0.04f) {
            player_render_work.fog_scroll_delta[0] = -0.04f;
        }
        pitch_delta = player_render_work.fog_scroll_delta[0] - 0.002f;
    }

    player_render_work.fog_scroll_delta[0] = pitch_delta;
    pitch = game_camera.rot[0] + pitch_delta;
    game_camera.rot[0] = pitch;
    player_render_work.height -= 0.1f;

    if (3.1415927410125732f < pitch) {
        game_camera.rot[0] = pitch - 6.2831854820251465f;
    }
    if (game_camera.rot[0] < -3.1415927410125732f) {
        game_camera.rot[0] += 6.2831854820251465f;
    }
    if (3.1415927410125732f < game_camera.rot[1]) {
        game_camera.rot[1] -= 6.2831854820251465f;
    }
    if (game_camera.rot[1] < -3.1415927410125732f) {
        game_camera.rot[1] += 6.2831854820251465f;
    }

    neg_pitch = -game_camera.rot[0];
    sceVu0RotMatrixY(view_proj_matrix_a, identity_matrix, 3.1415927410125732f - game_camera.rot[1]);
    sceVu0RotMatrixX(view_proj_matrix_a, view_proj_matrix_a, neg_pitch);
    sceVu0RotMatrixZ(view_proj_matrix_a, view_proj_matrix_a, game_camera.rot[2]);
    sceVu0InversMatrix(player_render_work.camera_matrix, view_proj_matrix_a);

    neg_cam_pos[0] = -game_camera.pos[0];
    neg_cam_pos[1] = -game_camera.pos[1];
    neg_cam_pos[2] = -game_camera.pos[2];
    neg_cam_pos[3] = 1.0f;
    Vector_Copy(eye_offset, neg_cam_pos);
    eye_offset[1] = -player_render_work.eye_height_offset;

    Vector_ApplyMatrix(neg_cam_pos, view_proj_matrix_a, neg_cam_pos);
    Vector_ApplyMatrix(eye_offset, view_proj_matrix_a, eye_offset);
    sceVu0TransMatrix(camera_eye_view_matrix, view_proj_matrix_a, eye_offset);
    sceVu0TransMatrix(view_proj_matrix_a, view_proj_matrix_a, neg_cam_pos);
    sceVu0MulMatrix(world_view_matrix, screen_view_matrix, view_proj_matrix_a);
    sceVu0MulMatrix(camera_eye_view_matrix, screen_view_matrix, camera_eye_view_matrix);
}

void core_resolve_player_stage_collision(void) {
    if (player_render_work.collision_disabled & 1) {
        return;
    }
    game_work_state.prev_room_id = game_work_state.room_id;
    resolve_player_stage_collision_impl(0);
}

void core_resolve_player_stage_collision_zoned(void) {
    if (player_render_work.collision_disabled & 1) {
        return;
    }
    resolve_player_stage_collision_impl(1);
}

static void resolve_player_stage_collision_impl(s32 filter_zone) {
    sceVu0FVECTOR probe_pos;
    CorePlayerCollisionAccum accum;
    u16 slot_count;
    u16 prop_count;
    u16 actor_count;
    s32 active_zone;

    if (player_render_work.step_up_active == 0) {
        player_render_work.step_up_timer = 0;
    }
    if (player_render_work.step_down_active == 0) {
        player_render_work.step_down_timer = 0;
    }

    actor_count = stage_control->active_slots;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    active_zone = filter_zone ? (s32)game_work_state.active_zone : 0;

    accum.best_floor_y = 65536.0f;
    accum.best_actor_y = 65536.0f;
    accum.best_slot = NULL;
    accum.hit_floor = 0;
    accum.best_surface_type = 0;
    accum.player_y = player_render_work.eye_height_offset;
    accum.player_radius = player_render_work.radius;
    accum.player_height = player_render_work.height;

    probe_pos[0] = game_camera.pos[0];
    probe_pos[1] = game_camera.pos[1];
    probe_pos[2] = game_camera.pos[2];
    probe_pos[3] = 1.0f;

    resolve_actor_cylinders((CoreStageModelSlot *)(uintptr_t)stage_actor_model_slots, actor_count, filter_zone, active_zone, probe_pos, &accum);
    resolve_model_slot_collisions((CoreStageModelSlot *)(uintptr_t)stage_model_slots, slot_count, filter_zone, active_zone, 1, 1, probe_pos, &accum);
    resolve_model_slot_collisions((CoreStageModelSlot *)(uintptr_t)stage_prop_model_slots, prop_count, filter_zone, active_zone, 0, 0, probe_pos, &accum);

    apply_ground_step_resolution(probe_pos, &accum);
}

static void resolve_actor_cylinders(CoreStageModelSlot *actor_slots, u16 actor_count, s32 filter_zone, s32 active_zone, f32 *probe_pos, CorePlayerCollisionAccum *accum) {
    sceVu0FVECTOR push_dir;
    CoreStageModelSlot *slot;
    u16 remaining;
    f32 actor_y;

    if (actor_count == 0) {
        return;
    }

    slot = actor_slots;
    remaining = actor_count;
    do {
        u16 flags = slot->flags;
        if (!(flags & 4) && !(flags & 2) && !(flags & 0x20) && (slot->actor_behavior->flags & 4) &&
            (!filter_zone || ((slot->model_info->zone_flags & 1) == active_zone))) {
            probe_pos[1] = accum->player_y;
            CORE_COLLISION_SPR_RESULT->hit = 0;
            core_w45_d_cylinder_cylinder(probe_pos, slot->pos, accum->player_radius, accum->player_height, slot->radius, slot->height);
            if (CORE_COLLISION_SPR_RESULT->hit != 0) {
                actor_y = slot->pos[1];
                if (actor_y < (accum->player_y - (accum->player_height * 0.8f))) {
                    slot->pos[1] = probe_pos[1] - accum->player_height;
                } else if (!(slot->model_header->flags & 8) && (accum->player_y < (actor_y - (slot->height * 0.8f)))) {
                    accum->best_actor_y = actor_y - slot->height;
                    accum->hit_floor = 1;
                } else {
                    push_dir[0] = probe_pos[0] - slot->pos[0];
                    push_dir[1] = 0.0f;
                    push_dir[2] = probe_pos[2] - slot->pos[2];
                    push_dir[3] = 0.0f;
                    sceVu0Normalize(push_dir, push_dir);
                    Vector_Scale(push_dir, push_dir, accum->player_radius + 0.1f);
                    probe_pos[0] = CORE_COLLISION_SPR_RESULT->point[0] + push_dir[0];
                    probe_pos[2] = CORE_COLLISION_SPR_RESULT->point[2] + push_dir[2];
                }
            }
        }
        remaining--;
        slot++;
    } while (remaining != 0);
}

static void resolve_model_slot_collisions(CoreStageModelSlot *slots, u16 slot_count, s32 filter_zone, s32 active_zone, s32 check_skip_flag, s32 record_ground_slot, f32 *probe_pos, CorePlayerCollisionAccum *accum) {
    sceVu0FVECTOR push_dir;
    CoreStageModelSlot *slot;
    CoreStageCollisionMesh *coll_mesh;
    CoreStageCollisionGroup *group;
    CoreStageCollisionEntry *entry;
    s32 slot_idx;
    s32 group_remaining;
    s32 tri_remaining;
    f32 hit_y;

    if (slot_count == 0) {
        return;
    }

    slot = slots;
    for (slot_idx = 0; slot_idx < slot_count; slot_idx++, slot++) {
        if (slot->flags & 2) {
            continue;
        }
        if (check_skip_flag && (slot->flags & 0x20)) {
            continue;
        }
        if (filter_zone && ((slot->model_info->zone_flags & 1) != active_zone)) {
            continue;
        }

        coll_mesh = slot->collision_mesh;
        if (coll_mesh->vertex_count < 4U) {
            continue;
        }
        if (core_test_slot_xz_bounds(slot, probe_pos, coll_mesh->bounding_radius + accum->player_radius) != 0) {
            continue;
        }

        transform_collision_vertices(slot->matrix, coll_mesh->vertices, coll_mesh->vertex_count);

        group_remaining = coll_mesh->group_count;
        group = coll_mesh->groups;
        while (group_remaining != 0) {
            tri_remaining = (s32)group->strip_vertex_count - 2;
            entry = (CoreStageCollisionEntry *)(group + 1);
            if (entry->wall_flag == 0xFF) {
                probe_pos[1] = accum->player_y;
                do {
                    core_test_wall_triangle_collision(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr, probe_pos, accum->player_radius, accum->player_height);
                    if (CORE_COLLISION_SPR_RESULT->hit != 0) {
                        push_dir[0] = probe_pos[0] - CORE_COLLISION_SPR_RESULT->point[0];
                        push_dir[1] = 0.0f;
                        push_dir[2] = probe_pos[2] - CORE_COLLISION_SPR_RESULT->point[2];
                        push_dir[3] = 0.0f;
                        sceVu0Normalize(push_dir, push_dir);
                        Vector_Scale(push_dir, push_dir, accum->player_radius);
                        probe_pos[0] = CORE_COLLISION_SPR_RESULT->point[0] + push_dir[0];
                        probe_pos[2] = CORE_COLLISION_SPR_RESULT->point[2] + push_dir[2];
                    }
                    tri_remaining--;
                    entry++;
                } while (tri_remaining != 0);
            } else if (entry->floor_flag == 0xFF) {
                probe_pos[1] = accum->player_y - 80.0f;
                do {
                    core_w45_d_drop_onto_triangle(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr, probe_pos);
                    if (CORE_COLLISION_SPR_RESULT->hit != 0) {
                        hit_y = CORE_COLLISION_SPR_RESULT->point[1];
                        if (hit_y < accum->best_floor_y) {
                            accum->best_floor_y = hit_y;
                            accum->best_surface_type = (s32)entry->surface_type;
                            if (record_ground_slot) {
                                player_render_work.ground_slot_index = (s16)slot_idx;
                            }
                            accum->best_slot = slot;
                            accum->hit_floor = 1;
                        }
                    }
                    tri_remaining--;
                    entry++;
                } while (tri_remaining != 0);
            } else {
                entry += group_remaining;
            }
            group = (CoreStageCollisionGroup *)(entry + 2);
            group_remaining--;
        }
    }
}

static void transform_collision_vertices(sceVu0FMATRIX matrix, const sceVu0FVECTOR *src_verts, u32 vertex_count) {
    sceVu0FVECTOR *dst_verts;
    u32 i;

    dst_verts = CORE_COLLISION_SPR_VERTS;
    Vu0_LoadMatrix(matrix);
    for (i = 0; i < vertex_count; i++) {
        Vector_ApplyMatrix(dst_verts[i], matrix, (void *)src_verts[i]);
    }
}

static void apply_ground_step_resolution(const f32 *probe_pos, const CorePlayerCollisionAccum *accum) {
    CoreStageModelSlot *ground_slot;
    f32 floor_y;
    f32 delta_y;

    if (accum->hit_floor != 0) {
        floor_y = accum->best_floor_y;
        if (accum->best_actor_y < floor_y) {
            floor_y = accum->best_actor_y;
        }

        if (accum->player_y != floor_y) {
            if (accum->player_y < floor_y) {
                player_render_work.step_down_active = 0;
                player_render_work.step_down_timer = 0;
                player_render_work.target_floor_y = floor_y;
                core_step_player_up();
            } else {
                player_render_work.step_up_active = 0;
                player_render_work.step_up_timer = 0;
                player_render_work.target_floor_y = floor_y;
                core_step_player_down();
            }
            if ((accum->best_surface_type != 1) && (accum->best_surface_type != 2)) {
                player_render_work.surface_type = (s8)accum->best_surface_type;
            } else if ((accum->player_y - player_render_work.target_floor_y) > -50.0f) {
                player_render_work.surface_hazard_timer = 0x7FFF;
                game_work_state.hazard_saved_hp = game_work_state.player_hp;
                player_render_work.surface_type = (s8)accum->best_surface_type;
            }
        } else {
            player_render_work.step_up_timer = 0;
            player_render_work.step_down_active = 0;
            player_render_work.step_up_active = 0;
            player_render_work.step_down_timer = 0;
        }

        delta_y = floor_y - player_render_work.eye_height_offset;
        if (delta_y < 0.0f) {
            delta_y = -delta_y;
        }
        if (delta_y < 80.0f) {
            player_render_work.on_platform = 1;
            if (player_render_work.platform_actor != accum->best_slot) {
                Vector_Copy(player_render_work.anchor_pos, accum->best_slot->pos);
                Vector_Copy(player_render_work.anchor_rot, accum->best_slot->rot);
            }
            player_render_work.platform_actor = accum->best_slot;
        } else {
            player_render_work.on_platform = 0;
        }
    }

    game_camera.pos[0] = probe_pos[0];
    game_camera.pos[2] = probe_pos[2];
    ground_slot = &((CoreStageModelSlot *)(uintptr_t)stage_model_slots)[(u16)player_render_work.ground_slot_index];
    game_work_state.room_id = ground_slot->model_info->room_id;
}
