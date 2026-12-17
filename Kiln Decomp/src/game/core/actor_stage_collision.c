/* Active actor stage, prop, and actor-cylinder collision detection and step resolution. */
#include "common.h"
#include "core/actor_stage_collision.h"
#include "core/core_w45_d.h"
#include "core/memory.h"
#include "math/vu0.h"
#include <stdint.h>

static void collect_collidable_actors(u16 actor_count, CoreActorCollisionBatch *batch);
static void resolve_actor_cylinder_collisions(u16 actor_count, s32 active_zone);
static void push_actor_apart_xz(CoreActorCollisionSlot *slot, CoreActorCollisionObj *actor, f32 push_radius);
static void resolve_stage_mesh_collisions(CoreActorStageModelSlot *slots, u16 slot_count, s32 is_stage_slot, CoreActorCollisionBatch *batch);
static void transform_mesh_vertices(sceVu0FMATRIX matrix, const sceVu0FVECTOR *src_verts, u32 vertex_count);
static void test_actor_against_mesh(CoreActorCollisionSlot *actor_slot, s32 actor_idx, s32 model_idx, s32 is_stage_slot, CoreActorCollisionMesh *coll_mesh, CoreActorCollisionBatch *batch);
static void apply_actor_floor_steps(CoreActorCollisionBatch *batch);

void core_resolve_actor_stage_collisions(void) {
    CoreActorCollisionBatch batch;
    u16 slot_count;
    u16 prop_count;
    u16 actor_count;

    batch.active_zone = (s32)stage_tex_alt_bank_active;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    actor_count = stage_control->active_slots;
    batch.collidable_count = 0;

    Memory_ZeroWords(batch.hit_floor, sizeof(batch.hit_floor) / sizeof(u32));
    Memory_ZeroWords(batch.out_of_bounds, sizeof(batch.out_of_bounds) / sizeof(u32));

    collect_collidable_actors(actor_count, &batch);
    if (batch.collidable_count == 0) {
        return;
    }

    resolve_actor_cylinder_collisions(actor_count, batch.active_zone);
    resolve_stage_mesh_collisions((CoreActorStageModelSlot *)(uintptr_t)stage_model_slots, slot_count, 1, &batch);
    resolve_stage_mesh_collisions((CoreActorStageModelSlot *)(uintptr_t)stage_prop_model_slots, prop_count, 0, &batch);
    apply_actor_floor_steps(&batch);
}

static void collect_collidable_actors(u16 actor_count, CoreActorCollisionBatch *batch) {
    CoreActorCollisionSlot *slot;
    CoreActorCollisionObj *actor;
    u16 remaining;
    s32 count;

    if (actor_count == 0) {
        return;
    }

    slot = active_actor_slots;
    remaining = actor_count;
    count = 0;
    do {
        actor = slot->actor;
        if (slot->step_up_active == 0) {
            slot->step_up_timer = 0;
        }
        if (slot->step_down_active == 0) {
            slot->step_down_timer = 0;
        }
        slot->collision_flags = 0;

        if (!(actor->flags & 0x6) && !(actor->flags & 0x20) &&
            !((slot->behavior_flags & 0x2) && (slot->behavior_flags & 0x1)) &&
            ((actor->model_info->zone_flags & 1) == batch->active_zone)) {
            batch->best_floor_y[count] = CORE_ACTOR_COLL_FALL_FLOOR_Y;
            batch->double_radii[count] = 2.0f * actor->radius;
            collidable_actor_slot_ptrs[count] = slot;
            count += 1;
        }

        remaining -= 1;
        slot += 1;
    } while (remaining != 0);

    batch->collidable_count = count;
}

static void push_actor_apart_xz(CoreActorCollisionSlot *slot, CoreActorCollisionObj *actor, f32 push_radius) {
    sceVu0FVECTOR push_dir;

    push_dir[0] = actor->pos[0] - CORE_ACTOR_COLL_SPR_RESULT->point[0];
    push_dir[1] = 0.0f;
    push_dir[2] = actor->pos[2] - CORE_ACTOR_COLL_SPR_RESULT->point[2];
    sceVu0Normalize(push_dir, push_dir);
    Vector_Scale(push_dir, push_dir, push_radius);
    actor->pos[0] = CORE_ACTOR_COLL_SPR_RESULT->point[0] + push_dir[0];
    actor->pos[2] = CORE_ACTOR_COLL_SPR_RESULT->point[2] + push_dir[2];
    slot->collision_flags |= 0x4;
}

