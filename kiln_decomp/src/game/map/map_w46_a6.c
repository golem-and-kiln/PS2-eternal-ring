/* Map beholder death sequence step handler (0x001494A0 - 0x001496E3). */
#include "common.h"
#include "map/map_w46_a.h"

extern f32 entity_act_d_sin_quarter_turn(s32 step, s32 total);
extern void entity_act_e_deactivate(MapW46ACtrl *ctrl);
extern void entity_free_voice(MapW46ACtrl *ctrl, s32 stop_flag);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapW46ACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_scale_velocity_and_move(MapW46ACtrl *ctrl, f32 scale);
extern void *entity_spawn_actor_spell(MapW46ACtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern void map_beholder_hover_steer(MapW46ACtrl *ctrl, MapW46AActor *actor);
extern void map_beholder_set_hover_params(MapW46ACtrl *ctrl, f32 accel_x, f32 lift, f32 accel_y, f32 turn_limit);
extern void map_beholder_set_voice(MapW46ACtrl *ctrl, s32 slot, f32 volume);
extern void map_beholder_spawn_beam(MapW46ACtrl *ctrl, MapW46AActor *actor, s32 play_sfx);

void map_w46_a_beholder_die_step(MapW46ACtrl *ctrl, MapW46AActor *actor) {
    f32 scale;
    f32 pulse;
    MapW46AActorInfo *info;
    u16 bone_state;

    switch (ctrl->step_state) {
    case 0:
        map_beholder_set_voice(ctrl, 1, 1300.0f);
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        scale = 0.9f;
        entity_w31_d_scale_velocity_and_move(ctrl, scale);
        ctrl->hover_vel_x *= scale;
        ctrl->hover_vel_y *= scale;
        if ((entity_motion_op_b890(ctrl, 2, ctrl->step_timer, 0x1E, 1, 0.4f) != 0) && (ctrl->step_timer >= 0x5B)) {
            ctrl->step_state += 1;
        }
        break;
    case 2:
        map_beholder_set_hover_params(ctrl, map_beholder_hover_accel_x, map_beholder_die_hover_lift, map_beholder_die_accel_y, map_beholder_die_turn_limit);
        ctrl->step_timer = 0;
        ctrl->step_state += 1;
        /* fallthrough */
    case 3:
        bone_state = actor->model->bones[0].state_id;
        if ((bone_state == 0) || (bone_state == 0x10) || (bone_state == 0x20)) {
            map_beholder_spawn_beam(ctrl, actor, 0);
        }
        map_beholder_hover_steer(ctrl, actor);
        if (ctrl->step_timer >= 0x123) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 4:
        scale = 0.8f;
        entity_w31_d_scale_velocity_and_move(ctrl, scale);
        ctrl->hover_vel_x *= scale;
        ctrl->hover_vel_y *= scale;
        if (ctrl->step_timer < 0xA) {
            pulse = entity_act_d_sin_quarter_turn(ctrl->step_timer, 0xA) + 1.0f;
            info = actor->info;
            actor->scale[0] = info->base_scale[0] * pulse;
            actor->scale[1] = info->base_scale[1] * pulse;
            actor->scale[2] = info->base_scale[2] * pulse;
        } else {
            ctrl->flags |= 4;
            entity_free_voice(ctrl, 1);
            entity_spawn_actor_spell(ctrl, 0x95, 2, actor->pos, actor->rot);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 5:
        if (ctrl->step_timer >= 0x1F) {
            entity_act_e_deactivate(ctrl);
        }
        break;
    }
}
