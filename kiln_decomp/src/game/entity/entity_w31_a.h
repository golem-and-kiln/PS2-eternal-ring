/* Entity bone transforms, aim angles, and spell spawn helpers. */
#ifndef ER_ENTITY_ENTITY_W31_A_H
#define ER_ENTITY_ENTITY_W31_A_H

#include "common.h"
#include <libvu0.h>

typedef struct EntityW31ABone {
    sceVu0FMATRIX mat;              /* 0x00 */
    sceVu0FVECTOR pos;              /* 0x40 */
    sceVu0FVECTOR rot;              /* 0x50 */
    sceVu0FVECTOR scale;            /* 0x60 */
    struct EntityW31ABone *child;   /* 0x70 */
    struct EntityW31ABone *sibling; /* 0x74 */
    u8 pad_78[0x28];                /* 0x78 */
} EntityW31ABone;                   /* 0xA0 */

typedef struct {
    u8 pad_00[0x50];         /* 0x00 */
    sceVu0FMATRIX world_mat; /* 0x50 */
    sceVu0FVECTOR pos;       /* 0x90 */
    sceVu0FVECTOR rot;       /* 0xA0 */
    sceVu0FVECTOR scale;     /* 0xB0 */
    u8 pad_C0[0x20];         /* 0xC0 */
    EntityW31ABone *bones;   /* 0xE0 */
} EntityW31AActor;

typedef struct {
    EntityW31AActor *actor;   /* 0x000 */
    u8 pad_04[0x7C];          /* 0x004 */
    sceVu0FVECTOR anchor_pos; /* 0x080 */
    u8 pad_90[0xA0];          /* 0x090 */
    f32 *target_pos;          /* 0x130 */
    f32 *target_rot;          /* 0x134 */
} EntityW31ACtrl;

extern sceVu0FMATRIX identity_matrix;

extern void Matrix_Multiply(void *dst, void *lhs, void *rhs);
extern void ModelXform_BuildInstanceMatrix(EntityW31AActor *actor);
extern void ModelXform_BuildXyzViewMatrix(EntityW31AActor *actor, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_ApplyMatrix(f32 *dst, void *matrix, f32 *src);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void *effect_w29_b_spawn_spell(s16 effect_id, f32 *pos, f32 *rot, s32 param_a, u32 param_b);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *in_mat);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern void entity_ctrl_calc_aim_angles(EntityW31ACtrl *ctrl, f32 *out_angles, f32 *from_pos);
extern void tex_ops_c_calc_part_angles(EntityW31AActor *actor, s32 part_id, f32 *out_angles);
extern void *entity_spawn_actor_spell(EntityW31ACtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);

void *entity_w31_a_spawn_aimed_bone_spell(EntityW31ACtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx, f32 *local_offset);
void entity_w31_a_spawn_bone_spell_simple(s8 effect_id, EntityW31AActor *actor, s32 bone_idx, f32 *local_offset);
void entity_w31_a_build_actor_view_matrix(EntityW31AActor *actor);
void entity_w31_a_update_actor_matrices(EntityW31AActor *actor);
void entity_w31_a_build_bone_matrix(EntityW31ABone *bone, sceVu0FMATRIX parent_mat);
void entity_w31_a_update_bone_tree(EntityW31ABone *bone, sceVu0FMATRIX parent_mat);
void entity_w31_a_bone_offset_to_local(f32 *out_vec, EntityW31AActor *actor, s32 bone_idx, f32 *in_vec);
void entity_w31_a_bone_offset_to_world_neg(f32 *out_vec, EntityW31AActor *actor, s32 bone_idx, f32 *in_vec);
void entity_w31_a_actor_forward_offset(f32 *out_vec, EntityW31AActor *actor, f32 offset_z);
void entity_w31_a_copy_bone_matrix(sceVu0FMATRIX out_mat, EntityW31AActor *actor, s32 bone_idx);
void entity_w31_a_copy_bone_pos(f32 *out_pos, EntityW31AActor *actor, s32 bone_idx);
void entity_w31_a_get_bone_pos_and_angles(f32 *out_pos, f32 *out_angles, EntityW31AActor *actor, s32 bone_idx);
void entity_w31_a_world_to_bone_local(f32 *out_vec, EntityW31AActor *actor, s32 bone_idx, f32 *world_pos);
f32 entity_w31_a_calc_bone_aim_yaw_wrapped(EntityW31AActor *actor, s32 bone_idx, f32 *target_pos);
f32 entity_w31_a_calc_target_yaw_diff(EntityW31ACtrl *ctrl, f32 *from_pos);

#endif
