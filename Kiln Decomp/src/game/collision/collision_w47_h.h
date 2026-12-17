/* Flying enemy attack, fall, and part-check behaviors (0x0013E410 - 0x0013E8C7). */
#ifndef ER_COLLISION_COLLISION_W47_H_H
#define ER_COLLISION_COLLISION_W47_H_H

#include "common.h"

#define COLLISION_W47_H_SPR_BASE 0x70000000
#define COLLISION_W47_H_COLLISION ((CollisionW47HCollisionResult *)COLLISION_W47_H_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit;      /* 0x10 */
    f32 distance; /* 0x14 */
} CollisionW47HCollisionResult;

typedef struct {
    u8 pad_00[0x90];   /* 0x000 */
    f32 pos[4];        /* 0x090 */
    f32 rot[4];        /* 0x0A0 */
} CollisionW47HActor;

typedef struct CollisionW47HCtrl CollisionW47HCtrl;

struct CollisionW47HCtrl {
    CollisionW47HActor *actor; /* 0x000 */
    u8 pad_04[0x04];           /* 0x004 */
    s8 anim_id;                /* 0x008 */
    u8 pad_09[0x04];           /* 0x009 */
    s8 voice_active;           /* 0x00D */
    u8 pad_0E[0x4C];           /* 0x00E */
    u8 flags_5a;               /* 0x05A */
    u8 pad_5B[0x0F];           /* 0x05B */
    s16 part_state;            /* 0x06A */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x20];           /* 0x070 */
    f32 velocity[4];           /* 0x090 */
    u8 pad_A0[0x10];           /* 0x0A0 */
    f32 fall_accel;            /* 0x0B0 */
    u8 pad_B4[0x34];           /* 0x0B4 */
    CollisionW47HCtrl *parent; /* 0x0E8 */
    CollisionW47HCtrl *child;  /* 0x0EC */
    CollisionW47HCtrl *sibling;/* 0x0F0 */
    u8 pad_F4[0x3C];           /* 0x0F4 */
    f32 *target_pos;           /* 0x130 */
};

typedef struct {
    u8 pad_00[0xDC]; /* 0x000 */
    f32 radius;      /* 0x0DC */
    f32 height;      /* 0x0E0 */
    u8 pad_E4[0x08]; /* 0x0E4 */
    f32 eye_height;  /* 0x0EC */
} CollisionW47HRenderWork;

void collision_w47_h_flyer_attack(CollisionW47HCtrl *ctrl, CollisionW47HActor *actor);
void collision_w47_h_fall_and_deactivate(CollisionW47HCtrl *ctrl, CollisionW47HActor *actor);
s32 collision_w47_h_all_parts_clear(CollisionW47HCtrl *ctrl);

extern CollisionW47HRenderWork player_render_work;
extern f32 flyer_attack_dash_speed;
extern f32 flyer_attack_speed_decay;
extern f32 flyer_attack_stop_speed;

#endif
