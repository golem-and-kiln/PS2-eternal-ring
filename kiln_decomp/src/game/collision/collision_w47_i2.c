/* Collision entity part idle behavior (0x0013D688 - 0x0013D7A3). */
#include "common.h"
#include "collision/collision_w47_i.h"

// match: caller passes anchor_buf and volume ignored by entity_alloc_voice
extern u8 entity_alloc_voice(CollisionW47ICtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern s32 entity_act_c_blend_or_play(CollisionW47ICtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern void collision_w31_f_reset_motion_timers(CollisionW47ICtrl *ctrl);
extern s32 collision_orbit_part_step(CollisionW47ICtrl *ctrl, void *actor);
extern s32 entity_rand_range(s32 min_val, s32 max_val);

void collision_w47_i_part_idle(CollisionW47ICtrl *ctrl, void *actor) {
    s32 timer;

    switch (ctrl->step_state) {
    case 0:
        entity_alloc_voice(ctrl, 3, 0, ctrl->anchor_buf, 2500.0f);
        entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x3C, 0.08f, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, 0x3C, 0.08f, 0) != 0) {
            collision_w31_f_reset_motion_timers(ctrl);
            ctrl->step_state++;
        }
        break;
    case 1:
        if (collision_orbit_part_step(ctrl, actor) != 0) {
            ctrl->state_timer = entity_rand_range(0, 3);
            ctrl->step_state++;
        }
        break;
    case 2:
        timer = ctrl->state_timer - 1;
        ctrl->state_timer = timer;
        if (timer < 0) {
            ctrl->step_state = 1;
        }
        break;
    }
}
