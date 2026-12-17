/* Map W35 J guardian leap attack and leap velocity setup (0x00145760 - 0x001459A7). */
#include "common.h"
#include "map/map_w35_j.h"

extern s32 entity_ctrl_apply_vertical_step(MapW35JCtrl *ctrl, f32 delta_y);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapW35JCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(MapW35JActor *actor, s32 anim_id);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);

extern s32 entity_w48_a_calc_jump_frames(f32 start_y, f32 target_y, f32 vel_y, f32 gravity);
extern s32 entity_try_apply_in_bone_state_range(MapW35JCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapW35JCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w30_f_attack_step(MapW35JCtrl *ctrl, MapW35JActor *actor);
extern void map_w30_f_patrol_step(MapW35JCtrl *ctrl, MapW35JActor *actor);

void map_w35_j_leap_attack(MapW35JCtrl *ctrl, MapW35JActor *actor) {
    s32 step_state;

    step_state = ctrl->step_state;
    ctrl->state_flags |= 8;
    switch (step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 1.0f);
        map_w35_j_calc_leap_vel(ctrl);
        ctrl->part_flag = 0;
        ctrl->step_timer = 0;
        ctrl->step_state += 1;
        break;
    case 1:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 6, 0, 0.3f) != 0) {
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
        if (entity_motion_op_b890(ctrl, 0xE, ctrl->step_timer, 0x1E, 0, 0.3f) != 0) {
            if (entity_motion_op_ba30(actor, 0xE) != 0) {
                entity_w41_b_set_band_step_handler(ctrl, map_w30_f_attack_step, map_w30_f_attack_step,
                              map_w30_f_patrol_step, map_w30_f_patrol_step, map_w30_f_patrol_step);
            }
        }
        break;
    }
}

void map_w35_j_calc_leap_vel(MapW35JCtrl *ctrl) {
    f32 init_vel_y;
    f32 flight_frames;
    f32 *target_pos;
    MapW35JActor *actor;

    init_vel_y = -map_guardian_leap_init_vel_y;
    ctrl->gravity = zone_b_jump_gravity;
    ctrl->vel[1] = init_vel_y;
    flight_frames = (f32)(entity_w48_a_calc_jump_frames(ctrl->actor->pos[1], ctrl->jump_height, init_vel_y, zone_b_jump_gravity) - 4);
    target_pos = ctrl->target_pos;
    actor = ctrl->actor;
    ctrl->vel[0] = (target_pos[0] - actor->pos[0]) / flight_frames;
    ctrl->vel[2] = (target_pos[2] - actor->pos[2]) / flight_frames;
}
