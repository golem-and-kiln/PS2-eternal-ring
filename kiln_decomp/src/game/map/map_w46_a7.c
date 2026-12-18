/* Map sentry initializer (0x001498D8 - 0x0014991B). */
#include "common.h"
#include "map/map_w46_a.h"

extern s32 entity_w31_d_queue_step_handler(MapW46ACtrl *ctrl, void *handler);
extern void map_sentry_action_idle(MapW46ACtrl *ctrl);
extern void map_sentry_cleanup(MapW46ACtrl *ctrl, MapW46AActor *actor);
extern void map_sentry_on_die(MapW46ACtrl *ctrl, void *target);
extern void map_sentry_on_hit(MapW46ACtrl *ctrl);

void map_w46_a_sentry_init(MapW46ACtrl *ctrl) {
    ctrl->on_update = map_sentry_cleanup;
    ctrl->on_hit_b = ctrl->on_hit_a = map_sentry_on_hit;
    ctrl->on_damage = map_sentry_on_die;
    ctrl->flags |= 8;
    entity_w31_d_queue_step_handler(ctrl, map_sentry_action_idle);
}
