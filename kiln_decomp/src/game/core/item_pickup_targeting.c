/* Bounds and swept-cylinder collision tests and camera-targeted pickup pull/collection. */
#include "common.h"
#include "core/item_pickup_targeting.h"
#include "math/vu0.h"
#include <math.h>
#include <stdint.h>

static f32 wrap_angle_pi(f32 angle);
static void transform_pickup_mesh_vertices(sceVu0FMATRIX matrix, sceVu0FVECTOR *src_verts, u32 vertex_count);
static void try_select_pickup_target(CorePickupModelSlot *slot, f32 *origin, f32 min_y_diff, f32 max_y_diff, u8 slot_idx, s32 is_drop);
static void show_pickup_notification(s32 item_id, CorePickupModelInfo *model_info);
static void update_pickup_yaw(CorePickupModelSlot *slot, s32 snap_if_close);
static void grant_collected_pickup(CorePickupModelSlot *slot, s32 item_id);

s32 core_test_slot_xz_bounds(void *slot, f32 *point, f32 radius) {
    CorePickupModelSlot *model_slot;
    f32 delta_x;
    f32 delta_z;
    f32 neg_radius;

    model_slot = (CorePickupModelSlot *)slot;
    delta_x = point[0] - model_slot->pos[0];
    delta_z = point[2] - model_slot->pos[2];
    if (radius < delta_x) {
        return 1;
    }

    neg_radius = -radius;
    if ((delta_x < neg_radius) || (radius < delta_z) || (delta_z < neg_radius)) {
        return 1;
    }

    if ((radius * radius) < ((delta_x * delta_x) + (delta_z * delta_z))) {
        return 1;
    }

    return 0;
}

