/* Stage prop ground slot assignment and sphere, wall cylinder, and ray triangle collision tests. */
#include "common.h"
#include "core/core_w45_d.h"
#include "core/core_w45_h.h"
#include "core/memory.h"
#include "core/stage_triangle_collision.h"
#include "math/vu0.h"
#include <math.h>
#include <stdint.h>

static s32 is_point_in_triangle_projection(const sceVu0FVECTOR normal, const sceVu0FVECTOR edge_a,
                                           const sceVu0FVECTOR edge_c, const sceVu0FVECTOR rel_point,
                                           f32 zero_threshold);
static void test_edge_capsule_hit(f32 *point, f32 *base, sceVu0FVECTOR edge, f32 reach_sq);
static void flatten_normal_xz(sceVu0FVECTOR normal, f32 top_dist, f32 zero_threshold);

void core_assign_prop_ground_slots(void) {
    sceVu0FMATRIX scaled_matrix;
    sceVu0FVECTOR probe_pos;
    u8 prop_hit_floor[CORE_STAGE_TRI_MAX_PROPS];
    u8 prop_out_of_bounds[CORE_STAGE_TRI_MAX_PROPS];
    f32 prop_best_floor_y[CORE_STAGE_TRI_MAX_PROPS];
    CoreStageTriModelSlot *stage_slot;
    CoreStageTriModelSlot *prop_slot;
    CoreStageTriCollisionMesh *coll_mesh;
    CoreStageTriMeshGroup *group;
    CoreStageTriMeshEntry *entry;
    sceVu0FVECTOR *spr_verts;
    u16 prop_count;
    u16 slot_count;
    s32 slot_idx;
    s32 prop_idx;
    s32 skipped_count;
    s32 group_remaining;
    s32 tri_remaining;
    u32 vert_idx;
    f32 stage_radius;
    f32 floor_y;
    f32 hit_y;

    prop_count = stage_control->prop_count;
    slot_count = stage_control->slot_count;
    Memory_ZeroWords(prop_hit_floor, sizeof(prop_hit_floor) / sizeof(u32));

    for (prop_idx = 0; prop_idx < (s32)prop_count; prop_idx += 1) {
        prop_best_floor_y[prop_idx] = CORE_STAGE_TRI_FALL_FLOOR_Y;
    }

    stage_slot = (CoreStageTriModelSlot *)(uintptr_t)stage_model_slots;
    for (slot_idx = 0; slot_idx < (s32)slot_count; slot_idx += 1, stage_slot += 1) {
        if (stage_slot->flags & 0x2) {
            continue;
        }
        coll_mesh = stage_slot->collision_mesh;
        if (coll_mesh->vertex_count < 4U) {
            continue;
        }

        skipped_count = 0;
        stage_radius = coll_mesh->bounding_radius;
        prop_slot = (CoreStageTriModelSlot *)(uintptr_t)stage_prop_model_slots;
        for (prop_idx = 0; prop_idx < (s32)prop_count; prop_idx += 1, prop_slot += 1) {
            prop_out_of_bounds[prop_idx] = 0;
            if (((stage_slot->model_info->zone_flags & 1) != (prop_slot->model_info->zone_flags & 1)) ||
                (core_test_slot_xz_bounds(stage_slot, prop_slot->pos,
                                          prop_slot->collision_mesh->bounding_radius + stage_radius) != 0)) {
                prop_out_of_bounds[prop_idx] = 1;
                skipped_count += 1;
            }
        }
        if (skipped_count == (s32)prop_count) {
            continue;
        }

        Matrix_Multiply(scaled_matrix, stage_slot->matrix, stage_collision_scale_matrix);
        Vu0_LoadMatrix(scaled_matrix);
        spr_verts = CORE_STAGE_TRI_SPR_VERTS;
        for (vert_idx = 0; vert_idx < coll_mesh->vertex_count; vert_idx += 1) {
            Vector_ApplyMatrix(spr_verts[vert_idx], scaled_matrix, coll_mesh->vertices[vert_idx]);
        }

        prop_slot = (CoreStageTriModelSlot *)(uintptr_t)stage_prop_model_slots;
        for (prop_idx = 0; prop_idx < (s32)prop_count; prop_idx += 1, prop_slot += 1) {
            if (prop_out_of_bounds[prop_idx] != 0) {
                continue;
            }
            floor_y = prop_best_floor_y[prop_idx];
            probe_pos[0] = prop_slot->pos[0];
            probe_pos[1] = prop_slot->pos[1] - CORE_STAGE_TRI_DROP_OFFSET_Y;
            probe_pos[2] = prop_slot->pos[2];

            group_remaining = coll_mesh->group_count;
            group = coll_mesh->groups;
            while (group_remaining != 0) {
                entry = (CoreStageTriMeshEntry *)(group + 1);
                tri_remaining = (s32)group->strip_vertex_count - 2;
                if (entry->floor_flag == 0xFF) {
                    do {
                        core_w45_d_drop_onto_triangle(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr,
                                                      probe_pos);
                        if (CORE_STAGE_TRI_SPR_RESULT->hit != 0) {
                            hit_y = CORE_STAGE_TRI_SPR_RESULT->point[1];
                            if (hit_y < floor_y) {
                                floor_y = hit_y;
                                prop_slot->ground_slot_index = (s16)slot_idx;
                            }
                            prop_hit_floor[prop_idx] = 1;
                        }
                        tri_remaining -= 1;
                        entry += 1;
                    } while (tri_remaining != 0);
                } else {
                    entry += tri_remaining;
                }
                group = (CoreStageTriMeshGroup *)(entry + 2);
                group_remaining -= 1;
            }
            prop_best_floor_y[prop_idx] = floor_y;
        }
    }
}

