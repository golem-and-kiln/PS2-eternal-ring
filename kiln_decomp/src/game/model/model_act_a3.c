/* Model flyer movement and dive transition (part 3: 0x0013A888 - 0x0013AA24). */
#include "common.h"
#include "model/model_act_a.h"

extern void Vector_Add(f32 *out, f32 *vec_a, f32 *vec_b);

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b6b0
extern s32 entity_motion_op_b6b0(ModelActACtrl *ctrl, s32 anim_id, s32 blend, f32 speed);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelActACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

extern void entity_w44_e_set_forward_velocity(ModelActACtrl *ctrl, f32 param);
extern s32 sound_ops_a_play_se_simple(s32 param0, s32 param1);

void model_act_a_flyer_move(ModelActACtrl *ctrl) {
    ModelActAActor *actor = ctrl->actor;
    s8 phase = ctrl->sub_phase;
    f32 speed;
    s32 count;
    f64 abs_pitch;

    if (phase != 0) {
        entity_motion_op_b6b0(ctrl, 0x10, 1, 0.1f);
        ctrl->move_speed *= model_flyer_move_speed_decay;
        if (ctrl->move_speed < model_flyer_dash_stop_speed) {
            ctrl->sub_phase = 0;
            ctrl->step_timer = 0;
        }
    } else {
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x17, 1, 0.18f) != 0) {
            if (actor->skeleton->wing_state == 5) {
                sound_ops_a_play_se_simple(ctrl->actor->model->model_id, 0x7F);
            }
        }
        speed = ctrl->move_speed + flyer_leap_accel;
        ctrl->move_speed = speed;
        if (speed > flyer_leap_max_speed) {
            ctrl->move_speed = flyer_leap_max_speed;
            count = ctrl->dash_count + 1;
            ctrl->dash_count = count;
            if (count >= (s32)flyer_leap_max_dash_ticks) {
                abs_pitch = actor->rot[0];
                if (abs_pitch < 0.0) {
                    abs_pitch = -abs_pitch;
                }
                if (abs_pitch <= (f64)((0.1f * PI) / 180.0f) &&
                    actor->skeleton->wing_state < 4) {
                    ctrl->sub_phase = 1;
                    actor->rot[0] = (0.1f * PI) / 180.0f;
                    ctrl->step_timer = 0;
                }
            }
        } else {
            ctrl->dash_count = 0;
        }
    }
    entity_w44_e_set_forward_velocity(ctrl, ctrl->move_speed);
    Vector_Add(actor->pos, actor->pos, ctrl->push_vec);
}
