/* Bone FX handle release helpers (0x001441B0 - 0x00144217). */
#include "common.h"
#include "collision/collision_ai.h"

void bone_fx_release_all(BoneFxSetCtrl *ctrl) {
    bone_fx_release(&ctrl->primary_fx[0]);
    bone_fx_release(&ctrl->primary_fx[2]);
    bone_fx_release(&ctrl->primary_fx[1]);
    bone_fx_release(&ctrl->aux_fx[1]);
    bone_fx_release(&ctrl->aux_fx[0]);
}

void bone_fx_release(BoneFxHandle **handle_ptr) {
    BoneFxHandle *handle;

    handle = *handle_ptr;
    if (handle != NULL) {
        *handle_ptr = NULL;
        handle->remove_flag = 1;
    }
}
