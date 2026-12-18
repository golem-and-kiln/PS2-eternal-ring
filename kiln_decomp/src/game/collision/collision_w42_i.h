/* Boss close-range strike collision-action step handler (0x0013C750 - 0x0013C9A3). */
#ifndef ER_COLLISION_COLLISION_W42_I_H
#define ER_COLLISION_COLLISION_W42_I_H

#include "common.h"

typedef struct {
    u8 pad_00[0x8C]; /* 0x00 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} CollisionW42IBone;

typedef struct {
    CollisionW42IBone bones[4]; /* 0x000 */
} CollisionW42IModel;

typedef struct {
    u8 pad_00[0xE0];           /* 0x000 */
    CollisionW42IModel *model; /* 0x0E0 */
    u8 pad_E4[0x63];           /* 0x0E4 */
    u8 anim_flags;             /* 0x147 */
} CollisionW42IActor;

typedef struct {
    u8 pad_00[0x08];   /* 0x00 */
    s8 hit_flag;       /* 0x08 */
    u8 pad_09[0x07];   /* 0x09 */
    s32 state_timer;   /* 0x10 */
    s32 patrol_timer;  /* 0x14 */
    u8 pad_18[0x54];   /* 0x18 */
    s16 step_timer;    /* 0x6C */
    s16 step_state;    /* 0x6E */
    u8 pad_70[0x04];   /* 0x70 */
    s16 recover_timer; /* 0x74 */
} CollisionW42ICtrl;

void collision_w42_i_boss_strike(CollisionW42ICtrl *ctrl, CollisionW42IActor *actor);

#endif
