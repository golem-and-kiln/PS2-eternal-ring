/* Winged flyer collision-action wing attack and banking update (0x0013AEA0 - 0x0013B214). */
#ifndef ER_COLLISION_COLLISION_W39_H_H
#define ER_COLLISION_COLLISION_W39_H_H

#include "common.h"

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    f32 local[4];   /* 0x40 */
    f32 rot[4];     /* 0x50 */
    u8 pad_60[0x2C]; /* 0x60 */
    u16 state_id;   /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} CollisionW39HBone; /* 0xA0 */

typedef struct {
    CollisionW39HBone bones[16];
} CollisionW39HModel;

typedef struct {
    u8 pad_00[0x90];           /* 0x000 */
    f32 pos[4];                /* 0x090 */
    f32 rot[4];                /* 0x0A0 */
    u8 pad_B0[0x30];           /* 0x0B0 */
    CollisionW39HModel *model; /* 0x0E0 */
} CollisionW39HActor;

typedef struct {
    CollisionW39HActor *actor; /* 0x000 */
    u8 pad_04[0x20];           /* 0x004 */
    s32 action_timer;          /* 0x024 */
    u8 pad_28[0x20];           /* 0x028 */
    f32 turn_rate;             /* 0x048 */
    u8 pad_4C[0x20];           /* 0x04C */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x04];           /* 0x070 */
    s16 wait_timer;            /* 0x074 */
} CollisionW39HCtrl;

void collision_w39_h_wing_attack(CollisionW39HCtrl *ctrl, CollisionW39HActor *actor);
void collision_w39_h_flyer_update(CollisionW39HCtrl *ctrl, CollisionW39HActor *actor);

extern f32 model_flyer_turn_max_deg;
extern f32 model_flyer_bank_max_deg;

#endif
