/* Player/unit stalker behavior: leap velocity calculation and callbacks. */
#include "common.h"
#include "player/player_behav.h"

extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern s32 effect_burst_run(void *ctrl, void *target);

extern s32 entity_w48_a_calc_jump_frames(f32 start_y, f32 target_y, f32 vel_y, f32 gravity);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);

// match: caller passes 2 args ignored by map_w31_j_stalker_get_chase_fn
extern void *map_w31_j_stalker_get_chase_fn(PlayerBehavCtrl *ctrl, void *target);
extern void map_w31_j_stalker_clear_orb(PlayerBehavCtrl *ctrl);

void player_stalker_calc_leap_vel(PlayerBehavCtrl *ctrl) {
    f32 init_vel_y;
    f32 flight_frames;
    f32 *target_pos;
    PlayerBehavActor *actor;

    init_vel_y = -stalker_leap_init_vel_y;
    ctrl->gravity = player_stalker_leap_gravity;
    ctrl->velocity[1] = init_vel_y;
    flight_frames = (f32)entity_w48_a_calc_jump_frames(ctrl->actor->pos[1], ctrl->jump_height, init_vel_y, player_stalker_leap_gravity);
    target_pos = ctrl->target_pos;
    actor = ctrl->actor;
    ctrl->velocity[0] = (target_pos[0] - actor->pos[0]) / flight_frames;
    ctrl->velocity[2] = (target_pos[2] - actor->pos[2]) / flight_frames;
}

void player_stalker_on_die_fx(PlayerBehavCtrl *ctrl) {
    map_w31_j_stalker_clear_orb(ctrl);
}

void player_stalker_on_hit(PlayerBehavCtrl *ctrl, PlayerBehavActor *target) {
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w31_j_stalker_get_chase_fn(ctrl, target));
    }
}

void player_stalker_on_event(PlayerBehavCtrl *ctrl, PlayerBehavActor *target) {
    if (entity_w31_d_get_step_handler(ctrl) == player_stalker_idle) {
        entity_w31_d_queue_step_handler(ctrl, map_w31_j_stalker_get_chase_fn(ctrl, target));
    }
}

void player_stalker_on_die(PlayerBehavCtrl *ctrl, void *target) {
    if (ctrl->step_state == 0) {
        map_w31_j_stalker_clear_orb(ctrl);
    }
    effect_burst_run(ctrl, target);
}
