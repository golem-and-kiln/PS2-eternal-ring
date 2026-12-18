/* Wyvern boss takeoff step handler (0x00156B60 - 0x00156C87). */
#include "common.h"
#include "enemy/enemy_w46_d.h"

void enemy_w46_d_wyvern_takeoff_step(EnemyW46DCtrl *ctrl, EnemyW46DActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        enemy_wyvern_set_action(ctrl, enemy_w40_g_update_wing_aim);
        entity_play_sfx_channel(ctrl, 1, 100000.0f);
        ctrl->track_target = 0;
        ctrl->step_state++;
        /* fall through */
    case 1:
        if (entity_act_c_blend_channels(ctrl, 0xF, 2, ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
            if (actor->model->bones[11].state_id == 0x4E) {
                entity_play_sfx_channel(ctrl, 6, 100000.0f);
            }
            if (entity_motion_op_ba30(actor, 2) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
        }
        break;
    case 2:
        if (ctrl->step_timer >= 0x5B) {
            entity_act_e_deactivate(ctrl);
        }
        break;
    }
}
