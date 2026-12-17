/* Entity step-state dispatch, wait timer, no-op callbacks, and event dispatch (0x00132020 - 0x00132108). */
#include "common.h"
#include "entity/entity_w43_j.h"

s32 entity_w43_j_run_step_and_check_changed(EntityW43JCtrl *ctrl) {
    ctrl->step_fn(ctrl);
    return ctrl->prev_step_fn != ctrl->step_fn;
}

s32 entity_w43_j_tick_wait_timer(EntityW43JCtrl *ctrl) {
    if (ctrl->wait_limit == 0 || --ctrl->wait_limit == 0) {
        entity_w31_d_queue_step_handler(ctrl, ctrl->step_fn);
        return 0;
    }
    return 1;
}

void entity_w43_j_noop_a(void) {
}

void entity_w43_j_noop_b(void) {
}

void entity_w43_j_dispatch_event(EntityW43JCtrl *ctrl, u16 event_flags) {
    if (event_flags & 0x10) {
        entity_act_e_init_targets(ctrl);
    }
    if (ctrl->event_fn != NULL) {
        ctrl->event_fn(ctrl, event_flags);
    }
}
