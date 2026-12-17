/* Attack action and push-recovery handler (0x0013EE58 - 0x0013F067). */
#include "common.h"
#include "collision/collision_act_a.h"

extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);

extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(void *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void collision_winged_serpent_hover_step(CollisionActACtrl *ctrl, CollisionActAActor *actor);
extern void collision_w37_a_set_wings_active(void *ctrl, s32 flag);

void collision_act_a_attack(CollisionActACtrl *ctrl, CollisionActAActor *actor) {
    f32 *actor_pos;

    switch (ctrl->step_state) {
    case 0:
        ctrl->hit_flag = 0;
        actor_pos = actor->pos;
        ctrl->step_state += 1;
        ctrl->aim_pos[0] = actor->pos[0];
        ctrl->aim_pos[1] = actor_pos[1];
        ctrl->aim_pos[2] = actor_pos[2];
        break;
    case 1:
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, 0.1f) == 0) {
            ctrl->aim_pos[1] = ctrl->target_pos[1];
            entity_w31_d_turn_toward_target(ctrl, 8.0f);
        } else if (actor->model->bones[0].state_id == 0x14) {
            entity_play_sfx_channel_default(ctrl, 3);
        }
        if (ctrl->hit_flag == 0) {
            if (entity_try_apply_in_bone_state_range(ctrl, 1, 0x1E, 0x270F) != 0) {
                ctrl->hit_flag = 1;
            }
        }
        if ((entity_motion_op_ba30(actor, 9) != 0) && (ctrl->step_timer >= 0x5B)) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x14, 1, 0.1f) != 0) {
            entity_w31_d_queue_step_handler(ctrl, collision_winged_serpent_hover_step);
        }
        break;
    }
    collision_act_a_steer_approach(ctrl, actor);
}

void collision_act_a_push_recover(CollisionActACtrl *ctrl) {
    collision_w37_a_set_wings_active(ctrl, 0);
    ctrl->velocity[1] += 0.1f;
    if (effect_push_step_primary(ctrl, 3) != 0) {
        collision_w37_a_set_wings_active(ctrl, 1);
        entity_w31_d_queue_step_handler(ctrl, collision_winged_serpent_hover_step);
    }
}