void core_test_sphere_triangle_collision(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point, f32 radius) {
    sceVu0FVECTOR scaled_normal;
    sceVu0FVECTOR edge_a;
    sceVu0FVECTOR edge_c;
    sceVu0FVECTOR rel_point;
    sceVu0FVECTOR normal;
    sceVu0FVECTOR plane_point;
    f32 zero_thresh;
    f32 plane_dist;
    f32 reach_sq;

    CORE_STAGE_TRI_SPR_RESULT->hit = 0;
    Vector_Subtract(edge_a, corner_a, corner_b);
    Vector_Subtract(edge_c, corner_c, corner_b);
    Vector_Cross(normal, edge_a, edge_c);
    sceVu0Normalize(normal, normal);

    zero_thresh = sphere_tri_zero_threshold;
    plane_dist = (normal[0] * corner_a[0]) + (normal[1] * corner_a[1]) + (normal[2] * corner_a[2]) +
                 ((-normal[0] * point[0]) - (normal[1] * point[1]) - (normal[2] * point[2]));
    if (plane_dist < zero_thresh) {
        normal[0] = -normal[0];
        normal[1] = -normal[1];
        normal[2] = -normal[2];
        plane_dist = -plane_dist;
    }
    if (radius <= plane_dist) {
        return;
    }

    Vector_Scale(scaled_normal, normal, plane_dist);
    Vector_Subtract(plane_point, point, scaled_normal);
    Vector_Subtract(rel_point, plane_point, corner_b);
    CORE_STAGE_TRI_SPR_RESULT->distance = plane_dist;

    if (is_point_in_triangle_projection(normal, edge_a, edge_c, rel_point, zero_thresh)) {
        CORE_STAGE_TRI_SPR_RESULT->hit = 1;
        Vector_Copy(CORE_STAGE_TRI_SPR_RESULT->point, plane_point);
        return;
    }

    reach_sq = radius * radius;
    test_edge_capsule_hit(point, corner_b, edge_a, reach_sq);
    if (CORE_STAGE_TRI_SPR_RESULT->hit != 0) {
        return;
    }
    test_edge_capsule_hit(point, corner_b, edge_c, reach_sq);
    if (CORE_STAGE_TRI_SPR_RESULT->hit != 0) {
        return;
    }
    Vector_Subtract(edge_a, corner_c, corner_a);
    test_edge_capsule_hit(point, corner_a, edge_a, reach_sq);
}

