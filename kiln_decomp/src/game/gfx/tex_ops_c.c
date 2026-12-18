/* Model animation timer completion query. */
#include "common.h"
#include "gfx/tex_ops_c.h"

s32 tex_ops_c_is_anim_finished(TexOpsCModelInstance *model) {
    TexOpsCAnimState *anim = model->anim;

    return anim->frame_timer >= anim->headers[anim->active_slot]->duration;
}
