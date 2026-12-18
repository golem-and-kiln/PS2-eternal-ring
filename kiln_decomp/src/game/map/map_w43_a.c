/* Enemy flyer hover state (0x001485A8 - 0x001486EF). */
#include "common.h"
#include "map/map_w43_a.h"

extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern void *entity_w31_d_pick_step_handler(void *ctrl, s32 chance, void *handler_a, void *handler_b);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern void enemy_flyer_swoop(void *ctrl, void *target);
extern void map_w38_h_flyer_spit_attack(void *ctrl, void *target);

void map_w43_a_flyer_hover(MapW43AFlyerCtrl *ctrl, MapW43AFlyerActor *target) {
    target->pos[1] += ((ctrl->hover_height - 100.0f) - target->pos[1]) / 10.0f;
    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0x14, 0.2f, 1);
    if (entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 0xF, 0.2f, 1) == 0) {
        return;
    }
    switch (entity_ctrl_get_target_band(ctrl)) {
    case 0:
    case 1:
        entity_w31_d_queue_step_handler(ctrl, enemy_flyer_swoop);
        break;
    case 2:
        if (ctrl->move_timer <= 0) {
            entity_w31_d_pick_step_handler(ctrl, 0x3C, map_w38_h_flyer_spit_attack, enemy_flyer_swoop);
        }
        break;
    case 3:
        if (ctrl->move_timer <= 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w38_h_flyer_spit_attack);
        }
        break;
    case 4:
        break;
    }
}
