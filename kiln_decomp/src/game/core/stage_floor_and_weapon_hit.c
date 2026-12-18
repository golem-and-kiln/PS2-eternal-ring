/* Player weapon sweep hit detection, stage floor queries, and initial ground snapping. */
#include "common.h"
#include "core/stage_floor_and_weapon_hit.h"
#include <math.h>
#include <stdint.h>

static void transform_hit_mesh_vertices(sceVu0FMATRIX matrix, sceVu0FVECTOR *src_verts, u32 vertex_count);
static void resolve_ground_sync_actors(CoreStageHitModelSlot *actor_slots, u16 actor_count, s32 active_zone, f32 *probe_pos, CoreStageGroundSyncAccum *accum);
static void resolve_ground_sync_models(CoreStageHitModelSlot *slots, u16 slot_count, s32 filter_flags, s32 record_ground_slot, s32 active_zone, f32 *probe_pos, CoreStageGroundSyncAccum *accum);
static void apply_ground_sync_step(const CoreStageGroundSyncAccum *accum);

void core_check_player_sword_hits(CoreWeaponModelSlot *weapon_model) {
    sceVu0FVECTOR blade_start;
    sceVu0FVECTOR blade_end;
    sceVu0FVECTOR sweep_dir;
    sceVu0FVECTOR sweep_origin;
    CoreStageHitSpellPower power_copy;
    CoreStageHitActorSlot *slot;
    CoreStageHitActorObj *actor;
    CoreStageHitActorBehavior *behavior;
    u16 actor_count;
    s32 base_pair_idx;
    s32 slot_idx;
    s32 should_damage;
    s32 byte_idx;
    s32 bit_idx;
    f32 remaining_reach;
    f32 sweep_len;
    u8 flip_flag;

    base_pair_idx = (s32)weapon_model->anim_state->frame_idx * 2;
    flip_flag = player_render_work.attack_data->flip_flag;

    Vector_Copy(blade_start, player_weapon_hit_verts[base_pair_idx + flip_flag]);
    Vector_Copy(sweep_origin, blade_start);
    Vector_Copy(blade_end, player_weapon_hit_verts[base_pair_idx + (1 - flip_flag)]);
    Vector_Subtract(sweep_dir, blade_end, blade_start);

    sweep_len = sqrtf((sweep_dir[0] * sweep_dir[0]) + (sweep_dir[1] * sweep_dir[1]) + (sweep_dir[2] * sweep_dir[2]));
    remaining_reach = sweep_len * CORE_STAGE_HIT_SWEEP_REACH_SCALE;
    sceVu0Normalize(sweep_dir, sweep_dir);

    actor_count = stage_control->active_slots;
    if (actor_count == 0) {
        return;
    }

    slot = active_actor_slots;
    for (slot_idx = 0; slot_idx < (s32)actor_count; slot_idx += 1, slot += 1) {
        should_damage = 1;
        if ((slot->slot_id == 0) || (slot->health <= 0)) {
            continue;
        }

        actor = slot->actor;
        if ((actor->flags & 0x27) || ((actor->model_info->zone_flags & 1) != game_work_state.active_zone)) {
            continue;
        }

        byte_idx = slot_idx >> 3;
        bit_idx = slot_idx & 7;
        if ((player_render_work.hit_actor_mask[byte_idx] >> bit_idx) & 1) {
            continue;
        }

        CORE_STAGE_HIT_SPR_RESULT->extra.ray.hit = 0;
        core_test_swept_cylinder_hit(actor->pos, sweep_origin, sweep_dir, actor->radius, actor->height, remaining_reach);
        if (CORE_STAGE_HIT_SPR_RESULT->extra.ray.hit == 0) {
            continue;
        }

        remaining_reach = CORE_STAGE_HIT_SPR_RESULT->extra.ray.distance;
        player_render_work.hit_actor_mask[byte_idx] |= (u8)(1U << bit_idx);

        if (slot->on_hit_callback != NULL) {
            flip_flag = player_render_work.attack_data->flip_flag;
            Vector_Copy(CORE_STAGE_HIT_SPR_RESULT->point, player_weapon_hit_verts[base_pair_idx + (1 - flip_flag)]);
            Vector_Copy(CORE_STAGE_HIT_SPR_RESULT->extra.prev_pos, player_weapon_hit_verts[(base_pair_idx - 2) + (1 - flip_flag)]);
            CORE_STAGE_HIT_SPR_RESULT->attack_id = (s16)player_render_work.attack_data->attack_id;
            should_damage = slot->on_hit_callback(slot, CORE_STAGE_HIT_SPR_RESULT->point, player_render_work.attack_data);
            if (should_damage == 0) {
                continue;
            }
        }

        if (should_damage != 2) {
            power_copy = player_render_work.attack_data->power_data;
            if (game_work_state.mode_flags & 4) {
                power_copy.elem_power[0] += power_copy.elem_power[6] / 2;
            }

            slot->hit_flags_60 |= 1;
            slot->hit_flags_62 |= player_render_work.attack_data->attack_id;
            spell_damage_attacker_buf.power_data = &power_copy;
            spell_damage_attacker_buf.resist_table = sound_player_base_stats.resist_table;
            spell_damage_attacker_buf.status_timers = sound_player_base_stats.status_timers;

            behavior = actor->actor_behavior;
            spell_damage_defender_buf.power_data = &behavior->attacks[0];
            spell_damage_defender_buf.resist_table = behavior->resist_table;
            spell_damage_defender_buf.status_immunity_mask = behavior->status_immunity_mask;
            spell_damage_defender_buf.status_timers = slot->status_timers;
            libdev_calc_actor_spell_damage();

            slot->damage_accum += craft_preview_result.damage;
            slot->pending_damage += craft_preview_result.damage;
            if ((game_work_state.mode_flags & 4) && (slot->slot_id == 5)) {
                slot->hit_counter += 1;
            }
        }

        if ((slot->damage_clear_timer == 0) && (slot->slot_id != 5)) {
            effect_w29_b_spawn_spell(2, CORE_STAGE_HIT_SPR_RESULT->point, CORE_STAGE_HIT_SPR_RESULT->point,
                                     (s32)(uintptr_t)&player_spell_power_buf, 0x100);
        }
    }
}

