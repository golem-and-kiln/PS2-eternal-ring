/* Wyvern tail aim update handler (0x00157258 - 0x001573CB). */
#include "common.h"
#include "enemy/enemy_w40_g.h"

void enemy_w40_g_update_tail_aim(EnemyW40GCtrl *ctrl, EnemyW40GActor *actor) {
    f32 aim_pos[4];
    f64 abs_yaw;
    f32 yaw;
    f32 dist;
    f32 angle;

    Vector_Copy(aim_pos, ctrl->target_pos);
    abs_yaw = ctrl->aim_yaw_rate;
    if (abs_yaw < 0.0) {
        abs_yaw = -abs_yaw;
    }
    if (abs_yaw > (f64)0.01f) {
        yaw = entity_act_d_wrap_angle_add(entity_calc_xz_yaw(actor->pos, aim_pos), ctrl->aim_yaw_rate);
        dist = Vec_DistanceXZ(actor->pos, aim_pos);
        angle = 1.5707963705062866f - yaw;
        aim_pos[0] = actor->pos[0] + (dist * cosf(angle));
        aim_pos[2] = actor->pos[2] + (dist * sinf(angle));
    }
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 0x27, 0xB, aim_pos, &enemy_wyvern_tail_base_aim_limits, enemy_wyvern_tail_base_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_rolled_deg(actor, 0x28, 0x27, aim_pos, &enemy_wyvern_tail_tip_aim_limits, enemy_wyvern_tail_tip_aim_rate, -enemy_wyvern_tail_pitch_deg * ctrl->speed_scale);
    entity_w31_a_update_actor_matrices(actor);
}
