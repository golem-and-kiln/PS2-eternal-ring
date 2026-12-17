/* Flyer turn-back state (0x00140D00 - 0x00140DD7). */
#include "common.h"
#include "collision/collision_w46_c.h"

extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void Vector_Cross(f32 *dst, f32 *lhs, f32 *rhs);
extern void entity_matrix_to_euler_zyx(f32 *out, f32 *mat);
extern void player_flyer_perch_wait(void *ctrl, void *target);

void collision_w46_c_flyer_turn_back(CollisionW46CCtrl *ctrl, CollisionW46CActor *actor) {
    f32 cross_vec[4];
    f32 up_vec[4];
    f32 dir_vec[4];
    f32 angles[4];

    if (ctrl->step_state == 0) {
        Vector_Copy(dir_vec, ctrl->fly_dir);
        up_vec[0] = 0.0f;
        up_vec[1] = 1.0f;
        up_vec[2] = 0.0f;
        up_vec[3] = 0.0f;
        Vector_Cross(cross_vec, up_vec, dir_vec);
        entity_matrix_to_euler_zyx(angles, cross_vec);
        ctrl->start_yaw = actor->rot[1];
        ctrl->target_yaw = angles[1];
        actor->rot[1] = angles[1];
        ctrl->step_state++;
    }
    entity_act_h_ease_angle_toward(&actor->rot[0], -HALF_PI, 10.0f);
    if (ctrl->step_timer >= 0x15) {
        entity_w31_d_queue_step_handler(ctrl, player_flyer_perch_wait);
    }
}