s32 core_find_stage_floor_y(f32 *pos, f32 *out_y) {
    CoreStageHitModelSlot *slot;
    CoreStageHitCollisionMesh *coll_mesh;
    CoreStageHitMeshGroup *group;
    CoreStageHitMeshEntry *entry;
    s32 active_zone;
    s32 slot_count;
    s32 slot_idx;
    s32 group_remaining;
    s32 tri_remaining;
    s32 best_surface_type;
    f32 best_floor_y;
    f32 hit_y;

    active_zone = (s32)stage_tex_alt_bank_active;
    best_floor_y = CORE_STAGE_HIT_FALL_FLOOR_Y;
    best_surface_type = -1;
    slot_count = (s32)stage_control->slot_count;
    slot = (CoreStageHitModelSlot *)(uintptr_t)stage_model_slots;

    for (slot_idx = 0; slot_idx < slot_count; slot_idx += 1, slot += 1) {
        if ((slot->flags & 0x22) || ((slot->model_info->zone_flags & 1) != active_zone)) {
            continue;
        }

        coll_mesh = slot->collision_mesh;
        if (coll_mesh->vertex_count < 4U) {
            continue;
        }
        if (core_test_slot_xz_bounds(slot, pos, coll_mesh->bounding_radius) != 0) {
            continue;
        }

        transform_hit_mesh_vertices(slot->matrix, coll_mesh->vertices, coll_mesh->vertex_count);

        group_remaining = coll_mesh->group_count;
        group = coll_mesh->groups;
        while (group_remaining != 0) {
            tri_remaining = (s32)group->strip_vertex_count - 2;
            entry = (CoreStageHitMeshEntry *)(group + 1);
            if ((entry->floor_flag == 0xFF) && (entry->surface_type != 1)) {
                do {
                    core_w45_d_drop_onto_triangle(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr, pos);
                    if (CORE_STAGE_HIT_SPR_RESULT->extra.ray.hit != 0) {
                        hit_y = CORE_STAGE_HIT_SPR_RESULT->point[1];
                        if (hit_y < best_floor_y) {
                            best_floor_y = hit_y;
                            best_surface_type = entry->surface_type;
                        }
                    }
                    tri_remaining -= 1;
                    entry += 1;
                } while (tri_remaining != 0);
            } else {
                entry += tri_remaining;
            }
            group = (CoreStageHitMeshGroup *)(entry + 2);
            group_remaining -= 1;
        }
    }

    *out_y = best_floor_y;
    return best_surface_type + 1;
}