void core_test_swept_cylinder_hit(f32 *cylinder_pos, f32 *ray_origin, f32 *ray_dir, f32 radius, f32 height, f32 ray_len) {
    sceVu0FVECTOR start_pos;
    sceVu0FVECTOR end_pos;
    sceVu0FVECTOR seg_vec;
    sceVu0FVECTOR rel_vec;
    sceVu0FVECTOR plane_normal;
    sceVu0FVECTOR hit_pos;
    f32 *endpoint;
    f32 radius_sq;
    f32 cyl_top;
    f32 cyl_bottom;
    f32 denom;
    f32 ray_t;
    f32 end_xz_dist_sq;
    f32 perp_dx;
    f32 perp_dz;
    f32 perp_dist_sq;
    f32 chord_half;
    f32 end_chord;
    f32 seg_xz_len;
    f32 start_dx;
    f32 start_dz;
    f32 approach_xz_dist;

    radius_sq = radius * radius;
    CORE_PICKUP_SPR_RESULT->hit = 0;
    Vector_Copy(start_pos, ray_origin);

    end_pos[0] = ray_origin[0] + (ray_dir[0] * ray_len);
    end_pos[1] = ray_origin[1] + (ray_dir[1] * ray_len);
    end_pos[2] = ray_origin[2] + (ray_dir[2] * ray_len);

    cyl_top = cylinder_pos[1];
    if ((cyl_top < end_pos[1]) && (cyl_top < start_pos[1])) {
        return;
    }

    cyl_bottom = cyl_top - height;
    if ((end_pos[1] < cyl_bottom) && (start_pos[1] < cyl_bottom)) {
        return;
    }

    Vector_Subtract(seg_vec, end_pos, start_pos);
    plane_normal[0] = seg_vec[0];
    plane_normal[1] = 0.0f;
    plane_normal[2] = seg_vec[2];
    if ((radius_sq + (ray_len * ray_len)) < ((seg_vec[0] * seg_vec[0]) + (seg_vec[2] * seg_vec[2]))) {
        return;
    }

    sceVu0Normalize(plane_normal, plane_normal);
    denom = (plane_normal[0] * seg_vec[0]) + (plane_normal[1] * seg_vec[1]) + (plane_normal[2] * seg_vec[2]);
    if ((-CORE_PICKUP_RAY_PARALLEL_EPS < denom) && (denom < CORE_PICKUP_RAY_PARALLEL_EPS)) {
        hit_pos[0] = start_pos[0];
        hit_pos[1] = cylinder_pos[1];
        hit_pos[2] = start_pos[2];
        Vector_Subtract(seg_vec, cylinder_pos, hit_pos);
        if (((seg_vec[0] * seg_vec[0]) + (seg_vec[2] * seg_vec[2])) <= radius_sq) {
            CORE_PICKUP_SPR_RESULT->hit = 1;
            CORE_PICKUP_SPR_RESULT->point[0] = hit_pos[0];
            CORE_PICKUP_SPR_RESULT->point[1] = hit_pos[1];
            CORE_PICKUP_SPR_RESULT->point[2] = hit_pos[2];
        }
        return;
    }

    ray_t = ((plane_normal[0] * cylinder_pos[0]) + (plane_normal[1] * cylinder_pos[1]) + (plane_normal[2] * cylinder_pos[2]) +
             (((-plane_normal[0] * start_pos[0]) - (plane_normal[1] * start_pos[1])) - (plane_normal[2] * start_pos[2]))) *
            (1.0f / denom);
    hit_pos[0] = start_pos[0] + (seg_vec[0] * ray_t);
    hit_pos[1] = start_pos[1] + (seg_vec[1] * ray_t);
    hit_pos[2] = start_pos[2] + (seg_vec[2] * ray_t);

    if ((ray_t < swept_cyl_zero_threshold) || (1.0f < ray_t)) {
        endpoint = (ray_t < swept_cyl_zero_threshold) ? start_pos : end_pos;
        Vector_Subtract(rel_vec, cylinder_pos, endpoint);
        end_xz_dist_sq = (rel_vec[0] * rel_vec[0]) + (rel_vec[2] * rel_vec[2]);
        if (radius_sq < end_xz_dist_sq) {
            return;
        }

        perp_dx = hit_pos[0] - cylinder_pos[0];
        perp_dz = hit_pos[2] - cylinder_pos[2];
        perp_dist_sq = (perp_dx * perp_dx) + (perp_dz * perp_dz);
        chord_half = sqrtf(radius_sq - perp_dist_sq);
        end_chord = sqrtf(end_xz_dist_sq - perp_dist_sq);
        seg_xz_len = sqrtf((seg_vec[0] * seg_vec[0]) + (seg_vec[2] * seg_vec[2]));

        CORE_PICKUP_SPR_RESULT->hit = 1;
        CORE_PICKUP_SPR_RESULT->distance = (ray_len * (seg_xz_len - (chord_half - end_chord))) / seg_xz_len;
        CORE_PICKUP_SPR_RESULT->point[0] = hit_pos[0];
        CORE_PICKUP_SPR_RESULT->point[1] = hit_pos[1];
        CORE_PICKUP_SPR_RESULT->point[2] = hit_pos[2];
        return;
    }

    Vector_Subtract(rel_vec, cylinder_pos, hit_pos);
    perp_dist_sq = (rel_vec[0] * rel_vec[0]) + (rel_vec[2] * rel_vec[2]);
    if (radius_sq < perp_dist_sq) {
        return;
    }
    if ((hit_pos[1] > cylinder_pos[1]) || ((cylinder_pos[1] - height) > hit_pos[1])) {
        return;
    }

    start_dx = cylinder_pos[0] - start_pos[0];
    start_dz = cylinder_pos[2] - start_pos[2];
    if (((start_dx * start_dx) + (start_dz * start_dz)) < radius_sq) {
        CORE_PICKUP_SPR_RESULT->distance = 0.0f;
        CORE_PICKUP_SPR_RESULT->point[0] = start_pos[0];
        CORE_PICKUP_SPR_RESULT->point[1] = start_pos[1];
        CORE_PICKUP_SPR_RESULT->point[2] = start_pos[2];
    } else {
        chord_half = sqrtf(radius_sq - perp_dist_sq);
        Vector_Subtract(rel_vec, hit_pos, start_pos);
        approach_xz_dist = sqrtf((rel_vec[0] * rel_vec[0]) + (rel_vec[2] * rel_vec[2]));
        CORE_PICKUP_SPR_RESULT->distance = approach_xz_dist - chord_half;
        CORE_PICKUP_SPR_RESULT->point[0] = hit_pos[0];
        CORE_PICKUP_SPR_RESULT->point[1] = hit_pos[1];
        CORE_PICKUP_SPR_RESULT->point[2] = hit_pos[2];
    }
    CORE_PICKUP_SPR_RESULT->hit = 1;
}

