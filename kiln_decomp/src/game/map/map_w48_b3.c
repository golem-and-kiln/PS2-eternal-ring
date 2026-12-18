/* Sentry scout master-tracking strafe state (0x00142F88). */
#include "common.h"
#include "map/map_w48_b.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_world_to_actor_local_neg_xz(f32 *out, MapW48BActor *actor, f32 *pos);
extern void map_sentry_strafe_fire_step(void *ctrl, void *target);

void map_w48_b_sentry_track(MapW48BSentryCtrl *ctrl, MapW48BActor *actor) {
    f32 local_pos[4];
    f32 dir_x;
    f32 next_x;
    f32 dir_z;
    f32 next_z;

    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x14, 1, 0.1f);
    entity_world_to_actor_local_neg_xz(local_pos, actor, ctrl->master->actor->pos);

    dir_x = -1.0f;
    if (local_pos[0] >= 0.0f) {
        dir_x = 1.0f;
    }
    next_x = ctrl->vel_x + (dir_x * sentry_strafe_turn_accel);
    ctrl->vel_x = next_x;
    ctrl->vel_x = (next_x < -sentry_track_vel_x_max) ? -sentry_track_vel_x_max : ((next_x > sentry_track_vel_x_max) ? sentry_track_vel_x_max : next_x);

    dir_z = -1.0f;
    if (local_pos[2] >= sentry_track_z_threshold) {
        dir_z = 1.0f;
    }
    next_z = ctrl->vel_z + (dir_z * sentry_strafe_speed_step);
    ctrl->vel_z = next_z;
    ctrl->vel_z = (next_z < -sentry_track_vel_z_max) ? -sentry_track_vel_z_max : ((next_z > sentry_track_vel_z_max) ? sentry_track_vel_z_max : next_z);

    entity_w41_b_set_band_step_handler(ctrl, map_sentry_strafe_fire_step, map_sentry_strafe_fire_step, NULL, NULL, NULL);
}
