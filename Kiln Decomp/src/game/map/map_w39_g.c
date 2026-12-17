/* Enemy ambush behavior init and idle step handlers (0x00146FE0 - 0x001470FF). */
#include "common.h"
#include "map/map_w39_g.h"

extern void enemy_behav_recover_push(void *ctrl);
extern void enemy_behav_step_sub(void *ctrl, void *target);
extern void enemy_leap_slam(void *ctrl);
extern void enemy_leap_pursue(void *ctrl, void *target);

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

extern s32 entity_w47_d_project_check_bounds(f32 *pos, s32 half_w, s32 half_h);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_enemy_strafe_pursue(void *ctrl, void *actor);

void map_w39_g_init_behav(MapW39GCtrl *ctrl, void *on_damage) {
    ctrl->on_damage = on_damage;
    ctrl->active_flag = 0;
    ctrl->on_hit_a = enemy_behav_recover_push;
    ctrl->on_hit_b = enemy_behav_recover_push;
    ctrl->on_update = enemy_behav_step_sub;
    entity_w31_d_queue_step_handler(ctrl, map_w39_g_idle_step);
}

s32 map_w39_g_idle_step(MapW39GCtrl *ctrl, MapW39GActor *actor) {
    if (ctrl->kind == 0x1F) {
        if (entity_w41_b_set_band_step_handler(ctrl, NULL, map_enemy_strafe_pursue, map_enemy_strafe_pursue, map_enemy_strafe_pursue, map_enemy_strafe_pursue) == 0) {
            if (entity_w47_d_project_check_bounds(actor->pos, 0x50, 0x96) != 0) {
                return entity_w31_d_queue_step_handler(ctrl, enemy_leap_slam);
            } else {
                return entity_w31_d_queue_step_handler(ctrl, enemy_leap_pursue);
            }
        }
    } else if (entity_w41_b_set_band_step_handler(ctrl, enemy_leap_pursue, map_enemy_strafe_pursue, map_enemy_strafe_pursue, map_enemy_strafe_pursue, NULL) == 0) {
        return entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.2f);
    }
    return 0;
}
