/* Enemy linked action callbacks: hover wait (0x001550C8 - 0x001551E7). */
#include "common.h"
#include "enemy/enemy_act_c.h"

void enemy_act_c_hover_wait(EnemyActCCtrl *ctrl) {
    s32 band;

    if (ctrl->step_state == 0) {
        ctrl->wait_limit = entity_rand_range(0x1E0, 0x2D0);
        ctrl->step_state++;
    }
    band = entity_ctrl_get_target_band(ctrl);
    if (band == 0) {
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);
        return;
    }
    entity_act_c_blend_channels(ctrl, 3, 0xE, ctrl->step_timer, 0x3C, 1, 0.1f);
    if (ctrl->step_timer > ctrl->wait_limit) {
        switch (band) {
            case 0:
                entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);
                break;
            case 1:
            case 2:
            case 3:
                entity_w31_d_queue_step_handler(ctrl, enemy_linked_strafe_step);
                break;
            case 4:
                entity_w31_d_queue_step_handler(ctrl, enemy_linked_patrol_step);
                break;
        }
    }
}
