/* Colossus bone effect spawn and position update (0x00144100 - 0x001441AB). */
#include "common.h"
#include "map/map_w47_j.h"
#include "math/vu0.h"

// match: caller receives void * without entity_ctrl.h EntityEffectNode typedef
extern void *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);

void map_w47_j_colossus_update_bone_fx(MapW47JActor *actor, MapW47JFxHandle **fx_slot, s32 bone_index, f32 *offset) {
    f32 local_pos[4];
    MapW47JFxHandle *fx_handle;
    MapW47JFxPos *pos_ref;

    fx_handle = *fx_slot;
    if (fx_handle == NULL) {
        effect_particle_params.fade = 0x1B;
        fx_handle = entity_spawn_effect_simple(0x2B, actor->pos, actor->rot);
        if (fx_handle == NULL) {
            return;
        }
        *fx_slot = fx_handle;
    }
    pos_ref = fx_handle->pos_ref;
    Vector_ApplyMatrix(local_pos, actor->model->bones[bone_index].mat, offset);
    Vector_Add(pos_ref->pos, local_pos, actor->model->bones[bone_index].mat[3]);
}
