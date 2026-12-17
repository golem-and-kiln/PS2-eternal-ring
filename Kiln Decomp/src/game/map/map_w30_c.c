/* Map object and flyer entity lifecycle helpers (0x0014E118 - 0x0014E258). */
#include "common.h"
#include "map/map_w30_c.h"

extern void entity_act_e_deactivate(MapW30CCtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(MapW30CCtrl *ctrl, f32 delta_y);
extern void entity_free_voice(MapW30CCtrl *ctrl, s32 stop_flag);
extern s32 entity_w31_d_queue_step_handler(MapW30CCtrl *ctrl, void *handler);
extern void map_w31_b_nop_init(void);
extern void map_w31_b_nop_b(void);
extern void map_w31_i_set_cb_b(MapW30CCtrl *ctrl, void *callback);
extern void map_w31_i_set_cb_a(MapW30CCtrl *ctrl, void *callback);
extern void map_w31_i_set_cb_c(MapW30CCtrl *ctrl, void *callback);

void map_w30_c_nop_init(void) {
}

void map_w30_c_cleanup_voice(MapW30CCtrl *ctrl) {
    map_w30_c_clear_effect(ctrl);
    entity_free_voice(ctrl, 0);
}

void map_w30_c_enter_state_a(MapW30CCtrl *ctrl) {
    entity_w31_d_queue_step_handler(ctrl, map_w31_b_nop_init);
}

void map_w30_c_fall_and_deactivate(MapW30CCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->goal_pos[1] = 0.0f;
        ctrl->goal_pos[2] = 0.0f;
        ctrl->breath_scale = 0.0f;
        map_w31_i_set_cb_b(ctrl, map_w31_b_nop_b);
        map_w31_i_set_cb_a(ctrl, map_w31_b_nop_b);
        map_w31_i_set_cb_c(ctrl, map_w31_b_nop_b);
        map_w30_c_clear_effect(ctrl);
        entity_free_voice(ctrl, 1);
        ctrl->flags |= 8;
        ctrl->rise_accel = 1.0f;
        ctrl->step_state++;
        ctrl->velocity[0] = 0.0f;
        ctrl->velocity[1] = 0.0f;
        ctrl->velocity[2] = 0.0f;
        ctrl->velocity[3] = 0.0f;
    }
    ctrl->velocity[1] += ctrl->rise_accel;
    if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}

void map_w30_c_nop_hit(void) {
}

void map_w30_c_nop_die(void) {
}
