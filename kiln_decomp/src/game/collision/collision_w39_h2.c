/* Winged flyer per-frame banking update (0x0013B170 - 0x0013B214). */
#include "common.h"
#include "collision/collision_w39_h.h"

extern void entity_act_c_step_ctrl(CollisionW39HCtrl *ctrl, CollisionW39HActor *actor);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);

void collision_w39_h_flyer_update(CollisionW39HCtrl *ctrl, CollisionW39HActor *actor) {
    if (ctrl->action_timer != 0) {
        ctrl->action_timer--;
    }
    entity_act_c_step_ctrl(ctrl, actor);
    entity_act_h_ease_angle_toward(
        &actor->model->bones[0].rot[2],
        (-((model_flyer_bank_max_deg * 3.1415927410125732f) / 180.0f) * ctrl->turn_rate) / ((model_flyer_turn_max_deg * 3.1415927410125732f) / 180.0f),
        2.0f
    );
}
