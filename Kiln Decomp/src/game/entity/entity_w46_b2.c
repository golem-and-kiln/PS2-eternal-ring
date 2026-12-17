/* Bone aim yaw turn step helper (0x00134358 - 0x001343E8). */
#include "common.h"
#include "entity/entity_w46_b.h"

f32 entity_w46_b_turn_bone_aim(EntityW46BCtrl *ctrl, f32 turn_rate) {
    EntityW46BActor *actor;
    f32 angle;

    actor = ctrl->actor;
    if (ctrl->aim_target_pos == NULL) {
        return 99999.0f;
    }
    angle = entity_w31_a_calc_bone_aim_yaw_wrapped(actor, 0, ctrl->aim_target_pos) + TWO_PI;
    angle = (angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI;
    return entity_act_d_abs_turn_step(&actor->model->yaw, angle, turn_rate);
}
