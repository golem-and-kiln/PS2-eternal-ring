/* Guardian controller reset and chase step helpers (0x0014BD50 - 0x0014BF40). */
#include "common.h"
#include "map/map_w44_a.h"

extern void Vector_Normalize(void *dst, void *src);
extern void Vector_Subtract(void *out, void *lhs, void *rhs);
extern s32 entity_act_c_blend_channels(MapW44AGuardianCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_clamp_vector_length(f32 *vec, f32 max_len);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);

void map_w44_a_reset_action(MapW44AGuardianCtrl *ctrl) {
    ctrl->track_target = 0;
    ctrl->action_fn = NULL;
}

void map_w44_a_reset_timers(MapW44AGuardianCtrl *ctrl) {
    ctrl->work_timer = 0;
    ctrl->fx_timer_b = 0;
}

s32 map_w44_a_guardian_chase_step(MapW44AGuardianCtrl *ctrl, MapW44AActor *actor) {
    f32 dir[4];
    s32 result;
    u16 state_id;

    result = 0;
    entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
    Vector_Subtract(dir, ctrl->target_pos, actor->pos);
    dir[1] = 0.0f;
    Vector_Normalize(dir, dir);
    ctrl->fx_timer_b += 1;
    state_id = actor->model->bones[0].state_id;
    entity_act_c_blend_channels(ctrl, 3, 1, ctrl->fx_timer_b, 8, 1, 0.3f);

    switch (ctrl->work_timer) {
    case 0:
        ctrl->work_timer = 1;
        /* fallthrough */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 5.0f);
        ctrl->velocity[0] += dir[0] * map_guardian_chase_accel;
        ctrl->velocity[2] += dir[2] * map_guardian_chase_accel;
        entity_clamp_vector_length(ctrl->velocity, map_guardian_chase_max_speed);
        ctrl->work_timer = 2;
        break;
    case 2:
        if (state_id == 1) {
            result = 1;
        }
        if (state_id == 0x10) {
            result = -1;
        }
        if (result != 0) {
            ctrl->work_timer = 3;
        }
        break;
    case 3:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        ctrl->velocity[0] *= map_guardian_chase_vel_decay;
        ctrl->velocity[2] *= map_guardian_chase_vel_decay;
        if ((state_id == 7) || (state_id == 0x15)) {
            ctrl->work_timer = 1;
        }
        break;
    }

    actor->pos[0] += ctrl->velocity[0];
    actor->pos[2] += ctrl->velocity[2];
    return result;
}
