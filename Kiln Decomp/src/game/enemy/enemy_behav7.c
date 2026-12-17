/* Enemy hover boss orbit state (0x00148FF8 - 0x001490AF). */
#include "common.h"
#include "enemy/enemy_behav.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

// match: entity_ai2.c declares void return, but retail returns f32 in $f0
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w46_a_beholder_hover_step(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
extern void map_w46_a_beholder_beam_step(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
extern void map_beholder_spawn_beam(EnemyBehavCtrl *ctrl, EnemyBehavActor *target, s32 mode);

void enemy_hover_orbit(EnemyBehavCtrl *ctrl, EnemyBehavActor *target) {
    if (entity_w41_b_set_band_step_handler(ctrl, map_w46_a_beholder_beam_step, map_w46_a_beholder_hover_step, map_w46_a_beholder_hover_step, map_w46_a_beholder_hover_step, NULL) != 0) {
        return;
    }
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x78, 1, 0.05f);
    entity_w31_d_scale_velocity_and_move(ctrl, 0.98f);
    ctrl->aim_yaw *= 0.995f;
    ctrl->turn_dir *= 0.995f;
    if ((ctrl->step_timer & 0x7F) == 0) {
        map_beholder_spawn_beam(ctrl, target, 1);
    }
}
