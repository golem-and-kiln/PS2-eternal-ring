/* Model handler setup, idle animation, patrol turn, and alert check (part 1: 0x00139CA8 - 0x00139EE0). */
#include "common.h"
#include "model/model_act_a.h"

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b6b0
extern s32 entity_motion_op_b6b0(ModelActACtrl *ctrl, s32 anim_id, s32 blend, f32 speed);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelActACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b930
extern s32 entity_motion_op_b930(ModelActACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_rand_signed_range(s32 min_val, s32 max_val);
extern s32 entity_lerp_actor_yaw(ModelActACtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);

extern f32 entity_w31_d_abs_turn_toward_target(ModelActACtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ModelActACtrl *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(ModelActACtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void model_w43_e_approach_step(ModelActACtrl *ctrl, ModelActAActor *target);

void model_act_a_init_handlers(ModelActACtrl *ctrl) {
    ctrl->on_damage_a = model_act_a_on_damage;
    ctrl->on_damage_b = model_act_a_on_damage;
    ctrl->on_alert = model_act_a_on_alert;
    ctrl->on_update = model_act_a_on_update;
    ctrl->on_death = model_act_a_on_death;
    if (ctrl->state_flags == 0x3D) {
        entity_w31_d_queue_step_handler(ctrl, model_act_a_idle_anim);
    } else {
        entity_w31_d_queue_step_handler(ctrl, model_act_a_patrol_turn);
    }
}

void model_act_a_idle_anim(ModelActACtrl *ctrl) {
    entity_motion_op_b930(ctrl, 0, ctrl->step_timer, 0x270F, 0, 0.01f);
}

void model_act_a_patrol_turn(ModelActACtrl *ctrl, ModelActAActor *target) {
    s32 rand_deg;

    if (entity_w41_b_set_band_step_handler(ctrl, model_w43_e_approach_step, model_w43_e_approach_step, model_w43_e_approach_step, model_w43_e_approach_step, NULL) != 0) {
        return;
    }
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = entity_rand_range(0x78, 0xF0);
        ctrl->saved_yaw = target->rot[1];
        rand_deg = entity_rand_signed_range(0x14, 0x46);
        ctrl->turn_steps = 0;
        ctrl->step_state += 1;
        ctrl->target_delta = (f32)rand_deg * 3.1415927410125732f / 180.0f;
    }
    ctrl->wait_timer -= 1;
    if (ctrl->wait_timer > 0) {
        entity_motion_op_b6b0(ctrl, 0, 1, 0.1f);
        ctrl->step_timer = 0;
    } else {
        ctrl->wait_timer = 0;
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 6, 1, 0.3f) != 0) {
            ctrl->turn_steps += 1;
            if (entity_lerp_actor_yaw(ctrl, ctrl->turn_steps, 0x14, ctrl->saved_yaw, ctrl->target_delta) != 0) {
                entity_w31_d_queue_step_handler(ctrl, model_act_a_patrol_turn);
            }
        }
    }
}

void model_act_a_check_alert(ModelActACtrl *ctrl) {
    entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 6, 1, 0.3f);
    if (entity_w31_d_abs_turn_toward_target(ctrl, 20.0f) <= 0.08726647f) {
        entity_w31_d_queue_step_handler(ctrl, model_w43_e_approach_step);
    }
}
