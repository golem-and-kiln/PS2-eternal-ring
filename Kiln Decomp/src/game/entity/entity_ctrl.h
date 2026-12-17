/* Entity motion triggers, effect spawners, local transforms, and targeting helpers. */
#ifndef ER_ENTITY_ENTITY_CTRL_H
#define ER_ENTITY_ENTITY_CTRL_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x60]; /* 0x40 */
} EntityCtrlBone;   /* 0xA0 */

typedef struct {
    u8 pad_00[0x50];       /* 0x00 */
    f32 world_mat[4][4];   /* 0x50 */
    f32 pos[4];            /* 0x90 */
    f32 rot[4];            /* 0xA0 */
    u8 pad_B0[0x30];       /* 0xB0 */
    EntityCtrlBone *bones; /* 0xE0 */
} EntityCtrlActor;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    s32 param_a;     /* 0x10 */
    s32 param_b;     /* 0x14 */
    u8 pad_18[0x18]; /* 0x18 */
    f32 scale;       /* 0x30 */
} EntityEffectNode;

typedef struct {
    f32 max_y;         /* 0x00 */
    f32 max_angle;     /* 0x04 */
    f32 thresholds[4]; /* 0x08 */
} EntityCtrlTargetRange;

typedef struct {
    EntityCtrlActor *actor;           /* 0x000 */
    u8 pad_04[0x12C];                 /* 0x004 */
    f32 *target_pos;                  /* 0x130 */
    u8 pad_134[4];                    /* 0x134 */
    EntityCtrlTargetRange target_range; /* 0x138 */
} EntityCtrl;

void *entity_ctrl_spawn_effect_at_actor(EntityCtrl *ctrl, u16 effect_id, s32 flag);
void *entity_ctrl_spawn_bone_back_fx(EntityCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx);
void entity_ctrl_spawn_bone_offset_fx(EntityCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx, f32 *dir, f32 offset_y, f32 offset_z);
void *entity_ctrl_spawn_bone_up_fx(EntityCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx);
void *entity_ctrl_spawn_local_effect(EntityCtrl *ctrl, u16 effect_id, s32 flag, f32 *local_pos, f32 *rot);
EntityEffectNode *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);
EntityEffectNode *entity_actor_spawn_local_effect(EntityCtrlActor *actor, s8 effect_id, f32 *local_pos);
void entity_spawn_effect_type_7e(f32 *pos, s32 param_a);
void entity_actor_calc_local_delta(f32 *out_delta, EntityCtrlActor *actor, f32 *local_delta);
void entity_actor_calc_forward_delta(f32 *out_delta, EntityCtrlActor *actor, f32 speed);
void entity_actor_calc_strafe_delta(f32 *out_delta, EntityCtrlActor *actor, f32 strafe_speed, f32 forward_speed);
void entity_bone_offset_xz_to_world(f32 *out_pos, EntityCtrlActor *actor, s32 bone_idx, f32 offset_x, f32 offset_z);
void entity_bone_offset_yz_to_world(f32 *out_pos, EntityCtrlActor *actor, s32 bone_idx, f32 offset_y, f32 offset_z);
void entity_actor_world_to_local_delta(f32 *out_delta, EntityCtrlActor *actor, f32 *local_delta);
f32 entity_ctrl_abs_target_angle(EntityCtrl *ctrl, f32 *pos);
f32 entity_ctrl_yaw_diff_to_target(EntityCtrl *ctrl);
f32 entity_ctrl_abs_yaw_diff_to_target(EntityCtrl *ctrl);
f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
f32 entity_actor_yaw_diff_to_pos(EntityCtrlActor *actor, f32 *target_pos);
f32 entity_actor_yaw_turn_sign(EntityCtrlActor *actor, f32 *target_pos);
f32 entity_actor_yaw_turn_step(EntityCtrlActor *actor, f32 *target_pos, f32 step);
void entity_calc_pitch_yaw_angles(f32 *out_angles, f32 *from_pos, f32 *to_pos);
void entity_ctrl_calc_aim_angles(EntityCtrl *ctrl, f32 *out_angles, f32 *from_pos);
f32 entity_ctrl_dist_3d_to_target(EntityCtrl *ctrl);
f32 entity_ctrl_abs_height_diff_ref(EntityCtrl *ctrl);
f32 entity_ctrl_dist_xz_to_target(EntityCtrl *ctrl);
s32 entity_ctrl_get_target_band(EntityCtrl *ctrl);
void entity_dir_xz_from_player(f32 *out_dir, f32 *from_pos);

extern f32 game_camera[];
extern f32 player_eye_height_offset[];

#endif
