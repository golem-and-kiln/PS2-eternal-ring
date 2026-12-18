/* Collision entity behavior initialization (0x0013D5D0 - 0x0013D687). */
#include "common.h"
#include "collision/collision_w31_f.h"
#include "collision/collision_w47_i.h"

extern void effect_free_voice_cb(CollisionW31FCtrl *ctrl);
extern s32 mapobj_behav_get_default_mode(void);

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void collision_w31_f_init_ctrl(CollisionW31FCtrl *ctrl) {
    f32 clip_dist;
    f32 actor_clip_dist;

    clip_dist = 350.0f;
    ctrl->min_range = 0.0f;
    ctrl->track_flag = 0;
    actor_clip_dist = ctrl->actor->clip_dist;
    ctrl->motion_timer_a = 0;
    ctrl->motion_timer_b = 0;
    if (actor_clip_dist != ctrl->min_range) {
        clip_dist = actor_clip_dist;
    }
    ctrl->clip_dist = clip_dist;
    ctrl->scaled_clip_dist = clip_dist * 6.2831854820251465f;
    ctrl->on_default_mode = mapobj_behav_get_default_mode;
    ctrl->on_hit_a = collision_w31_f_on_hit;
    ctrl->on_hit_b = collision_w31_f_on_hit;
    ctrl->on_free_voice = effect_free_voice_cb;
    ctrl->on_damage = collision_w31_f_on_damage;
    ctrl->on_update = collision_w31_f_step_update;
    collision_w31_f_init_parts(ctrl);
    entity_w31_d_queue_step_handler(ctrl, collision_w47_i_part_idle);
}
