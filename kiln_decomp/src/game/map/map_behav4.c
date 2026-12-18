/* Map beholder beam spawn and voice allocation helpers. */
#include "common.h"
#include "map/map_behav.h"

extern void Vector_Add(f32 *out, f32 *vec_a, f32 *vec_b);
// match: retail caller passes extra f32 volume arg ignored by entity_alloc_voice
extern u8 entity_alloc_voice(MapBehavCtrl *ctrl, s32 slot, s32 param_a, f32 *pos, f32 volume);
extern void entity_free_voice(MapBehavCtrl *ctrl, s32 stop_flag);

extern void *entity_spawn_actor_spell(MapBehavCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern void entity_w31_a_bone_offset_to_world_neg(f32 *out, MapBehavActor *actor, s32 bone_idx, u8 *offset);
extern void entity_matrix_to_euler_zyx(f32 *out, f32 mat[4][4]);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);

void map_beholder_spawn_beam(MapBehavCtrl *ctrl, MapBehavActor *actor, s32 play_sfx) {
    f32 offset[4];
    f32 rot[4];

    entity_w31_a_bone_offset_to_world_neg(offset, actor, 2, map_beholder_beam_bone_offset);
    Vector_Add(offset, offset, actor->model->bones[2].mat[3]);
    entity_matrix_to_euler_zyx(rot, actor->model->bones[2].mat);
    if ((entity_spawn_actor_spell(ctrl, 0x93, 0, offset, rot) != NULL) && (play_sfx != 0)) {
        entity_play_sfx_channel_default(ctrl, 2);
    }
}

void map_beholder_set_voice(MapBehavCtrl *ctrl, s32 slot, f32 volume) {
    entity_free_voice(ctrl, 0);
    entity_alloc_voice(ctrl, slot, 0x7F, ctrl->actor->pos, volume);
}