static void resolve_actor_cylinder_collisions(u16 actor_count, s32 active_zone) {
    CoreActorCollisionSlot *slot;
    CoreActorCollisionSlot *other_slot;
    CoreActorCollisionObj *actor;
    CoreActorCollisionObj *other_actor;
    CoreActorBehaviorInfo *behavior;
    s32 i;
    s32 j;
    s16 priority;
    f32 actor_radius;
    f32 actor_height;
    f32 new_y;

    slot = active_actor_slots;
    for (i = 0; i < (s32)actor_count; i += 1, slot += 1) {
        actor = slot->actor;
        behavior = actor->actor_behavior;
        if ((actor->flags & 0x4) || (actor->flags & 0x2) || (actor->flags & 0x20)) {
            continue;
        }
        if (((actor->model_info->zone_flags & 1) != active_zone) || !(behavior->flags & 0x4)) {
            continue;
        }

        priority = behavior->push_priority;
        actor_radius = actor->radius;
        actor_height = actor->height;

        for (j = 0; j < (s32)actor_count; j += 1) {
            if (j == i) {
                if (slot->player_collidable == 0) {
                    continue;
                }
                CORE_ACTOR_COLL_SPR_RESULT->hit = 0;
                core_w45_d_cylinder_cylinder(actor->pos, player_actor_data.pos, actor_radius, actor_height,
                                             player_actor_data.radius, player_actor_data.height);
                if (CORE_ACTOR_COLL_SPR_RESULT->hit == 0) {
                    continue;
                }
                if (actor->pos[1] < (player_actor_data.pos[1] - (player_actor_data.height * 0.8f))) {
                    new_y = player_actor_data.pos[1] - player_actor_data.height;
                    actor->pos[1] = new_y;
                    slot->target_floor_y = new_y;
                    slot->collision_flags |= 0xC;
                } else if ((actor->pos[1] - (actor_height * 0.8f)) < player_actor_data.pos[1]) {
                    push_actor_apart_xz(slot, actor, actor_radius);
                }
            } else {
                other_slot = &active_actor_slots[j];
                other_actor = other_slot->actor;
                if ((other_actor->flags & 0x4) || (other_actor->flags & 0x2) || (other_actor->flags & 0x20)) {
                    continue;
                }
                if ((other_actor->model_info->zone_flags & 1) != active_zone) {
                    continue;
                }

                CORE_ACTOR_COLL_SPR_RESULT->hit = 0;
                core_w45_d_cylinder_cylinder(actor->pos, other_actor->pos, actor_radius, actor_height,
                                             other_actor->radius, other_actor->height);
                if (CORE_ACTOR_COLL_SPR_RESULT->hit == 0) {
                    continue;
                }
                if (actor->pos[1] < (other_actor->pos[1] - (other_actor->height * 0.8f))) {
                    new_y = other_actor->pos[1] - other_actor->height;
                    actor->pos[1] = new_y;
                    slot->target_floor_y = new_y;
                    slot->collision_flags |= 0xC;
                } else if ((other_actor->actor_behavior->push_priority >= priority) &&
                           ((actor->pos[1] - (actor_height * 0.8f)) < CORE_ACTOR_COLL_SPR_RESULT->point[1])) {
                    push_actor_apart_xz(slot, actor, actor->radius);
                }
            }
        }
    }
}

static void transform_mesh_vertices(sceVu0FMATRIX matrix, const sceVu0FVECTOR *src_verts, u32 vertex_count) {
    sceVu0FVECTOR *dst_verts;
    u32 i;

    dst_verts = CORE_ACTOR_COLL_SPR_VERTS;
    Vu0_LoadMatrix(matrix);
    for (i = 0; i < vertex_count; i += 1) {
        Vector_ApplyMatrix(dst_verts[i], matrix, (void *)src_verts[i]);
    }
}