void core_test_wall_triangle_collision(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point, f32 radius,
                                       f32 height) {
    sceVu0FVECTOR candidate;
    sceVu0FVECTOR edge_vec;
    sceVu0FVECTOR edge_xz;
    sceVu0FVECTOR normal;
    sceVu0FVECTOR probe;
    sceVu0FVECTOR edge_end;
    sceVu0FVECTOR edge_start;
    f32 zero_thresh;
    f32 mid_y;
    f32 plane_b_dot;
    f32 mid_dist;
    f32 top_dist;
    f32 neg_normal_y;
    f32 slope_t;
    f32 radius_sq;
    f32 best_dist_sq;
    f32 point_y;
    f32 edge_xz_len;
    f32 edge_t;
    f32 dist_sq;
    s32 edge_idx;

    CORE_STAGE_TRI_SPR_RESULT->hit = 0;
    Vector_Subtract(edge_vec, corner_a, corner_b);
    Vector_Subtract(edge_xz, corner_c, corner_b);
    Vector_Cross(normal, edge_vec, edge_xz);
    sceVu0Normalize(normal, normal);
    Vector_Copy(CORE_STAGE_TRI_SPR_RESULT->wall_normal, normal);

    mid_y = point[1] - (height * 0.5f);
    plane_b_dot = (normal[0] * corner_b[0]) + (normal[1] * corner_b[1]) + (normal[2] * corner_b[2]);
    mid_dist = ((-normal[0] * point[0]) - (normal[1] * mid_y) - (normal[2] * point[2])) + plane_b_dot;
    if (((radius * radius) + (height * height * 0.25f)) < (mid_dist * mid_dist)) {
        return;
    }

    top_dist = plane_b_dot + ((-normal[0] * point[0]) - (normal[1] * point[1]) - (normal[2] * point[2]));
    zero_thresh = wall_tri_zero_threshold;
    neg_normal_y = -normal[1];
    if ((-CORE_STAGE_TRI_WALL_SLOPE_EPS < neg_normal_y) && (neg_normal_y < CORE_STAGE_TRI_WALL_SLOPE_EPS)) {
        if (radius < top_dist) {
            return;
        }
        flatten_normal_xz(normal, top_dist, zero_thresh);
        probe[0] = point[0];
        probe[1] = point[1];
        probe[2] = point[2];
        core_test_ray_triangle_intersection(corner_a, corner_b, corner_c, probe, normal, radius);
        if (CORE_STAGE_TRI_SPR_RESULT->hit != 0) {
            return;
        }
        probe[1] = point[1] - height;
        core_test_ray_triangle_intersection(corner_a, corner_b, corner_c, probe, normal, radius);
        if (CORE_STAGE_TRI_SPR_RESULT->hit != 0) {
            return;
        }
    } else {
        slope_t = top_dist / neg_normal_y;
        if (slope_t < zero_thresh) {
            flatten_normal_xz(normal, top_dist, zero_thresh);
            core_test_ray_triangle_intersection(corner_a, corner_b, corner_c, point, normal, radius);
            if (CORE_STAGE_TRI_SPR_RESULT->hit != 0) {
                return;
            }
        } else if (height < slope_t) {
            probe[0] = point[0];
            probe[1] = point[1] - height;
            probe[2] = point[2];
            flatten_normal_xz(normal, top_dist, zero_thresh);
            core_test_ray_triangle_intersection(corner_a, corner_b, corner_c, probe, normal, radius);
            if (CORE_STAGE_TRI_SPR_RESULT->hit != 0) {
                return;
            }
        }
    }

    radius_sq = radius * radius;
    best_dist_sq = CORE_STAGE_TRI_MAX_DIST_SQ;
    for (edge_idx = 0; edge_idx < 3; edge_idx += 1) {
        if (edge_idx == 0) {
            Vector_Copy(edge_end, corner_a);
            Vector_Copy(edge_start, corner_b);
        } else if (edge_idx == 1) {
            Vector_Copy(edge_end, corner_b);
            Vector_Copy(edge_start, corner_c);
        } else {
            Vector_Copy(edge_end, corner_c);
            Vector_Copy(edge_start, corner_a);
        }

        point_y = point[1];
        if ((point_y < edge_start[1]) && (point_y < edge_end[1])) {
            continue;
        }
        if ((edge_start[1] < (point_y - height)) && (edge_end[1] < (point_y - height))) {
            continue;
        }

        Vector_Subtract(edge_vec, edge_end, edge_start);
        edge_xz[0] = edge_vec[0];
        edge_xz[1] = 0.0f;
        edge_xz[2] = edge_vec[2];
        sceVu0Normalize(edge_xz, edge_xz);
        edge_xz_len = (edge_xz[0] * edge_vec[0]) + (edge_xz[1] * edge_vec[1]) + (edge_xz[2] * edge_vec[2]);

        if ((-CORE_STAGE_TRI_EDGE_XZ_EPS < edge_xz_len) && (edge_xz_len < CORE_STAGE_TRI_EDGE_XZ_EPS)) {
            candidate[0] = edge_start[0];
            candidate[1] = point[1];
            candidate[2] = edge_start[2];
            Vector_Subtract(edge_vec, point, candidate);
            dist_sq = (edge_vec[0] * edge_vec[0]) + (edge_vec[2] * edge_vec[2]);
            if ((dist_sq <= radius_sq) && (dist_sq <= best_dist_sq)) {
                best_dist_sq = dist_sq;
                CORE_STAGE_TRI_SPR_RESULT->hit = 1;
                Vector_Copy(CORE_STAGE_TRI_SPR_RESULT->point, candidate);
            }
            continue;
        }

        edge_t = ((edge_xz[0] * point[0]) + (edge_xz[1] * point[1]) + (edge_xz[2] * point[2]) +
                  ((-edge_xz[0] * edge_start[0]) - (edge_xz[1] * edge_start[1]) - (edge_xz[2] * edge_start[2]))) *
                 (1.0f / edge_xz_len);
        if (edge_t < zero_thresh) {
            candidate[0] = edge_start[0];
            candidate[1] = point[1];
            candidate[2] = edge_start[2];
            Vector_Subtract(edge_vec, point, candidate);
            dist_sq = (edge_vec[0] * edge_vec[0]) + (edge_vec[2] * edge_vec[2]);
            if ((dist_sq <= radius_sq) && (dist_sq <= best_dist_sq)) {
                best_dist_sq = dist_sq;
                CORE_STAGE_TRI_SPR_RESULT->hit = 1;
                Vector_Copy(CORE_STAGE_TRI_SPR_RESULT->point, candidate);
            }
        } else if (CORE_STAGE_TRI_EDGE_MAX_T < edge_t) {
            candidate[0] = edge_end[0];
            candidate[1] = point[1];
            candidate[2] = edge_end[2];
            Vector_Subtract(edge_vec, point, candidate);
            dist_sq = (edge_vec[0] * edge_vec[0]) + (edge_vec[2] * edge_vec[2]);
            if ((dist_sq <= radius_sq) && (dist_sq <= best_dist_sq)) {
                best_dist_sq = dist_sq;
                CORE_STAGE_TRI_SPR_RESULT->hit = 1;
                Vector_Copy(CORE_STAGE_TRI_SPR_RESULT->point, candidate);
            }
        } else {
            candidate[0] = edge_start[0] + (edge_vec[0] * edge_t);
            candidate[1] = edge_start[1] + (edge_vec[1] * edge_t);
            candidate[2] = edge_start[2] + (edge_vec[2] * edge_t);
            Vector_Subtract(edge_vec, point, candidate);
            dist_sq = (edge_vec[0] * edge_vec[0]) + (edge_vec[2] * edge_vec[2]);
            if ((dist_sq <= radius_sq) && (dist_sq <= best_dist_sq) && (candidate[1] <= point[1]) &&
                ((point[1] - height) <= candidate[1])) {
                best_dist_sq = dist_sq;
                CORE_STAGE_TRI_SPR_RESULT->hit = 1;
                Vector_Copy(CORE_STAGE_TRI_SPR_RESULT->point, candidate);
            }
        }
    }
}

