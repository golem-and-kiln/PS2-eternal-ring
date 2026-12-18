/* Entity wing-boss fall death handler (0x00133F28 - 0x00133FBF). */
#include "common.h"
#include "entity/entity_w44_e.h"

void entity_w44_e_death_fall(EntityW44ECtrl *ctrl, EntityW44EActor *actor) {
    if (ctrl->step_state == 0) {
        entity_free_voice(ctrl, 1);
        entity_play_sfx_1c6(ctrl);
        ctrl->velocity[1] = 0.0f;
        ctrl->vel_y_step = 0.3f;
        ctrl->step_state++;
        return;
    }
    entity_act_h_ease_angle_toward(actor->rot, -1.5707963f, 15.0f);
    ctrl->velocity[1] += ctrl->vel_y_step;
    if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}
