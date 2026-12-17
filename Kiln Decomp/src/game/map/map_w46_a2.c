/* Enemy flyer initializer (0x00148360 - 0x001483E3). */
#include "common.h"
#include "map/map_w46_a.h"

extern void enemy_flyer_idle(MapW46ACtrl *ctrl);
extern void enemy_flyer_on_hit(MapW46ACtrl *ctrl);
extern void enemy_flyer_on_wake(MapW46ACtrl *ctrl);
extern void enemy_flyer_pause(MapW46ACtrl *ctrl);
extern void entity_set_part_flag(MapW46AActor *actor, s32 index, s8 flag);
extern s32 entity_w31_d_queue_step_handler(MapW46ACtrl *ctrl, void *handler);

void map_w46_a_flyer_init(MapW46ACtrl *ctrl) {
    ctrl->move_timer = 0;
    ctrl->on_hit_b = ctrl->on_hit_a = enemy_flyer_on_hit;
    ctrl->on_wake = enemy_flyer_on_wake;
    ctrl->on_update = enemy_flyer_pause;
    ctrl->flags |= 8;
    entity_set_part_flag(ctrl->actor, 4, 2);
    entity_set_part_flag(ctrl->actor, 5, 2);
    entity_w31_d_queue_step_handler(ctrl, enemy_flyer_idle);
}
