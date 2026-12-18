/* Winged map object strafe shooting step and spell spawn (0x0014CD88 - 0x0014D024). */
#include "common.h"
#include "map/map_w48_e.h"

extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern s32 entity_act_d_rand_percent(void);
extern f32 entity_act_h_rand_signed_range_f32(f32 base_val, f32 range_val);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void *entity_w30_e_spawn_aimed_spell_at_offset(void *ctrl, u16 effect_id, s32 attack_idx, f32 *spawn_pos, f32 offset_y, f32 offset_xz);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void map_w49_e_winged_hover(MapW48EWingCtrl *ctrl, MapW48EActor *actor);
extern void map_w31_b_set_action_if_changed(void *ctrl, void *action_fn);
extern void map_w44_a_wing_strafe_step(void *ctrl, void *actor);
extern s32 mapobj_winged_blend_idle(void *ctrl, s32 timer);
extern s32 mapobj_winged_toggle_shot_anim(s32 anim_id);

void map_w48_e_wing_strafe_shoot(MapW48EWingCtrl *ctrl) {
    s16 step_state;
    s16 step_timer;
    s32 finished;

    step_state = ctrl->step_state;
    finished = 0;
    switch (step_state) {
    case 0:
        {
            s32 anim_id;

            ctrl->sub_mode = 0;
            map_w31_b_set_action_if_changed(ctrl, map_w44_a_wing_strafe_step);
            anim_id = (entity_act_d_rand_percent() >= 0x33) ? 9 : 8;
            ctrl->step_state = 1;
            ctrl->action_param = anim_id;
        }
        /* fallthrough */
    case 1:
        if (map_w48_e_winged_fire_spell(ctrl, ctrl->action_param, ctrl->step_timer) != 0) {
            finished = 1;
            ctrl->action_param = mapobj_winged_toggle_shot_anim(ctrl->action_param);
            ctrl->step_timer = 0;
            ctrl->wait_limit = entity_rand_range(1, 0x5A);
            ctrl->step_state = 2;
        }
        break;
    case 2:
        step_timer = ctrl->step_timer;
        if (ctrl->wait_limit < step_timer) {
            if (map_w48_e_winged_fire_spell(ctrl, ctrl->action_param, step_timer) != 0) {
                ctrl->step_timer = 0;
                ctrl->wait_limit = entity_rand_range(0x3C, 0x78);
                ctrl->step_state = 3;
            }
        } else {
            mapobj_winged_blend_idle(ctrl, step_timer);
        }
        break;
    case 3:
        finished = 0;
        if (mapobj_winged_blend_idle(ctrl, ctrl->step_timer) != 0) {
            finished = 1;
        }
        break;
    }

    if (finished != 0) {
        switch (entity_ctrl_get_target_band(ctrl)) {
        case 0:
        case 1:
            entity_w31_d_queue_step_handler(ctrl, map_w49_e_winged_hover);
            break;
        case 2:
        case 3:
        case 4:
            if ((ctrl->step_state == 3) && (ctrl->step_timer > ctrl->wait_limit)) {
                entity_w31_d_queue_step_handler(ctrl, map_w48_e_wing_strafe_shoot);
            }
            break;
        }
    }
}

s32 map_w48_e_winged_fire_spell(MapW48EWingCtrl *ctrl, s32 anim_id, s32 step_timer) {
    if ((entity_act_c_blend_or_play(ctrl, 0, anim_id & 0xFF, step_timer, 0xF, 0.25f, 0) != 0) &&
        (entity_act_c_is_anim_finished(ctrl->actor, 0, anim_id) != 0)) {
        s32 bone_idx = (anim_id == 8) ? 0xE : 0x13;
        f32 offset_xz = entity_act_h_rand_signed_range_f32(10.0f, 150.0f);

        entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0xAB, 0, ctrl->actor->bones[bone_idx].mat[3], 0.0f, offset_xz);
        return 1;
    }
    return 0;
}
