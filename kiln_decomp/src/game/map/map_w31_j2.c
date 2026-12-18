/* Stalker orb tracking and sentry scout initialization (0x00142860 - 0x00142A68). */
#include "common.h"
#include "map/map_w31_j.h"

extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_ApplyMatrix(f32 *dst, f32 matrix[4][4], f32 *src);
extern void *entity_actor_spawn_local_effect(void *actor, s8 effect_id, f32 *local_pos);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern void entity_w31_a_update_actor_matrices(void *actor);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 entity_w41_b_has_entity_id(void *ctrl, s32 entity_id);
extern void map_sentry_strafe_fire_step(void *ctrl, void *target);
extern void map_w48_b_sentry_track(void *ctrl, void *actor);
extern void map_w48_b_sentry_on_hit(MapW31JSentryCtrl *ctrl);
extern void sentry_scout_idle(MapW31JSentryCtrl *ctrl);
extern void sentry_scout_on_death(MapW31JSentryCtrl *ctrl, void *target);
extern void sentry_scout_update(MapW31JSentryCtrl *ctrl, void *target);
extern void sentry_scout_wait(MapW31JSentryCtrl *ctrl);

void map_w31_j_stalker_update_orb(MapW31JStalkerCtrl *ctrl, MapW31JStalkerActor *actor) {
    f32 world_offset[4];
    MapW31JOrbEffect *orb;

    if (ctrl->orb_fx == NULL) {
        effect_particle_params.fade = 0x1B;
        orb = entity_actor_spawn_local_effect(actor, 0x2B, (f32 *)9);
        if (orb == NULL) {
            return;
        }
        ctrl->orb_fx = orb;
        ctrl->orb_pos = orb->sub->pos;
    }
    entity_w31_a_update_actor_matrices(actor);
    Vector_ApplyMatrix(world_offset, actor->model->bones[11].mat, map_stalker_orb_bone_offset);
    Vector_Add(ctrl->orb_pos, world_offset, actor->model->bones[11].mat[3]);
}

void map_w31_j_stalker_clear_orb(MapW31JStalkerCtrl *ctrl) {
    MapW31JOrbEffect *orb;

    orb = ctrl->orb_fx;
    if (orb != NULL) {
        ctrl->orb_fx = NULL;
        orb->stop_flag = 1;
        ctrl->orb_pos = NULL;
    }
}

void map_w31_j_sentry_init(MapW31JSentryCtrl *ctrl) {
    if (entity_w41_b_has_entity_id(ctrl->master, 0xE) != 0) {
        ctrl->track_target = 1;
    } else {
        ctrl->track_target = 0;
    }
    ctrl->cooldown = 0;
    ctrl->vel_x = 0;
    ctrl->vel_z = 0;
    if (ctrl->track_target != 0) {
        ctrl->on_defend = ctrl->on_attack = (MapW31JSentryFn)(void *)map_w48_b_sentry_track;
        ctrl->on_hit_b = ctrl->on_hit_a = map_w48_b_sentry_on_hit;
        ctrl->on_death = sentry_scout_on_death;
    } else {
        ctrl->on_attack = (MapW31JSentryFn)sentry_scout_idle;
        ctrl->on_defend = (MapW31JSentryFn)sentry_scout_wait;
        ctrl->on_hit_b = ctrl->on_hit_a = map_w48_b_sentry_on_hit;
    }
    ctrl->on_update = sentry_scout_update;
    ctrl->state_flags |= 8;
    entity_w31_d_queue_step_handler(ctrl, map_w31_j_sentry_action);
}

void map_w31_j_sentry_action(MapW31JSentryCtrl *ctrl) {
    if (ctrl->track_target != 0) {
        entity_w31_d_call_step_handler(ctrl, map_w48_b_sentry_track);
        return;
    }
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.1f);
    entity_w41_b_set_band_step_handler(ctrl, map_sentry_strafe_fire_step, map_sentry_strafe_fire_step, ctrl->on_attack, ctrl->on_defend, NULL);
}
