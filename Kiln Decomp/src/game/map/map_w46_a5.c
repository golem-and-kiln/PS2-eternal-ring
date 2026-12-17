/* Map beholder hover and beam attack steps (0x001490B0 - 0x001492CB). */
#include "common.h"
#include "map/map_w46_a.h"

extern void enemy_hover_orbit(MapW46ACtrl *ctrl, MapW46AActor *target);
extern void map_beholder_hover_steer(MapW46ACtrl *ctrl, MapW46AActor *actor);
extern void entity_aim_bone_euler(MapW46AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, f32 *cfg);
extern s32 entity_ctrl_get_target_band(MapW46ACtrl *ctrl);
extern void entity_free_voice(MapW46ACtrl *ctrl, s32 stop_flag);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapW46ACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_w31_d_queue_step_handler(MapW46ACtrl *ctrl, void *handler);
extern f32 entity_w31_d_scale_velocity_and_move(MapW46ACtrl *ctrl, f32 scale);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapW46ACtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_beholder_set_hover_params(MapW46ACtrl *ctrl, f32 accel_x, f32 lift, f32 accel_y, f32 turn_limit);
extern void map_beholder_set_voice(MapW46ACtrl *ctrl, s32 slot, f32 volume);
extern void map_beholder_spawn_beam(MapW46ACtrl *ctrl, MapW46AActor *actor, s32 play_sfx);

void map_w46_a_beholder_hover_step(MapW46ACtrl *ctrl, MapW46AActor *actor) {
    if (ctrl->step_state == 0) {
        map_beholder_set_hover_params(ctrl, map_beholder_hover_accel_x_2, map_beholder_hover_lift, map_beholder_hover_accel_y, map_beholder_hover_turn_limit);
        ctrl->step_state += 1;
    }
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x78, 1, 0.05f);
    map_beholder_hover_steer(ctrl, actor);
    if ((ctrl->step_timer & 0x3F) == 0) {
        map_beholder_spawn_beam(ctrl, actor, 1);
    }
    entity_w41_b_set_band_step_handler(ctrl, map_w46_a_beholder_beam_step, NULL, NULL, NULL, enemy_hover_orbit);
}

void map_w46_a_beholder_beam_step(MapW46ACtrl *ctrl, MapW46AActor *actor) {
    s32 band;

    if (ctrl->step_state == 0) {
        ctrl->anim_sub = 0;
        ctrl->step_state += 1;
    }
    ctrl->hover_vel_x *= 0.8f;
    ctrl->hover_vel_y *= 0.8f;
    entity_w31_d_scale_velocity_and_move(ctrl, 0.9f);
    entity_aim_bone_euler(actor, 1, 0, ctrl->target_pos, map_beholder_eye_aim_rates);
    if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x3C, 0, 0.1f) != 0) {
        if (ctrl->anim_sub == 0) {
            map_beholder_set_voice(ctrl, 3, 1000.0f);
            ctrl->anim_sub = 1;
        }
        if ((ctrl->step_timer & 0x1F) == 0) {
            map_beholder_spawn_beam(ctrl, actor, 0);
        }
        band = entity_ctrl_get_target_band(ctrl);
        if (band != 1) {
            if (band < 2) {
                goto done;
            }
            if (band >= 5) {
                goto done;
            }
        } else {
            if (ctrl->step_timer < 0x12C) {
                goto done;
            }
        }
        entity_free_voice(ctrl, 1);
        entity_w31_d_queue_step_handler(ctrl, map_w46_a_beholder_hover_step);
    }
done:;
}
