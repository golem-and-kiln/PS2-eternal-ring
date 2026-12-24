/* Map creature swoop and idle behavior state machine (0x00151800 - 0x00151CFC). */
#include "common.h"
#include "map/map_w30_d.h"

extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_act_d_rand_percent(void);
extern void entity_act_c_set_bone_channel_mask_range(MapW30DActor *actor, s32 start_bone, s32 end_bone, s32 mask);
extern s32 entity_act_c_blend_channels(MapW30DCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern s32 entity_act_c_is_anim_finished(MapW30DActor *actor, s32 channel, s32 anim_id);
extern s32 entity_motion_op_ba30(MapW30DActor *actor, s32 anim_id);
extern void *entity_ctrl_spawn_bone_back_fx(MapW30DCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx);
extern void entity_init_actor_anim_pose(void *init_arg);
extern f32 entity_w31_d_turn_toward_target(MapW30DCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(MapW30DCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(MapW30DCtrl *ctrl, void *handler);
extern s32 effect_behav_rand_slot(void);
extern void effect_behav_init_slot(MapW30DCtrl *ctrl, MapW30DActor *actor, s32 slot_idx);
extern void effect_behav_emerge_step(MapW30DCtrl *ctrl, MapW30DActor *actor);
extern void effect_behav_raise_head(MapW30DCtrl *ctrl, MapW30DActor *actor);
extern void effect_behav_primary_update(MapW30DCtrl *ctrl, MapW30DActor *actor);
extern void effect_behav_retract_step(MapW30DCtrl *ctrl, MapW30DActor *actor);

void map_w30_d_enter(MapW30DCtrl *ctrl) {
    entity_w31_d_queue_step_handler(ctrl, map_w30_d_init);
}

void map_w30_d_init(MapW30DCtrl *ctrl, MapW30DActor *init_arg) {
    entity_init_actor_anim_pose(init_arg);
    ctrl->phase = 0;
    ctrl->track_target = 0;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 2, 0xC, 1);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xD, 0x12, 1);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x13, 0x20, 1);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x24, 0x26, 1);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0, 1, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x28, 0x32, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x34, 0x3E, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x21, 0x23, 4);
    ctrl->actor->model->bones[51].visible = 1;
    ctrl->actor->model->bones[39].visible = 1;
    ctrl->on_update = effect_behav_primary_update;
    ctrl->on_damage = effect_behav_retract_step;
    ctrl->flags |= 0xA;
    ctrl->mode.flags &= ~((u64)1 << 50);
    ctrl->param_b4 = map_w30_d_init_scale_b4;
    effect_behav_init_slot(ctrl, init_arg, 1);
    entity_act_c_blend_channels(ctrl, 3, 0, 1, 1, 1, 1.0f);
    entity_w31_d_call_step_handler(ctrl, map_w30_d_idle_choose);
}

void map_w30_d_dive_reset(MapW30DCtrl *ctrl, MapW30DActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            // match: retail passes ctrl in $a0 before effect_behav_rand_slot
            effect_behav_init_slot(ctrl, actor, ((s32 (*)(MapW30DCtrl *))(void *)effect_behav_rand_slot)(ctrl));
            ctrl->track_target = 1;
            entity_act_c_blend_channels(ctrl, 3, 0xB, 1, 1, 0, 1.0f);
            ctrl->step_state++;
            /* fallthrough */
        case 1:
            if (entity_motion_op_ba30(actor, 0xB) != 0) {
                entity_act_c_blend_channels(ctrl, 3, 0, 1, 1, 1, 1.0f);
                entity_w31_d_queue_step_handler(ctrl, map_w30_d_idle_choose);
            } else {
                ctrl->phase = 1;
                effect_behav_init_slot(ctrl, actor, ctrl->spawn_slot);
            }
            break;
    }
}

void map_w30_d_idle_choose(MapW30DCtrl *ctrl, MapW30DActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            ctrl->mode.wait.wait_limit = entity_rand_range(0x1E, 0x3C);
            ctrl->step_state++;
            break;
        case 1:
            if (entity_act_c_is_anim_finished(actor, 0, 0) != 0) {
                if (entity_act_d_rand_percent() >= 0x33) {
                    entity_w31_d_call_step_handler(ctrl, effect_behav_emerge_step);
                } else {
                    entity_w31_d_call_step_handler(ctrl, map_w30_d_swoop_step);
                }
            }
            break;
    }
}

void map_w30_d_swoop_step(MapW30DCtrl *ctrl, MapW30DActor *actor) {
    s16 state = ctrl->step_state;
    u16 bone_state;

    switch (state) {
        case 0:
            ctrl->track_target = 0;
            if (entity_act_c_blend_channels(ctrl, 5, 8, ctrl->step_timer, 0x32, 0, 0.1f) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
            break;
        case 1:
            if (actor->model->bones[0].state_id >= 0xAU) {
                ctrl->track_target = state;
                bone_state = actor->model->bones[0].state_id;
                if (bone_state == 0x19 || bone_state == 0x1E || bone_state == 0x2D) {
                    entity_ctrl_spawn_bone_back_fx(ctrl, 0xA3, 0, 0x23);
                }
            }
            if (entity_act_c_is_anim_finished(actor, 0, 8) != 0 && ctrl->step_timer >= 0x79) {
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
            break;
        case 2:
            if (entity_act_c_blend_channels(ctrl, 5, 0, ctrl->step_timer, 0x3C, 1, 0.1f) != 0) {
                entity_w31_d_queue_step_handler(ctrl, effect_behav_raise_head);
            }
            break;
    }
    if (ctrl->track_target != 0) {
        if (actor->model->bones[40].state_id < 0x2DU) {
            entity_w31_d_turn_toward_target(ctrl, effect_behav_emerge_turn_rate);
        } else {
            entity_w31_d_turn_toward_target(ctrl, map_w30_d_swoop_late_turn_rate);
        }
    }
}
