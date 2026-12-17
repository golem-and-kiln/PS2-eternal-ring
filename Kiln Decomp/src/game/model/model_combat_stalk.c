/* Model combat initialization, dodge stepping, spell cast, and stalker movement states. */
#include "common.h"
#include "model/model_combat_stalk.h"

extern void Vector_Copy(void *dst, void *src);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern void entity_act_c_set_bone_channel_mask_range(void *actor, s32 start_bone, s32 end_bone, s32 mask);
extern void entity_actor_move_forward(void *actor, f32 speed);
extern void entity_actor_move_strafe(void *actor, f32 strafe_speed, f32 forward_speed);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern f32 entity_ctrl_dist_xz_to_target(void *ctrl);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern void *entity_w30_e_spawn_aimed_spell_at_offset(void *ctrl, u16 effect_id, s32 attack_idx, f32 *spawn_pos, f32 offset_y, f32 offset_xz);
extern void *entity_w31_d_pick_step_handler(void *ctrl, s32 chance, void *handler_a, void *handler_b);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern void *entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(void *ctrl, s32 slot, s32 start_frame, s32 end_frame);

void model_combat_init(ModelCombatStalkCtrl *ctrl) {
    ctrl->on_damage_b = model_combat_update_b;
    ctrl->on_update = model_combat_pause;
    ctrl->on_damage_a = model_combat_update_a;
    ctrl->on_death = model_combat_on_hit;
    ctrl->on_evade_check = model_combat_evade_check;
    ctrl->alert_range_sq = 25000000.0f;
    ctrl->anim_speed = 0.4f;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 3, 0xF, 2);
    entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
}

void model_combat_cast_spell(ModelCombatStalkCtrl *ctrl, ModelCombatStalkActor *target) {
    f32 anim_speed;

    switch (ctrl->step_state) {
    case 0:
        anim_speed = 0.1f;
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0x1E, anim_speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, 0xA, ctrl->step_timer, 0x1E, anim_speed, 0) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 1:
        if (ctrl->step_timer == 0x1A) {
            entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0x83, 2, target->skeleton->bones[10].mat[3], 0.0f, 0.0f);
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (entity_motion_op_ba30(target, 0xA) != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
        }
        break;
    default:
        break;
    }
}

void model_combat_step_arena_push(ModelCombatStalkCtrl *ctrl) {
    ModelCombatStalkActor *actor = ctrl->actor;
    ModelCombatStalkSkeleton *skeleton;

    if (actor->channel_anims[0] != 1) {
        return;
    }
    skeleton = actor->skeleton;
    if (skeleton->bones[21].state_id == 0xA) {
        model_combat_arena_push((ModelCtrl *)ctrl, 0x15, model_combat_foot_offset_b);
        skeleton = actor->skeleton;
    }
    if (skeleton->bones[18].state_id == 0x28) {
        model_combat_arena_push((ModelCtrl *)ctrl, 0x12, model_combat_foot_offset_a);
    }
}

s32 model_combat_dodge_step(ModelCombatStalkCtrl *ctrl, ModelCombatStalkActor *target, ModelCombatStalkDodgeCfg *cfg) {
    f32 anim_speed;

    ctrl->reset_flag = 0;
    if (ctrl->step_state == 0) {
        ctrl->saved_pos[0] = target->pos[0];
        ctrl->saved_pos[1] = target->pos[1];
        ctrl->saved_pos[2] = target->pos[2];
        Vector_Copy(ctrl->push_vec, cfg->velocity);
        ctrl->step_height = cfg->step_height;
        ctrl->step_state += 1;
    }
    if (ctrl->step_state == 1) {
        anim_speed = 0.2f;
        entity_act_c_blend_or_play(ctrl, 0, cfg->anim_a, ctrl->step_timer, 0xA, anim_speed, 0);
        entity_act_c_blend_or_play(ctrl, 1, cfg->anim_a, ctrl->step_timer, 0xA, anim_speed, 0);
        entity_actor_move_strafe(target, ctrl->push_vec[0], ctrl->push_vec[2]);
        ctrl->push_vec[1] += ctrl->step_height;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->push_vec[1]) != 0) {
            model_behav_arena_effect((ModelBehavCtrl *)ctrl, target->pos);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        return 0;
    }
    if (ctrl->step_state == 2) {
        anim_speed = 0.2f;
        entity_act_c_blend_or_play(ctrl, 0, cfg->anim_b, ctrl->step_timer, 0xA, anim_speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, cfg->anim_b, ctrl->step_timer, 0xA, anim_speed, 0) != 0) {
            return 1;
        }
    }
    return 0;
}

void model_behav_stalk_init(ModelCombatStalkCtrl *ctrl) {
    ctrl->ctrl_flags |= 8;
    ctrl->on_damage_b = model_behav_stalk_on_damage;
    ctrl->on_update = model_behav_stalk_update;
    ctrl->anim_speed = 0.2f;
    ctrl->move_speed = 0.0f;
    ctrl->target_yaw_raw = 0;
    ctrl->on_damage_a = model_behav_stalk_on_damage;
    entity_w31_d_queue_step_handler(ctrl, model_behav_stalk_idle);
}

void model_behav_stalk_idle(ModelCombatStalkCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state += 1;
    }
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x3C, 1, 0.05f);
    entity_w31_d_turn_toward_target(ctrl, 50.0f);
    entity_w41_b_set_band_step_handler(ctrl, model_behav_stalk_engage, model_behav_stalk_approach,
                                       model_behav_stalk_wait, model_behav_stalk_retreat, NULL);
}

void model_behav_stalk_engage(ModelCombatStalkCtrl *ctrl, ModelCombatStalkActor *target) {
    if (ctrl->step_state == 0) {
        ctrl->hit_flag = 0;
        ctrl->step_state += 1;
    }
    model_behav_stalk_move_range(ctrl, 210.0f);
    if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, 0.1f) != 0) {
        if (target->skeleton->bones[0].state_id == 0x23) {
            entity_play_sfx_channel_default(ctrl, 2);
        }
        if ((ctrl->hit_flag == 0) && (entity_try_apply_in_bone_state_range(ctrl, 0, 0x1E, 0x55) != 0)) {
            ctrl->hit_flag = 1;
        }
        if (entity_motion_op_ba30(target, 9) != 0) {
            if (entity_w41_b_set_band_step_handler(ctrl, NULL, model_behav_stalk_approach,
                                                   model_behav_stalk_wait, model_behav_stalk_retreat,
                                                   model_behav_stalk_idle) == 0) {
                entity_w31_d_pick_step_handler(ctrl, 0x3C, model_behav_stalk_approach, model_behav_stalk_engage);
            }
        }
    }
}

void model_behav_stalk_move_range(ModelCombatStalkCtrl *ctrl, f32 target_dist) {
    f32 dist;
    f32 next_speed;
    f32 speed_limit;

    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    dist = entity_ctrl_dist_xz_to_target(ctrl);
    if (((dist - target_dist) * ctrl->move_speed) < 0.0f) {
        ctrl->move_speed *= model_stalk_speed_decay;
    }
    if (dist < target_dist) {
        speed_limit = -3.0f;
        next_speed = ctrl->move_speed - 0.02f;
        if (next_speed <= speed_limit) {
            next_speed = speed_limit;
        }
    } else {
        speed_limit = 4.0f;
        next_speed = ctrl->move_speed + 0.03f;
        if (next_speed >= speed_limit) {
            next_speed = speed_limit;
        }
    }
    ctrl->move_speed = next_speed;
    entity_actor_move_forward(ctrl->actor, ctrl->move_speed);
}
