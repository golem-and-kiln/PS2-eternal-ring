/* Model combat pause, update, hit reaction, evasion, and idle motion helpers. */
#include "common.h"
#include "model/model_ops.h"
#include "entity/entity_ctrl.h"
#include "model/model_behav.h"

extern void Vector_Add(void *out, void *vec_a, void *vec_b);
extern void Vector_Scale(void *out, void *vec, f32 scale);

extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 slot);
// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(ModelCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern void entity_world_to_actor_local_neg_xz(f32 *out, ModelActor *actor, f32 *pos);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_w31_d_call_step_handler(ModelCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void entity_act_e_deactivate(ModelCtrl *ctrl);
extern void model_combat_step_arena_push(ModelCtrl *ctrl);

extern void entity_free_voice(ModelCtrl *ctrl, s32 stop_flag);
extern s32 effect_push_step_primary(ModelCtrl *ctrl, s32 anim_base);
extern s32 effect_is_within_arena(f32 *pos);

void model_combat_pause(ModelCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    model_combat_step_arena_push(ctrl);
}

void model_combat_update_a(ModelCtrl *ctrl) {
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
    }
}

void model_combat_update_b(ModelCtrl *ctrl) {
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
    }
}

void model_combat_on_hit(ModelCtrl *ctrl, ModelActor *target) {
    f32 speed;
    f32 effect_pos[4];
    u16 bone_state;
    u32 i;

    if (ctrl->step_state == 0) {
        entity_free_voice(ctrl, 1);
        ctrl->hit_counter = 0;
        ctrl->step_state += 1;
    }
    speed = 0.1f;
    entity_act_c_blend_or_play(ctrl, 0, 2, ctrl->step_timer, 0x14, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 1, 2, ctrl->step_timer, 0x14, speed, 0) != 0) {
        bone_state = target->skeleton->bones[0].state_id;
        if (bone_state == 0x14) {
            entity_play_sfx_channel_default(ctrl, 4);
        }
        for (i = 0; i < 9; i++) {
            if (bone_state == model_hit_effect_entries[i].part_id) {
                entity_actor_calc_strafe_delta(effect_pos, (EntityCtrlActor *)target, model_hit_effect_entries[i].offset_x, model_hit_effect_entries[i].offset_z);
                Vector_Add(effect_pos, target->pos, effect_pos);
                if (i != 8) {
                    model_behav_arena_effect((ModelBehavCtrl *)ctrl, effect_pos);
                } else {
                    if (effect_is_within_arena(effect_pos) != 0) {
                        entity_spawn_effect_simple(0x17, effect_pos, target->rot);
                        entity_play_sfx_channel_default(ctrl, 7);
                    }
                }
            }
        }
    }
    if (entity_act_c_is_anim_finished(target, 1, 2) != 0) {
        ctrl->hit_counter += 1;
        if (ctrl->hit_counter >= 0x5B) {
            entity_act_e_deactivate(ctrl);
        }
    }
}

void model_combat_evade_check(ModelCtrl *ctrl, ModelHitPayload *hit) {
    f32 local_pos[4];
    void *handler;
    f64 abs_x;

    handler = entity_w31_d_get_step_handler(ctrl);
    if ((handler != model_combat_idle) &&
        (handler != model_combat_approach) &&
        (handler != model_combat_lunge) &&
        (handler != model_combat_turn_to_attack) &&
        (handler != model_combat_wait_attack) &&
        (handler != model_combat_decide_near) &&
        (handler != model_combat_decide_mid) &&
        (handler != model_combat_decide_far)) {
        return;
    }
    entity_world_to_actor_local_neg_xz(local_pos, ctrl->actor, hit->hit_pos);
    Vector_Scale(local_pos, local_pos, 1.0f / ctrl->actor->radius);
    abs_x = local_pos[0];
    if (abs_x < 0.0) {
        abs_x = -abs_x;
    }
    if (abs_x > 200.0) {
        return;
    }
    if ((local_pos[2] > 800.0f) || (local_pos[2] <= 0.0f) || (local_pos[1] < -250.0f)) {
        return;
    }
    if (entity_ctrl_dist_xz_to_target((EntityCtrl *)ctrl) <= model_combat_evade_min_dist) {
        return;
    }
    if (local_pos[0] >= 0.0f) {
        if (model_behav_can_dodge_dir((ModelBehavCtrl *)ctrl, -1.0f, 0.0f) != 0) {
            entity_w31_d_call_step_handler(ctrl, model_combat_dodge_left);
        }
    } else {
        if (model_behav_can_dodge_dir((ModelBehavCtrl *)ctrl, 1.0f, 0.0f) != 0) {
            entity_w31_d_call_step_handler(ctrl, model_combat_dodge_right);
        }
    }
}

void model_combat_play_idle(ModelCtrl *ctrl, s16 blend) {
    f32 speed = 0.08f;

    entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, blend, speed, 1);
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, blend, speed, 1);
}