void core_sync_player_stage_ground(void) {
    sceVu0FVECTOR probe_pos;
    CoreStageGroundSyncAccum accum;
    CoreStageHitModelSlot *ground_slot;
    u16 slot_count;
    u16 prop_count;
    u16 actor_count;
    s32 active_zone;
    u8 room_id;

    actor_count = stage_control->active_slots;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    active_zone = (s32)game_work_state.active_zone;

    accum.best_floor_y = CORE_STAGE_HIT_FALL_FLOOR_Y;
    accum.hit_floor = 0;
    accum.best_surface_type = 0;
    accum.player_radius = player_render_work.radius;
    accum.player_height = player_render_work.height;
    accum.probe_y_base = game_camera.pos[1] + accum.player_height;

    probe_pos[0] = game_camera.pos[0];
    probe_pos[1] = player_render_work.eye_height_offset;
    probe_pos[2] = game_camera.pos[2];
    probe_pos[3] = 1.0f;

    resolve_ground_sync_actors((CoreStageHitModelSlot *)(uintptr_t)stage_actor_model_slots, actor_count, active_zone, probe_pos, &accum);
    resolve_ground_sync_models((CoreStageHitModelSlot *)(uintptr_t)stage_model_slots, slot_count, 0, 1, active_zone, probe_pos, &accum);
    resolve_ground_sync_models((CoreStageHitModelSlot *)(uintptr_t)stage_prop_model_slots, prop_count, 1, 0, active_zone, probe_pos, &accum);

    apply_ground_sync_step(&accum);

    game_camera.pos[0] = probe_pos[0];
    game_camera.pos[2] = probe_pos[2];
    ground_slot = &((CoreStageHitModelSlot *)(uintptr_t)stage_model_slots)[(u16)player_render_work.ground_slot_index];
    room_id = ground_slot->model_info->room_id;
    game_work_state.prev_room_id = 0xFF;
    game_work_state.room_id = (u16)room_id;
    core_update_room_visibility(current_stage_id);
}

void core_snap_actors_to_stage_floor(void) {
    u8 hit_flags[CORE_STAGE_HIT_ACTOR_POOL_CAP];
    u8 out_of_bounds[CORE_STAGE_HIT_ACTOR_POOL_CAP];
    f32 best_floor_y[CORE_STAGE_HIT_ACTOR_POOL_CAP];
    sceVu0FVECTOR probe_pos;
    CoreStageHitActorSlot *actor_slot;
    CoreStageHitActorObj *actor;
    CoreStageHitModelSlot *model_slot;
    CoreStageHitCollisionMesh *coll_mesh;
    CoreStageHitMeshGroup *group;
    CoreStageHitMeshEntry *entry;
    s32 actor_count;
    s32 slot_count;
    s32 collected;
    s32 model_idx;
    s32 actor_idx;
    s32 skipped_count;
    s32 group_remaining;
    s32 tri_remaining;
    f32 floor_y;
    f32 hit_y;

    actor_count = (s32)stage_control->active_slots;
    slot_count = (s32)stage_control->slot_count;
    Memory_ZeroWords(hit_flags, sizeof(hit_flags) / sizeof(u32));

    collected = 0;
    actor_slot = active_actor_slots;
    for (actor_idx = 0; actor_idx < actor_count; actor_idx += 1, actor_slot += 1) {
        best_floor_y[collected] = CORE_STAGE_HIT_FALL_FLOOR_Y;
        actor_slot->collision_flags = 0;
        collidable_actor_slot_ptrs[collected] = actor_slot;
        collected += 1;
    }

    if (collected == 0) {
        return;
    }

    model_slot = (CoreStageHitModelSlot *)(uintptr_t)stage_model_slots;
    for (model_idx = 0; model_idx < slot_count; model_idx += 1, model_slot += 1) {
        if (model_slot->flags & 2) {
            continue;
        }

        coll_mesh = model_slot->collision_mesh;
        if (coll_mesh->vertex_count < 4U) {
            continue;
        }

        skipped_count = 0;
        for (actor_idx = 0; actor_idx < collected; actor_idx += 1) {
            actor = collidable_actor_slot_ptrs[actor_idx]->actor;
            out_of_bounds[actor_idx] = 0;
            if (((model_slot->model_info->zone_flags & 1) != (actor->model_info->zone_flags & 1)) ||
                (core_test_slot_xz_bounds(model_slot, actor->pos, actor->radius + coll_mesh->bounding_radius) != 0)) {
                out_of_bounds[actor_idx] = 1;
                skipped_count += 1;
            }
        }
        if (skipped_count == collected) {
            continue;
        }

        transform_hit_mesh_vertices(model_slot->matrix, coll_mesh->vertices, coll_mesh->vertex_count);

        for (actor_idx = 0; actor_idx < collected; actor_idx += 1) {
            if (out_of_bounds[actor_idx] != 0) {
                continue;
            }

            floor_y = best_floor_y[actor_idx];
            actor = collidable_actor_slot_ptrs[actor_idx]->actor;
            probe_pos[0] = actor->pos[0];
            probe_pos[1] = actor->pos[1] - CORE_STAGE_HIT_DROP_OFFSET_Y;
            probe_pos[2] = actor->pos[2];

            group_remaining = coll_mesh->group_count;
            group = coll_mesh->groups;
            while (group_remaining != 0) {
                tri_remaining = (s32)group->strip_vertex_count - 2;
                entry = (CoreStageHitMeshEntry *)(group + 1);
                if (entry->floor_flag == 0xFF) {
                    do {
                        core_w45_d_drop_onto_triangle(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr, probe_pos);
                        if (CORE_STAGE_HIT_SPR_RESULT->extra.ray.hit != 0) {
                            hit_y = CORE_STAGE_HIT_SPR_RESULT->point[1];
                            if (hit_y < floor_y) {
                                actor->ground_slot_index = (u16)model_idx;
                                floor_y = hit_y;
                            }
                            hit_flags[actor_idx] = 1;
                        }
                        tri_remaining -= 1;
                        entry += 1;
                    } while (tri_remaining != 0);
                } else {
                    entry += tri_remaining;
                }
                group = (CoreStageHitMeshGroup *)(entry + 2);
                group_remaining -= 1;
            }

            best_floor_y[actor_idx] = floor_y;
        }
    }

    actor_slot = active_actor_slots;
    for (actor_idx = 0; actor_idx < actor_count; actor_idx += 1, actor_slot += 1) {
        actor = actor_slot->actor;
        if (hit_flags[actor_idx] != 0) {
            actor_slot->target_floor_y = best_floor_y[actor_idx];
        } else {
            actor_slot->target_floor_y = actor->pos[1];
            actor->ground_slot_index = 0xFFFF;
        }
    }
}

