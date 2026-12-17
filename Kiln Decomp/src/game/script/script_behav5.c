/* Script-driven guard shield and recovery states (part 5: 0x0013C258 - 0x0013C4E0). */
#include "common.h"
#include "script/script_behav.h"

extern s32 effect_push_step_primary(ScriptBehavCtrl *ctrl, s32 anim_base);
extern s32 effect_burst_run(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ScriptBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ScriptBehavActor *actor, s32 anim_id);

extern void entity_act_c_step_ctrl(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
extern ScriptBehavEffect *entity_spawn_actor_spell(ScriptBehavCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern s32 entity_w31_d_queue_step_handler(ScriptBehavCtrl *ctrl, void *handler);

void script_behav_guard_turn_wait(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, 0.15f) != 0) {
                if (entity_motion_op_ba30(actor, 9) != 0) {
                    ctrl->step_timer = 0;
                    ctrl->step_state++;
                }
            }
            break;
        case 1:
            if (ctrl->step_timer >= 0x10) {
                entity_w31_d_queue_step_handler(ctrl, script_behav_guard_attack_end);
            }
            break;
    }
}

void script_behav_guard_update(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
}

void script_behav_guard_on_hit(ScriptBehavCtrl *ctrl) {
    if (ctrl->step_state == 0 && script_behav_is_shield_up(ctrl) != 0) {
        script_behav_drop_shield_zero(ctrl);
    }
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
    }
}

void script_behav_guard_on_damage(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor) {
    if (ctrl->step_state == 0 && script_behav_is_shield_up(ctrl) != 0) {
        script_behav_drop_shield_zero(ctrl);
    }
    effect_burst_run(ctrl, actor);
}

void script_behav_guard_reset_anim(ScriptBehavCtrl *ctrl) {
    if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 0, 0.1f) != 0) {
        ctrl->actor->anim_flags &= 0xFE;
    }
}

void script_behav_set_shield_flag(ScriptBehavCtrl *ctrl, s32 enabled) {
    ctrl->actor->model->bones[16].sub_flag = (enabled == 0);
}

s32 script_behav_is_shield_up(ScriptBehavCtrl *ctrl) {
    return ctrl->actor->model->bones[16].sub_flag == 0;
}

ScriptBehavEffect *script_behav_drop_shield(ScriptBehavCtrl *ctrl, f32 y_offset) {
    f32 pos[4];
    ScriptBehavActor *actor;

    script_behav_set_shield_flag(ctrl, 0);
    actor = ctrl->actor;
    pos[0] = actor->rot[0];
    pos[1] = actor->rot[1] + y_offset;
    pos[2] = actor->rot[2];
    pos[3] = 0.0f;
    return entity_spawn_actor_spell(ctrl, 0x85, 1, actor->model->bones[16].mat[3], pos);
}

void script_behav_drop_shield_zero(ScriptBehavCtrl *ctrl) {
    script_behav_drop_shield(ctrl, 0.0f)->param_30 = 0.0f;
}
