/* Enemy strafe approach and orbit flip helpers (0x00148210 - 0x0014835F). */
#include "common.h"
#include <math.h>
#include "enemy/enemy_behav.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);

s32 enemy_update_strafe_approach(EnemyBehavCtrl *ctrl) {
    EnemyBehavActor *actor;
    f32 yaw;

    ctrl->move_timer += 1;
    actor = ctrl->actor;
    if (ctrl->move_mode != 2) {
        ctrl->move_timer = 0;
        ctrl->move_mode = 2;
        yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        ctrl->aim_yaw = (yaw - (f32)(s32)(yaw / TWO_PI) * TWO_PI) - PI;
    } else {
        entity_act_h_ease_angle_toward(&actor->rot[1], ctrl->aim_yaw, 20.0f);
        entity_motion_op_b890(ctrl, ctrl->phase_b, ctrl->move_timer, 6, 0, 0.3f);
        if (sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]) <= map_enemy_strafe_stop_speed) {
            return 1;
        }
    }
    entity_w31_d_scale_velocity_and_move(ctrl, enemy_action_vel_decay);
    return 0;
}

void enemy_flip_orbit_dir(EnemyBehavCtrl *ctrl) {
    if (ctrl->turn_dir == 1.0f) {
        enemy_set_orbit_dir(ctrl, -1.0f);
        return;
    }
    enemy_set_orbit_dir(ctrl, 1.0f);
}