static void test_actor_against_mesh(CoreActorCollisionSlot *actor_slot, s32 actor_idx, s32 model_idx, s32 is_stage_slot,
                                    CoreActorCollisionMesh *coll_mesh, CoreActorCollisionBatch *batch) {
    sceVu0FVECTOR probe_pos;
    sceVu0FVECTOR push_dir;
    CoreActorCollisionObj *actor;
    CoreActorCollisionGroup *group;
    CoreActorCollisionEntry *entry;
    s32 group_remaining;
    s32 tri_remaining;
    s32 ground_slot_idx;
    s32 test_walls;
    s32 test_floors;
    s32 restricted_mode;
    f32 double_radius;
    f32 actor_height;
    f32 floor_y;
    f32 hit_y;

    actor = actor_slot->actor;
    double_radius = batch->double_radii[actor_idx];
    floor_y = batch->best_floor_y[actor_idx];
    actor_height = actor->height;
    probe_pos[0] = actor->pos[0];
    probe_pos[2] = actor->pos[2];
    ground_slot_idx = (s32)actor->ground_slot_index;

    restricted_mode = (actor_slot->behavior_flags & 0x3) != 0;
    if (restricted_mode) {
        test_walls = (actor_slot->behavior_flags & 0x2) != 0;
        test_floors = !test_walls;
    } else {
        test_walls = 1;
        test_floors = 1;
    }

    group_remaining = coll_mesh->group_count;
    group = coll_mesh->groups;
    while (group_remaining != 0) {
        entry = (CoreActorCollisionEntry *)(group + 1);
        tri_remaining = (s32)group->strip_vertex_count - 2;
        if (test_walls && (entry->wall_flag == 0xFF)) {
            probe_pos[1] = actor->pos[1];
            do {
                core_test_wall_triangle_collision(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr,
                                                  probe_pos, double_radius, actor_height);
                if (CORE_ACTOR_COLL_SPR_RESULT->hit != 0) {
                    push_dir[0] = probe_pos[0] - CORE_ACTOR_COLL_SPR_RESULT->point[0];
                    push_dir[1] = 0.0f;
                    push_dir[2] = probe_pos[2] - CORE_ACTOR_COLL_SPR_RESULT->point[2];
                    sceVu0Normalize(push_dir, push_dir);
                    Vector_Scale(push_dir, push_dir, double_radius);
                    Vector_Copy(actor_slot->wall_normal, CORE_ACTOR_COLL_SPR_RESULT->wall_normal);
                    probe_pos[0] = CORE_ACTOR_COLL_SPR_RESULT->point[0] + push_dir[0];
                    probe_pos[2] = CORE_ACTOR_COLL_SPR_RESULT->point[2] + push_dir[2];
                    actor_slot->collision_flags |= 0x1;
                }
                tri_remaining -= 1;
                entry += 1;
            } while (tri_remaining != 0);
        } else if (test_floors && (entry->floor_flag == 0xFF)) {
            probe_pos[1] = actor->pos[1] - CORE_ACTOR_COLL_DROP_OFFSET_Y;
            do {
                core_w45_d_drop_onto_triangle(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr, probe_pos);
                if (CORE_ACTOR_COLL_SPR_RESULT->hit != 0) {
                    hit_y = CORE_ACTOR_COLL_SPR_RESULT->point[1];
                    s32 is_lower = (hit_y < floor_y);

                    if (is_lower) {
                        floor_y = hit_y;
                    }
                    if (is_lower || (is_stage_slot && restricted_mode)) {
                        batch->hit_floor[actor_idx] = 1;
                        actor_slot->collision_flags |= 0x2;
                        if (is_stage_slot) {
                            ground_slot_idx = model_idx;
                        }
                        if (is_stage_slot || !restricted_mode) {
                            batch->surface_types[actor_idx] = entry->surface_type;
                        }
                    }
                }
                tri_remaining -= 1;
                entry += 1;
            } while (tri_remaining != 0);
        } else {
            entry += tri_remaining;
        }
        group = (CoreActorCollisionGroup *)(entry + 2);
        group_remaining -= 1;
    }

    actor->pos[0] = probe_pos[0];
    actor->pos[2] = probe_pos[2];
    if (is_stage_slot && (actor->ground_slot_index != 0xFFFF)) {
        actor->ground_slot_index = (u16)ground_slot_idx;
    }
    batch->best_floor_y[actor_idx] = floor_y;
}

