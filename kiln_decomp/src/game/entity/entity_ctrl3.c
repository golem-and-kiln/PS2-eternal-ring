/* Entity yaw/pitch targeting, distance, and range band helpers (0x001301F8 - 0x001307E0). */
#include "common.h"
#include "entity/entity_ctrl.h"
#include "math/vec_math.h"
#include "math/vu0.h"
#include <math.h>

extern f64 fabs(f64 value);
extern f32 entity_w31_a_calc_target_yaw_diff(EntityCtrl *ctrl, f32 *pos);
extern s32 entity_eval_target_range(EntityCtrl *ctrl, EntityCtrlTargetRange *range);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);

f32 entity_ctrl_abs_target_angle(EntityCtrl *ctrl, f32 *pos) {
    return (f32)fabs((f64)entity_w31_a_calc_target_yaw_diff(ctrl, pos));
}

f32 entity_ctrl_yaw_diff_to_target(EntityCtrl *ctrl) {
    EntityCtrlActor *actor;
    f32 yaw;
    f32 angle;

    actor = ctrl->actor;
    yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
    angle = actor->rot[1] + TWO_PI;
    return entity_act_h_wrap_angle_diff(yaw, (angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI);
}

f32 entity_ctrl_abs_yaw_diff_to_target(EntityCtrl *ctrl) {
    EntityCtrlActor *actor;
    f32 yaw;
    f32 angle;

    actor = ctrl->actor;
    yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
    angle = actor->rot[1] + TWO_PI;
    return (f32)fabs((f64)entity_act_h_wrap_angle_diff(yaw, (angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI));
}

f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos) {
    f32 diff[4];

    Vector_Subtract(diff, to_pos, from_pos);
    return atan2f(diff[0], diff[2]);
}

f32 entity_actor_yaw_diff_to_pos(EntityCtrlActor *actor, f32 *target_pos) {
    f32 diff[4];
    f32 angle;

    Vector_Subtract(diff, target_pos, actor->pos);
    angle = atan2f(diff[0], diff[2]) + TWO_PI;
    return entity_act_h_wrap_angle_diff((angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI, actor->rot[1]);
}

f32 entity_actor_yaw_turn_sign(EntityCtrlActor *actor, f32 *target_pos) {
    f32 diff[4];
    f32 angle;
    f32 delta;

    Vector_Subtract(diff, target_pos, actor->pos);
    angle = atan2f(diff[0], diff[2]) + TWO_PI;
    delta = entity_act_h_wrap_angle_diff((angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI, actor->rot[1]);
    if (delta == 0.0f) {
        return 0.0f;
    }
    if (delta < 0.0f) {
        return -1.0f;
    }
    return 1.0f;
}

f32 entity_actor_yaw_turn_step(EntityCtrlActor *actor, f32 *target_pos, f32 step) {
    f32 diff[4];
    f32 angle;
    f32 delta;
    f32 sign;
    f32 signed_step;

    Vector_Subtract(diff, target_pos, actor->pos);
    angle = atan2f(diff[0], diff[2]) + TWO_PI;
    delta = entity_act_h_wrap_angle_diff((angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI, actor->rot[1]);
    if (delta == 0.0f) {
        sign = 0.0f;
    } else if (delta < 0.0f) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    signed_step = step;
    if (sign < 0.0f) {
        signed_step = -signed_step;
    }
    return signed_step;
}

void entity_calc_pitch_yaw_angles(f32 *out_angles, f32 *from_pos, f32 *to_pos) {
    f32 diff[4];
    f32 xz_dist;

    Vector_Subtract(diff, to_pos, from_pos);
    xz_dist = sqrtf(diff[0] * diff[0] + diff[2] * diff[2]);
    out_angles[0] = atan2f(-diff[1], xz_dist);
    out_angles[1] = atan2f(diff[0], diff[2]);
    out_angles[2] = 0.0f;
    out_angles[3] = 0.0f;
}

void entity_ctrl_calc_aim_angles(EntityCtrl *ctrl, f32 *out_angles, f32 *from_pos) {
    f32 diff[4];
    f32 xz_dist;
    f32 *target_pos;

    target_pos = ctrl->target_pos;
    Vector_Subtract(diff, target_pos, from_pos);
    xz_dist = sqrtf(diff[0] * diff[0] + diff[2] * diff[2]);
    out_angles[0] = atan2f(-diff[1], xz_dist);
    out_angles[1] = atan2f(diff[0], diff[2]);
    out_angles[2] = 0.0f;
    out_angles[3] = 0.0f;
}

f32 entity_ctrl_dist_3d_to_target(EntityCtrl *ctrl) {
    return Vec_Distance3D(ctrl->actor->pos, ctrl->target_pos);
}

f32 entity_ctrl_abs_height_diff_ref(EntityCtrl *ctrl) {
    return (f32)fabs((f64)(player_eye_height_offset[0] - ctrl->actor->pos[1]));
}

f32 entity_ctrl_dist_xz_to_target(EntityCtrl *ctrl) {
    return Vec_DistanceXZ(ctrl->actor->pos, ctrl->target_pos);
}

s32 entity_ctrl_get_target_band(EntityCtrl *ctrl) {
    return entity_eval_target_range(ctrl, &ctrl->target_range);
}

void entity_dir_xz_from_player(f32 *out_dir, f32 *from_pos) {
    f32 diff[4];

    Vector_Subtract(diff, from_pos, game_camera);
    diff[1] = 0.0f;
    Vector_Normalize(out_dir, diff);
}
