/* Flying enemy fall and deactivate handler (0x0013E760 - 0x0013E817). */
#include "common.h"
#include "collision/collision_w47_h.h"

extern void collision_act_b_sync_parent_flag(void *ctrl);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern void entity_act_e_deactivate(void *ctrl);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern s32 entity_play_sfx_1c6(void *slot);

void collision_w47_h_fall_and_deactivate(CollisionW47HCtrl *ctrl, CollisionW47HActor *actor) {
    if (ctrl->step_state == 0) {
        ctrl->voice_active = 0;
        ctrl->velocity[1] = 0.0f;
        ctrl->fall_accel = 0.2f;
        entity_play_sfx_1c6(ctrl);
        ctrl->step_state++;
    }
    entity_act_h_ease_angle_toward(actor->rot, -1.5707963f, 15.0f);
    ctrl->velocity[1] += ctrl->fall_accel;
    if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
        entity_act_e_deactivate(ctrl);
        if (collision_w47_h_all_parts_clear(ctrl) != 0) {
            collision_act_b_sync_parent_flag(ctrl->parent);
        }
    }
}
