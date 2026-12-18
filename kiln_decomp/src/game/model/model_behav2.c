/* Model dodge direction selection and arena safety check. */
#include "common.h"
#include "model/model_behav.h"

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Add(f32 *out, f32 *vec_a, f32 *vec_b);
extern void Vector_Subtract(void *out, void *vec_a, void *vec_b);

extern f32 entity_w31_a_calc_target_yaw_diff(ModelBehavCtrl *ctrl, f32 *pos);
extern void entity_actor_calc_strafe_delta(f32 *out, ModelBehavActor *actor, f32 offset_x, f32 offset_z);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

extern void model_combat_dodge_back(ModelBehavCtrl *ctrl, ModelBehavActor *target);
extern void model_combat_dodge_left(ModelBehavCtrl *ctrl, ModelBehavActor *target);
extern void model_combat_dodge_right(ModelBehavCtrl *ctrl, ModelBehavActor *target);

s32 model_behav_try_dodge(ModelBehavCtrl *ctrl) {
    f32 angle = entity_w31_a_calc_target_yaw_diff(ctrl, ctrl->actor->pos);
    f64 abs_angle = angle;

    if (abs_angle < 0.0) {
        abs_angle = -abs_angle;
    }
    if (abs_angle <= (f64)((10.0f * PI) / 180.0f)) {
        if (model_behav_can_dodge_dir(ctrl, 0.0f, -1.0f) != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_dodge_back);
            return 1;
        }
    }
    if (angle > 0.0f) {
        if (model_behav_can_dodge_dir(ctrl, -1.0f, 0.0f) != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_dodge_left);
            return 1;
        }
    }
    if (model_behav_can_dodge_dir(ctrl, 1.0f, 0.0f) != 0) {
        entity_w31_d_queue_step_handler(ctrl, model_combat_dodge_right);
        return 1;
    }
    return 0;
}

s32 model_behav_can_dodge_dir(ModelBehavCtrl *ctrl, f32 dir_x, f32 dir_z) {
    f32 from_center[4];
    f32 step_world[4];
    f32 next_pos[4];

    Vector_Subtract(from_center, arena_center_pos, ctrl->actor->pos);
    entity_actor_calc_strafe_delta(step_world, ctrl->actor, dir_x * 200.0f, dir_z * 200.0f);
    if ((step_world[0] * from_center[0] + step_world[2] * from_center[2]) >= 0.0f) {
        return 1;
    }
    Vector_Add(next_pos, ctrl->actor->pos, step_world);
    if (Vec_DistanceXZ(arena_center_pos, next_pos) < 1800.0f) {
        return 1;
    }
    return 0;
}
