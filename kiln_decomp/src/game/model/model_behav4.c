/* Model sentinel idle and turn-target evaluation state. */
#include "common.h"
#include "model/model_behav.h"

extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_rand_signed_range(s32 min_val, s32 max_val);

extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, ModelBehavCtrl *ctrl, f32 *pos);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

extern void model_sentinel_dash_step(ModelBehavCtrl *ctrl, ModelBehavActor *target);
extern void model_sentinel_melee_attack(ModelBehavCtrl *ctrl, ModelBehavActor *target);
extern void model_w46_i_sentinel_beam(ModelBehavCtrl *ctrl, ModelBehavActor *target);
extern s32 model_behav_step_wing_flap(ModelBehavCtrl *ctrl);
extern void model_w41_d_sentinel_start_dash(ModelBehavCtrl *ctrl, s32 band);

void model_behav_sentinel_idle(ModelBehavCtrl *ctrl, ModelBehavActor *target) {
    s32 band;
    f32 raw_angle;
    f32 delta_yaw;
    f64 abs_yaw;

    switch (ctrl->step_state) {
    case 0:
        ctrl->wait_timer = entity_rand_range(0x1E, 0xF0);
        ctrl->idle_frames = 0;
        ctrl->step_state += 1;
        return;
    case 1:
        model_behav_step_wing_flap(ctrl);
        if (ctrl->sub_phase != 0) {
            model_w41_d_sentinel_start_dash(ctrl, entity_ctrl_get_target_band(ctrl));
            return;
        }
        band = entity_ctrl_get_target_band(ctrl);
        if (band == 4) {
            ctrl->idle_frames = 0;
        } else {
            ctrl->idle_frames += 1;
        }
        ctrl->wait_timer -= 1;
        if (ctrl->wait_timer <= 0) {
            if (ctrl->idle_frames >= 0x79) {
                if (band == 0) {
                    entity_w31_d_queue_step_handler(ctrl, model_sentinel_melee_attack);
                } else {
                    entity_w31_d_queue_step_handler(ctrl, model_w46_i_sentinel_beam);
                }
                return;
            }
            if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, target->pos) != 0) {
                raw_angle = entity_calc_xz_yaw(target->pos, ctrl->aim_pos) + 6.2831854820251465f;
                raw_angle -= (f32)(s32)(raw_angle / 6.2831854820251465f) * 6.2831854820251465f;
                delta_yaw = entity_act_h_wrap_angle_diff(raw_angle - 3.1415927410125732f, target->rot[1]);
                delta_yaw = (delta_yaw < -1.5707963705062866f) ? -1.5707963705062866f
                          : ((delta_yaw > 1.5707963705062866f) ? 1.5707963705062866f : delta_yaw);
            } else {
                delta_yaw = (f32)entity_rand_signed_range(0x1E, 0x5A) * 3.1415927410125732f / 180.0f;
            }
            abs_yaw = delta_yaw;
            if (abs_yaw < 0.0) {
                abs_yaw = -abs_yaw;
            }
            if (abs_yaw <= (f64)((5.0f * PI) / 180.0f)) {
                ctrl->dash_count = entity_rand_range(1, 6);
                ctrl->work4C.target_yaw = target->rot[1];
                entity_w31_d_queue_step_handler(ctrl, model_sentinel_dash_step);
            } else {
                ctrl->dash_count = entity_rand_range(1, 6);
                ctrl->work4C.target_yaw = target->rot[1] + delta_yaw;
                entity_w31_d_queue_step_handler(ctrl, model_sentinel_dash_step);
            }
        }
        break;
    }
}
