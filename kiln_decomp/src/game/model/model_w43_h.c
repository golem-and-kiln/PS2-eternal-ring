/* Target-band step handler dispatcher (0x00139B38 - 0x00139C28). */
#include "common.h"
#include "model/model_w43_h.h"
#include "model/model_w32_a.h"
#include "entity/entity_w31_d.h"

void *model_w43_h_queue_band_step_handler(ModelW43HCtrl *ctrl, void *band0_handler, void *band1_handler,
                                          void *band2_handler, void *band3_handler, void *band4_handler) {
    s32 band;

    band = model_w32_a_get_target_band_and_aim((ModelW32ACtrl *)ctrl);
    switch (band) {
    case 0:
        entity_w31_d_queue_step_handler((EntityW31DCtrl *)ctrl, (EntityW31DStepFn)band0_handler);
        return band0_handler;
    case 1:
        entity_w31_d_queue_step_handler((EntityW31DCtrl *)ctrl, (EntityW31DStepFn)band1_handler);
        return band1_handler;
    case 2:
        entity_w31_d_queue_step_handler((EntityW31DCtrl *)ctrl, (EntityW31DStepFn)band2_handler);
        return band2_handler;
    case 3:
        entity_w31_d_queue_step_handler((EntityW31DCtrl *)ctrl, (EntityW31DStepFn)band3_handler);
        return band3_handler;
    case 4:
        entity_w31_d_queue_step_handler((EntityW31DCtrl *)ctrl, (EntityW31DStepFn)band4_handler);
        return band4_handler;
    default:
        return NULL;
    }
}
