/* Map zone B swoop attack state handler (0x00146C20 - 0x00146DF4). */
#include "common.h"
#include "map/map_zone_b.h"

extern s32 entity_ctrl_apply_vertical_step(MapZoneBCtrl *ctrl, f32 delta_y);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapZoneBCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(MapZoneBCtrl *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(MapZoneBCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_scale_velocity_and_move(MapZoneBCtrl *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(MapZoneBCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(MapZoneBCtrl *ctrl, void *handler);
extern void map_zone_b_action_pursue_b(MapZoneBCtrl *ctrl, MapZoneBActor *actor);
extern void map_w46_f_calc_swoop_arc(MapZoneBCtrl *ctrl);

void map_zone_b_action_swoop_b(MapZoneBCtrl *ctrl, MapZoneBActor *actor) {
    s32 step_state;

    step_state = ctrl->step_state;
    ctrl->state_flags |= 8;
    switch (step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 4.0f);
        map_w46_f_calc_swoop_arc(ctrl);
        entity_play_sfx_channel_default(ctrl, 2);
        ctrl->part_flag = 0;
        ctrl->step_timer = 0;
        ctrl->step_state += 1;
        break;
    case 1:
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, (s16)map_zone_b_swoop_blend_frames, 0, 0.3f) != 0) {
            if (ctrl->part_flag == 0) {
                if (entity_try_apply_in_bone_state_range(ctrl, 0, 1, 0x3E7) != 0) {
                    ctrl->part_flag = step_state;
                }
            }
        }
        actor->pos[0] += ctrl->vel[0];
        actor->pos[2] += ctrl->vel[2];
        ctrl->vel[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->vel[1]) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        entity_w31_d_scale_velocity_and_move(ctrl, 0.97f);
        if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x3C, 0, 0.15f) != 0) {
            ctrl->state_flags &= ~8;
            entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_pursue_b);
        }
        break;
    }
}
