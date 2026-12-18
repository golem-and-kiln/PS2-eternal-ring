/* Winged flyer fall and peer steering collision-action helpers (0x0013B2B0 - 0x0013B5AF). */
#ifndef ER_COLLISION_COLLISION_W47_G_H
#define ER_COLLISION_COLLISION_W47_G_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
    f32 rot[4];      /* 0x0A0 */
} CollisionW47GActor;

typedef struct {
    CollisionW47GActor *actor; /* 0x000 */
    u8 pad_04[0x44];           /* 0x004 */
    f32 turn_rate;             /* 0x048 */
    u8 pad_4C[0x20];           /* 0x04C */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x20];           /* 0x070 */
    f32 velocity[4];           /* 0x090 */
    u8 pad_A0[0x10];           /* 0x0A0 */
    f32 accel_y;               /* 0x0B0 */
} CollisionW47GCtrl;

void collision_w47_g_flyer_fall_step(CollisionW47GCtrl *ctrl, CollisionW47GActor *actor);
s32 collision_w47_g_steer_from_front_peer(CollisionW47GCtrl *ctrl, CollisionW47GActor *actor);

extern f32 model_flyer_turn_max_deg;
extern f32 model_flyer_turn_accel_deg;

#endif
