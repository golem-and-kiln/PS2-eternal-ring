/* Winged map object hover and burst cast step handler (0x0014CA60 - 0x0014CC08). */
#include "common.h"
#include "map/map_w49_e.h"

extern s32 entity_act_c_blend_or_play(MapW49ECtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(MapW49EActor *actor, s32 channel, s32 anim_id);
extern s32 entity_ctrl_get_target_band(MapW49ECtrl *ctrl);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_w31_d_queue_step_handler(MapW49ECtrl *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(MapW49ECtrl *ctrl, f32 speed);
extern void map_w31_b_rise_step(MapW49ECtrl *ctrl, MapW49EActor *actor);
extern void map_w31_b_set_action_if_changed(MapW49ECtrl *ctrl, void *action_fn);
extern s32 mapobj_winged_blend_idle(MapW49ECtrl *ctrl, s32 timer);
extern void mapobj_winged_retreat(MapW49ECtrl *ctrl);
extern void mapobj_winged_spawn_bone14_fx(MapW49ECtrl *ctrl);

void map_w49_e_winged_hover(MapW49ECtrl *ctrl, MapW49EActor *actor) {
    s32 remaining_bursts;

    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    switch (ctrl->step_state) {
    case 0:
        map_w31_b_set_action_if_changed(ctrl, map_w31_b_rise_step);
        ctrl->action_param = entity_rand_range(2, 4);
        ctrl->step_state = 1;
        break;
    case 1:
        if (entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0x1E, 0.2f, 0) != 0) {
            if (actor->model->bones[5].state_id == 2) {
                mapobj_winged_spawn_bone14_fx(ctrl);
            } else if (entity_act_c_is_anim_finished(actor, 0, 0xA) != 0) {
                remaining_bursts = ctrl->action_param - 1;
                ctrl->action_param = remaining_bursts;
                if (remaining_bursts > 0) {
                    ctrl->step_timer = 0;
                } else {
                    ctrl->wait_limit = entity_rand_range(0xB4, 0x12C);
                    ctrl->step_state = 2;
                }
            }
        }
        break;
    case 2:
        mapobj_winged_blend_idle(ctrl, ctrl->step_timer);
        if (entity_ctrl_get_target_band(ctrl) >= 3) {
            entity_w31_d_queue_step_handler(ctrl, mapobj_winged_retreat);
        } else if (ctrl->wait_limit < ctrl->step_timer) {
            entity_w31_d_queue_step_handler(ctrl, map_w49_e_winged_hover);
        }
        break;
    }
}
