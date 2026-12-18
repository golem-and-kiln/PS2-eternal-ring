/* Boss close-range strike collision-action step handler (0x0013C750 - 0x0013C9A3). */
#include "common.h"
#include "collision/collision_w42_i.h"

extern void collision_w29_d_boss_patrol(CollisionW42ICtrl *ctrl);
extern void collision_w31_f_set_track_flag(CollisionW42ICtrl *ctrl, s32 track_flag);
extern s32 entity_act_c_blend_or_play(CollisionW42ICtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(CollisionW42IActor *actor, s32 channel, s32 anim_id);
extern s32 entity_ctrl_get_target_band(CollisionW42ICtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(CollisionW42ICtrl *ctrl, void *handler);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(CollisionW42ICtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void script_behav_boss_alert(CollisionW42ICtrl *ctrl);

void collision_w42_i_boss_strike(CollisionW42ICtrl *ctrl, CollisionW42IActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_play_sfx_channel_default(ctrl, 3);
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        if (entity_act_c_blend_or_play(ctrl, 0, 0xD, ctrl->step_timer, 0x5A, 0.1f, 0) != 0) {
            actor->anim_flags &= 0xFE;
            ctrl->state_timer = 0;
            ctrl->patrol_timer = 0;
            ctrl->step_state += 1;
        }
        collision_w31_f_set_track_flag(ctrl, 2);
        break;
    case 2:
        ctrl->state_timer += 1;
        switch (entity_ctrl_get_target_band(ctrl)) {
        case 0:
        case 1:
        case 2:
            ctrl->step_state += 1;
            break;
        case 3:
            if (ctrl->state_timer >= 0x79) {
                entity_w31_d_queue_step_handler(ctrl, script_behav_boss_alert);
            }
            break;
        case 4:
            ctrl->patrol_timer += 1;
            if (ctrl->patrol_timer >= 2) {
                entity_w31_d_queue_step_handler(ctrl, collision_w29_d_boss_patrol);
            }
            break;
        }
        break;
    case 3:
        actor->anim_flags |= 1;
        ctrl->hit_flag = 0;
        collision_w31_f_set_track_flag(ctrl, 1);
        ctrl->recover_timer = 0;
        ctrl->step_state += 1;
        /* fallthrough */
    case 4:
        if (entity_act_c_is_anim_finished(actor, 0, 0xD) != 0) {
            ctrl->recover_timer += 1;
            if (ctrl->recover_timer >= 0x1F) {
                entity_w31_d_queue_step_handler(ctrl, script_behav_boss_alert);
            }
        } else {
            if ((ctrl->hit_flag == 0) && (entity_try_apply_in_bone_state_range(ctrl, 0, 1, 0x11) != 0)) {
                ctrl->hit_flag = 1;
            }
            if (actor->model->bones[3].state_id == 0x14) {
                entity_play_sfx_channel_default(ctrl, 4);
            }
        }
        break;
    }
}
