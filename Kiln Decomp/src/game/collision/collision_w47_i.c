/* Boss entity initialization (0x0013C510 - 0x0013C657). */
#include "common.h"
#include "collision/collision_w47_i.h"

extern s32 entity_act_d_has_parent_id(CollisionW47ICtrl *ctrl, s32 target_id);
extern void collision_w31_f_init_parts(CollisionW47ICtrl *ctrl);
extern s32 entity_play_actor_anim(CollisionW47IActor *actor, s32 channel, s32 anim_id, s32 start_frame);
extern s32 entity_w31_d_queue_step_handler(CollisionW47ICtrl *ctrl, void *handler);

extern void collision_w29_d_update(CollisionW47ICtrl *ctrl, CollisionW47IActor *actor);
extern void collision_w29_d_on_hit(CollisionW47ICtrl *ctrl, CollisionW47IActor *actor);
extern void collision_w29_d_on_damage(CollisionW47ICtrl *ctrl);
extern s32 collision_w29_d_on_sight(CollisionW47ICtrl *ctrl);
extern void collision_w29_d_on_alert(CollisionW47ICtrl *ctrl);
extern s32 collision_w29_d_check_guard(CollisionW47ICtrl *ctrl, CollisionW47IActor *actor, void *hit_span);
extern void collision_boss_death_sequence(CollisionW47ICtrl *ctrl, CollisionW47IActor *actor);
extern s32 mapobj_behav_get_default_mode(void);
extern s32 effect_get_burst_count(void);
extern void script_behav_boss_idle(CollisionW47ICtrl *ctrl);

void collision_w47_i_boss_init(CollisionW47ICtrl *ctrl) {
    CollisionW47IActor *actor;

    ctrl->attack_active = 0;
    ctrl->on_hit_b = ctrl->on_hit_a = collision_w29_d_on_hit;
    ctrl->on_damage = collision_w29_d_on_damage;
    ctrl->on_update = collision_w29_d_update;
    ctrl->on_die = collision_boss_death_sequence;
    if (entity_act_d_has_parent_id(ctrl, 0x16) != 0) {
        ctrl->actor->model->flags_36 = ctrl->parent->actor->model->flags_36;
        ctrl->aim_yaw_limit = PI;
        ctrl->on_default_mode = mapobj_behav_get_default_mode;
        ctrl->on_check_guard = effect_get_burst_count;
        ctrl->group_flags = ctrl->parent->group_flags;
        ctrl->on_alert = NULL;
        ctrl->sight_range = 0.0f;
    } else {
        ctrl->on_default_mode = collision_w29_d_on_sight;
        ctrl->on_alert = collision_w29_d_on_alert;
        ctrl->sight_range = 1000000.0f;
        ctrl->on_check_guard = collision_w29_d_check_guard;
    }
    collision_w31_f_init_parts(ctrl);
    ctrl->actor->sub_e0->boss_parts_active = 1;
    actor = ctrl->actor;
    actor->scale[2] = actor->scale[1] = actor->scale[0] = 1.5f;
    entity_play_actor_anim(actor, 1, 0, 0);
    entity_play_actor_anim(ctrl->actor, 0, 0, 0);
    entity_w31_d_queue_step_handler(ctrl, script_behav_boss_idle);
}