static void resolve_stage_mesh_collisions(CoreActorStageModelSlot *slots, u16 slot_count, s32 is_stage_slot,
                                          CoreActorCollisionBatch *batch) {
    CoreActorStageModelSlot *model_slot;
    CoreActorCollisionMesh *coll_mesh;
    CoreActorCollisionSlot *actor_slot;
    s32 model_idx;
    s32 actor_idx;
    s32 skipped_count;
    u8 outside;

    if (slot_count == 0) {
        return;
    }

    model_slot = slots;
    for (model_idx = 0; model_idx < (s32)slot_count; model_idx += 1, model_slot += 1) {
        if (is_stage_slot && (model_slot->flags & 0x20)) {
            continue;
        }
        if ((model_slot->flags & 0x2) || ((model_slot->model_info->zone_flags & 1) != batch->active_zone)) {
            continue;
        }

        coll_mesh = model_slot->collision_mesh;
        if (coll_mesh->vertex_count < 4U) {
            continue;
        }

        skipped_count = 0;
        for (actor_idx = batch->collidable_count - 1; actor_idx >= 0; actor_idx -= 1) {
            actor_slot = collidable_actor_slot_ptrs[actor_idx];
            outside = (u8)core_test_slot_xz_bounds(model_slot, actor_slot->actor->pos,
                                                   batch->double_radii[actor_idx] + coll_mesh->bounding_radius);
            batch->out_of_bounds[actor_idx] = outside;
            if (outside != 0) {
                skipped_count += 1;
            }
        }
        if (skipped_count == batch->collidable_count) {
            continue;
        }

        transform_mesh_vertices(model_slot->matrix, coll_mesh->vertices, coll_mesh->vertex_count);

        for (actor_idx = batch->collidable_count - 1; actor_idx >= 0; actor_idx -= 1) {
            if (batch->out_of_bounds[actor_idx] == 0) {
                test_actor_against_mesh(collidable_actor_slot_ptrs[actor_idx], actor_idx, model_idx, is_stage_slot,
                                        coll_mesh, batch);
            }
        }
    }
}

static void apply_actor_floor_steps(CoreActorCollisionBatch *batch) {
    CoreActorCollisionSlot *actor_slot;
    CoreActorCollisionObj *actor;
    s32 actor_idx;
    u8 surface;
    f32 floor_y;

    for (actor_idx = batch->collidable_count - 1; actor_idx >= 0; actor_idx -= 1) {
        actor_slot = collidable_actor_slot_ptrs[actor_idx];
        actor = actor_slot->actor;

        if (batch->hit_floor[actor_idx] != 0) {
            surface = batch->surface_types[actor_idx];
            switch (surface) {
            case 1:
            case 2:
                if (!(actor_slot->behavior_flags & 0x8) &&
                    ((actor->pos[1] - actor_slot->target_floor_y) > CORE_ACTOR_COLL_HAZARD_DROP_TOLERANCE)) {
                    actor_slot->health = 0;
                    actor->surface_type = surface;
                }
                break;
            default:
                break;
            }

            if (actor->surface_type != 1) {
                floor_y = batch->best_floor_y[actor_idx];
                if (actor->pos[1] < floor_y) {
                    actor_slot->step_down_active = 0;
                    actor_slot->step_down_timer = 0;
                    if (!(actor_slot->collision_flags & 0x8)) {
                        actor_slot->target_floor_y = floor_y;
                        if (!(actor_slot->behavior_flags & 0x8)) {
                            core_step_actor_up(actor_slot);
                        }
                    }
                } else if (floor_y < actor->pos[1]) {
                    actor_slot->step_up_active = 0;
                    actor_slot->step_up_timer = 0;
                    actor_slot->target_floor_y = floor_y;
                    core_step_actor_down(actor_slot);
                } else {
                    actor_slot->step_down_active = 0;
                    actor_slot->step_up_active = 0;
                    actor_slot->step_down_timer = 0;
                    actor_slot->step_up_timer = 0;
                }
            }
        }

        if (actor->surface_type == 1) {
            actor_slot->target_floor_y = CORE_ACTOR_COLL_FALL_FLOOR_Y;
            core_step_actor_up(actor_slot);
        }
    }
}
