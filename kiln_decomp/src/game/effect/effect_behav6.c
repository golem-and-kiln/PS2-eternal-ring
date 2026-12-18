/* Effect-driven orb callbacks, hover steering, and mode selection (part 6: 0x00152FB0 - 0x001533F0). */
#include "common.h"
#include "effect/effect_behav.h"

extern void entity_free_voice(EffectBehavCtrl *ctrl, s32 stop_flag);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(EffectBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_ctrl_apply_vertical_step(EffectBehavCtrl *ctrl, f32 delta_y);
extern void entity_clamp_arena_pos(EffectBehavActor *actor);

extern void entity_act_c_step_ctrl(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
extern void entity_w31_a_update_actor_matrices(EffectBehavActor *actor);
extern void entity_world_to_actor_local_neg_xz(f32 *out, EffectBehavActor *actor, f32 *pos);
extern f32 entity_calc_anchor_strafe_sign(EffectBehavCtrl *ctrl, s32 param);
extern void entity_aim_bone_clamped_rad(EffectBehavActor *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
extern void entity_act_h_ease_f32_clamped(f32 *value, f32 target, f32 rate_up, f32 rate_down);
extern s32 entity_act_h_add_clamped_f32(f32 *value, f32 target, f32 rate);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *param, EffectBehavCtrl *ctrl, f32 *pos);
extern void entity_w44_e_set_strafe_velocity(EffectBehavCtrl *ctrl, f32 vel_x, f32 vel_z);
extern f32 entity_w31_d_turn_toward_target(EffectBehavCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
// match: caller uses s32/void* without module-private entity_w41_b_change_band_step_handler typedef
extern s32 entity_w41_b_change_band_step_handler(void *ctrl, void *cb0, void *cb1, void *cb2, void *cb3, void *cb4);
extern s32 entity_w41_b_has_entity_id(EffectBehavCtrl *ctrl, s32 entity_id);
extern void effect_orb_charge_attack(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
extern s32 enemy_w48_f_set_linked_progress(EffectBehavCtrl *ctrl, f32 scale);
extern s32 enemy_w44_i_count_active_spawns(EffectBehavCtrl *ctrl);
extern void enemy_w44_i_deactivate_spawns(EffectBehavCtrl *ctrl);

void effect_orb_update(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    if (entity_w31_d_get_step_handler(ctrl) != effect_orb_idle_wait) {
        ctrl->offset_x *= effect_orb_strafe_decay;
        ctrl->offset_y *= effect_orb_strafe_decay;
    }
    entity_act_c_step_ctrl(ctrl, actor);
    if (entity_w31_d_get_step_handler(ctrl) != ctrl->on_damage) {
        entity_w31_a_update_actor_matrices(actor);
        entity_aim_bone_clamped_rad(actor, 5, 4, ctrl->target_pos, effect_orb_bone_aim_limits_rad, effect_orb_bone_aim_rate);
    }
    entity_clamp_arena_pos(actor);
    effect_orb_update_child_rings(ctrl);
}

s32 effect_orb_check_child_hit(EffectBehavCtrl *ctrl, EffectBehavHitInfo *hit) {
    EffectBehavCtrl *node = ctrl->child;

    while (node != NULL) {
        if (entity_w41_b_has_entity_id(node, 0x30) != 0 && hit->owner == node) {
            return 2;
        }
        node = node->sibling;
    }
    return 1;
}

void effect_orb_on_hit(EffectBehavCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        enemy_w48_f_set_linked_progress(ctrl, 0.0f);
        ctrl->step_state++;
    }
    if (ctrl->step_timer >= 0x1F) {
        effect_orb_choose_mode(ctrl);
    }
}

void effect_orb_on_damage(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            entity_free_voice(ctrl, 0);
            enemy_w48_f_set_linked_progress(ctrl, 0.0f);
            enemy_w44_i_deactivate_spawns(ctrl);
            actor->model->bones[21].sub_flag = 1;
            ctrl->step_state++;
            /* fallthrough */
        case 1:
            if (entity_motion_op_b890(ctrl, 7, ctrl->step_timer, 0x78, 0, 0.05f) != 0) {
                actor->anim_flags &= 0xFE;
                ctrl->velocity[1] = 0.0f;
                ctrl->step_state++;
            }
            break;
        case 2:
            ctrl->velocity[1] += 0.7f;
            entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]);
            break;
    }
}

void effect_orb_steer_hover(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    f32 target_vec[4];
    f32 target_vel[4];

    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    entity_world_to_actor_local_neg_xz(target_vec, actor, ctrl->target_pos);
    target_vel[0] = entity_calc_anchor_strafe_sign(ctrl, 1) * effect_orb_hover_strafe_scale;
    target_vel[2] = -effect_orb_hover_z_accel;
    if (target_vec[2] > effect_orb_hover_max_dist || entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        target_vel[2] = -target_vel[2];
    }
    entity_act_h_add_clamped_f32(&ctrl->offset_x, target_vel[0], effect_orb_hover_accel_x);
    entity_act_h_add_clamped_f32(&ctrl->offset_y, target_vel[2], effect_orb_hover_forward_limit);
    entity_w44_e_set_strafe_velocity(ctrl, ctrl->offset_x, ctrl->offset_y);
    target_vel[1] = (target_vec[1] < 0.0f) ? -effect_orb_hover_vel_y_step_2 : effect_orb_hover_vel_y_step_2;
    entity_act_h_add_clamped_f32(&ctrl->velocity[1], target_vel[1], effect_orb_hover_vel_y_step);
    actor->pos[0] += ctrl->velocity[0];
    actor->pos[1] += ctrl->velocity[1];
    actor->pos[2] += ctrl->velocity[2];
    entity_act_h_ease_f32_clamped(&actor->pos[1], ctrl->target_pos[1], effect_orb_hover_ease_rate, effect_orb_hover_ease_max);
}

void effect_orb_choose_mode(EffectBehavCtrl *ctrl) {
    if (ctrl->health < 1000 && enemy_w44_i_count_active_spawns(ctrl) == 0) {
        entity_w31_d_queue_step_handler(ctrl, effect_orb_charge_attack);
    } else {
        entity_w41_b_change_band_step_handler(ctrl, effect_orb_idle_wait, effect_orb_idle_wait, effect_orb_idle_wait, effect_orb_idle_wait, effect_orb_idle_wait);
    }
}
