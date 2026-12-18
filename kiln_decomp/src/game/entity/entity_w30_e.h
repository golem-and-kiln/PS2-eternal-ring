/* Entity facing, line-of-sight, bone state, and spell spawn helpers. */
#ifndef ER_ENTITY_ENTITY_W30_E_H
#define ER_ENTITY_ENTITY_W30_E_H

#include "common.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x4C]; /* 0x40 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} EntityW30EBone;    /* 0xA0 */

typedef struct {
    u8 pad_00[0x1A4];  /* 0x000 */
    u16 bone_tags[32]; /* 0x1A4 */
} EntityW30EActorMeta;

typedef struct {
    u8 pad_00[0x04];           /* 0x000 */
    u16 bone_count;            /* 0x004 */
    u8 pad_06[0x4A];           /* 0x006 */
    f32 world_mat[4][4];       /* 0x050 */
    f32 pos[4];                /* 0x090 */
    u8 pad_A0[0x40];           /* 0x0A0 */
    EntityW30EBone *bones;     /* 0x0E0 */
    u8 pad_E4[0x38];           /* 0x0E4 */
    EntityW30EActorMeta *meta; /* 0x11C */
} EntityW30EActor;

typedef struct {
    EntityW30EActor *actor; /* 0x000 */
    u8 pad_04[0x7C];        /* 0x004 */
    f32 anchor_pos[4];      /* 0x080 */
    u8 pad_90[0xA0];        /* 0x090 */
    f32 *target_pos;        /* 0x130 */
    f32 *target_rot;        /* 0x134 */
} EntityW30ECtrl;

extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern s32 entity_w36_h_clamp_pos_xz_box(f32 *out_pos, EntityW30ECtrl *ctrl, f32 *target_pos);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, EntityW30ECtrl *ctrl, f32 *pos);
extern void *entity_spawn_actor_spell(EntityW30ECtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
extern void entity_w45_e_dir_to_wrapped_angles(f32 *out_rot, f32 *dir);

s32 entity_w30_e_is_point_in_front(EntityW30EActor *actor, f32 *point);
s32 entity_w30_e_is_target_visible(EntityW30ECtrl *ctrl);
s32 entity_w30_e_has_bone_state_in_range(EntityW30EActor *actor, u32 tag_kind, s32 min_state, s32 max_state);
void *entity_w30_e_spawn_aimed_spell_at_offset(EntityW30ECtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *spawn_pos, f32 offset_y, f32 offset_xz);
void *entity_w30_e_spawn_spell_dir(EntityW30ECtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *dir);

#endif
