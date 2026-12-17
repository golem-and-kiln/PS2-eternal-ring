/* Entity caster AI hit/death callbacks, update, and bone aiming helpers. */
#include "common.h"
#include "entity/entity_ai.h"

extern void entity_act_c_step_ctrl_masked(EntityAiCtrl *ctrl, s32 slot);
extern void entity_w31_a_update_actor_matrices(EntityAiActor *actor);
extern void entity_aim_bone_clamped_rad(EntityAiActor *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 effect_burst_run(EntityAiCtrl *ctrl, void *target);
extern s32 effect_push_and_step_motion(EntityAiCtrl *ctrl, s32 anim_base, s32 part_mask);
extern void enemy_w48_f_caster_decide(EntityAiCtrl *ctrl, EntityAiActor *actor);

void entity_caster_on_hit(EntityAiCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->track_target = 0;
    }
    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        ctrl->track_target = 1;
        entity_w31_d_queue_step_handler(ctrl, enemy_w48_f_caster_decide);
    }
}

void entity_caster_on_die(EntityAiCtrl *ctrl, void *target) {
    if (ctrl->step_state == 0) {
        ctrl->track_target = 0;
    }
    effect_burst_run(ctrl, target);
}

void entity_caster_update(EntityAiCtrl *ctrl, EntityAiActor *actor) {
    if (ctrl->track_target != 0) {
        EntityAiModel *model;

        entity_caster_aim_bones(ctrl, actor);
        model = actor->model;
        model->bones[9].visible = 1;
        model->bones[11].visible = 1;
    } else {
        EntityAiModel *model = actor->model;

        model->bones[9].visible = 0;
        model->bones[11].visible = 0;
    }
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
}

void entity_caster_aim_bones(EntityAiCtrl *ctrl, EntityAiActor *actor) {
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_rad(actor, 9, 2, ctrl->target_pos, entity_caster_bone9_aim_limits, entity_caster_head_aim_rate_2);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_rad(actor, 0xB, 0xA, ctrl->target_pos, entity_caster_bone_b_aim_limits_rad, entity_caster_head_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
}
