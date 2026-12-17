/* Winged flyer hover collision-action step handler (0x0013AD40 - 0x0013AE9C). */
#include "common.h"
#include "collision/collision_w41_f.h"

extern void collision_w39_h_wing_attack(CollisionW41FCtrl *ctrl, CollisionW41FActor *actor);
extern s32 entity_ctrl_get_target_band(CollisionW41FCtrl *ctrl);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(CollisionW41FCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void *entity_w31_d_pick_step_handler(CollisionW41FCtrl *ctrl, s32 chance, void *handler_a, void *handler_b);
extern s32 entity_w31_d_queue_step_handler(CollisionW41FCtrl *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(CollisionW41FCtrl *ctrl, f32 turn_rate);
extern void collision_flyer_leap_attack(void *ctrl, void *actor);

void collision_w41_f_flyer_hover_step(CollisionW41FCtrl *ctrl, CollisionW41FActor *actor) {
    if (ctrl->step_state == 0) {
        ctrl->state_timer = entity_rand_range(0x78, 0x12C);
        ctrl->step_state++;
    }
    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    if (entity_motion_op_b890(ctrl, 0xC, ctrl->step_timer, 0x1E, 0, 0.1f) != 0) {
        actor->anim_flags &= 1;
    }
    switch (entity_ctrl_get_target_band(ctrl)) {
    case 0:
        entity_w31_d_queue_step_handler(ctrl, collision_w39_h_wing_attack);
        break;
    case 1:
        entity_w31_d_pick_step_handler(ctrl, 0x46, collision_flyer_leap_attack, collision_w39_h_wing_attack);
        break;
    case 2:
    case 3:
        ctrl->state_timer--;
        if (ctrl->state_timer < 0) {
            entity_w31_d_queue_step_handler(ctrl, collision_w39_h_wing_attack);
        }
        break;
    case 4:
        entity_w31_d_queue_step_handler(ctrl, collision_flyer_leap_attack);
        break;
    }
}
