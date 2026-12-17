/* Wing-boss distance-band action selection dispatch (0x00132CF8 - 0x00132E7F). */
#include "common.h"
#include "entity/entity_w42_h.h"

void entity_w42_h_select_band_action(EntityW42HCtrl *ctrl) {
    s32 roll;
    s32 band;

    roll = rand() % 100;
    band = entity_ctrl_get_target_band(ctrl);
    switch (band) {
    case 0:
        if (roll < 0x1F) {
            entity_w31_d_queue_step_handler(ctrl, entity_wing_jump_attack);
        } else {
            entity_w31_d_queue_step_handler(ctrl, entity_act_f_select_next);
        }
        break;
    case 1:
        if (roll < 0x15) {
            entity_w31_d_queue_step_handler(ctrl, entity_act_f_select_next);
        } else if (roll < 0x33) {
            entity_w31_d_queue_step_handler(ctrl, entity_wing_jump_attack);
        } else {
            entity_w31_d_queue_step_handler(ctrl, entity_act_f_dash_attack);
        }
        break;
    case 2:
        entity_w31_d_queue_step_handler(ctrl, entity_act_f_strafe_circle);
        break;
    case 3:
        entity_w31_d_queue_step_handler(ctrl, entity_act_f_idle_turn);
        break;
    case 4:
        entity_motion_op_b6b0(ctrl, 0, 1, 0.1f);
        break;
    default:
        break;
    }
}
