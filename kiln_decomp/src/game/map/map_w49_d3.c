/* Map stalker swim step and guardian initialization (0x0014B0F8 - 0x0014B338). */
#include "common.h"
#include "map/map_w49_d.h"

// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(MapW49DCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(MapW49DActor *actor, s32 channel, s32 anim_id);
extern void entity_act_c_set_bone_channel_mask_range(MapW49DActor *actor, s32 start_bone, s32 end_bone, s32 mask);
extern s32 entity_w30_e_is_target_visible(MapW49DCtrl *ctrl);
extern f32 entity_w31_d_move_forward_xz_velocity(MapW49DCtrl *ctrl, f32 speed, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(MapW49DCtrl *ctrl, f32 speed);
extern void entity_w44_e_set_forward_velocity(MapW49DCtrl *ctrl, f32 speed);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(MapW49DCtrl *ctrl, s32 channel);
extern void map_guardian_action_idle(MapW49DCtrl *ctrl);
extern void map_guardian_cleanup(MapW49DCtrl *ctrl);
extern void map_guardian_on_hit(MapW49DCtrl *ctrl);

s32 map_w49_d_stalker_swim_step(MapW49DCtrl *ctrl, MapW49DActor *actor, s32 sync_sub) {
    s32 done;
    s32 anim_id;
    s32 step;
    s32 timer;

    done = 0;
    step = ctrl->swim_step;
    anim_id = (ctrl->alt_flag != 0) ? 0xA : 1;
    timer = ctrl->swim_timer + 1;
    switch (step) {
    case 0:
        if (entity_w30_e_is_target_visible(ctrl) == 0) {
            return 1;
        }
        step = 1;
        /* fallthrough */
    case 1:
        {
            s32 anim_byte;

            entity_w31_d_turn_toward_target(ctrl, 10.0f);
            anim_byte = (u8)anim_id;
            if (sync_sub != 0) {
                entity_act_c_blend_or_play(ctrl, 1, anim_byte, timer, 0x14, 0.08f, 0);
            }
            if (entity_act_c_blend_or_play(ctrl, 0, anim_byte, timer, 0x14, 0.08f, 0) != 0) {
                entity_w44_e_set_forward_velocity(ctrl, map_stalker_swim_forward_speed);
                step += 1;
            } else if (timer == 0xA) {
                entity_play_sfx_channel_default(ctrl, 3);
            }
        }
        break;
    case 2:
        if (actor->model->bones[0].state_id < 0x1FU) {
            entity_w31_d_turn_toward_target(ctrl, 50.0f);
            entity_w31_d_move_forward_xz_velocity(ctrl, map_stalker_swim_accel, map_stalker_swim_max_speed);
        } else if (entity_act_c_is_anim_finished(actor, 0, anim_id) != 0) {
            entity_play_sfx_channel_default(ctrl, 4);
            step = 0;
            timer = 0;
            done = 1;
            ctrl->alt_flag ^= 1;
        }
        break;
    }
    ctrl->swim_step = step;
    ctrl->swim_timer = timer;
    return done;
}

void map_w49_d_guardian_init(MapW49DCtrl *ctrl) {
    ctrl->alt_flag = 0;
    ctrl->swim_timer = 0;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xA, 0xE, 4);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 7, 0x19, 2);
    ctrl->on_hit_b = ctrl->on_hit_a = map_guardian_on_hit;
    ctrl->on_cleanup = map_guardian_cleanup;
    entity_w31_d_queue_step_handler(ctrl, map_guardian_action_idle);
}
