/* Model sentinel death callback and beam position/alpha accessors. */
#include "common.h"
#include "model/model_behav.h"

extern void Vector_Add(f32 *out, f32 *vec_a, f32 *vec_b);
extern s32 effect_burst_run(void *ctrl, void *target);

// match: arg1 is s32 bone index (0x1D, 0x1A) in retail call sites
extern void gfx_find_bone_marker_pos(ModelBehavActor *actor, s32 bone_idx, f32 *out_pos);
extern s32 model_w46_i_sentinel_set_beam_alpha(ModelBehavCtrl *ctrl, f32 alpha);

void model_behav_sentinel_on_death(ModelBehavCtrl *ctrl, ModelBehavActor *target) {
    if (ctrl->step_state == 0) {
        ctrl->sub_phase = 0;
        model_w46_i_sentinel_set_beam_alpha(ctrl, 0.0f);
    }
    effect_burst_run(ctrl, target);
}

void model_behav_calc_beam_origin(f32 *out_pos, ModelBehavActor *actor) {
    f32 bone_a[4];
    f32 bone_b[4];

    gfx_find_bone_marker_pos(actor, 0x1D, bone_a);
    gfx_find_bone_marker_pos(actor, 0x1A, bone_b);
    Vector_Add(out_pos, bone_a, bone_b);
    out_pos[0] *= 0.5f;
    out_pos[1] *= 0.5f;
    out_pos[2] *= 0.5f;
}

void model_behav_update_beam_pos(ModelBehavCtrl *ctrl) {
    if (ctrl->work48.beam != NULL) {
        model_behav_calc_beam_origin(ctrl->work48.beam->pos, ctrl->actor);
    }
}

f32 model_behav_get_beam_alpha(ModelBehavCtrl *ctrl) {
    if (ctrl->work48.beam != NULL) {
        return ctrl->work48.beam->alpha;
    }
    return 1.0f;
}