static void transform_hit_mesh_vertices(sceVu0FMATRIX matrix, sceVu0FVECTOR *src_verts, u32 vertex_count) {
    sceVu0FVECTOR *dst_verts;
    u32 i;

    dst_verts = CORE_STAGE_HIT_SPR_VERTS;
    Vu0_LoadMatrix(matrix);
    for (i = 0; i < vertex_count; i += 1) {
        Vector_ApplyMatrix(dst_verts[i], matrix, src_verts[i]);
    }
}

static void resolve_ground_sync_actors(CoreStageHitModelSlot *actor_slots, u16 actor_count, s32 active_zone, f32 *probe_pos, CoreStageGroundSyncAccum *accum) {
    sceVu0FVECTOR push_dir;
    CoreStageHitModelSlot *slot;
    u16 remaining;

    if (actor_count == 0) {
        return;
    }

    slot = actor_slots;
    remaining = actor_count;
    do {
        if (!(slot->flags & 4) && !(slot->flags & 2) && (slot->actor_behavior->flags & 4) &&
            ((slot->model_info->zone_flags & 1) == active_zone)) {
            probe_pos[1] = accum->probe_y_base;
            CORE_STAGE_HIT_SPR_RESULT->extra.ray.hit = 0;
            core_w45_d_cylinder_cylinder(probe_pos, slot->pos, accum->player_radius, accum->player_height, slot->radius, slot->height);
            if (CORE_STAGE_HIT_SPR_RESULT->extra.ray.hit != 0) {
                push_dir[0] = probe_pos[0] - CORE_STAGE_HIT_SPR_RESULT->point[0];
                push_dir[1] = 0.0f;
                push_dir[2] = probe_pos[2] - CORE_STAGE_HIT_SPR_RESULT->point[2];
                sceVu0Normalize(push_dir, push_dir);
                Vector_Scale(push_dir, push_dir, accum->player_radius);
                probe_pos[0] = CORE_STAGE_HIT_SPR_RESULT->point[0] + push_dir[0];
                probe_pos[2] = CORE_STAGE_HIT_SPR_RESULT->point[2] + push_dir[2];
            }
        }
        remaining -= 1;
        slot += 1;
    } while (remaining != 0);
}

