/* Entity debug mode setup (0x00132200 - 0x00132264). */
#include "common.h"
#include "entity/entity_w48_i.h"

void entity_w48_i_init_debug_mode(EntityW48ICtrl *ctrl) {
    ctrl->on_frame = entity_debug_health_step;
    ctrl->flags_ext &= ~((u64)0x40000 << 32);
    ctrl->on_debug_cam = entity_act_e_debug_enter_cam;
    ctrl->on_debug_menu = entity_act_e_debug_enter_menu;
    ctrl->debug_menu_index = 0;
    ctrl->on_death = entity_act_e_init_health;
    entity_w31_d_queue_step_handler(ctrl, entity_act_e_init_health);
}
