/* Enemy hit-recovery, wake, and reaction init handlers (0x00146F10 - 0x00146FDF). */
#include "common.h"
#include "map/map_w31_c.h"

extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern void enemy_behav_burst_die(void *ctrl, void *target);
extern void enemy_behav_hit_react(void *ctrl, void *target);
extern void map_zone_b_action_idle_b(void *ctrl);

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void map_w46_f_patrol_swoop(void *ctrl, void *actor);
extern void map_zone_b_action_pursue_b(void *ctrl, void *actor);
extern void map_w39_g_init_behav(void *ctrl, void *on_damage);

void map_w31_c_recover_push(MapW31CCtrl *ctrl) {
    ctrl->flags &= ~8;
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_pursue_b);
    }
}

void map_w31_c_on_wake(MapW31CCtrl *ctrl) {
    void *state = entity_w31_d_get_step_handler(ctrl);

    if (state == map_zone_b_action_idle_b || state == map_w46_f_patrol_swoop) {
        entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_pursue_b);
    }
}

void map_w31_c_init_hit_react(MapW31CCtrl *ctrl) {
    map_w39_g_init_behav(ctrl, enemy_behav_hit_react);
}

void map_w31_c_init_burst_die(MapW31CCtrl *ctrl) {
    map_w39_g_init_behav(ctrl, enemy_behav_burst_die);
}
