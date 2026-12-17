/* Serpent falling step callback (0x0013F3B0 - 0x0013F467). */
#include "common.h"
#include "collision/collision_w47_b.h"

extern void collision_act_b_sync_parent_flag(void *ctrl);
extern void entity_act_e_deactivate(void *ctrl);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern s32 entity_play_sfx_1c6(void *slot);

void collision_w47_b_serpent_fall_step(CollisionW47BCtrl *ctrl, CollisionW47BActor *actor) {
    f32 next_vel_y;

    if (ctrl->step_state >= 2) {
        return;
    }
    if (ctrl->step_state == 0) {
        entity_play_sfx_1c6(ctrl);
        collision_act_b_sync_parent_flag(ctrl);
        ctrl->aim_pos[0] = entity_act_h_rand_signed_range_f32(0.3490658700466156f, 1.5707963705062866f);
        ctrl->fall_accel = 0.7f;
        ctrl->step_state += 1;
        ctrl->velocity[1] = 0.0f;
    }
    entity_act_h_ease_angle_toward(&actor->rot[0], ctrl->aim_pos[0], 15.0f);
    next_vel_y = ctrl->velocity[1] + ctrl->fall_accel;
    ctrl->velocity[1] = next_vel_y;
    if (entity_ctrl_apply_vertical_step(ctrl, next_vel_y) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}
