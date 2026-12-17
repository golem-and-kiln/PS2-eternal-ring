/* Entity target-band dispatchers (0x00131090 - 0x001313A8). */
#include "common.h"
#include "entity/entity_w41_b.h"

extern s32 entity_eval_target_range(EntityW41BCtrl *ctrl, EntityW41BTargetRange *range);
extern s32 entity_set_step_handler(EntityW41BCtrl *ctrl, EntityW41BStepFn handler, s32 call_now);

s32 entity_w41_b_pick_band_value(EntityW41BCtrl *ctrl, s32 val0, s32 val1, s32 val2, s32 val3, s32 val4) {
    switch (entity_eval_target_range(ctrl, &ctrl->target_range)) {
    case 0:
        return val0;
    case 1:
        return val1;
    case 2:
        return val2;
    case 3:
        return val3;
    case 4:
        return val4;
    default:
        return 0;
    }
}

EntityW41BStepFn entity_w41_b_set_band_step_handler(EntityW41BCtrl *ctrl, EntityW41BStepFn fn0, EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4) {
    EntityW41BStepFn selected;

    selected = fn4;
    switch (entity_eval_target_range(ctrl, &ctrl->target_range)) {
    case 0:
        selected = fn0;
        break;
    case 1:
        selected = fn1;
        break;
    case 2:
        selected = fn2;
        break;
    case 3:
        selected = fn3;
        break;
    case 4:
        break;
    default:
        selected = NULL;
        break;
    }
    entity_set_step_handler(ctrl, selected, 0);
    return selected;
}

EntityW41BStepFn entity_w41_b_call_band_handler(EntityW41BCtrl *ctrl, EntityW41BStepFn fn0, EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4) {
    EntityW41BStepFn selected;

    selected = fn4;
    switch (entity_eval_target_range(ctrl, &ctrl->target_range)) {
    case 0:
        selected = fn0;
        break;
    case 1:
        selected = fn1;
        break;
    case 2:
        selected = fn2;
        break;
    case 3:
        selected = fn3;
        break;
    case 4:
        break;
    default:
        selected = NULL;
        break;
    }
    if (selected != NULL) {
        selected(ctrl, ctrl->actor);
    }
    return selected;
}

EntityW41BStepFn entity_w41_b_change_band_step_handler(EntityW41BCtrl *ctrl, EntityW41BStepFn fn0, EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4) {
    EntityW41BStepFn selected;

    selected = fn4;
    switch (entity_eval_target_range(ctrl, &ctrl->target_range)) {
    case 0:
        selected = fn0;
        break;
    case 1:
        selected = fn1;
        break;
    case 2:
        selected = fn2;
        break;
    case 3:
        selected = fn3;
        break;
    case 4:
        break;
    default:
        selected = NULL;
        break;
    }
    if (selected != ctrl->step_fn) {
        entity_set_step_handler(ctrl, selected, 0);
    } else {
        selected = NULL;
    }
    return selected;
}
