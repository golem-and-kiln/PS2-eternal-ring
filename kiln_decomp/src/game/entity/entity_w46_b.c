/* Player/unit idle effect step handler (0x00134160 - 0x00134298). */
#include "common.h"
#include "entity/entity_w46_b.h"

void entity_w46_b_idle_effect_step(EntityW46BCtrl *ctrl, EntityW46BActor *actor) {
    s16 state;
    EntityW46BModel *model;
    f32 rot[4];

    state = ctrl->step_state;
    switch (state) {
    case 0:
        entity_w46_b_turn_bone_aim(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x1E, 0, 0.1f) != 0) {
            model = actor->model;
            if (model->effect_type == 0x1A) {
                rot[0] = 0.0f;
                rot[1] = model->yaw;
                rot[2] = 0.0f;
                rot[3] = 0.0f;
                entity_spawn_actor_spell(ctrl, 0x80, 0, model->effect_pos, rot);
                ctrl->step_state++;
            }
        }
        break;
    case 1:
        if (entity_motion_op_ba30(actor, 9) != 0) {
            ctrl->wait_timer = state;
            ctrl->step_state++;
        }
        break;
    case 2:
        ctrl->wait_timer--;
        if (ctrl->wait_timer < 0) {
            entity_w31_d_queue_step_handler(ctrl, player_idle_wait);
        }
        break;
    }
}
