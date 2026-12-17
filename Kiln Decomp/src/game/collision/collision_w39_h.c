/* Winged flyer wing attack action (0x0013AEA0 - 0x0013AFC4). */
#include "common.h"
#include "collision/collision_w39_h.h"

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(CollisionW39HCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(CollisionW39HActor *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(CollisionW39HCtrl *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(CollisionW39HCtrl *ctrl, f32 speed);
extern void *entity_spawn_actor_spell(CollisionW39HCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);

extern void collision_w41_f_flyer_hover_step(CollisionW39HCtrl *ctrl, void *actor);

void collision_w39_h_wing_attack(CollisionW39HCtrl *ctrl, CollisionW39HActor *actor) {
    CollisionW39HModel *model;
    s32 wing_state;

    switch (ctrl->step_state) {
        case 0:
            if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0xA, 0, 0.1f) != 0) {
                model = actor->model;
                wing_state = model->bones[7].state_id;
                if (wing_state < 0x1E) {
                    entity_w31_d_turn_toward_target(ctrl, 15.0f);
                } else if (wing_state >= 0x36) {
                    entity_spawn_actor_spell(ctrl, 0x86, 0, model->bones[3].mat[3], actor->rot);
                    ctrl->wait_timer = 0;
                    ctrl->step_state++;
                }
            }
            break;
        case 1:
            if (entity_motion_op_ba30(actor, 8) != 0) {
                ctrl->wait_timer++;
                if (ctrl->wait_timer >= 0x1F) {
                    entity_w31_d_queue_step_handler(ctrl, collision_w41_f_flyer_hover_step);
                }
            }
            break;
    }
}
