/* Model dodge/turn readiness check (0x00136F50 - 0x00137023). */
#include "common.h"
#include "model/model_w48_d.h"

extern f32 entity_w31_d_abs_turn_toward_target(ModelW48DCtrl *ctrl, f32 turn_rate);
extern f32 entity_w31_d_move_forward_xz_velocity(ModelW48DCtrl *ctrl, f32 speed, f32 max_speed);

s32 model_w48_d_can_dodge_or_turn(ModelW48DCtrl *ctrl, ModelW48DActor *target, s32 should_turn) {
    f32 delta[4];
    f32 yaw_diff;
    s32 result;
    s32 in_front;

    if (should_turn != 0) {
        yaw_diff = entity_w31_d_abs_turn_toward_target(ctrl, 10.0f);
    } else {
        yaw_diff = 180.0f;
    }
    entity_w31_d_move_forward_xz_velocity(ctrl, 0.4f, 8.0f);
    result = 0;
    if (!(0.5235988f < yaw_diff)) {
        delta[0] = ctrl->target_pos[0] - target->pos[0];
        delta[2] = ctrl->target_pos[2] - target->pos[2];
        in_front = 1;
        if (!((delta[0] * ctrl->push_vec[0] + delta[2] * ctrl->push_vec[2]) >= 0.0f)) {
            in_front = 0;
        }
        result = in_front;
    }
    return result;
}
