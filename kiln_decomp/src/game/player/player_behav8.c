/* Player/unit stalker behavior: hover pause state. */
#include "common.h"
#include "player/player_behav.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);

// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void player_stalker_orbit_chase(PlayerBehavCtrl *ctrl, PlayerBehavActor *target);

void player_stalker_hover_pause(PlayerBehavCtrl *ctrl) {
    if (entity_w41_b_set_band_step_handler(ctrl, player_stalker_orbit_chase, player_stalker_orbit_chase, NULL, NULL, NULL) != 0) {
        return;
    }
    entity_motion_op_b890(ctrl, 0x10, ctrl->step_timer, 0xA, 0, 0.2f);
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = entity_rand_range(0xF, 0x28);
        ctrl->step_state += 1;
    }
    ctrl->wait_timer -= 1;
    if ((s16)ctrl->wait_timer < 0) {
        entity_w41_b_set_band_step_handler(ctrl, player_stalker_orbit_chase, player_stalker_orbit_chase, player_stalker_orbit_chase, player_stalker_idle, player_stalker_idle);
    }
}