void core_test_ray_triangle_intersection(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *ray_origin, f32 *ray_dir,
                                         f32 max_dist) {
    sceVu0FVECTOR edge_a;
    sceVu0FVECTOR edge_c;
    sceVu0FVECTOR rel_point;
    sceVu0FVECTOR normal;
    sceVu0FVECTOR hit_point;
    f32 zero_thresh;
    f32 denom;
    f32 hit_dist;

    CORE_STAGE_TRI_SPR_RESULT->hit = 0;
    Vector_Subtract(edge_a, corner_a, corner_b);
    Vector_Subtract(edge_c, corner_c, corner_b);
    Vector_Cross(normal, edge_a, edge_c);

    denom = (normal[0] * ray_dir[0]) + (normal[1] * ray_dir[1]) + (normal[2] * ray_dir[2]);
    if ((-CORE_STAGE_TRI_RAY_PARALLEL_EPS < denom) && (denom < CORE_STAGE_TRI_RAY_PARALLEL_EPS)) {
        return;
    }

    zero_thresh = ray_tri_zero_threshold;
    hit_dist = ((normal[0] * corner_a[0]) + (normal[1] * corner_a[1]) + (normal[2] * corner_a[2]) +
                ((-normal[0] * ray_origin[0]) - (normal[1] * ray_origin[1]) - (normal[2] * ray_origin[2]))) /
               denom;
    if ((hit_dist < zero_thresh) || (max_dist < hit_dist)) {
        return;
    }

    hit_point[0] = ray_origin[0] + (ray_dir[0] * hit_dist);
    hit_point[1] = ray_origin[1] + (ray_dir[1] * hit_dist);
    hit_point[2] = ray_origin[2] + (ray_dir[2] * hit_dist);
    CORE_STAGE_TRI_SPR_RESULT->distance = hit_dist;
    Vector_Subtract(rel_point, hit_point, corner_b);

    if (is_point_in_triangle_projection(normal, edge_a, edge_c, rel_point, zero_thresh)) {
        CORE_STAGE_TRI_SPR_RESULT->hit = 1;
        Vector_Copy(CORE_STAGE_TRI_SPR_RESULT->point, hit_point);
    }
}