static void resolve_ground_sync_models(CoreStageHitModelSlot *slots, u16 slot_count, s32 filter_flags, s32 record_ground_slot, s32 active_zone, f32 *probe_pos, CoreStageGroundSyncAccum *accum) {
    sceVu0FVECTOR push_dir;
    CoreStageHitModelSlot *slot;
    CoreStageHitCollisionMesh *coll_mesh;
    CoreStageHitMeshGroup *group;
    CoreStageHitMeshEntry *entry;
    s32 slot_idx;
    s32 group_remaining;
    s32 tri_remaining;
    f32 hit_y;

    if (slot_count == 0) {
        return;
    }

    slot = slots;
    for (slot_idx = 0; slot_idx < (s32)slot_count; slot_idx += 1, slot += 1) {
        if (filter_flags && (slot->flags & 3)) {
            continue;
        }
        if ((slot->model_info->zone_flags & 1) != active_zone) {
            continue;
        }

        coll_mesh = slot->collision_mesh;
        if (coll_mesh->vertex_count < 4U) {
            continue;
        }
        if (core_test_slot_xz_bounds(slot, game_camera.pos, coll_mesh->bounding_radius + accum->player_radius) != 0) {
            continue;
        }

        transform_hit_mesh_vertices(slot->matrix, coll_mesh->vertices, coll_mesh->vertex_count);

        group_remaining = coll_mesh->group_count;
        group = coll_mesh->groups;
        while (group_remaining != 0) {
            tri_remaining = (s32)group->strip_vertex_count - 2;
            entry = (CoreStageHitMeshEntry *)(group + 1);
            if (entry->wall_flag == 0xFF) {
                do {
                    probe_pos[1] = accum->probe_y_base;
                    core_test_wall_triangle_collision(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr,
                                                      probe_pos, accum->player_radius, accum->player_height);
                    if (CORE_STAGE_HIT_SPR_RESULT->extra.ray.hit != 0) {
                        push_dir[0] = probe_pos[0] - CORE_STAGE_HIT_SPR_RESULT->point[0];
                        push_dir[1] = 0.0f;
                        push_dir[2] = probe_pos[2] - CORE_STAGE_HIT_SPR_RESULT->point[2];
                        sceVu0Normalize(push_dir, push_dir);
                        Vector_Scale(push_dir, push_dir, accum->player_radius);
                        probe_pos[0] = CORE_STAGE_HIT_SPR_RESULT->point[0] + push_dir[0];
                        probe_pos[2] = CORE_STAGE_HIT_SPR_RESULT->point[2] + push_dir[2];
                    }
                    tri_remaining -= 1;
                    entry += 1;
                } while (tri_remaining != 0);
            } else if (entry->floor_flag == 0xFF) {
                do {
                    probe_pos[1] = accum->probe_y_base - CORE_STAGE_HIT_DROP_OFFSET_Y;
                    core_w45_d_drop_onto_triangle(entry[0].vertex_ptr, entry[1].vertex_ptr, entry[2].vertex_ptr, probe_pos);
                    if (CORE_STAGE_HIT_SPR_RESULT->extra.ray.hit != 0) {
                        hit_y = CORE_STAGE_HIT_SPR_RESULT->point[1];
                        if (hit_y < accum->best_floor_y) {
                            accum->best_floor_y = hit_y;
                            accum->best_surface_type = (u8)entry->surface_type;
                            if (record_ground_slot) {
                                player_render_work.ground_slot_index = (s16)slot_idx;
                            }
                            accum->hit_floor = 1;
                        }
                    }
                    tri_remaining -= 1;
                    entry += 1;
                } while (tri_remaining != 0);
            } else {
                entry += tri_remaining;
            }
            group = (CoreStageHitMeshGroup *)(entry + 2);
            group_remaining -= 1;
        }
    }
}

static void apply_ground_sync_step(const CoreStageGroundSyncAccum *accum) {
    if (accum->hit_floor == 0) {
        return;
    }

    if (accum->probe_y_base < accum->best_floor_y) {
        player_render_work.target_floor_y = accum->best_floor_y;
        player_render_work.step_down_active = 0;
        player_render_work.step_down_timer = 0;
        core_step_player_up();
        if ((accum->best_surface_type == 1) &&
            ((player_render_work.eye_height_offset - player_render_work.target_floor_y) > CORE_STAGE_HIT_HAZARD_DROP_LIMIT)) {
            player_render_work.surface_hazard_timer = 0x7FFF;
            game_work_state.hazard_saved_hp = game_work_state.player_hp;
            player_render_work.surface_type = (s8)accum->best_surface_type;
        }
    } else if (accum->best_floor_y < player_render_work.eye_height_offset) {
        player_render_work.target_floor_y = accum->best_floor_y;
        player_render_work.step_up_active = 0;
        player_render_work.step_up_timer = 0;
        core_step_player_down();
    } else {
        player_render_work.step_up_timer = 0;
        player_render_work.step_down_active = 0;
        player_render_work.step_up_active = 0;
        player_render_work.step_down_timer = 0;
    }
}
