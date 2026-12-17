/* Map object creature AI melee combo attack, hit, and death callbacks (0x0014C220 - 0x0014C4D4). */
#include "common.h"
#include "map/map_w30_b.h"

extern s32 effect_sfx_and_step_motion(MapW30BCtrl *ctrl, s32 anim_base, s32 part_mask);
extern s32 entity_act_c_blend_channels(MapW30BCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_d_rand_percent(void);
extern void entity_act_e_deactivate(MapW30BCtrl *ctrl);
extern s32 entity_play_sfx_1c6(MapW30BCtrl *ctrl);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_w31_d_queue_step_handler(MapW30BCtrl *ctrl, void *handler);
extern s32 map_w49_e_mapobj_attack_step(MapW30BCtrl *ctrl, s32 anim_id, s32 timer);
extern s32 mapobj_blend_idle_anim(MapW30BCtrl *ctrl, s32 timer);
extern void mapobj_nop_action(void);
extern s32 mapobj_register_callbacks(MapW30BCtrl *ctrl);
extern void mapobj_set_action(MapW30BCtrl *ctrl, MapW30BActionFn action_fn);
extern void mapobj_step_chase_motion(MapW30BCtrl *ctrl, MapW30BActor *actor);
extern s32 mapobj_toggle_attack_anim(s32 anim_id);

void map_w30_b_attack_action(MapW30BCtrl *ctrl) {
    s16 timer;
    s32 next_anim;

    switch (ctrl->step_state) {
    case 0:
        ctrl->action_param = (entity_act_d_rand_percent() >= 0x33) ? 9 : 8;
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        if ((map_w49_e_mapobj_attack_step(ctrl, ctrl->action_param, ctrl->step_timer) != 0) &&
            (mapobj_register_callbacks(ctrl) == 0)) {
            next_anim = mapobj_toggle_attack_anim(ctrl->action_param);
            ctrl->step_timer = 0;
            ctrl->action_param = next_anim;
            ctrl->wait_limit = entity_rand_range(1, 0x1E);
            ctrl->step_state += 1;
        }
        return;
    case 2:
        timer = ctrl->step_timer;
        if (ctrl->wait_limit < timer) {
            if (map_w49_e_mapobj_attack_step(ctrl, ctrl->action_param, timer) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state += 1;
                return;
            }
        } else {
            mapobj_blend_idle_anim(ctrl, timer);
        }
        break;
    case 3:
        if ((mapobj_blend_idle_anim(ctrl, ctrl->step_timer) != 0) &&
            (mapobj_register_callbacks(ctrl) == 0)) {
            entity_w31_d_queue_step_handler(ctrl, map_w30_b_attack_action);
        }
        break;
    }
}

void map_w30_b_on_hit(MapW30BCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->aim_enabled = 0;
        mapobj_set_action(ctrl, (MapW30BActionFn)mapobj_nop_action);
    }
    if (effect_sfx_and_step_motion(ctrl, 3, 3) != 0) {
        mapobj_register_callbacks(ctrl);
        mapobj_set_action(ctrl, mapobj_step_chase_motion);
        ctrl->aim_enabled = 1;
    }
}

void map_w30_b_on_die(MapW30BCtrl *ctrl) {
    switch (ctrl->step_state) {
    case 0:
        ctrl->aim_enabled = 0;
        mapobj_set_action(ctrl, (MapW30BActionFn)mapobj_nop_action);
        entity_play_sfx_1c6(ctrl);
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        if (entity_act_c_blend_channels(ctrl, 3, 2, ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (ctrl->step_timer >= 0xB5) {
            entity_act_e_deactivate(ctrl);
        }
        break;
    }
}
