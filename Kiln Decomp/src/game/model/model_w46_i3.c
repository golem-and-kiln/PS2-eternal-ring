/* Sentinel beam alpha update helper (0x001387C0). */
#include "common.h"
#include "model/model_w46_i.h"

s32 model_w46_i_sentinel_set_beam_alpha(ModelW46ICtrl *ctrl, f32 alpha) {
    ModelW46IBeam *beam = ctrl->beam;

    if (beam != NULL) {
        beam->yaw = ctrl->actor->rot[1];
        beam->alpha = alpha;
        if (alpha >= 1.0f) {
            ctrl->beam = NULL;
        }
        return 1;
    }
    return 0;
}
