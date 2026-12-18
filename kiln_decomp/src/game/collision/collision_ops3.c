/* Sentry scout death callback and cooldown helpers (0x00143230 - 0x001432D8). */
#include "common.h"
#include "collision/collision_ops.h"

extern s32 effect_burst_run(void *ctrl, void *target);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void sentry_scout_on_death(SentryScoutCtrl *ctrl, void *target) {
    SentryMasterCtrl *master;

    if (ctrl->step_state == 0) {
        master = ctrl->master;
        master->health = 0;
        entity_w31_d_queue_step_handler(master, master->on_death);
    }
    effect_burst_run(ctrl, target);
}

void sentry_scout_set_cooldown(SentryScoutCtrl *ctrl, s32 min_val, s32 max_val) {
    s32 cooldown = entity_rand_range(min_val, max_val);

    ctrl->cooldown = cooldown;
    if (ctrl->slot_type == 0x40) {
        ctrl->cooldown = cooldown / 3;
    }
}

s32 sentry_scout_cooldown_ready(SentryScoutCtrl *ctrl) {
    return ctrl->cooldown < 1;
}
