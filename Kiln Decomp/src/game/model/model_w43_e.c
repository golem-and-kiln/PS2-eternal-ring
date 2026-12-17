/* Model approach and pursuit step state machine (0x00139EE0). */
#include "common.h"
#include "model/model_w43_e.h"

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelW43ECtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern void entity_w44_e_set_forward_velocity(ModelW43ECtrl *ctrl, f32 speed);
extern f32 entity_w31_d_move_forward_xz_velocity(ModelW43ECtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_turn_toward_target(ModelW43ECtrl *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(ModelW43ECtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void model_act_a_attack_step(ModelW43ECtrl *ctrl, ModelW43EActor *target);
extern void model_act_a_patrol_engage(ModelW43ECtrl *ctrl, ModelW43EActor *target);

void model_w43_e_approach_step(ModelW43ECtrl *ctrl, ModelW43EActor *target) {
    if (entity_w41_b_set_band_step_handler(ctrl, model_act_a_attack_step, NULL, NULL, NULL, model_act_a_patrol_engage) != 0) {
        return;
    }
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 25.0f);
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.25f) != 0) {
            ctrl->step_state += 1;
        }
        break;
    case 1:
        entity_w44_e_set_forward_velocity(ctrl, model_approach_init_speed);
        ctrl->step_state += 1;
        /* fallthrough */
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 25.0f);
        entity_w31_d_move_forward_xz_velocity(ctrl, model_w43_e_approach_accel, model_approach_max_speed);
        if (target->skeleton->bone0_state == 0xB) {
            ctrl->step_state += 1;
        }
        break;
    case 3:
        entity_w44_e_set_forward_velocity(ctrl, model_approach_init_speed);
        ctrl->step_state += 1;
        /* fallthrough */
    case 4:
        entity_w31_d_turn_toward_target(ctrl, 25.0f);
        entity_w31_d_move_forward_xz_velocity(ctrl, model_w43_e_approach_accel, model_approach_max_speed);
        if (target->skeleton->bone0_state == 0x2C) {
            ctrl->step_state = 1;
        }
        break;
    }
}
