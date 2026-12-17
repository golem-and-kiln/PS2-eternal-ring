/* Wing-boss callback registration (0x00132CC0 - 0x00132CF4). */
#include "common.h"
#include "entity/entity_act_f.h"

void entity_act_f_setup_callbacks(EntityActFCtrl *ctrl) {
    ctrl->on_hit_b = entity_act_f_on_hit_bc;
    ctrl->on_hit_c = entity_act_f_on_hit_bc;
    ctrl->on_hit_a = entity_act_f_on_hit_a;
    ctrl->motion_rate = 0.2f;
    entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);
}