void core_find_targeted_pickup(void) {
    sceVu0FVECTOR ray_origin;
    sceVu0FVECTOR ray_dir;
    sceVu0FMATRIX rot_matrix;
    CorePickupModelSlot *slot;
    CorePickupModelInfo *model_info;
    CorePickupCollisionMesh *coll_mesh;
    CorePickupMeshGroup *group;
    CorePickupMeshEntry *entry;
    u16 actor_count;
    u16 prop_count;
    u16 extra_count;
    s32 active_zone;
    s32 slot_idx;
    s32 group_remaining;
    s32 tri_remaining;
    f32 yaw_diff;
    f32 best_dist;
    f32 initial_range;
    f32 max_y_diff;

    yaw_diff = wrap_angle_pi(CORE_PICKUP_PI - game_camera.rot[1]);
    best_dist = player_render_work.pickup_range;
    initial_range = best_dist;
    active_zone = (s32)stage_tex_alt_bank_active;
    Vector_Copy(ray_dir, core_camera_forward_axis);

    sceVu0RotMatrixX(rot_matrix, identity_matrix, game_camera.rot[0]);
    sceVu0RotMatrixY(rot_matrix, rot_matrix, -yaw_diff);
    Vector_Copy(ray_origin, game_camera.pos);
    Vector_ApplyMatrix(ray_dir, rot_matrix, ray_dir);

    extra_count = stage_control->extra_slot_count;
    prop_count = stage_control->prop_count;
    actor_count = stage_control->active_slots;

    slot = (CorePickupModelSlot *)(uintptr_t)stage_actor_model_slots;
    for (slot_idx = 0; slot_idx < (s32)actor_count; slot_idx += 1, slot += 1) {
        model_info = slot->model_info;
        if (model_info->pickup_enabled == 0) {
            continue;
        }
        if ((slot->flags & 0x5) || (!(slot->flags & 0x100) && (slot->flags & 0x2))) {
            continue;
        }
        if ((model_info->zone_flags & 1) != active_zone) {
            continue;
        }
        if (core_test_slot_xz_bounds(slot, ray_origin, initial_range + slot->radius) != 0) {
            continue;
        }

        CORE_PICKUP_SPR_RESULT->hit = 0;
        core_test_swept_cylinder_hit(slot->pos, ray_origin, ray_dir, slot->radius, slot->height, best_dist);
        if (CORE_PICKUP_SPR_RESULT->hit != 0) {
            best_dist = CORE_PICKUP_SPR_RESULT->distance;
            player_render_work.target_slot = slot;
        }
    }

    slot = (CorePickupModelSlot *)(uintptr_t)stage_prop_model_slots;
    for (slot_idx = 0; slot_idx < (s32)prop_count; slot_idx += 1, slot += 1) {
        model_info = slot->model_info;
        if ((model_info->pickup_enabled == 0) || (slot->flags & 0x3)) {
            continue;
        }

        coll_mesh = slot->collision_mesh;
        if ((coll_mesh == NULL) || ((model_info->zone_flags & 1) != active_zone)) {
            continue;
        }
        if (core_test_slot_xz_bounds(slot, ray_origin, initial_range + coll_mesh->bounding_radius) != 0) {
            continue;
        }

        transform_pickup_mesh_vertices(slot->matrix, coll_mesh->vertices, coll_mesh->vertex_count);
        group_remaining = coll_mesh->group_count;
        group = coll_mesh->groups;
        while (group_remaining != 0) {
            tri_remaining = (s32)group->strip_vertex_count - 2;
            entry = (CorePickupMeshEntry *)(group + 1);
            while (tri_remaining != 0) {
                CORE_PICKUP_SPR_RESULT->hit = 0;
                core_test_ray_triangle_intersection(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr, ray_origin, ray_dir, best_dist);
                if (CORE_PICKUP_SPR_RESULT->hit != 0) {
                    best_dist = CORE_PICKUP_SPR_RESULT->distance;
                    player_render_work.target_slot = slot;
                }
                tri_remaining -= 1;
                entry += 1;
            }
            group = (CorePickupMeshGroup *)(entry + 2);
            group_remaining -= 1;
        }
    }

    max_y_diff = player_render_work.height + 50.0f;
    slot = (CorePickupModelSlot *)(uintptr_t)script_extra_model_slots;
    for (slot_idx = 0; slot_idx < (s32)extra_count; slot_idx += 1, slot += 1) {
        if (slot->flags & 0x1) {
            continue;
        }
        model_info = slot->model_info;
        if ((model_info->zone_flags & 1) != active_zone) {
            continue;
        }
        if ((model_info->hidden_flag != 0) && !(game_work_state.mode_flags & 0x1000)) {
            continue;
        }
        try_select_pickup_target(slot, ray_origin, -50.0f, max_y_diff, (u8)slot_idx, 0);
    }

    if (player_render_work.target_mode != 0xFF) {
        for (slot_idx = 0; slot_idx < CORE_PICKUP_DROP_SLOTS_CAP; slot_idx += 1) {
            if (entity_prop_drop_slots[slot_idx].active_id == 0) {
                continue;
            }
            try_select_pickup_target(entity_prop_drop_slots[slot_idx].model_slot, ray_origin, -20.0f, max_y_diff, (u8)slot_idx, 1);
        }
    }
}

