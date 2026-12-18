/* Sentinel alert callback (0x00138690). */
#include "common.h"
#include "model/model_w46_i.h"

void model_w46_i_sentinel_on_alert(ModelW46ICtrl *ctrl) {
    ctrl->sub_phase = 1;
}
