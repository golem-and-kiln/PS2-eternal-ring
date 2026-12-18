/* Enemy child-spawn helpers and hop-step state machine (0x001534D8 - 0x0015369B). */
#include "common.h"
#include "enemy/enemy_w44_i.h"

s32 enemy_w44_i_count_active_spawns(EnemyW44ICtrl *ctrl) {
    EnemyW44ICtrl *child;
    s32 count;

    child = ctrl->child;
    count = 0;
    if (child != NULL) {
        do {
            if (entity_w41_b_has_entity_id(child, 0x30) != 0) {
                if (!(child->flags & 0x80)) {
                    count++;
                }
            }
            child = child->sibling;
        } while (child != NULL);
    }
    return count;
}

void enemy_w44_i_deactivate_spawns(EnemyW44ICtrl *ctrl) {
    EnemyW44ICtrl *child;

    for (child = ctrl->child; child != NULL; child = child->sibling) {
        if ((entity_w41_b_has_entity_id(child, 0x30) != 0) && !(child->flags & 0x80)) {
            entity_free_voice(child, 0);
            entity_act_e_deactivate(child);
        }
    }
}

void enemy_w44_i_hop_step(EnemyW44ICtrl *ctrl) {
    f32 next_vel_y;

    switch (ctrl->step_state) {
    case 0:
        ctrl->step_state += 1;
        ctrl->velocity[1] = -12.0f;
        ctrl->velocity[2] = 0.0f;
        ctrl->velocity[3] = 0.0f;
        ctrl->velocity[0] = 0.0f;
        break;
    case 1:
        entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.2f);
        next_vel_y = ctrl->velocity[1] + 0.7f;
        ctrl->velocity[1] = next_vel_y;
        if (entity_ctrl_apply_vertical_step(ctrl, next_vel_y) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 30.0f);
        if (ctrl->step_timer >= 0x1F) {
            ctrl->step_state = 0;
        }
        break;
    }
}