s32 core_update_pickup_pull_and_collect(void) {
    sceVu0FVECTOR prev_pos;
    sceVu0FVECTOR forward_vec;
    sceVu0FMATRIX rot_matrix;
    CorePickupModelSlot *slot;
    CorePickupModelInfo *model_info;
    s32 item_id;
    f32 pull_dist;
    f32 pull_y_offset;
    f32 yaw_diff;
    f32 delta_x;
    f32 delta_y;
    f32 delta_z;

    Vector_Copy(forward_vec, core_camera_forward_axis);
    if (player_render_work.target_mode != 0) {
        slot = entity_prop_drop_slots[player_render_work.target_index].model_slot;
    } else {
        slot = &((CorePickupModelSlot *)(uintptr_t)script_extra_model_slots)[player_render_work.target_index];
    }

    model_info = slot->model_info;
    item_id = model_info->pickup_item_id;
    if (item_id < 0xC8) {
        pull_dist = 120.0f;
        pull_y_offset = 10.0f;
    } else if (item_id < 0x12C) {
        pull_dist = (item_id == 0xD0) ? 120.0f : 100.0f;
        pull_y_offset = (item_id == 0xD0) ? 5.0f : -5.0f;
    } else {
        pull_dist = (item_id < 0x1F4) ? 40.0f : 60.0f;
        pull_y_offset = 0.0f;
    }

    if (player_render_work.pickup_step == 1) {
        show_pickup_notification(item_id, model_info);
    }

    if ((player_render_work.pickup_step >= 5) && (player_render_work.pickup_step != 0x32) &&
        (pad_buttons_held.raw & 0x4000) && (pad_buttons_pressed & 0x4000)) {
        player_render_work.pickup_step = 0x32;
    }

    yaw_diff = wrap_angle_pi(CORE_PICKUP_PI - game_camera.rot[1]);
    sceVu0RotMatrixX(rot_matrix, identity_matrix, game_camera.rot[0]);
    sceVu0RotMatrixY(rot_matrix, rot_matrix, -yaw_diff);
    Vector_Copy(prev_pos, game_camera.pos);
    Vector_ApplyMatrix(forward_vec, rot_matrix, forward_vec);

    if (player_render_work.pickup_step < 0x1E) {
        Vector_Scale(forward_vec, forward_vec, pull_dist);
        Vector_Add(forward_vec, forward_vec, prev_pos);
        forward_vec[1] += pull_y_offset;
        update_pickup_yaw(slot, 0);
        player_render_work.pickup_step += 1;
    } else if (player_render_work.pickup_step == 0x32) {
        Vector_Scale(forward_vec, forward_vec, -120.0f);
        Vector_Add(forward_vec, forward_vec, prev_pos);
        update_pickup_yaw(slot, 1);
    } else {
        Vector_Scale(forward_vec, forward_vec, pull_dist);
        Vector_Add(forward_vec, forward_vec, prev_pos);
        forward_vec[1] += pull_y_offset;
        update_pickup_yaw(slot, 1);
    }

    Vector_Subtract(forward_vec, forward_vec, slot->pos);
    sceVu0DivVectorXYZ(forward_vec, forward_vec, 16.0f);
    Vector_Copy(prev_pos, slot->pos);
    Vector_Add(slot->pos, slot->pos, forward_vec);

    if (player_render_work.pickup_step >= 0x32) {
        Vector_Subtract(prev_pos, slot->pos, prev_pos);
        delta_x = (prev_pos[0] > 0.0f) ? prev_pos[0] : -prev_pos[0];
        delta_y = (prev_pos[1] > 0.0f) ? prev_pos[1] : -prev_pos[1];
        delta_z = (prev_pos[2] > 0.0f) ? prev_pos[2] : -prev_pos[2];
        prev_pos[0] = delta_x;
        prev_pos[1] = delta_y;
        prev_pos[2] = delta_z;

        if ((delta_x < 2.0f) && (delta_y < 2.0f) && (delta_z < 2.0f)) {
            grant_collected_pickup(slot, slot->model_info->pickup_item_id);
            return 1;
        }
    }

    return 0;
}

static f32 wrap_angle_pi(f32 angle) {
    if (CORE_PICKUP_PI < angle) {
        angle -= CORE_PICKUP_TWO_PI;
    }
    if (angle < -CORE_PICKUP_PI) {
        angle += CORE_PICKUP_TWO_PI;
    }
    return angle;
}

