/* Wing flap voice update and voice release (0x0013E678 - 0x0013E75F). */
#include "common.h"
#include "collision/collision_act_a.h"

extern void entity_free_voice(void *slot, s32 stop_flag);
extern f32 entity_ping_pong_deg(s32 *angle_deg, s32 *dir_sign, s32 step_deg, s32 min_deg, s32 max_deg);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 slot);

void collision_act_a_wing_flap_update(CollisionActACtrl *ctrl, CollisionActAActor *actor) {
    s32 step_a;
    s32 step_b;
    f32 angle_a;
    f32 angle_b;
    CollisionActAModel *model;

    if (ctrl->voice_active != 0) {
        step_a = entity_rand_range(0x1E, 0x32);
        step_b = entity_rand_range(0x1E, 0x2D);
        angle_a = entity_ping_pong_deg(&ctrl->wing_angle_a, &ctrl->wing_dir_a, step_a, -0xA, 0x3B);
        angle_b = entity_ping_pong_deg(&ctrl->wing_angle_b, &ctrl->wing_dir_b, step_b, -0xA, 0x3B);
        model = actor->model;
        model->bones[4].euler[1] = angle_b;
        model->bones[14].euler[1] = -angle_a;
        model->bones[3].euler[1] = -angle_b;
        model->bones[24].euler[1] = angle_a;
        collision_act_a_alloc_voice(ctrl);
    } else {
        entity_free_voice(ctrl, 0);
    }
    entity_act_c_step_ctrl_masked(ctrl, 1);
}

void collision_act_a_free_voice(CollisionActACtrl *ctrl) {
    entity_free_voice(ctrl, 1);
}
