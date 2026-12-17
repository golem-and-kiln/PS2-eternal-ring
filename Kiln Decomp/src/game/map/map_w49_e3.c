/* Map object melee/ranged attack step helper (0x0014C658 - 0x0014C740). */
#include "common.h"
#include "map/map_w49_e.h"

extern s32 entity_act_c_blend_or_play(MapW49ECtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(MapW49EActor *actor, s32 channel, s32 anim_id);
extern f32 entity_act_h_rand_signed_range_f32(f32 base_val, f32 range_val);
extern void *entity_w30_e_spawn_aimed_spell_at_offset(MapW49ECtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *spawn_pos, f32 offset_y, f32 offset_xz);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);

s32 map_w49_e_mapobj_attack_step(MapW49ECtrl *ctrl, s32 anim_id, s32 timer) {
    s32 bone_idx;
    f32 offset_xz;

    if (entity_act_c_blend_or_play(ctrl, 0, anim_id & 0xFF, timer, 8, 0.4f, 0) != 0) {
        if (ctrl->actor->model->bones[0x11].state_id == 0xC) {
            entity_play_sfx_channel_default(ctrl, 2);
            bone_idx = (anim_id == 8) ? 0x11 : 0x17;
            offset_xz = entity_act_h_rand_signed_range_f32(10.0f, map_w49_e_spell_offset_max);
            entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0xA4, 0, ctrl->actor->model->bones[bone_idx].mat[3], 0.0f, offset_xz);
        }
        if (entity_act_c_is_anim_finished(ctrl->actor, 0, anim_id) != 0) {
            return 1;
        }
    }
    return 0;
}