static void transform_pickup_mesh_vertices(sceVu0FMATRIX matrix, sceVu0FVECTOR *src_verts, u32 vertex_count) {
    sceVu0FVECTOR *dst_verts;
    u32 i;

    dst_verts = CORE_PICKUP_SPR_VERTS;
    Vu0_LoadMatrix(matrix);
    for (i = 0; i < vertex_count; i += 1) {
        Vector_ApplyMatrix(dst_verts[i], matrix, src_verts[i]);
    }
}

static void try_select_pickup_target(CorePickupModelSlot *slot, f32 *origin, f32 min_y_diff, f32 max_y_diff, u8 slot_idx, s32 is_drop) {
    f32 height_diff;
    f32 angle_diff;

    if (Vec_DistanceXZ(origin, slot->pos) >= player_render_work.pickup_range) {
        return;
    }

    height_diff = player_render_work.eye_height_offset - slot->pos[1];
    if ((height_diff <= min_y_diff) || (height_diff >= max_y_diff)) {
        return;
    }

    angle_diff = wrap_angle_pi(Vec_AngleXZ(origin, slot->pos) - game_camera.rot[1]);
    if (angle_diff <= 0.0f) {
        angle_diff = -angle_diff;
    }

    if (angle_diff < 1.0f) {
        player_render_work.target_slot = slot;
        player_render_work.target_index = slot_idx;
        if (is_drop != 0) {
            player_render_work.target_mode = 1;
        }
    }
}

static void show_pickup_notification(s32 item_id, CorePickupModelInfo *model_info) {
    u8 *entry_ptr;

    if (item_id < 0xC8) {
        entry_ptr = item_info_table + (item_id * 0x80) + 4;
    } else if (item_id < 0x12C) {
        entry_ptr = ring_info_table + ((item_id - 0xC8) * 0x100) + 0x3C;
    } else if (item_id < 0x1F4) {
        entry_ptr = spell_entry_table + ((item_id - 0x12C) * 0x100) + 0x40;
    } else {
        entry_ptr = magic_info_table + ((item_id - 0x1F4) * 0x80) + 4;
    }
    item_hud_push_area_banner(entry_ptr, 0x777, model_info);
}

static void update_pickup_yaw(CorePickupModelSlot *slot, s32 snap_if_close) {
    f32 target_yaw;
    f32 current_yaw;
    f32 yaw_delta;

    target_yaw = wrap_angle_pi(game_camera.rot[1] + CORE_PICKUP_PI);
    current_yaw = slot->rot[1];
    yaw_delta = target_yaw - current_yaw;
    if (CORE_PICKUP_PI < yaw_delta) {
        yaw_delta = (yaw_delta - CORE_PICKUP_PI) - current_yaw;
    } else if (yaw_delta < -CORE_PICKUP_PI) {
        yaw_delta = (target_yaw + CORE_PICKUP_TWO_PI) - current_yaw;
    }

    if ((snap_if_close != 0) && (-CORE_PICKUP_YAW_SNAP_EPS < yaw_delta) && (yaw_delta < CORE_PICKUP_YAW_SNAP_EPS)) {
        slot->rot[1] = current_yaw + yaw_delta;
    } else {
        slot->rot[1] = current_yaw + (yaw_delta * 0.0625f);
    }
}

static void grant_collected_pickup(CorePickupModelSlot *slot, s32 item_id) {
    s8 *count_ptr;
    s8 next_count;
    u8 *state_bytes;

    if (item_id < 0xC8) {
        count_ptr = &item_icon_flags[item_id];
    } else if (item_id < 0x12C) {
        count_ptr = &ring_icon_flags[item_id - 0xC8];
    } else if (item_id < 0x1F4) {
        count_ptr = &ring_owned_counts[item_id - 0x12C];
    } else {
        count_ptr = &magic_level_table[item_id - 0x1F4];
    }

    next_count = (s8)(*count_ptr + 1);
    if (next_count >= CORE_PICKUP_MAX_STACK) {
        next_count = CORE_PICKUP_MAX_STACK;
    }
    *count_ptr = next_count;

    if (player_render_work.target_mode != 0) {
        entity_prop_drop_slots[player_render_work.target_index].active_id = 0;
    } else {
        slot->flags |= 0x1;
        state_bytes = (u8 *)stage_field_state_b + (current_stage_id * 0x10) + (player_render_work.target_index >> 3);
        *state_bytes |= (u8)(1U << (player_render_work.target_index & 7));
    }
}
