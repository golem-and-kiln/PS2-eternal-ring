/* Winged map object hover rise state (0x0014C968). */
#include "map_object/mapobj_ops.h"

extern s32 entity_act_c_blend_or_play(MapObjCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_ctrl_apply_vertical_step(MapObjCtrl *ctrl, f32 height);
extern f32 entity_w31_d_turn_toward_target(MapObjCtrl *ctrl, f32 speed);

void mapobj_winged_hover_rise(MapObjCtrl *ctrl) {
    switch (ctrl->step_state) {
    case 0:
        ctrl->step_state += 1;
        ctrl->velocity[1] = -12.0f;
        ctrl->velocity[2] = 0.0f;
        ctrl->velocity[3] = 0.0f;
        ctrl->velocity[0] = 0.0f;
        break;
    case 1:
        entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, 0x14, 0.2f, 1);
        ctrl->velocity[1] += 0.7f;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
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
