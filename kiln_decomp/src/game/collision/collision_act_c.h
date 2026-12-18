/* Serpent tail pitch easing, bone aim clamping, and boss part callbacks (0x0013FF70 - 0x00140A1F). */
#ifndef ER_COLLISION_COLLISION_ACT_C_H
#define ER_COLLISION_COLLISION_ACT_C_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    f32 local_pos[4];/* 0x40 */
    f32 euler[4];    /* 0x50 */
    u8 pad_60[0x40]; /* 0x60 */
} CollisionActCBone; /* 0xA0 */

typedef struct {
    CollisionActCBone bones[25]; /* 0x000 */
} CollisionActCModel;

typedef struct {
    u8 pad_00[0x90];           /* 0x000 */
    f32 pos[4];                /* 0x090 */
    f32 rot[4];                /* 0x0A0 */
    u8 pad_B0[0x30];           /* 0x0B0 */
    CollisionActCModel *model; /* 0x0E0 */
} CollisionActCActor;

typedef struct CollisionActCCtrl CollisionActCCtrl;

struct CollisionActCCtrl {
    CollisionActCActor *actor; /* 0x000 */
    u8 pad_04[0x54];           /* 0x004 */
    union {
        u64 raw;
        struct {
            u16 pad_58;
            u8 state_flags;    /* 0x05A */
        } bytes;
    } status_flags;            /* 0x058 */
    u8 hit_active;             /* 0x060 */
    u8 pad_61[0x03];           /* 0x061 */
    s16 life_timer;            /* 0x064 */
    s16 hit_damage;            /* 0x066 */
    u8 pad_68[0x58];           /* 0x068 */
    void *on_spawn;            /* 0x0C0 */
    void *on_damage;           /* 0x0C4 */
    void *on_die;              /* 0x0C8 */
    void *on_step;             /* 0x0CC */
    u8 pad_D0[0x18];           /* 0x0D0 */
    CollisionActCCtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x44];           /* 0x0EC */
    f32 *target_pos;           /* 0x130 */
};

s32 collision_act_c_ease_tail_pitch_zero(CollisionActCCtrl *ctrl, CollisionActCActor *actor, f32 rate);
void collision_act_c_calc_head_target(f32 *out_pos, CollisionActCCtrl *ctrl, CollisionActCActor *actor);
void collision_act_c_debug_move_head(f32 *out_pos, CollisionActCCtrl *ctrl, CollisionActCActor *actor);
void collision_act_c_clamp_bone_euler(f32 *out_euler, f32 *dir, f32 max_pitch, f32 max_yaw, f32 unused_roll);
void collision_act_c_part_idle(void);
void collision_act_c_part_update(CollisionActCCtrl *ctrl, CollisionActCActor *actor);
void collision_act_c_part_on_hit(CollisionActCCtrl *ctrl);

extern sceVu0FMATRIX identity_matrix;
extern s32 pad_debug_buttons_held;
extern f32 collision_debug_head_move_step;
extern f32 serpent_head_close_y_offset;
extern f32 serpent_boss_head_target_offset_z;
extern f32 serpent_boss_close_range;
extern const f32 serpent_debug_head_min_offset[];
extern const f32 serpent_debug_move_max_delta[];

#endif