static s32 is_point_in_triangle_projection(const sceVu0FVECTOR normal, const sceVu0FVECTOR edge_a,
                                           const sceVu0FVECTOR edge_c, const sceVu0FVECTOR rel_point,
                                           f32 zero_threshold) {
    f32 nx_sq;
    f32 ny_sq;
    f32 nz_sq;
    f32 proj_ec_u;
    f32 proj_ec_v;
    f32 proj_ea_u;
    f32 proj_ea_v;
    f32 proj_rel_u;
    f32 proj_rel_v;
    f32 denom;
    f32 weight_c;
    f32 weight_a;

    nx_sq = normal[0] * normal[0];
    ny_sq = normal[1] * normal[1];
    nz_sq = normal[2] * normal[2];

    if ((ny_sq < nx_sq) && (nz_sq < nx_sq)) {
        proj_ec_u = edge_c[2];
        proj_ec_v = edge_c[1];
        proj_ea_u = edge_a[2];
        proj_ea_v = edge_a[1];
        proj_rel_u = rel_point[2];
        proj_rel_v = rel_point[1];
    } else if (nz_sq < ny_sq) {
        proj_ec_u = edge_c[0];
        proj_ec_v = edge_c[2];
        proj_ea_u = edge_a[0];
        proj_ea_v = edge_a[2];
        proj_rel_u = rel_point[0];
        proj_rel_v = rel_point[2];
    } else {
        proj_ec_u = edge_c[0];
        proj_ec_v = edge_c[1];
        proj_ea_u = edge_a[0];
        proj_ea_v = edge_a[1];
        proj_rel_u = rel_point[0];
        proj_rel_v = rel_point[1];
    }

    denom = (proj_ec_u * proj_ea_v) - (proj_ec_v * proj_ea_u);
    weight_c = ((proj_rel_u * proj_ea_v) - (proj_rel_v * proj_ea_u)) / denom;
    weight_a = ((proj_rel_v * proj_ec_u) - (proj_rel_u * proj_ec_v)) / denom;
    if ((weight_c < zero_threshold) || (weight_a < zero_threshold)) {
        return 0;
    }
    return (weight_c + weight_a) <= 1.0f;
}

static void test_edge_capsule_hit(f32 *point, f32 *base, sceVu0FVECTOR edge, f32 reach_sq) {
    f32 edge_len;

    edge_len = sqrtf((edge[0] * edge[0]) + (edge[1] * edge[1]) + (edge[2] * edge[2]));
    sceVu0DivVectorXYZ(edge, edge, edge_len);
    core_w45_h_test_point_capsule(point, base, edge, reach_sq, edge_len);
}

static void flatten_normal_xz(sceVu0FVECTOR normal, f32 top_dist, f32 zero_threshold) {
    normal[1] = 0.0f;
    sceVu0Normalize(normal, normal);
    if (top_dist < zero_threshold) {
        normal[0] = -normal[0];
        normal[2] = -normal[2];
    }
}
