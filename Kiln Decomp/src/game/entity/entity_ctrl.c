/* Entity effect spawner helpers (0x0012FCA0 - 0x0012FF78). */
#include "common.h"
#include "entity/entity_ctrl.h"
#include "math/vu0.h"

// match: caller passes f32 *local_pos in $a1 instead of s32 bone_idx matching retail callsite
extern void gfx_find_bone_marker_pos(EntityCtrlActor *actor, f32 *in_pos, f32 *out_pos);
extern void *entity_spawn_actor_spell(EntityCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
// match: caller declares s32 effect_id to match callsite argument promotion
extern void *entity_w30_e_spawn_spell_dir(EntityCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *dir);
// match: caller omits trailing s32 arg to match callsite register allocation
extern void entity_w31_a_get_bone_pos_and_angles(f32 *out_pos, f32 *out_rot, EntityCtrlActor *actor);
// match: caller passes s32 args while definition takes s16/u32
extern EntityEffectNode *effect_w29_b_spawn_spell(s32 effect_id, f32 *pos, f32 *rot, s32 param_a, s32 param_b);

void *entity_ctrl_spawn_effect_at_actor(EntityCtrl *ctrl, u16 effect_id, s32 flag) {
    f32 pos[4];
    f32 rot[4];

    entity_w31_a_get_bone_pos_and_angles(pos, rot, ctrl->actor);
    return entity_spawn_actor_spell(ctrl, effect_id, flag, pos, rot);
}

void *entity_ctrl_spawn_bone_back_fx(EntityCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx) {
    f32 dir[4];

    dir[0] = -ctrl->actor->bones[bone_idx].mat[2][0];
    dir[1] = -ctrl->actor->bones[bone_idx].mat[2][1];
    dir[2] = -ctrl->actor->bones[bone_idx].mat[2][2];
    dir[3] = 0.0f;
    return entity_w30_e_spawn_spell_dir(ctrl, effect_id, flag, ctrl->actor->bones[bone_idx].mat[3], dir);
}

void entity_ctrl_spawn_bone_offset_fx(EntityCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx, f32 *dir, f32 offset_y, f32 offset_z) {
    f32 pos[4];

    entity_bone_offset_yz_to_world(pos, ctrl->actor, bone_idx, offset_y, offset_z);
    Vector_Add(pos, ctrl->actor->bones[bone_idx].mat[3], pos);
    entity_w30_e_spawn_spell_dir(ctrl, effect_id, flag, pos, dir);
}

void *entity_ctrl_spawn_bone_up_fx(EntityCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx) {
    EntityCtrlBone *bone;

    bone = &ctrl->actor->bones[bone_idx];
    return entity_w30_e_spawn_spell_dir(ctrl, effect_id, flag, bone->mat[3], bone->mat[1]);
}

void *entity_ctrl_spawn_local_effect(EntityCtrl *ctrl, u16 effect_id, s32 flag, f32 *local_pos, f32 *rot) {
    f32 world_pos[4];

    gfx_find_bone_marker_pos(ctrl->actor, local_pos, world_pos);
    return entity_spawn_actor_spell(ctrl, effect_id, flag, world_pos, rot);
}

EntityEffectNode *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot) {
    return effect_w29_b_spawn_spell(effect_id, pos, rot, 0, 0);
}

EntityEffectNode *entity_actor_spawn_local_effect(EntityCtrlActor *actor, s8 effect_id, f32 *local_pos) {
    f32 world_pos[4];

    gfx_find_bone_marker_pos(actor, local_pos, world_pos);
    return effect_w29_b_spawn_spell(effect_id, world_pos, actor->rot, 0, 0);
}

void entity_spawn_effect_type_7e(f32 *pos, s32 param_a) {
    EntityEffectNode *node;

    node = effect_w29_b_spawn_spell(0x7E, pos, pos, 0, 0);
    if (node != NULL) {
        node->param_a = param_a;
    }
}
