/* Enemy ambush wait step handler (0x001475E0 - 0x001476FF). */
#include "common.h"
#include "map/map_w43_f.h"

extern s32 entity_ctrl_get_target_band(MapW43FCtrl *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapW43FCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_w30_e_is_target_visible(MapW43FCtrl *ctrl);
extern void *entity_w31_d_pick_step_handler(MapW43FCtrl *ctrl, s32 chance, void *handler_a, void *handler_b);
extern s32 entity_w31_d_queue_step_handler(MapW43FCtrl *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(MapW43FCtrl *ctrl, f32 turn_rate);

extern void enemy_leap_pursue(void *ctrl, void *target);
extern void enemy_leap_slam(void *ctrl);
extern void map_w31_c_state_ambush(void *ctrl);

void map_w43_f_ambush_wait(MapW43FCtrl *ctrl) {
    if ((ctrl->step_state == 0) && (entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x3C, 1, 0.1f) != 0)) {
        ctrl->wait_limit = entity_rand_range(0x3C, 0x96);
        ctrl->step_state += 1;
    }
    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    switch (entity_ctrl_get_target_band(ctrl)) {
    case 0:
        entity_w31_d_queue_step_handler(ctrl, enemy_leap_pursue);
        break;
    case 1:
    case 2:
        if (ctrl->step_timer > ctrl->wait_limit) {
            if (entity_w30_e_is_target_visible(ctrl) != 0) {
                entity_w31_d_queue_step_handler(ctrl, map_w31_c_state_ambush);
            } else {
                entity_w31_d_pick_step_handler(ctrl, 0x1E, map_w31_c_state_ambush, enemy_leap_slam);
            }
        }
        break;
    case 3:
    case 4:
        break;
    }
}
