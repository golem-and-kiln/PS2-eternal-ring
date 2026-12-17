/* Entity spatial targeting, bone aiming, movement, state, and RNG helpers. */
#ifndef ER_ENTITY_ENTITY_UTIL_H
#define ER_ENTITY_ENTITY_UTIL_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 mat[4][4];     /* 0x00 */
    f32 local_pos[4];  /* 0x40 */
    f32 rot[4];        /* 0x50 */
    u8 pad_60[0x40];   /* 0x60 */
} EntityUtilBone;      /* 0xA0 */

typedef struct EntityUtilCtrl EntityUtilCtrl;

typedef struct {
    u8 pad_00[0x0C];        /* 0x00 */
    EntityUtilCtrl *ctrl;   /* 0x0C */
    u8 pad_10[0x40];        /* 0x10 */
    f32 world_mat[4][4];    /* 0x50 */
    f32 pos[4];             /* 0x90 */
    f32 rot[4];             /* 0xA0 */
    u8 pad_B0[0x30];        /* 0xB0 */
    EntityUtilBone *bones;  /* 0xE0 */
} EntityUtilActor;

typedef void (*EntityUtilStepFn)(EntityUtilCtrl *ctrl, EntityUtilActor *actor);

struct EntityUtilCtrl {
    EntityUtilActor *actor;        /* 0x000 */
    u16 entity_id;                 /* 0x004 */
    u8 pad_06[0x4A];               /* 0x006 */
    f32 height_offset;             /* 0x050 */
    f32 max_height;                /* 0x054 */
    u16 pad_58;                    /* 0x058 */
    u8 flags;                      /* 0x05A */
    u8 sub_flag;                   /* 0x05B */
    s16 reset_flag;                /* 0x05C */
    u8 pad_5E[6];                  /* 0x05E */
    s16 health;                    /* 0x064 */
    u8 pad_66[6];                  /* 0x066 */
    u16 step_timer;                /* 0x06C */
    u16 step_state;                /* 0x06E */
    u16 prev_step_timer;           /* 0x070 */
    u16 prev_step_state;           /* 0x072 */
    s16 wait_limit;                /* 0x074 */
    u8 pad_76[0x1A];               /* 0x076 */
    f32 velocity[4];               /* 0x090 */
    u8 pad_A0[0x18];               /* 0x0A0 */
    EntityUtilStepFn step_fn;      /* 0x0B8 */
    EntityUtilStepFn prev_step_fn; /* 0x0BC */
    u8 pad_C0[0x28];               /* 0x0C0 */
    EntityUtilCtrl *parent;        /* 0x0E8 */
    EntityUtilCtrl *child;         /* 0x0EC */
    EntityUtilCtrl *sibling;       /* 0x0F0 */
    u8 pad_F4[0x3C];               /* 0x0F4 */
    f32 *target_pos;               /* 0x130 */
};

typedef struct {
    f32 max_y;         /* 0x00 */
    f32 max_angle;     /* 0x04 */
    f32 thresholds[4]; /* 0x08 */
} EntityTargetRange;

typedef struct {
    f32 pitch_min;     /* 0x00 */
    f32 pitch_max;     /* 0x04 */
    f32 yaw_min;       /* 0x08 */
    f32 yaw_max;       /* 0x0C */
} EntityAimLimits;

typedef struct {
    f32 rate_x;        /* 0x00 */
    f32 rate_y;        /* 0x04 */
    f32 rate_z;        /* 0x08 */
} EntityTurnRates;

s32 entity_get_bone_target_band(EntityUtilActor *actor, s32 bone_idx, EntityTargetRange *range);
void entity_dir_from_player(f32 *out_dir, f32 *pos);
void entity_actor_move_local(EntityUtilActor *actor, f32 *local_delta);
void entity_actor_move_forward(EntityUtilActor *actor, f32 speed);
void entity_actor_move_strafe(EntityUtilActor *actor, f32 strafe_speed, f32 forward_speed);
f32 entity_set_velocity_toward(EntityUtilCtrl *ctrl, f32 *target_pos, f32 speed);
f32 entity_ctrl_add_local_velocity(EntityUtilCtrl *ctrl, f32 *local_delta, f32 max_speed);
f32 entity_clamp_vector_length(f32 *vec, f32 max_len);
f32 entity_ctrl_add_forward_xz_vel(EntityUtilCtrl *ctrl, f32 speed, f32 max_speed);
f32 entity_ctrl_add_strafe_xz_vel(EntityUtilCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
s32 entity_ctrl_apply_vertical_step(EntityUtilCtrl *ctrl, f32 delta_y);
s32 entity_lerp_actor_yaw(EntityUtilCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
void entity_turn_toward_pos(EntityUtilCtrl *ctrl, f32 *target_pos, f32 turn_rate);
void entity_build_xz_basis(f32 (*out_mat)[4], f32 *from_pos, f32 *to_pos);
void entity_aim_bone_euler(EntityUtilActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, EntityTurnRates *rates);
void entity_aim_bone_clamped_deg(EntityUtilActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, f32 *limits_deg, f32 rate);
void entity_calc_aim_euler(f32 *out_euler, EntityUtilBone *parent_bone, f32 *local_offset, f32 *target_pos, EntityAimLimits *limits);
f32 entity_ping_pong_deg(s32 *angle_deg, s32 *dir_sign, s32 step_deg, s32 min_deg, s32 max_deg);
void entity_set_step_state(EntityUtilCtrl *ctrl, EntityUtilStepFn handler, s16 wait_limit);
s32 entity_set_step_handler(EntityUtilCtrl *ctrl, EntityUtilStepFn handler, s32 call_now);
EntityUtilCtrl *entity_find_nearest_peer_node(EntityUtilCtrl *ctrl, EntityUtilCtrl *node, f32 *best_dist);
s32 entity_rand_range(s32 min_val, s32 max_val);
s32 entity_rand_signed_range(s32 min_val, s32 max_val);
f32 entity_rand_range_f32(f32 min_val, f32 max_val);

extern f32 game_camera[];
extern sceVu0FVECTOR entity_unit_up_vec;

#endif
